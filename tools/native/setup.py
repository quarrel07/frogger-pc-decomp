#!/usr/bin/env python3
"""Make native arm64 builds of your own Visual C++ 4.2's CL, C1, C2, LINK, CVTRES and CVPACK, for tools/vcnative.sh and
linknative.sh (LINK /DEBUG starts CVPACK).

Usage: setup.py [new folder]        (default: build/native)
       setup.py --add PROGRAM [folder]   add one program (e.g. cvpack) to a build made before it was in the list
Needs: an arm64 Mac with Apple's command line tools (clang++), Python 3.9 or later, CMake 3.20 or later, Ninja, and
Ghidra 12.1.4 with the Java it needs. It finds cmake, ninja, clang++ and java in PATH, and Ghidra in GHIDRA_INSTALL_DIR
(the folder that has support/analyzeHeadless), or analyzeHeadless in PATH. No other Python packages.
Visual C++ 4.2 goes in reference/msvc42: each program must have the SHA-1 in tools/build.py (NEEDED).

Ghidra (its memory limit is GHIDRA_HEADLESS_MAXMEM, 3G if it isn't set) reads each program's machine code. The scripts here
turn it into C++ (recomp.py), which is built with the stand-ins for Windows in src/. Each Ghidra pass can show code that
only a table or a pointer reaches. That goes into the next pass, until there is nothing new.
The result is Microsoft's code in another form: keep it on your own computer, and never commit or share it.

It only writes in the new folder, which must not exist yet. bin/ is made last, so a build that stopped halfway is
never used. To try again, give another folder, or move the old one away first. To use a build in another folder, set
NATIVE_DIR. When setup.py is stopped in any way, all of its programs stop too.
"""
import os
import shutil
import signal
import subprocess
import sys
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
ROOT = os.path.dirname(TOOLS)
BIN = os.path.join(ROOT, 'reference/msvc42/MSDEV/BIN')
PROGRAMS = ['cl', 'cvtres', 'c1', 'link', 'c2', 'cvpack']
MAX_PASSES = 6


def fail(text):
    sys.exit('setup.py: ' + text)


def supervise(command):
    """Run one command, and stop it and everything it started when setup.py is gone (its end of stdin closes)"""
    def watch():
        os.read(0, 1)
        os.killpg(os.getpgrp(), signal.SIGKILL)
    p = subprocess.Popen(command, stdin=subprocess.DEVNULL)
    threading.Thread(target=watch, daemon=True).start()
    code = p.wait()
    sys.stdout.flush()
    os._exit(code if 0 <= code < 256 else 1)


def supervised(command, out, errors=subprocess.STDOUT, env=None):
    """Run a command in a process group of its own, and give its exit status"""
    p = subprocess.Popen([sys.executable, '-I', '-B', os.path.abspath(__file__), '--supervise', *command], stdin=subprocess.PIPE,
                         stdout=out, stderr=errors, start_new_session=True, env=dict(os.environ, **(env or {})))
    code = p.wait()
    p.stdin.close()
    return code


def run(what, command, log, env=None):
    """Run one step, and stop when it fails"""
    print(f'{time.strftime("%I:%M:%S %p")}  {what}', end='', flush=True)
    start = time.time()
    with open(log, 'x') as out:
        code = supervised(command, out, env=env)
    print(f': {time.time() - start:.1f} s', flush=True)
    if code:
        fail(f'that step failed (status {code}). See {log}')


def lines(path):
    with open(path) as f:
        return f.read().splitlines()


def write(path, text):
    with open(path, 'x') as f:
        f.write(text)


def find_tools():
    missing = []
    for name in ('cmake', 'ninja', 'clang++', 'java'):
        if not shutil.which(name):
            missing.append(f'{name} is not in PATH')
    ghidra = os.environ.get('GHIDRA_INSTALL_DIR')
    headless = os.path.join(ghidra, 'support/analyzeHeadless') if ghidra else shutil.which('analyzeHeadless')
    if not headless or not os.access(headless, os.X_OK):
        missing.append('Ghidra was not found: set GHIDRA_INSTALL_DIR to the folder that has support/analyzeHeadless')
    if sys.platform != 'darwin' or os.uname().machine != 'arm64':
        missing.append('this only works on an arm64 Mac')
    if missing:
        fail('these are missing:\n  ' + '\n  '.join(missing))
    return headless


