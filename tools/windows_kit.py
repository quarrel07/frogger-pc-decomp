#!/usr/bin/env python3
"""Make a folder with which a Windows PC can repeat the whole build with Microsoft's own tools (CL, LIB, CVTRES, LINK).

Usage: windows_kit.py [--out DIR] [--with-tools MSVCRT40.DLL]      (default: build/windows_kit)
FOR YOUR OWN USE ONLY. DON'T SHARE THE KIT: it has bytes from your own game (values, constants, resources and, as known
results, whole exes). With --with-tools it has your own Microsoft tools too (only for a local test, like one in a virtual machine).
The PC needs its own Visual C++ 4.2. Nothing is installed there. The kit has batch files, and tools/windows_kit.js (kit.js in the kit).

The commands, their order, options and response files aren't written a second time here. This tool runs build.py's own
main() in DIR_build, writes down each command that it runs, and makes the batch files from that list. It stops if a
command is of another kind, or if build.py doesn't end with status 0, the recorded exe without the stand-ins (A) and the original with them (B). Two things differ from
a normal build: the paths are relative (an object holds the path of its source), and CVTRES also runs as a step of its
own, with the options that LINK gives it, so that its result can be compared. The linker still reads the .res file.
Done on Windows by Microsoft's tools: every compile, the import libraries (LIB, from a .def file and compiled names),
the other libraries, CVTRES, and both links.
Ready-made by Python on the Mac, because Microsoft's tools can't do it:
- gen/ (gen_data.py: the starting values in the C), the .def files and their names (mklibs.py: from the DLLs on your disc),
  and the data objects and the .res file (extract_data.py): they come from your own game
- what attach.py and linker_standins.py add to objects, and the stand-ins' own object. kit.js joins each changed object on Windows.
  It only does it if CL's object there is the known one, apart from its time stamp. The contents of every section that CL wrote
  come from that object. The added sections, all headers, address fields, symbols and names come from the kit
- the response files. build.py's third link (link_marked), which only measures the stand-ins, isn't repeated
Every file that is made has a known result from the native build. kit.js compares it, and leaves out only time stamps
(and, in the import libraries, 3 bytes at the end of each section record that nothing uses), which it counts.
This tool never deletes or replaces anything: DIR and DIR_build must not exist, and git has to ignore them.
Exit status: 0 the kit is made, 2 something is missing, was refused or is not as expected
"""
import argparse
import collections
import os
import re
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import attach  # noqa: E402
import build  # noqa: E402
import extract_data  # noqa: E402
import linker_standins  # noqa: E402
import mklibs  # noqa: E402

OWN_USE = 'FOR YOUR OWN USE ONLY. DO NOT SHARE THIS FOLDER: it has bytes from your own game'
DLL = 'b6d1ac4d9f165403898531341d13885c770d4177'        # MSVCRT40.DLL 4.10.6038, from MSDEV/REDIST/ANSI on the VC 4.2 disc
PROGRAMS = ['CL.EXE', 'C1.EXE', 'C2.EXE', 'LINK.EXE', 'LIB.EXE', 'CVTRES.EXE', 'MSPDB41.DLL']
TEXTS = ['C1.ERR', 'C23.ERR', 'CL.ERR', 'CL32.MSG', 'CVTRES.ERR']       # the tools' messages
CVTRES = ['CVTRES.EXE', '/NOLOGO', '/READONLY', '/MACHINE:IX86', '/OUT:frogrsrc.obj', 'frogger.res']     # as LINK calls it
LINKS = {'link': 'a', 'link_standins': 'b'}


def stop(text):
    print('STOPPED: ' + text)
    sys.exit(2)


def read(path):
    with open(path, 'rb') as f:
        return f.read()


def put(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'xb') as f:
        f.write(data)


def put_lines(path, rows):
    put(path, ('\r\n'.join(rows) + '\r\n').encode('ascii'))


def ignored(path):
    return not subprocess.run(['git', '-C', ROOT, 'check-ignore', '-q', os.path.join(path, 'x')], capture_output=True).returncode


