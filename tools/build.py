#!/usr/bin/env python3
"""Build the whole FROGGER.EXE (v3.0e) from this repository and the user's own game and compiler, and compare it.

It links twice with the same objects and libraries:
  without the stand-ins   the recovered source                     build/exe/link/frogger.exe (and frogger.map)
  with the stand-ins      the same, plus the linker stand-ins      build/exe/link_standins/frogger.exe (and frogger.map)
The second one is the result. The first one must be exactly the recorded exe (ALONE), which isn't the original.
The recovered source is v3.0e's 1198 functions, and a few functions that v3.0e's linker very likely or likely dropped. Those
are rebuilt from another build (press, July 1997), not recovered from v3.0e (config/dropped.tsv, tools/dropped_check.py).
The stand-ins are NOT recovered code (tools/linker_standins.py, config/linker_standins.tsv). The first link never uses them.
Usage: build.py [--changed] [--tools native|microsoft] [--msvcrt40 PATH] [--no-standins] [--real-link] [--fill-missing] [--src DIR] [--out DIR]
       build.py --dll MRGLD16R [--changed] [--tools native|microsoft] [--msvcrt40 PATH]    a renderer DLL instead (tools/dll_build.py)
It needs game/disc (a copy of the whole disc) and Visual C++ 4.2 in reference/msvc42, checked by SHA-1 (NEEDED).
--tools          native: VC 4.2's tools translated to arm64 code (tools/native/setup.py; only on an arm64 Mac).
                 microsoft: Microsoft's own CL, LIB, CVTRES and LINK, directly on Windows and through Wine or CrossOver
                 elsewhere (CX_BOTTLE names the bottle). It needs MSVCRT40.DLL 4.10.6038 from the VC 4.2 disc (--msvcrt40, or
                 reference/msvc42_redist), and sets itself up in build/vctools (tools/vctools.py). The same commands, options
                 and response files.
                 The default: native on an arm64 Mac when the native tools are set up, microsoft otherwise (vctools.py).
The steps, all in build/exe/:
  1. gen_data.py: the starting values of the variables that the C defines, from the user's exe (gen/). These bytes are
     copied too, and the build counts them. Then compile every FROGGER file with its own options and /DGAME_DATA (obj/)
  2. extract_data.py: the variables the C does not define yet (none today), from the user's exe (data/). A BRIDGE: these bytes
     are copied as objects, and counted. attach.py puts each one, and the COMMON variables, in front of the object of its
     owner (config/vars.tsv; some owners are guesses). owners_check.py then stops the build if one is somewhere else
  3. mklibs.py: the import libraries that VC 4.2 does not have (lib/); the resources as a .res file (copied too)
  4. LIB: u446540.c is cdaudio.lib, and the files from 0x446b80 on are game.lib: code after the import stubs
  5. LINK 4.20, with a map. The time stamps come from the linker's clock, which is set to the original's link time and
     resource time (LINKNATIVE_TIME, LINKNATIVE_RESTIME; on the microsoft route, the clock proxies of tools/vctools.py read
     them): they are copied too. Nothing is changed in the exe after the link
  6. Compare every byte of the link without the stand-ins with the recorded exe (ALONE)
  7. Copy its inputs to link_standins/, add the stand-ins, link again, and measure what they put in the exe (link_marked/
     has a third link with every byte of theirs changed). Stop if it's more than the copied texts, or if the first link's
     files changed. Compare every byte with the original. If an exe isn't what it must be, firstdiff.py names the differences
Microsoft's own tools have also given both exes, on Windows XP, with one MSVCRT40.DLL beside them and the clock set (REAL_LINK).
If LINK cannot resolve a name, it stops with the list (build/exe/missing.tsv), and there is no exe.
Every program it starts has limits that the kernel enforces (vctools.limited_run).

--changed        build a game whose source you changed. A function that differs from the original doesn't stop the build; a file
                 that doesn't compile, or a failed link, still does. The end says how many functions differ (tools/check.py) and
                 where the exe is, and the exit status is 0. It is the link without the stand-ins: they are no code of the game,
                 they were chosen so that the original source gives the original's bytes, and the checks on them only fit that
--no-standins    only the link without the stand-ins. It doesn't load linker_standins.py or its table, so they can be missing
--fill-missing   go on with something for the missing names (filled.tsv): a second name for a variable that has another
                 name already (renamed in copies of the objects), functions that are 16 bytes of int3, and 4 zero
                 bytes for data. No stand-ins, and it's NOT a build of the game. It has nothing to do with the linker stand-ins
--src DIR        compile the .c files of another folder: a trial of source fixes
--real-link      link both inputs again with the real LINK.EXE (vc42.sh), and compare its exes with the native ones.
                 Only on the native route: the microsoft route links with the real LINK.EXE already
The last line says the result. Exit status:
  0  FROGGER.EXE matches the original. The normal build: with the stand-ins, and the link without them is exactly the recorded
     exe (ALONE). With --no-standins: the link without them matches the original (then the stand-ins aren't needed any more)
  1  something else was built: an exe differs from the original in another way, the link without the stand-ins isn't the
     recorded exe, or it matches the original although the stand-ins are still there (they aren't needed any more, or the two
     links are mixed up)
  2  something is missing, failed or was refused, and there is no result
  3  a trial (--src, --fill-missing), whatever the results are
  5  --no-standins, with the expected result: the recorded exe (ALONE), which doesn't match the original
  (4 isn't used any more. Before, it meant what 0 means now.)
"""
import argparse
import collections
import concurrent.futures
import glob
import hashlib
import os
import re
import shutil
import struct
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
if __name__ == '__main__':
    import vctools
    vctools.utf8_again()