def check_programs(programs=PROGRAMS):
    sys.path.insert(0, TOOLS)
    import build
    bad = []
    for m in programs:
        name = f'reference/msvc42/MSDEV/BIN/{m.upper()}.EXE'
        path = os.path.join(ROOT, name)
        if not os.path.exists(path):
            bad.append(f'{name}: not there')
        elif build.sha1(path) != build.NEEDED[name]:
            bad.append(f'{name}: SHA-1 {build.sha1(path)}, it must be {build.NEEDED[name]}')
    if bad:
        fail('these are not the right Visual C++ 4.2 programs:\n  ' + '\n  '.join(bad))


def script(folder, name, *args):
    """Run one of the scripts here, and give its output lines (kept in the folder)"""
    path = os.path.join(folder, name[:-3] + '.txt')
    with open(path, 'x') as out, open(path[:-4] + '.log', 'x') as errors:
        if supervised([sys.executable, '-I', '-B', os.path.join(HERE, name), *args], out, errors):
            fail(f'{name} failed. See {errors.name}')
    return lines(path)


def translate(m, headless, dest):
    exe = os.path.join(BIN, m.upper() + '.EXE')
    config = os.path.join(HERE, 'config', f'extra_funcs_{m}.txt')
    fixed = lines(config) if os.path.exists(config) else []     # starts that only pointers in the code or startup tables reach
    found, cases = set(), []                                    # what the passes showed: function starts and switch cases
    java = ' '.join(f'-Dapplication.{k}dir={dest}/ghidra/{k}' for k in ('settings', 'cache', 'temp'))
    env = {'GHIDRA_HEADLESS_MAXMEM': os.environ.get('GHIDRA_HEADLESS_MAXMEM', '3G'),
           'GHIDRA_HEADLESS_JAVA_OPTIONS': (os.environ.get('GHIDRA_HEADLESS_JAVA_OPTIONS', '') + ' ' + java).strip()}
    for n in range(1, MAX_PASSES + 1):
        d = os.path.join(dest, 'analysis', m, f'pass{n}')
        for sub in ('project', 'pcode'):
            os.makedirs(os.path.join(d, sub))
        extra, switches = os.path.join(d, 'extra_funcs.txt'), os.path.join(d, 'switch_targets.txt')
        write(extra, ''.join(x + '\n' for x in fixed + sorted(found)))
        write(switches, ''.join(x + '\n' for x in cases))
        log = os.path.join(d, 'ghidra.log')
        run(f'{m.upper()}: Ghidra, pass {n}', [
            headless, os.path.join(d, 'project'), m, '-import', exe, '-scriptPath', os.path.join(HERE, 'ghidra_scripts'),
            '-postScript', 'DataRefFuncs.java', '-postScript', 'ExtraFuncs.java', extra, '-postScript', 'FixNoReturn.java',
            '-postScript', 'FixFallIntoData.java', '-postScript', 'FixFlowGaps.java', switches,
            '-postScript', 'ExportPcode.java', os.path.join(d, 'pcode')], log, env)
        done = [x for x in lines(log) if 'PCODE DONE' in x]      # Ghidra's exit status is 0 when a script fails
        if len(done) != 1:
            fail(f'Ghidra did not finish its scripts. See {log}')
        print('             ' + done[0].split('PCODE DONE ')[1].split(' (')[0], flush=True)
        pcode = [x.split()[:2] for x in lines(os.path.join(d, 'pcode/pcode.txt')) if x[:2] in ('I ', 'F ')]
        starts, insns = os.path.join(d, 'func_starts.txt'), os.path.join(d, 'insn_addrs.txt')
        write(starts, ''.join(a + '\n' for kind, a in pcode if kind == 'F'))
        write(insns, ''.join(a + '\n' for kind, a in pcode if kind == 'I'))
        new_cases = script(d, 'switch_tables.py', exe, insns)
        new_found = found | set(script(d, 'vtable_funcs.py', exe, starts, insns)) | set(script(d, 'pushed_funcs.py', exe, starts, insns))
        if new_cases == cases and new_found == found:
            break
        cases, found = new_cases, new_found
    else:
        fail(f'{m.upper()} still shows new code after {MAX_PASSES} passes')
    left = script(d, 'imm_funcs.py', exe, starts, insns)
    print(f'             {n} passes, {len(found)} extra function starts and {len(cases)} switch cases found, '
          f'{len(left)} other code pointers', flush=True)
    from pe import PE
    slot = [va for _, name, va in PE(exe).imports if name == '_setjmp3']
    gen = os.path.join(dest, 'gen/recomp', f'gen_{m}')
    run(f'{m.upper()}: make the C++', [sys.executable, '-I', '-B', os.path.join(HERE, 'recomp.py'), os.path.join(d, 'pcode'), exe, gen],
        os.path.join(dest, 'analysis', m, 'recomp.log'),
        {'RECOMP_MODULE': m, 'RECOMP_CXX_HANDLER': '0', 'RECOMP_SETJMP_IAT': f'{slot[0]:08x}' if slot else ''})
    problems = lines(os.path.join(gen, 'problems.txt'))
    if problems:
        fail(f'{m.upper()} has {len(problems)} instructions that recomp.py does not know. See {gen}/problems.txt')


