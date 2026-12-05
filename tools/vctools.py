#!/usr/bin/env python3
"""Run Visual C++ 4.2's tools for build.py, check.py, gen_data.py and mklibs.py, by one of two routes.

  native     tools/vcnative.sh and tools/linknative.sh: the tools translated to arm64 code (tools/native/setup.py).
             Only on an arm64 Mac, and the default there when they are set up (build/native, or NATIVE_DIR)
  microsoft  Microsoft's own CL, LIB, CVTRES and LINK from your VC 4.2 (reference/msvc42/MSDEV): directly on Windows,
             and through Wine or CrossOver on macOS and Linux. The default everywhere else
build.py takes --tools; the others read VC_TOOLS (native or microsoft). Both routes get the same commands, options and
response files. Paths with spaces are refused: VC 4.2 breaks on them.

The microsoft route copies the programs to build/vctools/BIN and puts MSVCRT40.DLL 4.10.6038 from the VC 4.2 disc
(MSDEV\\REDIST\\ANSI, SHA-1 DLL_SHA1) beside them: without it, LINK gives another order of the imports. You give its path with
--msvcrt40, or put it in reference/msvc42_redist/MSVCRT40.DLL. The time stamps of the exe come from the tools' clock, so
setup also builds two small DLLs with your own VC 4.2, from tools/vctools_clock.c (no Microsoft bytes are in the repository):
  MSVCRT40.DLL  every export is forwarded to the disc's DLL (renamed REAL_DLL), except time() and malloc(): LINK, CL and the rest
  CRTDLL.DLL    CVTRES's imports are forwarded to the system's CRTDLL, except time()
time() gives the number in VC42_TIME (MSVCRT40.DLL) or VC42_RESTIME (CRTDLL.DLL) when it is set, and otherwise the real
clock. build.py's LINKNATIVE_TIME and LINKNATIVE_RESTIME become those two. Nothing is changed in the exe after the link.
malloc() is the real one, with the block zero-filled (ZERO_MALLOC): LINK 4.20 never sets the 3 Reserved bytes of the
IMAGE_DEBUG_MISC record it writes with /DEBUG, a malloc(0x110) block, so they would keep whatever the heap held before,
which depends on the paths of the build.

Usage: vctools.py setup [--msvcrt40 PATH]      make build/vctools again (build.py does it when it isn't ready)
       vctools.py check                         say whether build/vctools is ready
       vctools.py run PROGRAM [args...]         run CL.EXE, LIB.EXE, LINK.EXE or CVTRES.EXE in the current folder
Wine: WINE is the wine program. Without it: CrossOver's when CX_BOTTLE names a bottle, otherwise wine on the PATH, and
then CrossOver's. WINEPREFIX is the prefix, or CX_BOTTLE names a CrossOver bottle. Wine is kept quiet and gets no display driver.
VCTOOLS_DIR: another folder than build/vctools (tests use it).

Limits: every program that this file starts (limited_run) runs in a process group of its own, with limits that the
kernel enforces, set in the child before the program starts: CPU_SECONDS of CPU time, FILE_BYTES for any one file it
writes, and no core files. A time limit (wall clock) ends the whole group. On POSIX a small watcher process ends every
group that is still running when the Python program that started them ends in any way, even when it is killed.
Windows can't do the same without other packages: there a program gets a process group of its own and the time limit,
and at the time limit or at a normal end of Python, taskkill ends it and what it started. CPU and file size are not
limited there, and a Python program that is killed leaves its programs running. tools/limits_test.py watches each limit.
"""
import argparse
import atexit
import hashlib
import os
import platform
import shutil
import signal
import struct
import subprocess
import sys
import threading

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
VC = os.path.join(ROOT, 'reference', 'msvc42', 'MSDEV')
DLL_SHA1 = 'b6d1ac4d9f165403898531341d13885c770d4177'      # MSVCRT40.DLL 4.10.6038, 326,656 bytes
DLL_PLACE = os.path.join(ROOT, 'reference', 'msvc42_redist', 'MSVCRT40.DLL')
REAL_DLL = 'RT40REAL.DLL'                                     # the disc's DLL, renamed, beside the proxy
OWN = ('time', 'malloc')                                      # the MSVCRT40 proxy's own exports; the rest are forwarded
PROGRAMS = ['CL.EXE', 'C1.EXE', 'C2.EXE', 'LINK.EXE', 'LIB.EXE', 'CVTRES.EXE', 'MSPDB41.DLL',
            'C1.ERR', 'C23.ERR', 'CL.ERR', 'CL32.MSG', 'CVTRES.ERR', 'CVPACK.EXE', 'CVPACK.ERR']   # LINK /DEBUG starts CVPACK