def run_build(work):
    """Run build.py in `work` with relative paths. Returns [(folder, program, arguments)] for every command it ran."""
    steps, sources = [], []
    real_tool, real_compile, real_path, real_run = build.tool, build.compile_all, build.mklibs_path, mklibs.run

    def record(script, args, cwd):
        kind = {'vcnative.sh': ('CL.EXE',), 'linknative.sh': ('LIB.EXE', 'LINK.EXE')}.get(os.path.basename(script), ())
        if not args or args[0] not in kind or any(ROOT in x or ROOT.replace('/', '\\') in x for x in args):
            stop(f'build.py ran a command that this tool does not know: {script} {" ".join(args)}')
        steps.append((os.path.relpath(cwd, work), args[0], list(args[1:])))

    def tool(script, *args, cwd, env=None, log=None):
        record(script, args, cwd)
        return real_tool(script, *args, cwd=cwd, env=env, log=log)

    def run(command, cwd, env):
        record(command[0], command[1:], cwd)
        return real_run(command, cwd=cwd, env=env)

    def path(name):
        for start, folder in ((os.path.join(ROOT, 'src/game'), 'src'), (os.path.join(ROOT, 'include'), 'include'), (work, '')):
            if name == start or name.startswith(start + '/'):
                return os.path.normpath(os.path.join('..', folder, os.path.relpath(name, start))).replace('/', '\\')
        return real_path(name)

    def compile_all(files, out, gen):
        shutil.copytree(os.path.join(ROOT, 'src/game'), os.path.join(work, 'src'))
        shutil.copytree(os.path.join(ROOT, 'include'), os.path.join(work, 'include'))
        sources.extend(os.path.basename(f) for f in files)
        objects = real_compile(files, out, gen)
        shutil.copytree(out, os.path.join(work, 'raw'))             # as CL wrote them, before attach.py
        return objects
    build.tool, build.compile_all, build.mklibs_path = tool, compile_all, path
    mklibs.run = run
    before, sys.argv = sys.argv, ['build.py', '--out', work]
    try:
        build.main()
        status = 0
    except SystemExit as e:
        status = e.code
    finally:
        sys.argv, mklibs.run = before, real_run
        build.tool, build.compile_all, build.mklibs_path = real_tool, real_compile, real_path
    a, b = (os.path.join(work, x, 'frogger.exe') for x in LINKS)
    if status != 0 or build.sha1(a) != build.ALONE or build.sha1(b) != extract_data.SHA1:
        stop(f'build.py ended with status {status}, and not with 0, the recorded exe without the stand-ins and the original with them')
    # four compiles run at a time: write them down in build.py's order
    compiles = sorted((s for s in steps if s[0] == 'obj'), key=lambda s: sources.index(s[2][-1].split('\\')[-1]))
    return compiles + [s for s in steps if s[0] not in ('obj', 'link_marked')]


def object_ranges(b):
    return [(4, 4, 'stamp')]


def directories(b, base):
    """The time stamps of a resource table that starts at `base`"""
    out, todo = [], [0]
    while todo:
        at = base + todo.pop()
        out.append((at + 4, 4, 'stamp'))
        for k in range(sum(struct.unpack_from('<HH', b, at + 12))):
            to = struct.unpack_from('<I', b, at + 20 + 8 * k)[0]
            if to >> 31:
                todo.append(to & 0x7fffffff)
    return out


def resource_ranges(b):
    place = [struct.unpack_from('<I', b, 40 + 40 * k)[0] for k in range(struct.unpack_from('<H', b, 2)[0])
             if b[20 + 40 * k:28 + 40 * k] == b'.rsrc$01']
    return object_ranges(b) + directories(b, place[0])


def exe_ranges(b):
    pe = struct.unpack_from('<I', b, 60)[0]
    first = pe + 24 + struct.unpack_from('<H', b, pe + 20)[0]
    place = [struct.unpack_from('<I', b, first + 40 * k + 20)[0] for k in range(struct.unpack_from('<H', b, pe + 6)[0])
             if b[first + 40 * k:first + 40 * k + 8].rstrip(b'\0') == b'.rsrc']
    return [(pe + 8, 4, 'stamp')] + directories(b, place[0])