import attach  # noqa: E402
import changed  # noqa: E402
import check  # noqa: E402
import extract_data  # noqa: E402
import gen_data  # noqa: E402
import match  # noqa: E402
import mklibs  # noqa: E402
import own_vars  # noqa: E402
import owners_check  # noqa: E402
import relocs  # noqa: E402
import vctools  # noqa: E402

VC = 'reference/msvc42/MSDEV/'
NEEDED = {
    'game/disc/FROGGER/FROGGER.EXE': extract_data.SHA1,
    VC + 'BIN/CL.EXE': '20eb3132e1f8ecea6e7ddc7f602b0ba5b3ac85e8',
    VC + 'BIN/C1.EXE': 'e6df261b8688fe63aacf800dede913e07f14d3f3',
    VC + 'BIN/C2.EXE': 'c6ebf6446367b9148e7f2f136592d54ac26a1107',
    VC + 'BIN/LINK.EXE': 'cfaea7902c8299505f1b17a3e0b36bb34b2a77d7',
    VC + 'BIN/CVPACK.EXE': '06969ca1f09d8654b9ec81a54f3089132c865687',
    VC + 'BIN/CVTRES.EXE': 'a1f7e44314b3fdccd3668a68467a368d702f8096',
    VC + 'LIB/LIBC.LIB': '03efc5b18a73efe1e05e529f9a5d20809ab3e757',
    VC + 'LIB/OLDNAMES.LIB': '43181f95719882c180684b6fdd7bade0c29f10f8',
    VC + 'LIB/UUID.LIB': '4c91b0e0ced78d5c160e73b286ed43c8137c7270',
}
# What the recovered source gives today, without stand-ins. Change it only with a source change whose effect on A is understood.
ALONE = 'c6b6f5e8f767f40fb8bd7f069d266d81d04cf26c'
# Measured on December 1, 2026. Measure again before changing what this says.
REAL_LINK = '''Two builds have given the bytes of the link with the stand-ins, both with the original's time stamps and the stand-ins: the native one, and one on Windows XP on
December 1, 2026 (tools/windows_kit.py). There, Microsoft's own CL, LIB, CVTRES and LINK made both links, with one MSVCRT40.DLL from the VC 4.2
disc (4.10.6038) beside them. The one without stand-ins was the recorded exe (a2279f8b..., before WideToAnsi was in the source), and all 80 objects were as known, apart from time stamps. Some inputs were
made on a Mac: data from the exe, .def files, names, response files, what's joined to three objects, and the stand-ins. Without that
DLL beside them, the objects were the same, but the exes weren't (892 and 890 bytes, besides time stamps). Which DLL Windows took then wasn't checked. In CrossOver with its own DLL, an earlier
test gave another order of the import slots. It isn't known which tools or DLLs the original was made with, or shown that LINK's sort (qsort)
alone is the cause. None of this says anything about the code that the original's linker dropped.'''
STAMP, RES_STAMP = '0x350553ce', '0x350553ca'       # when the original was linked, and when CVTRES ran
# Two static libraries hold the code from 0x446540 on. LINK puts the COMMON variables of each library in a block of its
# own (tested). The block 0x4991c0-0x4991f4 is used only by 0x446540-0x446b7f, and no library code uses the game's.
CD_AUDIO, LIBRARY = 0x446540, 0x446b80              # the first functions of cdaudio.lib and game.lib
# The order that the import names in the exe show: KERNEL32 to winplay are read before the library, GDI32 to
# DSOUND give something only on the second pass. Where UUID.LIB stands only has to be before the library.
# DirectInput's data formats belong in dinput.lib. They have a library of their own, right behind it, because the
# native LIB.EXE cannot add an object to a library yet (it stops at sscanf "%ho"; the real one can).
BEFORE = ['KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB', 'dinput.lib', 'dinput_formats.lib', 'OLE32.LIB', 'ADVAPI32.LIB', 'WINMM.LIB',
          'dsound.lib', 'UUID.LIB', 'dplayx.lib', 'winplay.lib', 'cdaudio.lib', 'game.lib']
LINK_ENV = {'LINKNATIVE_TIME': STAMP, 'LINKNATIVE_RESTIME': RES_STAMP}
SWITCHES = ['/NOLOGO', '/SUBSYSTEM:WINDOWS', '/INCREMENTAL:NO', '/MACHINE:IX86', '/OUT:frogger.exe', '/MAP:frogger.map']