CLOCK = {'LINKNATIVE_TIME': 'VC42_TIME', 'LINKNATIVE_RESTIME': 'VC42_RESTIME'}
CLEARED = ['CL', '_CL_', 'LINK', '_LINK_', 'VC42_TIME', 'VC42_RESTIME']      # options and clocks that must not leak in
CROSSOVER = [p + '/Contents/SharedSupport/CrossOver/bin/wineloader'
             for p in ('/Applications/CrossOver/CrossOver.app', '/Applications/CrossOver.app', os.path.expanduser('~/Applications/CrossOver.app'))]
BOTTLES = os.path.expanduser('~/Library/Application Support/CrossOver/Bottles')
SCRIPTS = {'vcnative.sh': ('CL.EXE',), 'linknative.sh': ('LINK.EXE', 'LIB.EXE', 'CVTRES.EXE')}
TIMEOUT = 600                   # seconds of wall clock for one tool
CPU_SECONDS = 600               # seconds of CPU time for any one program
FILE_BYTES = 2 << 30            # the biggest file that any one program may write
CANT_RUN = "Visual C++ 4.2 can't run here: "


class Refused(Exception):
    pass


def utf8_again():
    """On Windows, run this script again in UTF-8 mode: Windows reads text files in its own code page by default"""
    if os.name == 'nt' and not sys.flags.utf8_mode:
        os.environ['PYTHONUTF8'] = '1'
        sys.exit(limited_run([sys.executable, '-X', 'utf8', *sys.argv], timeout=None, cpu=None, capture=False).returncode)


def arm64_mac():
    return sys.platform == 'darwin' and platform.machine() == 'arm64'


_default = []


def default_route():
    """native on an arm64 Mac when the native tools are set up, microsoft otherwise. Asked once per process."""
    if not _default:
        _default.append('native' if arm64_mac() and not native_problems() else 'microsoft')
    return _default[0]


def native_problems():
    """What is missing for the native route: [text] from vcnative.sh and linknative.sh, empty when both are set up"""
    bad = []
    for script in ('vcnative.sh', 'linknative.sh'):
        r = limited_run([os.path.join(ROOT, 'tools', script), '--where'], timeout=60)
        if r.returncode:
            bad.append(r.stderr.strip() or f'{script} --where ended with status {r.returncode}')
    return bad


def native_hint():
    return ', or set up the native tools on this arm64 Mac: python3 tools/native/setup.py' if arm64_mac() else ''


def route_problems(r, given=None):
    """What stops route r from running here: [text], empty when nothing does. It runs nothing of Visual C++ 4.2."""
    if r == 'native':
        why = check_route(r)
        return [why] if why else native_problems()
    bad = []
    if os.name != 'nt':
        try:
            wine()
        except Refused as e:
            bad.append(str(e))
    if problems():
        try:
            find_dll(given)
        except Refused as e:
            bad.append(str(e))
    return bad


def route():
    r = os.environ.get('VC_TOOLS') or default_route()
    if r not in ('native', 'microsoft'):
        raise Refused(f'VC_TOOLS is {r!r}: it can be native or microsoft')
    return r


def check_route(r):
    """None, or why this route can't run here"""
    if r == 'native' and default_route() != 'native':
        return ('the native tools run only on an arm64 Mac. Use --tools microsoft (VC_TOOLS=microsoft): Microsoft\'s own '
                'VC 4.2 tools, directly on Windows or through Wine')
    return None


def folder():
    return os.path.abspath(os.environ.get('VCTOOLS_DIR') or os.path.join(ROOT, 'build', 'vctools'))


def winpath(path):
    """A path as the VC 4.2 tools read it: as it is on Windows, on drive Z: in Wine and for the native tools"""
    path = os.path.abspath(path)
    return path if os.name == 'nt' else 'Z:' + path.replace('/', '\\')


def sha1(path):
    with open(path, 'rb') as f:
        return hashlib.sha1(f.read()).hexdigest()


# ---- the PE files ----

