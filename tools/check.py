#!/usr/bin/env python3
"""Compile every rewritten source file with Visual C++ 4.2 and compare each
annotated function with FROGGER.EXE.

A function is annotated by a comment on the line before its definition:
    /* FUNCTION 0x00401000 */
    void InitEntityList(void)

Usage: check.py [--no-proof] [FROGGER/u401000.c ...]   (default: every .c under FROGGER)
       check.py --dll MRGLD16R [FILE]   compare a built renderer DLL (default build/dlls/<NAME>.DLL, from build.py --dll) with
                                        game/disc/DLLS/<NAME>.DLL: every differing byte range, by section and name (its .map)
Prints one line per function and a summary. A function matches only when its size is the original's, switch
tables included (extents.py), every byte is the same, its addresses are in the places the exe's own .reloc
table lists, and each of them is known and points at the same thing (relocs.py). On every file it also needs
one marker for each game function, and runs callproof.py (not with --no-proof).

It needs the game, VC 4.2's headers and libraries, and a compiler: VC=vcnative the native one (the default on an arm64 Mac
where it is set up), VC=microsoft Microsoft's own CL.EXE as build.py --tools microsoft does (tools/vctools.py), directly on
Windows and through Wine or CrossOver elsewhere (the default everywhere else), or VC=vc42 vc42.sh and CL.EXE.
Every compiler it starts has the limits of vctools.limited_run.
If a file doesn't compile, callproof.py can't run. That is a PROOF problem too.

Exit status: 0 all match; 1 some functions differ; 2 something it needs is missing, so nothing was checked; from 10,
a problem that can make a match mean less (each is printed as PROBLEM <kind>, and the summary says which status it has):
  10 COMPILE a file does not compile      11 MARKER a marker that cannot be read    12 TWICE marked twice
  13 NOT A FUNCTION no function there     14 NO MARKER a game function has none     15 NO CODE not in the object
  16 ORIGINAL cannot be read              17 SIZE not the original's size           18 PLACE a number for an address
  19 TARGET a wrong address               20 NAME the linker would not find it      21 UNCHECKED cannot be checked
  22 PROOF callproof.py has problems      23 UNCLAIMED bytes between functions      24 FILL another kind of filler
"""
import concurrent.futures
import glob
import gzip
import hashlib
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import extents  # noqa: E402
import match  # noqa: E402
import pack_check  # noqa: E402
import relocs  # noqa: E402
import vctools  # noqa: E402


def vc_choice():
    """vcnative, vc42 or microsoft"""
    return os.environ.get('VC') or ('vcnative' if vctools.default_route() == 'native' else 'microsoft')

FLAGS = ['/nologo', '/c', '/W3']
# The original was compiled file by file and not every file used the same options. A source
# file states its own with a line `/* CL_FLAGS: /O2 */` near the top (copies of the file keep
# it); without one it gets /O2 /G5. The CL_FLAGS environment variable overrides both.
FLAGS_LINE = re.compile(r'/\*\s*CL_FLAGS:([^*]*)\*/')


def file_flags(src):
    if os.environ.get('CL_FLAGS'):
        return os.environ['CL_FLAGS'].split()
    m = FLAGS_LINE.search(open(src).read(4096))
    return m.group(1).split() if m else ['/O2', '/G5']


ANNOT = relocs.MARKER
# what can be wrong besides an ordinary difference (exit status 1). With several, the first one here decides.
EXIT = {'COMPILE': 10, 'MARKER': 11, 'TWICE': 12, 'NOT A FUNCTION': 13, 'NO MARKER': 14, 'NO CODE': 15, 'ORIGINAL': 16,
        'SIZE': 17, 'PLACE': 18, 'TARGET': 19, 'NAME': 20, 'UNCHECKED': 21, 'PROOF': 22, 'UNCLAIMED': 23, 'FILL': 24}


