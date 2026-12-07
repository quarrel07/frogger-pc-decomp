#!/usr/bin/env python3
"""Run Visual C++ 5.0 SP1's CL and LINK (reference/msvc50sp1/DEVSTUDIO/VC) for the setup programs.

Microsoft's own programs: directly on Windows, elsewhere through CrossOver (or Wine), hidden and silent (no display
driver, no sound, nothing to the network). Every program runs through tools/vctools.limited_run: its own process group,
CPU and file size limits set in the child, and the whole group ended at the time limit or when Python ends.

The programs are copied to build/vc5tools/BIN (never committed) with the disc's own MSVCRT.DLL and MSVCP50.DLL
(VC/REDIST) beside them. Wine always uses its own msvcrt for "MSVCRT.dll", so the copies of the tools import it as
MSVCR5.dll: only the import name is changed, in build/ only. MSVCR5.DLL is a small DLL built here by VC 5.0 itself from
tools/vc5_clock.c: every export is forwarded to the disc's MSVCRT.DLL (copied as RT50REAL.DLL), except time(),
which gives VC5_RESTIME in CVTRES and VC5_TIME in the other programs when they are set, and otherwise the real clock.

Usage: vc5tools.py CL.EXE|LINK.EXE|LIB.EXE|DUMPBIN.EXE [args...]   (in the current folder)
       vc5tools.py setup                                            (make build/vc5tools/BIN again)
Wine (not on Windows): WINE, or CrossOver's wineloader. The prefix: WINEPREFIX, or the CrossOver bottle named in CX_BOTTLE
(default VC5_BOTTLE below).
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vctools  # noqa: E402

ROOT = vctools.ROOT
VC5 = os.path.join(ROOT, 'reference', 'msvc50sp1', 'DEVSTUDIO', 'VC')
SHARED = os.path.join(ROOT, 'reference', 'msvc50sp1', 'DEVSTUDIO', 'SharedIDE', 'BIN')
BASE_LIB = os.path.join(ROOT, 'reference', 'msvc50', 'DEVSTUDIO', 'VC', 'LIB')
VC5_BOTTLE = 'Frogger VC5'
PROGRAMS = ('CL.EXE', 'LINK.EXE', 'LIB.EXE', 'DUMPBIN.EXE', 'CVTRES.EXE')
STAGE = os.path.join(ROOT, 'build', 'vc5tools', 'BIN')
TOOLS = PROGRAMS + ('C1.DLL', 'C1XX.DLL', 'C2.EXE', 'EDITBIN.EXE', 'MSDIS100.DLL', 'MSPDB50.DLL')
SP_SHARED = ('MSDIS100.DLL', 'MSPDB50.DLL')
REDIST = ('MSVCP50.DLL',)
CRT = 'MSVCR5.DLL'          # the clock proxy
REAL = 'RT50REAL.DLL'       # the disc's VC/REDIST/MSVCRT.DLL
CLOCK_VARS = ('VC5_TIME', 'VC5_RESTIME')


def renamed_crt(data):
    """The program with its import of MSVCRT.dll renamed MSVCR5.dll (same length, same case otherwise)"""
    out, low, at = bytearray(data), data.lower(), 0
    while (at := low.find(b'msvcrt.dll', at)) != -1:
        out[at + 5] = ord('5')
        at += 10
    return bytes(out)


def setup():
    """Copy the tools and the disc's C runtime DLLs to build/vc5tools/BIN"""
    os.makedirs(STAGE, exist_ok=True)
    for n in TOOLS:
        # The service pack updates these two in SharedIDE\BIN; its LINK.EXE needs the newer MSDIS100.DLL on Windows.
        data = open(os.path.join(SHARED if n in SP_SHARED else os.path.join(VC5, 'BIN'), n), 'rb').read()
        open(os.path.join(STAGE, n), 'wb').write(renamed_crt(data))
    for n in REDIST:
        data = open(os.path.join(VC5, 'REDIST', n), 'rb').read()
        open(os.path.join(STAGE, n), 'wb').write(renamed_crt(data))
    for n in os.listdir(os.path.join(VC5, 'BIN')):
        if n.upper().endswith('.ERR'):
            open(os.path.join(STAGE, n), 'wb').write(open(os.path.join(VC5, 'BIN', n), 'rb').read())
    real = os.path.join(STAGE, REAL)
    open(real, 'wb').write(open(os.path.join(VC5, 'REDIST', 'MSVCRT.DLL'), 'rb').read())
    # First the tools run on the real runtime under the proxy's name, to build the proxy itself.
    open(os.path.join(STAGE, CRT), 'wb').write(open(real, 'rb').read())
    proxy = os.path.join(ROOT, 'build', 'vc5tools', 'proxy')
    os.makedirs(proxy, exist_ok=True)
    import extract_data
    rows = vctools.exports(real)
    with open(os.path.join(proxy, 'msvcr5.def'), 'w', newline='\r\n') as f:
        f.write('LIBRARY MSVCR5\nEXPORTS\n' + ''.join(f'    {name}\n' if name == 'time' else f'    {name}={REAL[:-4]}.{name} @{n}\n'
                                                       for n, name, _ in rows))
    forwarded = [name for _, name, _ in rows if name != 'time']
    with open(os.path.join(proxy, 'names.obj'), 'wb') as f:
        f.write(extract_data.coff([], [(x + n, 0, -1, 2) for n in forwarded for x in ('', '_')]))
    src = os.path.join(ROOT, 'tools', 'vc5_clock.c')
    for program, args in (('CL.EXE', ['/nologo', '/c', '/O2', '/W3', '/Zl', '/Foclock.obj', vctools.winpath(src)]),
                          ('LINK.EXE', ['/NOLOGO', '/DLL', '/NODEFAULTLIB', '/ENTRY:DllMain', '/MACHINE:IX86', '/DEF:msvcr5.def',
                                        '/OUT:MSVCR5.DLL', 'clock.obj', 'names.obj', 'KERNEL32.LIB'])):
        r = run(program, args, proxy)
        if r.returncode:
            raise vctools.Refused(f'{program} for {CRT}: exit status {r.returncode}\n{r.stdout}{r.stderr}')
    built = os.path.join(proxy, 'MSVCR5.DLL')
    if {name for _, name, _ in vctools.exports(built)} != {name for _, name, _ in rows}:
        raise vctools.Refused(f'{CRT}: its exports are not the same names as the real runtime')
    open(os.path.join(STAGE, CRT), 'wb').write(open(built, 'rb').read())