def library_ranges(b, import_library):
    """The dates and object stamps of a library. In one that LIB made from a .def file, also the unused end of each section record"""
    out, pos = [], 8
    while pos + 60 <= len(b):
        size, at = int(b[pos + 48:pos + 58]), pos + 60
        out.append((pos + 16, 12, 'stamp'))
        if b[at:at + 2] == b'\x4c\x01':
            out.append((at + 4, 4, 'stamp'))
            table, count = struct.unpack_from('<II', b, at + 8)
            k = 0
            while import_library and k < count:
                e = at + table + 18 * k
                if b[e + 16] == 3 and b[e + 17]:
                    out.append((e + 18 + 15, 3, 'unused'))
                k += 1 + b[e + 17]
        pos = at + size + (size & 1)
    return out


def recipe(old, new):
    """How to make `new` from `old`: the contents of the old sections and the time stamp are copied, the rest is the kit's.
    Returns (the lines of the recipe, the kit's bytes, how many bytes are copied)."""
    def places(b):
        out = []
        for k in range(struct.unpack_from('<H', b, 2)[0]):
            name, _, _, size, at = struct.unpack_from('<8sIIII', b, 20 + struct.unpack_from('<H', b, 16)[0] + 40 * k)
            if at and size:
                out.append((name, b[at:at + size], at))
        return out
    copies, rest = [(4, 4, 4)], places(new)
    for name, data, at in places(old):
        while rest and rest[0][:2] != (name, data):
            rest.pop(0)
        if not rest:
            stop('a section of the compiled object is not in the changed object, in the same order')
        copies.append((rest.pop(0)[2], at, len(data)))
    ops, kit, pos = [], b'', 0
    for to, at, size in sorted(copies) + [(len(new), 0, 0)]:
        if to > pos:
            ops.append(f'K|{to - pos}')
            kit += new[pos:to]
        if size:
            ops.append(f'C|{at}|{size}')
        pos = to + size
    return ops, kit, sum(c[2] for c in copies)


def join_all(kit, pairs, which):
    """pairs: [(this PC's object, its known bytes, where they are in the kit, the new bytes, the new object)]"""
    rows, copied, ready = [], 0, 0
    for made, old, known, new, to in pairs:
        name = os.path.basename(made)[:-4]
        ops, mine, n = recipe(old, new)
        put_lines(f'{kit}/joins/{which}/{name}.txt', ops)
        put(f'{kit}/joins/{which}/{name}.bin', mine)
        rows.append('|'.join([made, known, f'joins/{which}/{name}', to]).replace('/', '\\'))
        copied, ready = copied + n, ready + len(mine)
    put_lines(f'{kit}/join_{which}.txt', rows)
    return f'{len(rows)} objects: {copied} bytes copied from the object made on Windows, {ready} bytes from the kit'


def batch(name, steps):
    out, folder = [f'rem {name}'], None
    for where, program, args in steps:
        if any(re.search(r'[%&<>|^"\s]', x) for x in args):
            stop(f'an option that a batch file would change: {args}')
        if where != folder:
            out.append(f'cd /d %KIT%work\\{where}')
            folder = where
        what = f'{program} {args[-1]}'
        out += [f'>>%LOG% echo {where}: {program} {" ".join(args)}', f'{program} {" ".join(args)} >>%LOG% 2>&1',
                f'if errorlevel 1 >>%FAILED% echo {where}: {what}']
    return out