def _pe(b):
    pe = struct.unpack_from('<I', b, 0x3c)[0]
    opt = pe + 24
    secs = [struct.unpack_from('<IIII', b, opt + struct.unpack_from('<H', b, pe + 20)[0] + 40 * i + 8)
            for i in range(struct.unpack_from('<H', b, pe + 6)[0])]

    def off(rva):
        return next(rva - v + r for vs, v, rs, r in secs if v <= rva < v + max(vs, rs))
    return opt, off


def _text(b, at):
    return b[at:b.index(b'\0', at)].decode('latin1')


def exports(path):
    """[(number, name, forwarded to or None)] from a DLL's export table"""
    with open(path, 'rb') as f:
        b = f.read()
    opt, off = _pe(b)
    rva, size = struct.unpack_from('<II', b, opt + 96)
    e = off(rva)
    base, count, named, funcs, names, numbers = struct.unpack_from('<IIIIII', b, e + 16)
    out, slot = [], lambda i: struct.unpack_from('<I', b, off(funcs) + 4 * i)[0]
    for k in range(named):
        name = _text(b, off(struct.unpack_from('<I', b, off(names) + 4 * k)[0]))
        index = struct.unpack_from('<H', b, off(numbers) + 2 * k)[0]
        target = slot(index)
        out.append((base + index, name, _text(b, off(target)) if rva <= target < rva + size else None))
    unnamed = sum(1 for i in range(count) if slot(i) and base + i not in {n for n, _, _ in out})
    if unnamed:
        raise Refused(f'{path} has {unnamed} exports without a name')
    return sorted(out)


def imports(path, dll):
    """The names that a program imports from one DLL"""
    with open(path, 'rb') as f:
        b = f.read()
    opt, off = _pe(b)
    at, out = off(struct.unpack_from('<I', b, opt + 104)[0]), []
    while struct.unpack_from('<I', b, at + 12)[0]:
        first, _, _, name, slots = struct.unpack_from('<IIIII', b, at)
        if _text(b, off(name)).lower() == dll.lower():
            t = off(first or slots)
            while struct.unpack_from('<I', b, t)[0]:
                v = struct.unpack_from('<I', b, t)[0]
                if v >> 31:
                    raise Refused(f'{path} imports from {dll} by number')
                out.append(_text(b, off(v) + 2))
                t += 4
        at += 20
    return out


# ---- running a tool ----

def wine():
    """(the wine program, its prefix or None)"""
    crossover = next((p for p in CROSSOVER if os.path.exists(p)), None)
    bottle = os.environ.get('CX_BOTTLE')
    program = os.environ.get('WINE') or (bottle and crossover) or shutil.which('wine') or crossover
    if bottle and not os.environ.get('WINE') and not crossover:
        raise Refused(CANT_RUN + f'CX_BOTTLE is set ({bottle}), but CrossOver is not in /Applications. Install CrossOver, or set '
                      'WINE to the wine program' + native_hint())
    if not program:
        raise Refused(CANT_RUN + "Wine isn't found and CX_BOTTLE isn't set. Install Wine or CrossOver (with CrossOver, set CX_BOTTLE "
                      'to the name of a bottle), or set WINE to the wine program' + native_hint())
    prefix = os.environ.get('WINEPREFIX')
    if not prefix and bottle:
        prefix = os.path.join(BOTTLES, bottle)
        if not os.path.isdir(prefix):
            raise Refused(f'CX_BOTTLE is {bottle}, but CrossOver has no bottle of that name ({prefix} is not there): set it to the name of a bottle')
    if not prefix and os.path.basename(program) == 'wineloader':
        raise Refused(CANT_RUN + "CrossOver is installed, but CX_BOTTLE isn't set. Set it to the name of a bottle (or WINEPREFIX "
                      "to a bottle's folder)" + native_hint())
    if prefix and not os.path.isdir(prefix):
        raise Refused(f'the Wine prefix {prefix} is not there')
    return program, prefix