def fail(text):
    print(text + '\n\nFROGGER.EXE was not built.', flush=True)
    sys.exit(2)


def sha1(path):
    with open(path, 'rb') as f:
        return hashlib.sha1(f.read()).hexdigest()


def check_inputs(dll=None):
    bad = []
    for path, want in NEEDED.items():
        full = os.path.join(ROOT, path)
        if not os.path.exists(full):
            bad.append(f'  {path}: not there')
        elif sha1(full) != want:
            bad.append(f'  {path}: SHA-1 {sha1(full)}, it must be {want}')
    bad += ['  ' + x for x in vctools.route_problems(vctools.route(), dll)]
    if bad:
        fail('These inputs are missing or not the right ones:\n' + '\n'.join(bad))
    if vctools.route() == 'microsoft':
        try:
            print(vctools.prepare(dll), flush=True)
        except vctools.Refused as e:
            fail(str(e))
        return
    where = [vctools.limited_run([os.path.join(ROOT, 'tools', s), '--where'], timeout=60).stdout.strip() for s in ('vcnative.sh', 'linknative.sh')]
    print('The native compiler and linker: ' + ', '.join(where))


def tool(script, *args, cwd, env=None, log=None):
    t = time.time()
    r = vctools.run(script, list(args), cwd, env=env, nice=True)
    text = r.stdout + r.stderr
    if log:
        with open(log, 'w') as f:
            f.write(text)
    return r.returncode, text, time.time() - t


def compile_all(sources, out, gen):
    os.makedirs(out)
    inc = '/I' + mklibs_path(os.path.join(ROOT, 'FROGGER'))

    def one(src):
        obj = os.path.join(out, os.path.basename(src)[:-2] + '.obj')
        code, text, _ = tool('vcnative.sh', 'CL.EXE', *check.FLAGS, *check.file_flags(src), '/DGAME_DATA', inc, '/I' + mklibs_path(gen),
                             '/Fo' + mklibs_path(obj), mklibs_path(src), cwd=out)
        return src, obj, code or not os.path.exists(obj) or not os.path.getsize(obj), text
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        results = list(pool.map(one, sources))
    bad = [(s, t) for s, _, wrong, t in results if wrong]
    if bad:
        fail('These files do not compile:\n' + '\n'.join(f'{os.path.relpath(s, ROOT)}\n{t}' for s, t in bad))
    return [o for _, o, _, _ in results]


def mklibs_path(path):
    """A path as the VC 4.2 tools read it."""
    return vctools.winpath(path)


def markers(sources):
    """{function address: its name in the C}, {file: its first function's address}"""
    names, first = {}, {}
    for s in sources:
        with open(s, encoding='latin1') as f:
            rows = [(int(m.group(1), 16), m.group(3)) for m in relocs.MARKER.finditer(f.read())]
        if not rows:
            fail(f'{s} has no FUNCTION marker, so its place in the link is not known')
        names.update(rows)
        first[s] = min(rows)[0]
    return names, first


def decorated(objects, names):
    """{function address: the object's own name for it}, for names other objects can see"""
    by = {}
    for o in objects:
        for s in match.Coff(o).symbols:
            if s['section'] > 0 and s['type'] == 0x20 and s['cls'] == 2:
                by[re.sub(r'^[_@]|@\d+$', '', s['name'])] = s['name']
    return {a: by[n] for a, n in names.items() if n in by}


def left_over(data, units, names):
    """What the C does not define of each block of variables: {its start: [(start, end, owner's first function)]}. The C's part of an
    original file's variables is at their end: LINK places an object's sections in order, and the bridge's come first."""
    rows = [r for r in own_vars.read() if r[4] == '.data']
    literals = set(gen_data.initializer_literals(data))
    out = {}
    for lo, hi, _, kind, _ in data.layout:
        if kind != 'vars':
            continue
        out[lo] = []
        mine = [r for r in rows if lo <= r[1] < hi]
        for first in sorted({r[3] for r in mine}, key=lambda f: min(r[1] for r in mine if r[3] == f)):
            part = [r for r in mine if r[3] == first]
            start, end = part[0][1], part[-1][1] + part[-1][2]
            inside = [u for u in units if start <= u[0] < end]
            if inside:
                for (_, a, _), (b, _, name) in zip(inside, inside[1:]):
                    if not a <= b < a + 8:
                        fail(f'{name}: the C defines nothing from {a:06x} to it')
                own = [r[1] for r in part if r[1] not in literals]
                end = start if inside[0][0] == own[0] else inside[0][0]
            if end > start:
                out[lo].append((start, end, first))
    return out