def missing_inputs(compiler=True):
    """What is not there and what to do, one line each. Without compiler: only the game."""
    out = []
    if not os.path.isfile(relocs.EXE):
        out.append(f'{os.path.relpath(relocs.EXE, ROOT)}: not there. Copy your whole disc to game/disc')
    if not compiler:
        return out
    import build        # not at the top: build.py imports this file
    import mklibs
    vc, script = os.path.join(ROOT, build.VC), vc_choice()
    made = {d[:-4].lower() + '.lib' for d in mklibs.DLLS} | {'cdaudio.lib', 'game.lib', 'dinput_formats.lib'}     # as in libdata.py
    need = ['INCLUDE'] + ['LIB/' + n for n in build.BEFORE + ['LIBC.LIB', 'OLDNAMES.LIB'] if n not in made]
    need += ['BIN/CL.EXE'] if script == 'vc42' else []
    gone = [n for n in need if not os.path.exists(vc + n)]
    if gone:
        out.append(f'{build.VC}: not there. Copy your own Visual C++ 4.2 to reference/msvc42' if not os.path.isdir(vc) else
                   f'{build.VC}: it has no {", ".join(gone)}. Copy them from your own Visual C++ 4.2')
    if script == 'microsoft':
        os.environ['VC_TOOLS'] = 'microsoft'
        tools = vctools.route_problems('microsoft')
        out += tools
        if not tools and not gone:
            try:
                vctools.prepare()
            except vctools.Refused as e:
                out.append(str(e))
    elif not os.path.isfile(os.path.join(ROOT, 'tools', script + '.sh')):
        out.append(f'tools/{script}.sh: not there. VC can be vcnative (the default on an arm64 Mac with the native tools), vc42 or microsoft')
    elif script == 'vcnative':      # only this script has --where
        r = vctools.limited_run([os.path.join(ROOT, 'tools/vcnative.sh'), '--where'], timeout=60)
        if r.returncode:
            out.append(r.stderr.strip() or f'vcnative.sh --where ended with status {r.returncode}')
    return out


def function_sizes():
    sizes = {}
    for line in open(os.path.join(ROOT, 'config/functions.tsv')).read().splitlines()[1:]:
        f = line.split('\t')
        sizes[int(f[0], 16)] = int(f[2], 16) - int(f[1], 16)
    return sizes


def compress(obj):
    """Keep the object as <name>.obj.gz only (match.read_obj and match.plain_obj read it)."""
    with open(obj, 'rb') as f:
        data = gzip.compress(f.read(), 6)
    tmp = f'{obj}.{os.getpid()}.tmp'
    with open(tmp, 'wb') as f:
        f.write(data)
    os.replace(tmp, obj + '.gz')
    os.remove(obj)


def scan_markers(text):
    """(readable markers as (address, name), [what is wrong]) for one source file"""
    read = [(int(m.group(1), 16), m.group(3)) for m in ANNOT.finditer(text)]
    spans = [m.span() for m in ANNOT.finditer(text)]
    wrong = []
    # the word FUNCTION, or any spelling of `function 0x...` in a comment, must belong to a marker that was read
    for m in re.finditer(r'\bFUNCTION\b|(?i:\bfunction\b)[ \t:]*(?:0x)?[0-9a-fA-F]{6,8}[ \t]*\*/', text):
        if not any(s <= m.start() < e for s, e in spans):
            line = text[text.rfind('\n', 0, m.start()) + 1:].split('\n', 1)[0]
            wrong.append(('MARKER', f'line {text.count(chr(10), 0, m.start()) + 1}: a FUNCTION marker that cannot be '
                                    f'read (the function must start on the next line): {line.strip()[:80]}'))
    names = [n for _, n in read]
    for n in sorted({n for n in names if names.count(n) > 1}):
        wrong.append(('TWICE', f'{n} has more than one FUNCTION marker'))
    return read, wrong