def environment(extra=None, bin_dir=None):
    """The environment of a Microsoft tool. LINKNATIVE_TIME and LINKNATIVE_RESTIME become the proxies' clock."""
    given = dict(os.environ, **(extra or {}))
    env = {k: v for k, v in given.items() if k not in CLEARED and k not in CLOCK}
    if given.get('LINKNATIVE_TIME'):
        env['VC42_TIME'] = env['VC42_RESTIME'] = given['LINKNATIVE_TIME']
    if given.get('LINKNATIVE_RESTIME'):
        env['VC42_RESTIME'] = given['LINKNATIVE_RESTIME']
    tmp = os.path.join(folder(), 'tmp')
    os.makedirs(tmp, exist_ok=True)
    bin_dir = bin_dir or os.path.join(folder(), 'BIN')
    env.update(INCLUDE=winpath(os.path.join(VC, 'INCLUDE')), LIB=winpath(os.path.join(VC, 'LIB')), TMP=winpath(tmp), TEMP=winpath(tmp))
    if os.name == 'nt':
        env['PATH'] = bin_dir + ';' + env.get('PATH', '')
    else:
        program, prefix = wine()
        env.update(WINEPATH=winpath(bin_dir), WINEDEBUG='-all',
                   WINEDLLOVERRIDES='msvcrt40,crtdll=n,b;winemac.drv,winex11.drv,winewayland.drv=')
        if prefix:
            env['WINEPREFIX'] = prefix
    return env


def command(script, args, env=None, nice=False):
    """(arguments, environment) to run one tool. script is vcnative.sh or linknative.sh, as the native route names it,
    args[0] the program (CL.EXE, LINK.EXE, LIB.EXE or CVTRES.EXE)."""
    r = route()
    if r == 'native':
        return (['nice', '-n', '10'] if nice else []) + [os.path.join(ROOT, 'tools', script), *args], dict(os.environ, **(env or {}))
    if not args or args[0].upper() not in SCRIPTS.get(script, ()):
        raise Refused(f'{script} {" ".join(args[:1])}: not one of the tools that this route runs')
    ready()
    exe = os.path.join(folder(), 'BIN', args[0].upper())
    if os.name == 'nt':
        return [exe, *args[1:]], environment(env)
    first = ['nice', '-n', '10'] if nice and shutil.which('nice') else []
    return first + [wine()[0], winpath(exe), *args[1:]], environment(env)


def run(script, args, cwd, env=None, nice=False, timeout=TIMEOUT):
    """One tool, with the limits (limited_run), its output as text. A time limit gives exit status 124."""
    argv, e = command(script, args, env, nice)
    return limited_run(argv, cwd=cwd, env=e, timeout=timeout, stopped=124)


def _raw(program, args, cwd, bin_dir, env=None):
    """A tool from another folder of programs (setup and tests)"""
    exe = os.path.join(bin_dir, program)
    argv = [exe, *args] if os.name == 'nt' else [wine()[0], winpath(exe), *args]
    return limited_run(argv, cwd=cwd, env=environment(env, bin_dir), timeout=TIMEOUT, stopped=124)


# ---- limits for every program that is started ----

# Run in the child, before the program: set the limits, then become the program.
_LIMITED = ('import os, resource, sys\n'
            'def cap(kind, value):\n'
            '    soft, hard = resource.getrlimit(kind)\n'
            '    value = value if hard == resource.RLIM_INFINITY else min(value, hard)\n'
            '    resource.setrlimit(kind, (value, value))\n'
            'cpu, size = int(sys.argv[1]), int(sys.argv[2])\n'
            'cap(resource.RLIMIT_CORE, 0)\n'
            'if cpu: cap(resource.RLIMIT_CPU, cpu)\n'
            'if size: cap(resource.RLIMIT_FSIZE, size)\n'
            'try:\n'
            '    os.execvp(sys.argv[3], sys.argv[3:])\n'
            'except OSError as e:\n'
            '    sys.stderr.write(f"{sys.argv[3]}: {e}\\n")\n'
            '    os._exit(127)\n')
# Ends every group that is still listed when its input closes: when the Python program that started it is gone.
_WATCHER = ('import os, signal, sys\n'
            'alive = set()\n'
            'for line in sys.stdin:\n'
            '    (alive.add if line[0] == "+" else alive.discard)(int(line[1:]))\n'
            'for group in alive:\n'
            '    try:\n'
            '        os.killpg(group, signal.SIGKILL)\n'
            '    except OSError:\n'
            '        pass\n')
_watch = []
_watch_lock = threading.Lock()
_windows_alive = set()


def _watcher(line):
    with _watch_lock:
        if not _watch:
            _watch.append(subprocess.Popen([sys.executable, '-I', '-S', '-c', _WATCHER], stdin=subprocess.PIPE, start_new_session=True,
                                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))
        _watch[0].stdin.write(line.encode())
        _watch[0].stdin.flush()


