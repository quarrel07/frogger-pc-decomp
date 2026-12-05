#!/usr/bin/env python3
"""Plant faults in the microsoft route's setup (tools/vctools.py) and make sure each one is caught, and check the clock proxies.

Usage: vctools_test.py [LINK FOLDER]      (default: build/exe/link, made by build.py --tools microsoft)
It needs build/vctools (vctools.py setup), and Wine on macOS and Linux. Writes only to out/vctools_test/.
  - the DLL check: a missing DLL and a wrong one are refused, with where to find the right one
  - a missing proxy, a changed one, and the real DLL in the proxy's place are refused (the programs are not run then),
    and setup's trial run of LINK and CVTRES with a fixed time finds a missing or real one
  - the proxies: every export of MSVCRT40.DLL except time() goes to the real DLL, under the same name and number,
    and every name that CVTRES takes from CRTDLL except time() goes to the system's CRTDLL
  - the clock: a small link and CVTRES with a fixed time write that time; without one they write the real clock's
  - no other byte: LINK with the proxy and no fixed time gives the same exe as LINK with the real DLL, apart from the
    time stamp. With a link folder, also for the whole game: A's inputs, apart from the stamps of the header and resources
Exit status 0: everything is right.
"""
import os
import shutil
import struct
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import vctools  # noqa: E402
import windows_kit  # noqa: E402

OUT = os.path.join(ROOT, 'out', 'vctools_test')
FIXED = 0x350553ce
results = []


def say(ok, text):
    results.append(bool(ok))
    print(f'{"ok  " if ok else "FAIL"} {text}', flush=True)


def refused(call, *words):
    try:
        call()
    except vctools.Refused as e:
        return all(w in str(e) for w in words), str(e).splitlines()[0][:140]
    return False, 'not refused'


def stamp(path):
    with open(path, 'rb') as f:
        b = f.read()
    return struct.unpack_from('<I', b, struct.unpack_from('<I', b, 60)[0] + 8)[0] if b[:2] == b'MZ' else struct.unpack_from('<I', b, 4)[0]


def masked(path, ranges):
    with open(path, 'rb') as f:
        b = bytearray(f.read())
    for at, n, _ in ranges(bytes(b)):
        b[at:at + n] = bytes(n)
    return bytes(b)


def faults(tools):
    ok, why = refused(lambda: vctools.find_dll(os.path.join(OUT, 'nothing', 'MSVCRT40.DLL')), 'REDIST\\ANSI', 'not there')
    say(ok, f'a missing DLL is refused: {why}')
    ok, why = refused(lambda: vctools.find_dll(os.path.join(tools, 'BIN', 'CVTRES.EXE')), vctools.DLL_SHA1, 'REDIST\\ANSI')
    say(ok, f'a wrong DLL is refused: {why}')
    ok, why = refused(lambda: vctools.find_dll(os.path.join(tools, 'BIN', 'MSVCRT40.DLL')), vctools.DLL_SHA1)
    say(ok, f'the proxy given as the DLL is refused: {why}')
    say(not vctools.problems(), 'build/vctools is ready as it is: ' + ('; '.join(vctools.problems()) or 'no problem'))
    for name, plant, words in (('missing', 'CRTDLL.DLL', ['CRTDLL.DLL is missing']), ('changed', 'MSVCRT40.DLL', ['MSVCRT40.DLL has changed']),
                               ('real', 'MSVCRT40.DLL', ['MSVCRT40.DLL', 'goes to the proxy itself'])):
        copy = os.path.join(OUT, name)
        shutil.copytree(tools, copy, ignore=shutil.ignore_patterns('tmp', 'real', 'proxy'))
        path = os.path.join(copy, 'BIN', plant)
        if name == 'missing':
            os.replace(path, path + '.away')
        elif name == 'changed':
            with open(path, 'r+b') as f:
                f.seek(0x400)
                f.write(b'\xcc')
        else:
            shutil.copyfile(os.path.join(copy, 'BIN', vctools.REAL_DLL), path)
            with open(os.path.join(copy, 'ready.txt'), 'w') as f:          # as if the list had been made for it
                f.write(''.join(f'{vctools.sha1(os.path.join(copy, "BIN", p))}  {p}\n' for p in sorted(os.listdir(os.path.join(copy, 'BIN')))))
        os.environ['VCTOOLS_DIR'] = copy
        vctools._ready.clear()
        bad = vctools.problems()
        ok, why = refused(lambda: vctools.command('linknative.sh', ['LINK.EXE', '/?']), *words)
        say(ok and any(words[0] in b for b in bad), f'{name} proxy ({plant}): the tools are refused: {why}')
        if name != 'changed':       # setup's own run of the tools must see it too
            bad = vctools.smoke(copy)
            want = 'CVTRES.EXE' if plant == 'CRTDLL.DLL' else 'LINK.EXE'
            say(bad and bad[0].startswith(want), f'{name} proxy ({plant}): setup\'s trial run says: {bad[0] if bad else "nothing"}')
        del os.environ['VCTOOLS_DIR']
        vctools._ready.clear()