def common_in(objects, data):
    """The game's COMMON variables that our objects define, each with its biggest size: [(start, end, symbol)]. One with a second
    name that the C uses too is left out: the bridge gives the second one (a wrong second variable: firstdiff.py shows it)."""
    at, size = {n: a for a, names in data.names.items() for n in names}, collections.Counter()
    for o in objects:
        for s in match.Coff(o).symbols:
            if s['section'] == 0 and s['value'] and s['cls'] == 2 and at.get(s['name'], 0) >= extract_data.DATA_END:
                size[s['name']] = max(size[s['name']], s['value'])
    for n in [n for n in size if data.sym(at[n]) in data.used - {n}]:
        print(f'{n[1:]} is there twice, the second time as {data.sym(at[n])[1:]}: the C uses both names')
        del size[n]
    return sorted((at[n], at[n] + k, n) for n, k in size.items())


def extract(out, functions, objects, data, units):
    """Run extract_data.py's work, with real names in place of _f_<address> in the pointers to functions."""
    os.makedirs(out)
    # the COMMON variables that the link will refer to: from our objects by name, and from the variables by address
    data.used = {s['name'] for o in objects for s in match.Coff(o).symbols if s['section'] == 0}
    data.keep = {a for a, n in data.names.items() if data.used & set(n)}
    data.keep |= {data.exe.u32(p) for p in data.places if p >= 0x46e000}
    common = common_in(objects, data)
    data.in_c = sorted([(a, b, '_' + data.link_names.get(n, n)) for a, b, n in units] + common)
    data.left = left_over(data, units, data.names)
    data.pieces = {lo: [(a, b) for a, b, _ in rows] for lo, rows in data.left.items()}
    data.common_in_c = [(a, b) for a, b, _ in common]
    rows = [r for r in own_vars.read() if r[4] == 'COMMON']
    data.common_owner = {a: max(rows, key=lambda r: (r[1] <= a, r[1]))[3] for a in data.symbols if 0x48a838 <= a < 0x4ab730}
    extract_data.extract(data, out)
    missing = collections.Counter()
    for path in glob.glob(os.path.join(out, '*.obj')):
        with open(path, 'rb') as f:
            raw = f.read()
        secs, syms, strings, _ = attach.parse(raw)
        if not any(attach.name_of(s, strings).startswith('_f_') for s in syms):
            continue
        sections = [(n.rstrip(b'\0').decode(), d if d is not None else size, fl,
                     [(off, attach.name_of(syms[i], strings), t) for off, i, t in rel]) for n, size, d, rel, fl in secs]

        def real(name):
            if not name.startswith('_f_'):
                return name
            if int(name[3:], 16) not in functions:
                missing[name] += 1
            return functions.get(int(name[3:], 16), name)
        symbols = [(real(attach.name_of(s, strings)), *struct.unpack_from('<Ih', s, 8), s[16]) for s in syms]
        sections = [(n, d, fl, [(off, real(s), t) for off, s, t in rel]) for n, d, fl, rel in sections]
        with open(path, 'wb') as f:
            f.write(extract_data.coff(sections, symbols))
    return missing


def place_data(data, firsts, objects, out):
    """Attach each extracted vars_ and common_ object to the file that owns it (config/vars.tsv). Returns the bytes copied."""
    starts = sorted((a, objects[s]) for s, a in firsts.items())
    copied, plan, rows = 0, collections.defaultdict(list), []
    for left in data.left.values():
        for lo, hi, first in left:
            plan[[o for a, o in starts if a <= first][-1]].append(lo)
            copied += hi - lo
    # the library's .bss: a library member with nothing that LINK looks for would never be loaded
    others = collections.defaultdict(list)
    others[next(o for a, o in starts if a >= LIBRARY)] = ['bss_48a5d0.obj']
    for first, name in data.common_files.items():
        others[[o for a, o in starts if a <= first][-1]].append(name)
    for obj in sorted(set(plan) | set(others)):
        blocks = plan[obj]
        with open(obj, 'rb') as f:
            merged = f.read()
        for name in others[obj]:
            if os.path.exists(os.path.join(out, name)):
                with open(os.path.join(out, name), 'rb') as f:
                    merged = attach.attach(merged, f.read())
        for lo in reversed(blocks):                     # each goes in front of what is there
            with open(os.path.join(out, 'vars_%06x.obj' % lo), 'rb') as f:
                merged = attach.attach(merged, f.read())
            rows.append((lo, os.path.basename(obj)))
        with open(obj, 'wb') as f:
            f.write(merged)
    return copied, sorted(rows)