def _end_group(p):
    """End a program and everything it started"""
    if os.name == 'nt':
        subprocess.run(['taskkill', '/T', '/F', '/PID', str(p.pid)], capture_output=True)
        p.kill()
    else:
        try:
            os.killpg(p.pid, signal.SIGKILL)
        except OSError:
            pass


@atexit.register
def _end_windows_programs():
    for p in list(_windows_alive):
        _end_group(p)


def limited_run(argv, cwd=None, env=None, timeout=TIMEOUT, cpu=CPU_SECONDS, size=FILE_BYTES, capture=True, stdout=None,
                stderr=None, pass_fds=(), stopped=None):
    """subprocess.run with the limits above, its output as text (capture) or where stdout and stderr say. At the time limit
    (seconds, or None) the whole group is ended, and subprocess.TimeoutExpired is raised, or with stopped, it is the exit status."""
    more = dict(stdout=subprocess.PIPE, stderr=subprocess.PIPE) if capture else dict(stdout=stdout, stderr=stderr)
    if os.name == 'nt':
        p = subprocess.Popen(argv, cwd=cwd, env=env, stdin=subprocess.DEVNULL, creationflags=subprocess.CREATE_NEW_PROCESS_GROUP, **more)
        _windows_alive.add(p)
    else:
        p = subprocess.Popen([sys.executable, '-I', '-S', '-c', _LIMITED, str(cpu or 0), str(size or 0), *argv], cwd=cwd, env=env,
                             stdin=subprocess.DEVNULL, start_new_session=True, pass_fds=pass_fds, **more)
        _watcher(f'+{p.pid}\n')
    try:
        out, err = p.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        _end_group(p)
        out, err = p.communicate()
        if stopped is None:
            raise
        p.returncode, err = stopped, (err or b'') + f'{os.path.basename(argv[0])}: stopped after {timeout} s'.encode()
    except BaseException:
        _end_group(p)
        p.communicate()
        raise
    finally:
        if os.name == 'nt':
            _windows_alive.discard(p)
        else:
            _watcher(f'-{p.pid}\n')
    if capture:         # as text=True gives it: \r\n and \r become \n
        out, err = (x.decode('utf-8', 'replace').replace('\r\n', '\n').replace('\r', '\n') for x in (out, err))
    return subprocess.CompletedProcess(argv, p.returncode, out, err)


# ---- setup ----

def find_dll(given=None):
    path = given or os.environ.get('MSVCRT40') or DLL_PLACE
    if not os.path.isfile(path):
        raise Refused(f'MSVCRT40.DLL 4.10.6038 is not there ({path}). LINK needs it beside it, or the imports come in '
                      'another order. It is in MSDEV\\REDIST\\ANSI on the Visual C++ 4.2 disc (326,656 bytes). Copy it to '
                      'reference/msvc42_redist/MSVCRT40.DLL, or give its path with --msvcrt40')
    if sha1(path) != DLL_SHA1:
        raise Refused(f'{path} is not MSVCRT40.DLL 4.10.6038 from the Visual C++ 4.2 disc: its SHA-1 is {sha1(path)}, it must be '
                      f'{DLL_SHA1} (MSDEV\\REDIST\\ANSI on the disc). Windows\' own MSVCRT40.DLL gives another exe')
    return path


def system_crtdll():
    """The system's CRTDLL, without .dll, as the proxy's forwards name it"""
    windows = os.environ.get('SystemRoot', r'C:\Windows') if os.name == 'nt' else r'C:\windows'
    return windows + r'\system32\crtdll'


def _cfg(where, var, dll):
    with open(os.path.join(where, 'clock_cfg.h'), 'w') as f:
        f.write(f'#define CLOCK_VAR "{var}"\n#define REAL_DLL "{dll.replace(chr(92), chr(92) * 2)}"\n')


def _def(where, name, rows):
    with open(os.path.join(where, name.lower() + '.def'), 'w', newline='\r\n') as f:
        f.write(f'LIBRARY {name}\nEXPORTS\n' + ''.join(f'    {r}\n' for r in rows))