def proxies(tools):
    real = vctools.exports(os.path.join(tools, 'BIN', vctools.REAL_DLL))
    got = vctools.exports(os.path.join(tools, 'BIN', 'MSVCRT40.DLL'))
    same = [(n, name) for n, name, _ in got] == [(n, name) for n, name, _ in real]
    forwarded = [name for _, name, to in got if to == f'{vctools.REAL_DLL[:-4]}.{name}']
    own = [name for _, name, to in got if to is None]
    say(same and own == ['malloc', 'time'] and len(forwarded) == len(got) - 2,
        f'MSVCRT40.DLL: {len(got)} exports with the real DLL\'s names and numbers, {len(forwarded)} forwarded to {vctools.REAL_DLL}, its own: {own}')
    link = vctools.imports(os.path.join(tools, 'BIN', 'LINK.EXE'), 'MSVCRT40.dll')
    say(all(n in forwarded for n in link if n not in ('time', 'malloc')) and 'qsort' in forwarded,
        f'every one of LINK\'s {len(link)} imports from MSVCRT40.dll except time and malloc goes to the real DLL (qsort among them)')
    names = vctools.imports(os.path.join(tools, 'BIN', 'CVTRES.EXE'), 'CRTDLL.dll')
    got = vctools.exports(os.path.join(tools, 'BIN', 'CRTDLL.DLL'))
    own = [name for _, name, to in got if to is None]
    say(sorted(n for _, n, _ in got) == sorted(names) and own == ['time'],
        f'CRTDLL.DLL: CVTRES\'s {len(names)} imports, all but {own} forwarded to {vctools.system_crtdll()}')


def clock(tools):
    work = os.path.join(OUT, 'clock')
    os.makedirs(work)
    with open(os.path.join(work, 'tiny.c'), 'w') as f:
        f.write('int __stdcall ExitProcess(int);\nvoid start(void) { ExitProcess(0); }\n')
    r = vctools._raw('CL.EXE', ['/nologo', '/c', '/O2', '/Zl', 'tiny.c'], work, os.path.join(tools, 'BIN'))
    say(not r.returncode, f'CL through the proxy compiles: exit status {r.returncode} {r.stdout.strip()[:80]}')
    exes = {}
    for case, bin_dir, env in (('fixed', 'BIN', {'LINKNATIVE_TIME': hex(FIXED)}), ('clock', 'BIN', {}), ('real', 'real', {})):
        t = time.time()
        r = vctools._raw('LINK.EXE', ['/NOLOGO', '/NODEFAULTLIB', '/ENTRY:start', '/SUBSYSTEM:CONSOLE', '/MACHINE:IX86', f'/OUT:{case}.exe',
                                      'tiny.obj', 'KERNEL32.LIB'], work, os.path.join(tools, bin_dir), env)
        exes[case] = os.path.join(work, case + '.exe')
        s = stamp(exes[case]) if os.path.exists(exes[case]) else 0
        want = (FIXED,) if case == 'fixed' else range(int(t) - 5, int(time.time()) + 5)
        say(not r.returncode and s in want, f'LINK, {case}: exit status {r.returncode}, time stamp {s:#x}'
            + (' (the fixed time)' if case == 'fixed' else f' ({int(time.time()) - s} s before now: the real clock)'))
    header = lambda b: [(struct.unpack_from('<I', b, 60)[0] + 8, 4, 'stamp')]  # noqa: E731
    say(len({masked(x, header) for x in exes.values()}) == 1, 'the three exes are the same apart from the time stamp')