def make(kit, work, steps, rows, dll):
    link, standins = os.path.join(work, 'link'), os.path.join(work, 'link_standins')
    compiles = [s for s in steps if s[0] == 'obj']
    import_steps = [s for s in steps if s[0] == 'lib']
    links = {f: [s for s in steps if s[0] == f] for f in LINKS}
    if len(compiles) + len(import_steps) + sum(map(len, links.values())) != len(steps) or any(
            s[-1][1:] != ('LINK.EXE', ['@link.rsp']) or any(x[1] != 'LIB.EXE' or not x[2][0].startswith('@') for x in s[:-1]) for s in links.values()):
        stop('build.py ran its commands in an order that this tool does not know')
    objects = sorted(f for f in os.listdir(os.path.join(work, 'raw')) if f.endswith('.obj'))
    if sorted(x.split('\\')[-1] for s in compiles for x in s[2] if x.startswith('/Fo')) != objects:
        stop('the compiles do not make exactly the objects that are there')
    compare = []                # (group, this PC's file, its known bytes, its ranges)

    def known(group, made, data, ranges, name=None):
        name = name or os.path.basename(made) + '.txt' if ranges else 'none'
        if ranges and not os.path.exists(f'{kit}/ranges/{name}'):
            put_lines(f'{kit}/ranges/{name}', ['%d|%d|%s' % r for r in ranges])
        where = 'known/' + made.replace('work/', '').replace('.exe', '.bin')
        put(f'{kit}/{where}', data)
        compare.append('|'.join([group, made, where, name]).replace('/', '\\'))
        return where
    # the inputs
    for folder in ('src', 'include', 'gen'):
        shutil.copytree(os.path.join(work, folder), f'{kit}/in/{folder}')
    for s in import_steps:
        for x in s[2]:
            x = x[5:] if x.startswith('/DEF:') else x
            if x.endswith(('.c', '.def')) and not os.path.exists(f'{kit}/in/lib/{x}'):
                put(f'{kit}/in/lib/{x}', read(os.path.join(work, 'lib', x)))
    used = set()
    for folder in LINKS:
        for f in sorted(os.listdir(os.path.join(work, folder))):
            if f.endswith('.rsp'):
                text = read(os.path.join(work, folder, f)).decode('ascii')
                put(f'{kit}/in/{folder}/{f}', text.replace('\n', '\r\n').encode())
                used |= set(text.split())
                if f == 'link.rsp':
                    second = text.replace('\nfrogger.res\n', '\nfrogrsrc.obj\n').replace('\n', '\r\n').encode()
                    if b'frogrsrc.obj' not in second:
                        stop('link.rsp has no frogger.res')
                    put(f'{kit}/in/{folder}/link2.rsp', second)
    ready = sorted(f for f in os.listdir(link) if f in used and f.endswith(('.obj', '.res')) and f not in objects)
    for f in ready:
        put(f'{kit}/in/link/{f}', read(os.path.join(link, f)))
    put(f'{kit}/in/link_standins/{linker_standins.OBJECT}', read(os.path.join(standins, linker_standins.OBJECT)))
    # the known results, and the joins
    raw = {o: read(os.path.join(work, 'raw', o)) for o in objects}
    a = {o: read(os.path.join(link, o)) for o in objects}
    b = {o: read(os.path.join(standins, o)) for o in objects}
    where = {o: known('Objects that CL compiled', f'work/obj/{o}', raw[o], object_ranges(raw[o]), 'object') for o in objects}
    names = [s for s in import_steps if s[1] == 'CL.EXE']
    for s in names:
        o = s[2][-1][:-2] + '.obj'
        known('Names for the import libraries that CL compiled', f'work/lib/{o}', read(os.path.join(work, 'lib', o)), [(4, 4, 'stamp')], 'object')
    for s in import_steps:
        if s[1] == 'LIB.EXE':
            lib = next(x[5:] for x in s[2] if x.startswith('/OUT:'))
            data = read(os.path.join(work, 'lib', lib))
            known('Import libraries that LIB made', f'work/lib/{lib}', data, library_ranges(data, True))
    in_a = {o: known('Joined objects for A', f'work/link/{o}', a[o], object_ranges(a[o]), 'object') for o in objects if a[o] != raw[o]}
    in_b = [o for o in objects if a[o] != b[o]]
    notes = [join_all(kit, [(f'work/obj/{o}', raw[o], where[o], a[o], f'work/link/{o}') for o in in_a], 'a')]
    for o in in_b:
        known('Joined objects for B', f'work/link_standins/{o}', b[o], object_ranges(b[o]), 'object')
    notes.append(join_all(kit, [(f'work/link/{o}', a[o], in_a.get(o, where[o]), b[o], f'work/link_standins/{o}') for o in in_b], 'b'))
    for folder, which in LINKS.items():
        for s in links[folder][:-1]:
            text = read(os.path.join(work, folder, s[2][0][1:])).decode()
            lib = re.search(r'/OUT:(\S+)', text).group(1)
            data = read(os.path.join(work, folder, lib))
            known(f'Libraries that LIB made for {which.upper()}', f'work/{folder}/{lib}', data, library_ranges(data, False), f'{which}_{lib}.txt')
    tool = subprocess.run([os.path.join(ROOT, 'tools/linknative.sh'), *CVTRES], cwd=link, capture_output=True, text=True,
                          env=dict(os.environ, LINKNATIVE_TIME=build.RES_STAMP))
    if tool.returncode:
        stop('CVTRES: ' + tool.stdout + tool.stderr)
    rsrc = read(os.path.join(link, CVTRES[4][5:]))
    known('The object that CVTRES made', 'work/link/frogrsrc.obj', rsrc, resource_ranges(rsrc))
    later = []
    for folder, which in LINKS.items():
        exe = read(os.path.join(work, folder, 'frogger.exe'))
        at = known(which.upper(), f'work/{folder}/frogger.exe', exe, exe_ranges(exe), f'{which}_exe.txt')
        later += [f'The object that CVTRES made|work\\clock_{which}\\frogrsrc.obj|known\\link\\frogrsrc.obj|none',
                  f'{which.upper()}|work\\clock_{which}\\frogger.exe|{at}|none'.replace('/', '\\')]
    put_lines(f'{kit}/compare.txt', compare)
    put_lines(f'{kit}/compare_clock.txt', later)
    stamps = [int(x, 16) for x in (build.STAMP, build.RES_STAMP)]
    info = [f'source|{build.SOURCE}', f'note|{linker_standins.summary(rows)}', f'sha1_A|{build.ALONE}', f'sha1_B|{extract_data.SHA1}',
            f'link_stamp|{stamps[0]}', f'res_stamp|{stamps[1]}', f'cvtres|{" ".join(CVTRES)}',
            f'rows|{len(compare)}', f'rows_clock|{len(later)}']
    put_lines(f'{kit}/info.txt', info)
    put(f'{kit}/bytes.bin', bytes(range(256)))
    put(f'{kit}/kit.js', read(os.path.join(ROOT, 'tools/windows_kit.js')).replace(b'\n', b'\r\n'))
    # the tools that the PC needs
    have = {f.lower() for f in os.listdir(link)}
    libs = sorted({x.upper() for x in build.BEFORE if x.lower() not in have} | {'LIBC.LIB', 'OLDNAMES.LIB'})
    need = [f'BIN/{x}' for x in PROGRAMS] + [f'LIB/{x}' for x in libs]
    sums = [f'{build.sha1(os.path.join(ROOT, build.VC, x))}|{x}|tool' for x in need] + [f'{DLL}|BIN/MSVCRT40.DLL|dll']
    put_lines(f'{kit}/tools.txt', [x.replace('/', '\\') for x in sums])
    if dll:
        for x in need + [f'BIN/{t}' for t in TEXTS]:
            put(f'{kit}/tools/{x}', read(os.path.join(ROOT, build.VC, x)))
        put(f'{kit}/tools/BIN/MSVCRT40.DLL', read(dll))
        shutil.copytree(os.path.join(ROOT, build.VC, 'INCLUDE'), f'{kit}/tools/INCLUDE')
    else:
        put(f'{kit}/tools/PUT_YOUR_TOOLS_HERE.TXT', b'BIN, INCLUDE and LIB go here: see README.txt.\r\n')
    # the batch files
    js = 'cscript //nologo //E:JScript %KIT%kit.js'
    start = ['@echo off', 'rem ' + OWN_USE, 'set KIT=%~dp0', 'set LOG=%KIT%work\\log.txt', 'set FAILED=%KIT%work\\failed.txt',
             'set CL=', 'set _CL_=', 'set LINK=', 'set LIB=%KIT%tools\\LIB', 'set INCLUDE=%KIT%tools\\INCLUDE', 'set TMP=%KIT%work\\tmp',
             'set TEMP=%KIT%work\\tmp', 'path %KIT%tools\\BIN;%PATH%', 'cd /d %KIT%']
    copy = ['for %%d in (obj tmp) do md %KIT%work\\%%d', 'for %%d in (src include gen lib link link_standins) do '
            'xcopy /e /i /q /r /y %KIT%in\\%%d %KIT%work\\%%d >nul', 'attrib -r %KIT%work\\*.* /s']
    steps_bat = batch('1. Compile every source file', compiles) + batch('2. The import libraries', import_steps)
    steps_bat += ['rem 3. Put the objects for A together', 'cd /d %KIT%', 'copy /b /y work\\obj\\*.obj work\\link >nul', 'copy /b /y work\\lib\\*.lib work\\link >nul',
                  f'{js} join a', 'if not exist %KIT%work\\joined_a.txt >>%FAILED% echo join a']
    steps_bat += batch('4. The libraries and the resources, and the link of A', links['link'][:-1] + [('link', CVTRES[0], CVTRES[1:])] + links['link'][-1:])
    steps_bat += ['rem 5. The same files with the stand-ins, which are not recovered code', 'cd /d %KIT%',
                  'for %%x in (obj lib res) do copy /b /y work\\link\\*.%%x work\\link_standins >nul',
                  f'{js} join b', 'if not exist %KIT%work\\joined_b.txt >>%FAILED% echo join b']
    steps_bat += batch('6. The libraries and the link of B', links['link_standins'])
    put_lines(f'{kit}/RUN.BAT', start + ['if exist %KIT%work echo STOPPED: there is a work folder already. Move it away first.', 'if exist %KIT%work goto end',
                                          f'{js} check %1', 'if not exist %KIT%work\\dll.txt echo STOPPED: the check did not finish.',
                                          'if not exist %KIT%work\\dll.txt goto end'] + copy + steps_bat
              + ['rem 7. Compare everything', 'cd /d %KIT%', f'{js} report', 'if not exist %KIT%work\\REPORT.TXT echo STOPPED: there is no report.', ':end'])
    put_lines(f'{kit}/CLOCK.BAT', start + [
        'if not "%1"=="YES" echo This is optional. It changes this PC\'s clock and sets it back (it needs an administrator). To do it: CLOCK.BAT YES',
        'if not "%1"=="YES" goto end', 'if exist work\\clock_a echo It was run already: use a new copy of the kit.', 'if exist work\\clock_a goto end',
        'for %%d in (a b) do md work\\clock_%%d', 'for %%x in (obj lib res rsp) do copy /b /y work\\link\\*.%%x work\\clock_a >nul',
        'for %%x in (obj lib res rsp) do copy /b /y work\\link_standins\\*.%%x work\\clock_b >nul', 'md work\\old',
        'for %%d in (a b) do if exist work\\clock_%%d\\frogrsrc.obj move work\\clock_%%d\\frogrsrc.obj work\\old\\%%d.obj >nul',
        f'{js} clock', 'if not exist %KIT%work\\clock_done.txt echo STOPPED: see above, and look at the clock.',
        'if not exist %KIT%work\\clock_done.txt goto end', f'{js} report clock', 'if not exist %KIT%work\\REPORT_CLOCK.TXT echo STOPPED: there is no report.', ':end'])
    put_lines(f'{kit}/README.txt', readme(dll, need))
    # nothing in the kit may show where it was made
    for folder, _, files in os.walk(kit):
        for f in files:
            data = read(os.path.join(folder, f))
            if any(x.encode() in data for x in (ROOT, ROOT.replace('/', '\\'))):
                stop(f'{os.path.join(folder, f)} holds the path of this repository')
    return collections.Counter(x.split('|')[0] for x in compare), notes, ready