ZERO_MALLOC = r"""/* malloc() for Visual C++ 4.2's tools: the real runtime's malloc, with the block zero-filled, so that bytes a tool
   never sets (LINK's IMAGE_DEBUG_MISC Reserved bytes) don't depend on what the heap held before. Written by vctools.py. */
#include <windows.h>
#include "clock_cfg.h"

typedef void *(__cdecl *MALLOCFN)(unsigned int);

void * __cdecl malloc(unsigned int n)
{
    static MALLOCFN real;
    unsigned char *p;
    unsigned int i;

    if (!real)
        real = (MALLOCFN)GetProcAddress(LoadLibraryA(REAL_DLL), "malloc");
    p = real ? (unsigned char *)real(n) : NULL;
    if (p)
        for (i = 0; i < n; i++)
            p[i] = 0;
    return p;
}
"""


def _proxy(where, name, real, forwarded, zero_malloc=False):
    """Compile and link one proxy with the tools in `real`. LINK 4.20 only writes a forward (name=DLL.name) when a
    symbol of that name is defined somewhere, so names.obj defines each one, and each one with _ in front, as an absolute symbol. None of them is used.
    zero_malloc: the proxy also has its own malloc (ZERO_MALLOC)."""
    import extract_data
    with open(os.path.join(where, 'names.obj'), 'wb') as f:
        f.write(extract_data.coff([], [(x + n, 0, -1, 2) for n in forwarded for x in ('', '_')]))
    src = os.path.join(ROOT, 'tools', 'vctools_clock.c')
    cl = ['/nologo', '/c', '/O2', '/W3', '/Zl', '/I' + winpath(where)]
    steps, objs = [('CL.EXE', cl + ['/Foclock.obj', winpath(src)])], ['clock.obj']
    if zero_malloc:
        with open(os.path.join(where, 'zero_malloc.c'), 'w', newline='\r\n') as f:
            f.write(ZERO_MALLOC)
        steps.append(('CL.EXE', cl + ['/Fozero_malloc.obj', 'zero_malloc.c']))
        objs.append('zero_malloc.obj')
    steps.append(('LINK.EXE', ['/NOLOGO', '/DLL', '/NODEFAULTLIB', '/ENTRY:DllMain', '/MACHINE:IX86', f'/DEF:{name.lower()}.def',
                               f'/OUT:{name}.DLL', *objs, 'names.obj', 'KERNEL32.LIB']))
    for n, (program, args) in enumerate(steps):
        r = _raw(program, args, where, real)
        with open(os.path.join(where, program[:-4].lower() + f'{n}.txt'), 'w') as f:
            f.write(r.stdout + r.stderr)
        if r.returncode or 'warning' in (r.stdout + r.stderr).lower():
            raise Refused(f'{program} for {name}.DLL: exit status {r.returncode}\n{r.stdout}{r.stderr}')
    return os.path.join(where, name + '.DLL')


def check_proxies(bin_dir):
    """What is wrong with the two proxies in bin_dir: [text]"""
    bad = []
    real = os.path.join(bin_dir, REAL_DLL)
    for f in ('MSVCRT40.DLL', 'CRTDLL.DLL', REAL_DLL):
        if not os.path.isfile(os.path.join(bin_dir, f)):
            bad.append(f'{f} is missing')
    if bad:
        return bad
    want = [(n, name, f'{REAL_DLL[:-4]}.{name}') for n, name, _ in exports(real)]
    got = exports(os.path.join(bin_dir, 'MSVCRT40.DLL'))
    if [(n, name) for n, name, _ in got] != [(n, name) for n, name, _ in want]:
        bad.append('MSVCRT40.DLL: its exports are not the same names and numbers as the real one')
    for (n, name, to), (_, _, should) in zip(got, want):
        if (to is None) != (name in OWN) or (to is not None and to != should):
            bad.append(f'MSVCRT40.DLL: {name} goes to {to or "the proxy itself"}')
    names = sorted(imports(os.path.join(bin_dir, 'CVTRES.EXE'), 'CRTDLL.dll'))
    got = exports(os.path.join(bin_dir, 'CRTDLL.DLL'))
    if sorted(name for _, name, _ in got) != names:
        bad.append('CRTDLL.DLL: its exports are not exactly what CVTRES imports')
    for _, name, to in got:
        if (to is None) != (name == 'time') or (to is not None and to.lower() != f'{system_crtdll()}.{name}'.lower()):
            bad.append(f'CRTDLL.DLL: {name} goes to {to or "the proxy itself"}')
    return bad