def cvtres(tools, link):
    res = os.path.join(link, 'frogger.res')
    if not os.path.exists(res):
        print(f'(there is no {os.path.relpath(res, ROOT)}, so CVTRES is not checked)')
        return
    objects = {}
    for case, bin_dir, env in (('fixed', 'BIN', {'LINKNATIVE_TIME': '0x350553ce', 'LINKNATIVE_RESTIME': '0x350553ca'}),
                               ('clock', 'BIN', {}), ('real', 'real', {})):
        work = os.path.join(OUT, 'cvtres_' + case)            # the object holds its own name: the same one in each folder
        os.makedirs(work)
        shutil.copyfile(res, os.path.join(work, 'frogger.res'))
        t = time.time()
        r = vctools._raw('CVTRES.EXE', ['/NOLOGO', '/READONLY', '/MACHINE:IX86', '/OUT:frogrsrc.obj', 'frogger.res'], work, os.path.join(tools, bin_dir), env)
        objects[case] = os.path.join(work, 'frogrsrc.obj')
        s = stamp(objects[case]) if os.path.exists(objects[case]) else 0
        want = (0x350553ca,) if case == 'fixed' else range(int(t) - 5, int(time.time()) + 5)
        say(not r.returncode and s in want, f'CVTRES, {case}: exit status {r.returncode}, time stamp {s:#x}'
            + (' (the fixed resource time)' if case == 'fixed' else ' (the real clock)'))
    def ranges(b):          # and the stamp at the end of .debug$S, which only CVTRES's object has (not the exe)
        at, size = [struct.unpack_from('<II', b, 20 + 40 * k + 16) for k in range(struct.unpack_from('<H', b, 2)[0])
                    if b[20 + 40 * k:28 + 40 * k] == b'.debug$S'][0][::-1]
        return windows_kit.resource_ranges(b) + [(at + size - 4, 4, 'stamp')]
    say(len({masked(x, ranges) for x in objects.values()}) == 1,
        'the three objects are the same apart from the time stamps of the object, its resource tables and .debug$S')


def whole(tools, link):
    if not os.path.exists(os.path.join(link, 'link.rsp')):
        print(f'(there is no {os.path.relpath(link, ROOT)}/link.rsp, so the whole game is not linked again)')
        return
    exes = {}
    for case in ('BIN', 'real'):
        work = os.path.join(OUT, 'whole_' + case)
        shutil.copytree(link, work, ignore=shutil.ignore_patterns('frogger.exe', 'frogger.map', '*.txt'))
        r = vctools._raw('LINK.EXE', ['@link.rsp'], work, os.path.join(tools, case))
        exes[case] = os.path.join(work, 'frogger.exe')
        say(not r.returncode and os.path.exists(exes[case]), f'the whole link of A, {"with the proxy" if case == "BIN" else "with the real DLL"} '
            f'and no fixed time: exit status {r.returncode}')
    if all(os.path.exists(x) for x in exes.values()):
        a, b = (masked(x, windows_kit.exe_ranges) for x in exes.values())
        say(a == b, f'the two exes are the same apart from the time stamps of the header and resources ({sum(x != y for x, y in zip(a, b))} other bytes differ)')


def main():
    link = os.path.abspath(sys.argv[1] if sys.argv[1:] else os.path.join(ROOT, 'build/exe/link'))
    os.environ['VC_TOOLS'] = 'microsoft'
    os.environ.pop('VCTOOLS_DIR', None)
    tools = vctools.folder()
    if vctools.problems():
        sys.exit('build/vctools is not ready: python3 tools/vctools.py setup')
    if os.path.exists(OUT):
        shutil.rmtree(OUT)
    os.makedirs(OUT)
    faults(tools)
    proxies(tools)
    clock(tools)
    cvtres(tools, link)
    whole(tools, link)
    print(f'{sum(results)} of {len(results)} are right')
    sys.exit(0 if all(results) else 1)


if __name__ == '__main__':
    main()