def readme(dll, need):
    tools = ['The Microsoft tools in the tools folder are your own copies. They are only for a local test. Do not share them.'] if dll else [
        'Copy these from your own Visual C++ 4.2 to this folder:', '  its BIN folder to tools\\BIN, INCLUDE to tools\\INCLUDE and LIB to tools\\LIB',
        '  MSVCRT40.DLL 4.10.6038 (326,656 bytes) to tools\\BIN. It is in MSDEV\\REDIST\\ANSI on the Visual C++ 4.2 disc.',
        'RUN.BAT checks ' + str(len(need)) + ' of those files, and the DLL, before it starts.']
    return [OWN_USE + '.', 'Some files here are your game: known\\link_standins\\frogger.bin is a copy of its FROGGER.EXE.', '',
            'This folder builds FROGGER.EXE (v3.0e) with Microsoft\'s own Visual C++ 4.2, and compares every step with the Mac\'s build.', *tools, '',
            '1. Put the folder where its path has no spaces, such as C:\\KIT. Nothing is installed, and nothing is written outside it.',
            '2. Open a command window there and type RUN.BAT. The results are on the screen and in work\\REPORT.TXT.',
            '3. Time stamps differ, because they come from the PC\'s clock. They are left out and counted.',
            '   Optional: CLOCK.BAT YES sets the PC\'s clock to the original\'s two times, links again and sets the clock back.',
            '   It needs an administrator. If it is interrupted, set the clock by hand. The clock only stands in for those time stamps.',
            '   Only use it on Windows (a virtual machine is best). Never use it in Wine or CrossOver: their clock is your own computer\'s.', '',
            'It links twice. Without the linker stand-ins, the result is NOT the original. With them it is, but the stand-ins are not',
            'recovered code. So that match does not show what the original\'s dropped code was, or which tools made the original.',
            'Not done by Microsoft\'s tools: the data from your game, the response files, and the parts that are added to some objects.',
            'kit.js adds them only to an object that is the same as the known one, apart from its time stamp.',
            'RUN.BAT any-dll goes on with another MSVCRT40.DLL, or none (a test: the order of the imports can then differ).',
            'Do not start the exes that this makes.']


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, allow_abbrev=False)
    ap.add_argument('--out', default=os.path.join(ROOT, 'build/windows_kit'))
    ap.add_argument('--with-tools', metavar='MSVCRT40.DLL')
    o = ap.parse_args()
    kit = os.path.abspath(o.out)
    work = kit + '_build'
    for x in (kit, work):
        if not ignored(x):
            stop(f'git does not ignore {x}, and the kit has bytes from your game')
        if os.path.lexists(x):
            stop(f'{x} is there already. Move it away first: this tool deletes nothing')
    if o.with_tools and (not os.path.exists(o.with_tools) or build.sha1(o.with_tools) != DLL):
        stop(f'{o.with_tools} is not MSVCRT40.DLL 4.10.6038 (SHA-1 {DLL})')
    print(OWN_USE + (', AND YOUR MICROSOFT TOOLS' * bool(o.with_tools)) + '.\nRunning build.py first, with relative paths:\n', flush=True)
    steps = run_build(work)
    os.makedirs(kit)
    counts, notes, ready = make(kit, work, steps, linker_standins.read(), o.with_tools)
    print(f'\nThe kit is {os.path.relpath(kit, ROOT)}. build.py ran there with the known A and B, and its {len(steps)} commands are in RUN.BAT '
          '(all except the third link, which only measures the stand-ins).\nKnown results to compare: '
          + ', '.join(f'{n} {g}' for g, n in counts.items()))
    print('Joins for A: ' + notes[0] + '\nJoins for B: ' + notes[1])
    print(f'Ready-made, from Python: gen/, the .def files and names, {", ".join(ready)} and {linker_standins.OBJECT}')
    print(OWN_USE + (', and your Microsoft tools.' if o.with_tools else '. It has no Microsoft files: README.txt says where to copy them from.'))


if __name__ == '__main__':
    main()