def main():
    if sys.argv[1:2] == ['--dll']:
        import dll_build    # not at the top: it imports this file
        if len(sys.argv) < 3 or sys.argv[2] not in dll_build.DLLS:
            print('check.py --dll NAME [FILE]: NAME is one of ' + ', '.join(sorted(dll_build.DLLS)))
            sys.exit(2)
        path = sys.argv[3] if len(sys.argv) > 3 else os.path.join(ROOT, 'build/dlls', sys.argv[2] + '.DLL')
        if not os.path.exists(path) or not os.path.exists(os.path.join(ROOT, 'game/disc/DLLS', sys.argv[2] + '.DLL')):
            print(f'Nothing was checked: {path} or game/disc/DLLS/{sys.argv[2]}.DLL is not there (build.py --dll {sys.argv[2]})')
            sys.exit(2)
        sys.exit(dll_build.report(sys.argv[2], path))
    gone = missing_inputs()
    if gone:
        print('Nothing was checked, because these inputs are missing (README.md, "Installation"):\n  '
              + '\n  '.join(gone))
        sys.exit(2)
    args = [a for a in sys.argv[1:] if a != '--no-proof']
    files = args or sorted(glob.glob(os.path.join(ROOT, 'FROGGER/*.c')))
    starts = extents.load()
    exe = relocs.EXE
    out_dir = os.path.join(ROOT, 'build/check')
    os.makedirs(out_dir, exist_ok=True)
    total = good = good_bytes = 0
    exe_img = relocs.Exe(exe)
    problems = []       # (kind in EXIT, text): everything that is not an ordinary difference
    seen = {}           # address -> file
    matching = set()
    shared = []         # functions whose original section is not like ours

    def problem(kind, why):
        problems.append((kind, why))
        print(f'PROBLEM {kind}: {why}')

    def compile_file(src):
        # object name unique per source path, so files with the same base name never collide
        tag = hashlib.sha1(src.encode()).hexdigest()[:8] if not src.startswith(os.path.join(ROOT, 'FROGGER')) else ''
        obj = os.path.join(out_dir, os.path.basename(src)[:-2] + (('_' + tag) if tag else '') + '.obj')
        for old in (obj, obj + '.gz'):
            if os.path.exists(old):
                os.remove(old)
        z = vctools.winpath
        cl = ['CL.EXE', *FLAGS, *file_flags(src), '/I' + z(os.path.join(ROOT, 'FROGGER')), '/Fo' + z(obj), z(src)]
        if vc_choice() == 'microsoft':
            return obj, vctools.run('vcnative.sh', cl, out_dir)
        return obj, vctools.limited_run([os.path.join(ROOT, 'tools', vc_choice() + '.sh'), *cl], cwd=out_dir, timeout=vctools.TIMEOUT, stopped=124)

    files = [os.path.abspath(f) for f in files]
    if vc_choice() == 'microsoft' and len(set(files)) == len(files):
        # each start of a Microsoft tool takes about a second: compile four files at a time, ahead of the comparison
        pool = concurrent.futures.ThreadPoolExecutor(4)
        compiled = pool.map(compile_file, files)
    else:
        compiled = map(compile_file, files)
    for src, (obj, r) in zip(files, compiled):
        rel = os.path.relpath(src, ROOT)
        text = open(src).read()
        marks, wrong = scan_markers(text)
        for kind, why in wrong:
            total += kind == 'MARKER'
            problem(kind, f'{rel}: {why}')
        for addr, name in marks:
            if addr in seen:
                problem('TWICE', f'{addr:#010x} is marked in {seen[addr]} and in {rel}')
            seen.setdefault(addr, rel)
        if not os.path.exists(obj) or not os.path.getsize(obj) or r.returncode:
            why = ('' if not os.path.exists(obj) else ' (the compiler wrote an empty object)' if not os.path.getsize(obj)
                   else f' (the compiler ended with status {r.returncode})')
            print(f'{rel}: does not compile{why}\n{r.stdout}{r.stderr}')
            problem('COMPILE', f'{rel} does not compile: its {len(marks)} functions are not checked')
            total += max(1, len(marks))
            if os.path.exists(obj):
                os.remove(obj)
            continue
        coff = match.Coff(obj)
        compress(obj)
        counts = [a for a, _ in marks]
        for addr, name in marks:
            total += 1
            if addr not in starts or not extents.GAME_START <= addr < extents.GAME_END or extents.stub(exe_img, addr):
                problem('NOT A FUNCTION', f'{addr:#010x} {name} ({rel}): no game function starts there')
                print(f'{addr:#010x} {name:40} NOT CHECKED: no game function starts there')
                continue
            if counts.count(addr) > 1 or seen[addr] != rel:
                print(f'{addr:#010x} {name:40} NOT CHECKED: the address is marked more than once')
                continue
            try:
                masks = coff.function(name)[1]
                code = coff.found_code
            except SystemExit:
                problem('NO CODE', f'{addr:#010x} {name} ({rel}): the object has no function of this name')
                print(f'{addr:#010x} {name:40} NOT CHECKED: the object has no function of this name')
                continue
            if coff.found_twice:
                problem('NO CODE', f'{addr:#010x} {name} ({rel}): more than one function in the object could be this one')
                print(f'{addr:#010x} {name:40} NOT CHECKED: more than one function has this name')
                continue
            orig = match.exe_bytes(exe, addr, len(code))
            bad = [i for i in range(len(code)) if i not in masks and code[i] != orig[i]]
            # the original's own size, with its switch tables (extents.py): ours must have exactly that size
            x = extents.extent(exe_img, addr, starts[addr])
            if x.error:
                problem('ORIGINAL', f'{addr:#010x} {name}: the original cannot be read: {x.error}')
            size = x.size or None
            if x.fill == 'npad':
                # the original's functions here share one section, so the compiler's filler is part of its object
                if coff.found_comdat:
                    shared.append(addr)
                else:
                    size += -(addr + size) % 16
            pbad, rbad, runk = [], [], []
            if not bad and len(code) == size:
                # the bytes match: now check that the addresses are in the same places (the exe's own .reloc table),
                # and that every address the linker fills in points at the same thing as in the original
                pbad = relocs.places(coff, exe_img, addr, size)
                _rok, rbad, runk = relocs.check(coff, exe_img, addr)
                for kind, lst in (('PLACE', pbad), ('UNCHECKED', runk)):
                    for off, sym, why in lst:
                        problem(kind, f'{addr:#010x} {name} +{off:#x} {sym}: {why}')
                for off, sym, why in rbad:
                    problem('NAME' if why.startswith('NAME: ') else 'TARGET', f'{addr:#010x} {name} +{off:#x} {sym}: {why}')
            ok = not bad and len(code) == size and not (pbad or rbad or runk)
            good += ok
            good_bytes += x.size if ok else 0
            if ok:
                matching.add(addr)
            wrongs = len(pbad) + len(rbad) + len(runk)
            # bytes that match with a wrong address must never look like a small difference
            state = ('MATCH' if ok else f'WRONG TARGET {wrongs}' if wrongs else
                     f'DIFF {len(bad)} bytes' if bad else f'SIZE {len(code)} vs {size}')
            print(f'{addr:#010x} {name:40} {state}')
            for off, sym, why in rbad + pbad + runk:
                print(f'    +{off:#x} {sym}: {why}')
            if state.startswith('SIZE'):
                problem('SIZE', f'{addr:#010x} {name}: our {len(code)} bytes are the original\'s as far as they go, but it has {size}')
    if shared:
        problem('FILL', f'{len(shared)} functions have compiler filler behind them, so in the original they share one section '
                        '(a file compiled without /Gy, as /Ox does); ours have a section each, and the linker would fill '
                        f'with int3: {" ".join(f"{a:#x}" for a in shared)}')
    summary = f'\n{good} of {total} annotated functions match; {good_bytes} '
    if args:
        print(summary + 'bytes')     # reading every function of the original would triple the time for one file
    else:
        game = extents.game_functions(exe_img)
        game_bytes = sum(x.size for x in game.values())
        for a in sorted(set(game) - set(seen)):
            problem('NO MARKER', f'{a:#010x}: a game function with no FUNCTION marker in FROGGER')
        for a, x in game.items():
            if x.error and a not in seen:
                problem('ORIGINAL', f'{a:#010x}: the original cannot be read: {x.error}')
            if x.rest is not None:
                problem('UNCLAIMED', f'{a + x.rest:#010x} to {starts[a]:#010x}: {starts[a] - a - x.rest} bytes that no listed function claims')
        print(summary + f'of {game_bytes} game code bytes ({100 * good_bytes / game_bytes:.2f}%; '
              'both with switch tables, without import stubs)')
    broken = any(k == 'COMPILE' for k, _ in problems)
    if not args and '--no-proof' not in sys.argv and broken:
        problem('PROOF', 'callproof.py did not run, because not every file compiles: nothing is proven')
    elif not args and '--no-proof' not in sys.argv:
        # every file checked: where each call and address in the matching functions goes, the way the linker decides it
        import callproof
        found, doubts, tally, proof = callproof.run(out_dir, matching)
        callproof.report(found, doubts, tally)
        if found:
            problems.append(('PROOF', f'{len(found)} problems'))
            print(f'{len(proof.failed)} of the {good} matching functions have an address the linker would not resolve like '
                  f'the original, so {good - len(proof.failed)} are proven: not proven are '
                  + ' '.join(f'{a:#x}' for a in sorted(proof.failed)))
    code = 0 if good == total and total else 1
    if problems:
        kinds = [k for k in EXIT if any(k == p for p, _ in problems)]
        code = EXIT[kinds[0]]
        print('problems: ' + ', '.join(f'{sum(k == p for p, _ in problems)} {k} (code {EXIT[k]})' for k in kinds) +
              f'; exit status {code}')
    sys.stdout.flush()
    pack_check.auto()
    sys.exit(code)


if __name__ == '__main__':
    vctools.utf8_again()
    main()