def ready():
    return all(os.path.exists(os.path.join(STAGE, n)) for n in TOOLS + REDIST + (CRT,))


def wine():
    program = os.environ.get('WINE') or next((p for p in vctools.CROSSOVER if os.path.exists(p)), None)
    if not program:
        raise vctools.Refused('vc5tools: neither WINE nor CrossOver is there')
    prefix = os.environ.get('WINEPREFIX') or os.path.join(vctools.BOTTLES, os.environ.get('CX_BOTTLE', VC5_BOTTLE))
    if not os.path.isdir(prefix):
        raise vctools.Refused(f'vc5tools: no Wine prefix at {prefix}')
    return program, prefix


def environment(tmp):
    """(Wine or None on Windows, environment)"""
    env = {k: v for k, v in os.environ.items() if k not in ('CL', '_CL_', 'LINK', '_LINK_')}
    w = vctools.winpath
    if os.name == 'nt':
        program = None
        env['PATH'] = STAGE + ';' + SHARED + ';' + env.get('PATH', '')
    else:
        program, prefix = wine()
        env.update(WINEPREFIX=prefix, WINEDEBUG='-all',
                   WINEDLLOVERRIDES='msvcr5=n;winemac.drv,winex11.drv,winewayland.drv,winealsa.drv,winecoreaudio.drv,mmdevapi=',
                   WINEPATH=w(STAGE) + ';' + w(SHARED))
    env.update(INCLUDE=w(os.path.join(VC5, 'INCLUDE')) + ';' + w(os.path.join(VC5, 'MFC', 'INCLUDE')),
               LIB=w(os.path.join(VC5, 'LIB')) + ';' + w(os.path.join(VC5, 'MFC', 'LIB')) + ';' + w(BASE_LIB),
               TMP=w(tmp), TEMP=w(tmp))
    return program, env


def run(program, args, cwd, timeout=vctools.TIMEOUT, stamp=None, res_stamp=None):
    """One tool, with the limits. stamp: time() in LINK and the rest (VC5_TIME); res_stamp: in CVTRES (VC5_RESTIME)"""
    if program.upper() not in PROGRAMS:
        raise vctools.Refused(f'vc5tools: {program} is not one of {PROGRAMS}')
    tmp = os.path.join(ROOT, 'build', 'vc5tmp')
    os.makedirs(tmp, exist_ok=True)
    wine_program, env = environment(tmp)
    for var, value in zip(CLOCK_VARS, (stamp, res_stamp)):
        env.pop(var, None)
        if value is not None:
            env[var] = str(value)
    if not ready() and not os.path.exists(os.path.join(STAGE, CRT)):
        setup()
    exe = os.path.join(STAGE, program.upper())
    argv = [exe, *args] if wine_program is None else [wine_program, vctools.winpath(exe), *args]
    return vctools.limited_run(argv, cwd=cwd, env=env, timeout=timeout, stopped=124)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    if sys.argv[1] == 'setup':
        return setup()
    r = run(sys.argv[1], sys.argv[2:], os.getcwd())
    sys.stdout.write(r.stdout)
    sys.stderr.write(r.stderr)
    sys.exit(r.returncode)


if __name__ == '__main__':
    main()