def smoke(where):
    """Run CL, LINK and CVTRES from where/BIN once, on a tiny program and resource of our own: they must start with the
    proxies, and write the fixed times they are given. Returns [text] of what is wrong."""
    work, tools, bad = os.path.join(where, 'proxy', 'smoke'), os.path.join(where, 'BIN'), []
    os.makedirs(work)
    with open(os.path.join(work, 'tiny.c'), 'w') as f:
        f.write('int __stdcall ExitProcess(int);\nvoid start(void) { ExitProcess(0); }\n')
    # one RCDATA resource (type 10, name 1) of 4 bytes, after the empty entry that every .res file starts with
    entry = lambda size, kind, name: struct.pack('<II4H', size, 32, 0xffff, kind, 0xffff, name) + bytes(16)  # noqa: E731
    with open(os.path.join(work, 'tiny.res'), 'wb') as f:
        f.write(entry(0, 0, 0) + entry(4, 10, 1) + b'TINY')
    steps = (('CL.EXE', ['/nologo', '/c', '/O2', '/Zl', 'tiny.c'], {}, None, None),
             ('LINK.EXE', ['/NOLOGO', '/NODEFAULTLIB', '/ENTRY:start', '/SUBSYSTEM:CONSOLE', '/MACHINE:IX86', '/OUT:tiny.exe', 'tiny.obj',
                           'KERNEL32.LIB'], {'LINKNATIVE_TIME': '0x350553ce'}, 'tiny.exe', 0x350553ce),
             ('CVTRES.EXE', ['/NOLOGO', '/READONLY', '/MACHINE:IX86', '/OUT:tinyres.obj', 'tiny.res'], {'LINKNATIVE_RESTIME': '0x350553ca'},
              'tinyres.obj', 0x350553ca))
    for program, args, env, made, want in steps:
        r = _raw(program, args, work, tools, env)
        with open(os.path.join(work, program[:-4].lower() + '.txt'), 'w') as f:
            f.write(r.stdout + r.stderr)
        path = os.path.join(work, made or 'tiny.obj')
        if r.returncode or not os.path.isfile(path):
            bad.append(f'{program} did not run with the proxies (exit status {r.returncode}; {os.path.join(work, program[:-4].lower() + ".txt")})'
                       + (': CVTRES needs CRTDLL.DLL, whose forwards name the system\'s CRTDLL by its full path' if program == 'CVTRES.EXE' else ''))
            break
        if want:
            with open(path, 'rb') as f:
                b = f.read()
            got = struct.unpack_from('<I', b, struct.unpack_from('<I', b, 60)[0] + 8 if b[:2] == b'MZ' else 4)[0]
            if got != want:
                bad.append(f'{program} wrote the time stamp {got:#x}, not the fixed {want:#x}: its clock proxy was not used')
    return bad


def setup(given=None):
    """Make the folder of tools again. Returns its path."""
    dll = find_dll(given)
    where = folder()
    for p in (ROOT, where):
        if ' ' in p:
            raise Refused(f'{p} has a space in its path, and VC 4.2 breaks on that: move it to a path without spaces')
    gone = [p for p in PROGRAMS if not os.path.isfile(os.path.join(VC, 'BIN', p))] + [
        p for p in ('INCLUDE', 'LIB') if not os.path.isdir(os.path.join(VC, p))]
    if gone:
        raise Refused(f'reference/msvc42/MSDEV has no {", ".join(gone)}: copy your own Visual C++ 4.2 there (BIN, INCLUDE and LIB)')
    if os.path.exists(where):
        if not os.path.exists(os.path.join(where, '.made_by_vctools')):
            raise Refused(f'{where} was not made by vctools.py, so it is left alone')
        shutil.rmtree(where)
    os.makedirs(where)
    open(os.path.join(where, '.made_by_vctools'), 'w').close()
    real, tools = os.path.join(where, 'real'), os.path.join(where, 'BIN')
    for d in (real, tools):
        os.makedirs(d)
        for p in PROGRAMS:
            shutil.copyfile(os.path.join(VC, 'BIN', p), os.path.join(d, p))
    shutil.copyfile(dll, os.path.join(real, 'MSVCRT40.DLL'))
    shutil.copyfile(dll, os.path.join(tools, REAL_DLL))
    # the proxy for LINK, CL and the rest: every export of the real DLL, with its number, except time and malloc
    one = os.path.join(where, 'proxy', 'msvcrt40')
    os.makedirs(one)
    _cfg(one, 'VC42_TIME', REAL_DLL)
    _def(one, 'MSVCRT40', [f'{name} @{n}' if name in OWN else f'{name}={REAL_DLL[:-4]}.{name} @{n}' for n, name, _ in exports(dll)])
    # the proxy for CVTRES: what it imports from CRTDLL, forwarded to the system's (by its full path: the proxy has its name)
    two = os.path.join(where, 'proxy', 'crtdll')
    os.makedirs(two)
    _cfg(two, 'VC42_RESTIME', system_crtdll() + '.dll')
    names = sorted(imports(os.path.join(tools, 'CVTRES.EXE'), 'CRTDLL.dll'))
    _def(two, 'CRTDLL', [name if name == 'time' else f'{name}={system_crtdll()}.{name}' for name in names])
    first = [name for _, name, _ in exports(dll) if name not in OWN]
    shutil.copyfile(_proxy(one, 'MSVCRT40', real, first, zero_malloc=True), os.path.join(tools, 'MSVCRT40.DLL'))
    shutil.copyfile(_proxy(two, 'CRTDLL', real, [n for n in names if n != 'time']), os.path.join(tools, 'CRTDLL.DLL'))
    bad = check_proxies(tools)
    bad = bad or smoke(where)
    if bad:
        raise Refused('the clock proxies are not right:\n  ' + '\n  '.join(bad))
    with open(os.path.join(where, 'ready.txt'), 'w') as f:
        f.write(''.join(f'{sha1(os.path.join(tools, p))}  {p}\n' for p in sorted(os.listdir(tools))))
    _ready.clear()
    return where