def fill_missing(missing, data, link, objects):
    """Define the missing names in filled.obj, and rename second names in link/. It is only for --fill-missing."""
    main_name = {a: n[0] for a, n in data.names.items()}
    second, rows, symbols, code, zeros = {}, [], [], 0, 0
    for name in missing:
        m = re.search(r'_(?:00)?(4[0-9a-f]{5})(@\d+)?$', name)
        addr = int(m.group(1), 16) if m else 0
        if addr >= 0x46e000 and main_name.get(addr, name) != name and any(
                lo <= addr < hi and kind not in ('literals', 'library') for lo, hi, _, kind, _ in data.layout):
            second[name] = main_name[addr]
            rows.append((name, 'second name of ' + main_name[addr]))
        elif addr >= 0x46e000:
            symbols.append((name, 4 * zeros, 2, 2))
            zeros += 1
            rows.append((name, '4 zero bytes'))
        else:
            symbols.append((name, 16 * code, 1, 2))
            code += 1
            rows.append((name, '16 bytes of int3'))
    for obj in objects:
        path = os.path.join(link, obj)
        with open(path, 'rb') as f:
            raw = attach.rename(f.read(), second)
        with open(path, 'wb') as f:
            f.write(raw)
    with open(os.path.join(link, 'filled.obj'), 'wb') as f:
        f.write(extract_data.coff([('.text', b'\xcc' * (16 * code), 0x60500020, []),
                                   ('.data', bytes(4 * zeros), 0xc0300040, [])], symbols))
    return rows


def run_tool(program, argument, folder):
    """A linker program, as both links use it"""
    return tool('linknative.sh', program, argument, cwd=folder, env=LINK_ENV)[:2]


def files_in(folder):
    return {f: sha1(os.path.join(folder, f)) for f in os.listdir(folder)}


def differ(got, want):
    """How many bytes differ as they stand, and the difference in size"""
    return sum(x != y for x, y in zip(got, want)) + abs(len(got) - len(want))


def differ_text(got, want):
    n = differ(got, want)
    return f'{n} byte{"s" * (n != 1)} differ{"s" * (n == 1)}'


def source(folder):
    """What the link without the stand-ins is built from: v3.0e's functions, and the ones that are rebuilt from another build"""
    counts = [0, 0]
    for path in glob.glob(os.path.join(folder, '*.c')):
        with open(path, encoding='latin1') as f:
            text = f.read()
        counts = [counts[0] + len(check.ANNOT.findall(text)), counts[1] + len(re.findall(r'^/\* DROPPED, from the press build', text, re.M))]
    more = ', and WideToAnsi, which the installer has too (config/README.md)' if os.path.exists(os.path.join(folder, 'u41b020.c')) else ''
    return (f"the recovered source (v3.0e's {counts[0]} functions, and {counts[1]} function{'s' * (counts[1] != 1)} that its linker very likely "
            f'or likely dropped, rebuilt from the July 1997 press build{more})')


SOURCE = source(os.path.join(ROOT, 'FROGGER'))


def compare_functions():
    """tools/check.py on every function of FROGGER, with the tools of this build -> changed.functions()'s result, or None"""
    env = dict(os.environ)
    if vctools.route() == 'microsoft':
        env['VC'] = 'microsoft'
    r = vctools.limited_run([sys.executable, os.path.join(ROOT, 'tools/check.py'), '--no-proof'], env=env, timeout=1800)
    return changed.functions('check.py', r.stdout)