def compile_all(dest, n):
    cmake = os.path.join(dest, 'cmake')
    run('CMake', ['cmake', '-G', 'Ninja', '-S', HERE, '-B', cmake, '-DCMAKE_BUILD_TYPE=Release', '-DCMAKE_CXX_COMPILER=clang++',
                  f'-DGEN={dest}/gen', f'-DVC_BIN={BIN}'], os.path.join(dest, f'cmake{n}.log'))
    run('Compile the programs', ['nice', '-n', '10', 'ninja', '-C', cmake, '-j3'], os.path.join(dest, f'ninja{n}.log'))
    return os.path.join(cmake, 'bin')


def add(m, dest):
    """Translate one more program into an existing build, compile again, and replace bin/ (every program in it is linked
    again with the same stand-ins)"""
    if m not in PROGRAMS:
        fail(f'{m} is not one of {", ".join(PROGRAMS)}')
    if not os.path.isdir(os.path.join(dest, 'bin')):
        fail(f'{dest} has no bin/: make a whole build first')
    if os.path.lexists(os.path.join(dest, 'analysis', m)):
        fail(f'{dest} already has {m}. Move {dest}/analysis/{m} and gen/recomp/gen_{m} away first to make it again')
    headless = find_tools()
    check_programs([m])
    sys.path.insert(0, HERE)
    start = time.time()
    translate(m, headless, dest)
    built = compile_all(dest, '_' + m)
    new = os.path.join(dest, 'bin.new')
    shutil.copytree(built, new)
    old = os.path.join(dest, 'bin.old')
    os.rename(os.path.join(dest, 'bin'), old)
    os.rename(new, os.path.join(dest, 'bin'))
    shutil.rmtree(old)
    print(f'{time.strftime("%I:%M:%S %p")}  Done in {time.time() - start:.0f} s: {dest}/bin/{m}')


def main():
    args = sys.argv[1:]
    if args[:1] == ['--add'] and len(args) in (2, 3):
        return add(args[1], os.path.abspath(args[2] if len(args) == 3 else os.path.join(ROOT, 'build/native')))
    if len(args) > 1 or args and args[0].startswith('-'):
        sys.exit(__doc__)
    dest = os.path.abspath(args[0] if args else os.path.join(ROOT, 'build/native'))
    if ' ' in dest + ROOT:
        fail('the path has a space in it. Visual C++ 4.2 and Ghidra\'s settings need a path without one')
    if os.path.lexists(dest):
        fail(f'{dest} is already there, and nothing in it was changed. Give a new folder, or move this one away first')
    headless = find_tools()
    check_programs()
    sys.path.insert(0, HERE)
    start = time.time()
    os.makedirs(dest)
    for k in ('settings', 'cache', 'temp'):                      # Ghidra's own folders, away from your normal ones
        os.makedirs(os.path.join(dest, 'ghidra', k))
    for m in PROGRAMS:
        translate(m, headless, dest)
    os.rename(compile_all(dest, ''), os.path.join(dest, 'bin'))
    print(f'{time.strftime("%I:%M:%S %p")}  Done in {time.time() - start:.0f} s: {dest}/bin')


if __name__ == '__main__':
    if sys.argv[1:2] == ['--supervise']:
        supervise(sys.argv[2:])
    main()