_ready = []


def problems():
    """What is wrong with the folder of tools: [text], empty when it's ready"""
    where = folder()
    listed = os.path.join(where, 'ready.txt')
    if not os.path.isfile(listed):
        return [f'{where} is not set up']
    bad = []
    with open(listed) as f:
        for line in f.read().splitlines():
            want, name = line.split('  ', 1)
            path = os.path.join(where, 'BIN', name)
            if not os.path.isfile(path):
                bad.append(f'BIN/{name} is missing')
            elif sha1(path) != want:
                bad.append(f'BIN/{name} has changed')
    if not bad:
        if sha1(os.path.join(where, 'BIN', REAL_DLL)) != DLL_SHA1:
            bad.append(f'BIN/{REAL_DLL} is not MSVCRT40.DLL 4.10.6038')
        bad += check_proxies(os.path.join(where, 'BIN'))
    return bad


def ready():
    """Stop with Refused if the folder of tools isn't ready. It's checked once per process."""
    if not _ready:
        bad = problems()
        if bad:
            raise Refused('the Microsoft tools are not ready (python3 tools/vctools.py setup makes them):\n  ' + '\n  '.join(bad))
        _ready.append(True)


def prepare(given=None):
    """Make the folder of tools if it isn't ready. Returns a line that says what was used."""
    bad = problems()
    if bad:
        print(f'Setting up the Microsoft tools in {os.path.relpath(folder(), ROOT)} ({"; ".join(bad)})', flush=True)
        setup(given)
    elif given and sha1(given) != DLL_SHA1:
        find_dll(given)
    ready()
    how = 'directly' if os.name == 'nt' else 'through ' + ' '.join(x for x in wine() if x)
    return f'Microsoft\'s CL, LIB, CVTRES and LINK from your VC 4.2, {how}, with MSVCRT40.DLL 4.10.6038 and the clock proxies'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, allow_abbrev=False)
    ap.add_argument('what', choices=['setup', 'check', 'run'])
    ap.add_argument('--msvcrt40')
    ap.add_argument('rest', nargs=argparse.REMAINDER)
    a = ap.parse_args()
    os.environ['VC_TOOLS'] = 'microsoft'
    try:
        if a.what == 'setup':
            print('ready: ' + setup(a.msvcrt40))
        elif a.what == 'check':
            bad = problems()
            print('\n'.join(bad) if bad else f'{folder()} is ready')
            sys.exit(2 if bad else 0)
        else:
            if not a.rest:
                sys.exit('run needs a program: CL.EXE, LIB.EXE, LINK.EXE or CVTRES.EXE')
            script = next((s for s, p in SCRIPTS.items() if a.rest[0].upper() in p), 'linknative.sh')
            r = run(script, a.rest, os.getcwd())
            sys.stdout.write(r.stdout + r.stderr)
            sys.exit(r.returncode)
    except Refused as e:
        print(f'vctools.py: {e}')
        sys.exit(2)


if __name__ == '__main__':
    main()