def verdict(want, alone, both=None, count=0):
    """-> (the last line, the exit status). alone, both: the bytes of the exes without and with the stand-ins. both is None
    when the stand-ins weren't used. count: how many stand-ins there are."""
    mine, sha = hashlib.sha1(alone).hexdigest(), extract_data.SHA1
    if both is None:
        if alone == want:
            return f'FROGGER.EXE matches v3.0e (SHA-1 {sha}), built without linker stand-ins', 0
        if mine == ALONE:
            return (f"FROGGER.EXE doesn't match the original: it was built without the linker stand-ins. Its SHA-1 is {mine}, and "
                    f'{differ_text(alone, want)}. That is the expected result without them', 5)
        return (f"FROGGER.EXE doesn't match the original, and it isn't the recorded build without the stand-ins either: its SHA-1 is "
                f'{mine} (recorded: {ALONE}), and {differ_text(alone, want)} from the original. Find out why', 1)
    if alone == want:
        return ("NOT ACCEPTED: the link without the stand-ins matches the original already, so they aren't needed any more, or the "
                'two links are mixed up', 1)
    if mine != ALONE:
        return (f"NOT ACCEPTED: the link without the stand-ins isn't the recorded exe (its SHA-1 is {mine}, recorded: {ALONE}, ALONE in "
                'build.py). Find out why', 1)
    standins = f'{count} linker stand-in' + 's' * (count != 1)
    if both != want:
        return (f"FROGGER.EXE doesn't match the original: with the {standins}, {differ_text(both, want)} (SHA-1 "
                f'{hashlib.sha1(both).hexdigest()})', 1)
    return f'FROGGER.EXE matches v3.0e (SHA-1 {sha}), built with {standins}', 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter, allow_abbrev=False)
    ap.add_argument('--tools', choices=['native', 'microsoft'], default=vctools.default_route())
    ap.add_argument('--msvcrt40', metavar='PATH')
    ap.add_argument('--changed', action='store_true')
    ap.add_argument('--no-standins', action='store_true')
    ap.add_argument('--fill-missing', action='store_true')
    ap.add_argument('--real-link', action='store_true')
    ap.add_argument('--src', default=os.path.join(ROOT, 'FROGGER'))
    ap.add_argument('--out', default=os.path.join(ROOT, 'build/exe'))
    ap.add_argument('--dll', metavar='NAME', help='build a renderer DLL instead: tools/dll_build.py')
    a = ap.parse_args()
    if a.changed and (a.fill_missing or a.real_link or a.src != ap.get_default('src')):
        ap.error('--changed builds FROGGER as it is: not with --fill-missing, --real-link or --src')
    why = vctools.check_route(a.tools)
    if why:
        fail(f'--tools {a.tools}: {why}')
    if a.dll:
        import dll_build    # only here: the exe doesn't need it
        if a.dll not in dll_build.DLLS:
            fail(f'--dll {a.dll}: only {", ".join(sorted(dll_build.DLLS))} can be built')
        os.environ['VC_TOOLS'] = a.tools
        if a.tools == 'microsoft':
            check_inputs(a.msvcrt40)
        sys.exit(dll_build.main([a.dll] + ['--changed'] * a.changed + (['--out', os.path.abspath(a.out)] if a.out != ap.get_default('out') else [])))
    if a.tools == 'microsoft' and a.real_link:
        fail('--real-link is only for the native route: the microsoft route links with the real LINK.EXE already')
    os.environ['VC_TOOLS'] = a.tools
    out = os.path.abspath(a.out)
    src = os.path.abspath(a.src)
    if a.tools == 'microsoft' and ' ' in ROOT + out + src:
        fail(f'VC 4.2 breaks on paths with spaces: move the repository, --out and --src to paths without them')
    global SOURCE
    SOURCE = source(src)
    trial = a.fill_missing or src != os.path.normpath(os.path.join(ROOT, 'FROGGER'))
    t0 = time.time()
    rows, note = [], ''
    if a.changed:
        print('Building a changed FROGGER.EXE, without the linker stand-ins.', flush=True)
    elif a.no_standins or a.fill_missing:
        print(f'Building FROGGER.EXE without the linker stand-ins, from {SOURCE}'
              + (', WITH SOMETHING FOR THE MISSING NAMES, SO NOT A BUILD OF THE GAME' * a.fill_missing) + '.', flush=True)
    else:
        try:
            import linker_standins      # only here: the link without them doesn't need it
            rows = linker_standins.read()
        except ImportError as e:
            fail(f'{e} (--no-standins builds without it)')
        except (linker_standins.Refused, OSError) as e:
            fail(str(e))
        note = linker_standins.summary(rows)
        print(f'Building FROGGER.EXE from {SOURCE}, with {note}.', flush=True)
    check_inputs(a.msvcrt40)
    if os.path.exists(out):
        if not os.path.exists(os.path.join(out, '.made_by_build')):
            fail(f'{out} was not made by build.py, so it is left alone')
        shutil.rmtree(out)
    os.makedirs(out)
    open(os.path.join(out, '.made_by_build'), 'w').close()
    if vctools.limited_run(['git', '-C', ROOT, 'check-ignore', '-q', os.path.join(out, 'x')], timeout=60).returncode:
        fail(f'git does not ignore {out}')

    def step(what):
        print(f'{time.time() - t0:6.1f} s  {what}', flush=True)
    sources = sorted(glob.glob(os.path.join(src, '*.c')))
    names, firsts = markers(sources)
    sources.sort(key=firsts.get)
    data = extract_data.Data(os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'), src)
    gen = os.path.join(out, 'gen')
    units, _, values = gen_data.generate(data, src, gen)
    step(f'values written for {len(units)} variables that the C defines: {values} bytes')
    objs = compile_all(sources, os.path.join(out, 'obj'), gen)
    objects = dict(zip(sources, objs))
    step(f'compiled {len(objs)} files')
    functions = decorated(objs, names)
    extract(os.path.join(out, 'data'), functions, objs, data, units)
    copied, owned = place_data(data, firsts, objects, os.path.join(out, 'data'))
    with open(os.path.join(out, 'vars_owners.tsv'), 'w') as f:
        f.write('vars\tobject\n' + ''.join(f'{lo:06x}\t{o}\n' for lo, o in owned))
    with open(os.path.join(out, 'common_gaps.tsv'), 'w') as f:
        f.write('name\taddress\tlargest size it can have there\tnext name the link uses\tat\n')
        kept = sorted(x for x in data.keep if 0x48a838 <= x < 0x4ab730)
        for x in sorted(data.unexplained):
            y = min((k for k in kept if k > x), default=0x4ab730)
            f.write(f'{data.sym(x)[1:]}\t{x:06x}\t{x & -x if x & 15 else "any"}\t{data.sym(y)[1:]}\t{y:06x}\n')
    step(f'variables taken from your exe: {copied} bytes; COMMON gaps that no size explains: {len(data.unexplained)} '
         f'({" ".join("%06x" % a for a in sorted(data.unexplained)[:12])})')
    with open(os.path.join(out, 'in_c.tsv'), 'w') as f:
        f.write('start\tend\tvariable of the C\n' + ''.join('%06x\t%06x\t%s\n' % x for x in data.in_c))
    wrong, text = owners_check.check(data, owners_check.read_objects(os.path.join(out, 'obj')), own_vars.read(), [x[:2] for x in data.in_c])
    if wrong:
        fail('These variables are not in the object of their owner (config/vars.tsv):\n  ' + '\n  '.join(x for _, x in wrong))
    step(text)
    mklibs.make(os.path.join(out, 'lib'))
    link = os.path.join(out, 'link')
    os.makedirs(link)
    for f in glob.glob(os.path.join(out, 'lib/*.lib')) + glob.glob(os.path.join(out, 'data/*')) + objs:
        shutil.copy(f, link)
    in_lib = [os.path.basename(objects[s]) for s in sources if firsts[s] >= LIBRARY]
    in_cd = [os.path.basename(objects[s]) for s in sources if CD_AUDIO <= firsts[s] < LIBRARY]
    in_exe = [os.path.basename(objects[s]) for s in sources if firsts[s] < CD_AUDIO]
    have = set(os.listdir(link))

    def some(*wanted):
        return [w for w in wanted if w in have]
    makers = (('cdaudio.lib', in_cd), ('game.lib', in_lib + some('const_46e7e0.obj')),
              ('dinput_formats.lib', ['dinput_formats.obj']))

    def make_libs():
        for lib, members in makers:
            rsp = lib[:-4] + '_lib.rsp'
            with open(os.path.join(link, rsp), 'w') as f:
                f.write(f'/NOLOGO /OUT:{lib}\n' + '\n'.join(members) + '\n')
            code, text, _ = tool('linknative.sh', 'LIB.EXE', '@' + rsp, cwd=link)
            if code or text.strip():
                print(text)
            if code:
                fail(f'LIB could not make {lib}')
    make_libs()
    game = some('const_46e000.obj', 'bss_48a5c0.obj')
    step(f'libraries made; game.lib has {len(in_lib)} of our files')

    def write_rsp(extra):
        with open(os.path.join(link, 'link.rsp'), 'w') as f:
            f.write('\n'.join(SWITCHES + game + in_exe + extra + ['frogger.res'] + BEFORE) + '\n')
    write_rsp([])
    log = os.path.join(out, 'link.txt')
    code, text, took = tool('linknative.sh', 'LINK.EXE', '@link.rsp', cwd=link, env=LINK_ENV, log=log)
    step(f'LINK, without the stand-ins: exit status {code}')
    missing = sorted(set(re.findall(r'unresolved external symbol "?(\S+?)"?\s*$', text, re.M)))
    print('\n'.join([x for x in text.splitlines() if 'LNK2001' not in x][:20]))
    if missing:
        users = collections.defaultdict(list)
        for o in objs:
            for s in match.Coff(o).symbols:
                if s['section'] == 0 and s['value'] == 0:
                    users[s['name']].append(os.path.basename(o)[:-4] + '.c')
        with open(os.path.join(out, 'missing.tsv'), 'w') as f:
            f.write('name\tused by\n')
            for n in missing:
                f.write(f'{n}\t{" ".join(users[n]) or "(extracted data or a library)"}\n')
        print(f'{len(missing)} names are used but defined nowhere (build/exe/missing.tsv). The first ones:')
        for n in missing[:15]:
            print(f'  {n:34} {" ".join(users[n][:5])}')
    stood = []
    if code and a.fill_missing and missing:
        stood = fill_missing(missing, data, link, in_exe + in_cd + in_lib)
        make_libs()
        with open(os.path.join(out, 'filled.tsv'), 'w') as f:
            f.write('name\tfilled with\n' + ''.join('%s\t%s\n' % r for r in stood))
        write_rsp(['filled.obj'])
        code, text, took = tool('linknative.sh', 'LINK.EXE', '@link.rsp', cwd=link, env=LINK_ENV, log=log)
        step(f'LINK again, with the missing names filled: exit status {code}')
        print('\n'.join(text.splitlines()[:20]))
    built = os.path.join(link, 'frogger.exe')
    if code or not os.path.exists(built):
        fail('The link failed, so there is no exe to compare.')
    want, alone, both, texts, unused = data.raw, open(built, 'rb').read(), None, [], ()
    if a.changed:
        found = compare_functions()
        if not found:
            fail(f'tools/check.py could not compare the functions (the exe is there: {built})')
        print(changed.finished(built, found, sha1(built) == ALONE or alone == want), flush=True)
        sys.exit(0)
    is_changed = sha1(built) != ALONE and alone != want and not trial
    hint = '\n' + changed.refused((compare_functions() or [[]])[0], 'tools/build.py') if is_changed else ''
    if rows:
        before, where = files_in(link), [os.path.join(out, x) for x in ('link_standins', 'link_marked')]
        try:
            linker_standins.link(rows, link, where[0], run_tool)
            texts, unused = linker_standins.measure(rows, link, *where, run_tool)
        except linker_standins.Refused as e:
            fail(str(e) + '\n' + hint)
        if files_in(link) != before:
            fail("A's files changed while B was made")
        with open(os.path.join(where[0], 'frogger.exe'), 'rb') as f:
            both = f.read()
        step('linked again with the linker stand-ins (the same objects and libraries), and measured what they put in the exe')
    if a.real_link:
        for x in [link] + where[:1] if rows else [link]:
            shutil.copy(os.path.join(x, 'link.rsp'), os.path.join(x, 'ref.rsp'))
            inputs = [f for f in glob.glob(os.path.join(x, '*')) if f.lower().endswith(('.obj', '.lib', '.res', '.rsp'))]
            r = vctools.limited_run([sys.executable, os.path.join(ROOT, 'tools/linkref.py'), os.path.join(out, 'ref_' + os.path.basename(x)),
                                     'LINK.EXE', ','.join(inputs), 'frogger.exe,frogger.map', '--', '@ref.rsp'], timeout=3600, capture=False)
            step(f'{"without" if x == link else "with"} the stand-ins: compared with the real LINK.EXE: exit status {r.returncode}')
    print('\nCopied from your exe, not from the C:')
    for what, n in copied_bytes(data, copied, values):
        print(f'  {n:7} bytes  {what}')
    print('  2 values       the time stamps of the link and of the resources, given to the linker and CVTRES as their clock')
    if rows:
        print(f'What the {len(rows)} linker stand-ins change (config/linker_standins.tsv; they are NOT recovered code):\n'
              f'  {sum(len(t) for _, t in texts):7} bytes  copies of texts that our objects have too, kept in place of theirs: '
              + ', '.join(f'{t[:-1].decode("latin1")!r} ({len(t)} at {x:#x})' for x, t in texts)
              + '\n                 Measured: no other byte, name, import or address field of the exe comes from them.'
              '\n                 They change the order of library code and imports, where those two texts are, the alignment'
              f'\n                 and header fields that follow from it, and .reloc\'s unused part: {unused[1]} zero bytes ({unused[0]} without them)')
    print(f'\noriginal                {extract_data.SHA1}  {len(want)} bytes\nwithout the stand-ins   {sha1(built)}  {len(alone)} bytes')
    if both is not None:
        print(f'with the stand-ins      {hashlib.sha1(both).hexdigest()}  {len(both)} bytes')
    if a.real_link:
        print(REAL_LINK)
    if stood:
        kinds = collections.Counter('second names' if w.startswith('second') else w for _, w in stood)
        print('MISSING NAMES WERE FILLED IN, SO THIS IS NOT A BUILD OF THE GAME: '
              + ', '.join(f'{n} {k}' for k, n in kinds.items()) + f' ({os.path.join(os.path.relpath(out, ROOT), "filled.tsv")})')
    if src != os.path.normpath(os.path.join(ROOT, 'FROGGER')):
        print(f'A TRIAL: the sources came from {os.path.relpath(src, ROOT)}, not FROGGER')
    line, status = verdict(want, alone, both, len(rows))
    # firstdiff.py names the differences of each exe that isn't what it must be
    wrong = [(link, 'without the stand-ins')] if sha1(built) != ALONE and alone != want else []
    if both is not None and both != want:
        wrong.append((where[0], 'with the stand-ins'))
    for folder, what in wrong:
        if os.path.exists(os.path.join(ROOT, 'tools/firstdiff.py')):
            print(f'\nThe differences of the exe {what}:\n', flush=True)
            vctools.limited_run([sys.executable, os.path.join(ROOT, 'tools/firstdiff.py'), os.path.join(folder, 'frogger.exe'),
                                 os.path.join(folder, 'frogger.map')], timeout=1800, capture=False)
    if status == 5:
        print(f'\n(tools/firstdiff.py {os.path.relpath(built, ROOT)} {os.path.relpath(built, ROOT)[:-3]}map names the differences.)')
    if trial:
        line, status = 'A TRIAL, NOT A BUILD OF THE GAME: ' + line, 3
    if hint:
        print(hint)
        line += '. For a changed game: tools/build.py --changed'
    print('\n' + line, flush=True)
    sys.exit(status)


def copied_bytes(data, copied, values):
    """(what, how many bytes) for everything the build takes from the user's exe"""
    sums = collections.Counter()
    for lo, hi, _, kind, _ in data.layout:
        if kind in ('vars', 'const', 'dinput'):
            sums[kind] += hi - lo
    return [('variables with starting values (.data), as extracted objects', copied),
            ('starting values of variables that the C defines (gen/)', values),
            ('constants: GUIDs and tables (.rdata)', sums['const']),
            ("DINPUT.LIB's data formats (.text)", sums['dinput']),
            ('resources (.rsrc)', sum(size for _, _, (_, size, _, _) in extract_data.resources(data)[0]))]


if __name__ == '__main__':
    main()
