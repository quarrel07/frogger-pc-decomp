#!/usr/bin/env python3
"""Compare the code of every function in build.py's objects with the original.

Usage: objects_check.py [--fault]   (run build.py first; it is enough that it gets as far as the link)
check.py compiles the files without the values of the variables. build.py compiles them with /DGAME_DATA, and a definition
more or less can change the code of a function behind it: check.py then says MATCH, but the code in the exe differs.
This compares the bytes (not the address fields, which check.py and firstdiff.py compare) and the sizes.
--fault also changes one byte of a function in each object, and then one size, in memory: each must be found.
Exit status: 0 when all functions are the same (and all faults are found), 1 when not, 2 when the game or
an object is missing, or an object is old.
"""
import glob
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import check  # noqa: E402
import extents  # noqa: E402
import match  # noqa: E402
import relocs  # noqa: E402


def compare(code, addr, masks, x, comdat, orig):
    """'' or what differs"""
    size = x.size + (-(addr + x.size) % 16 if x.fill == 'npad' and not comdat else 0)
    if len(code) != size:
        return f'{len(code)} bytes, the original has {size}'
    n = sum(1 for i in range(size) if i not in masks and code[i] != orig[i])
    return f'{n} bytes differ' if n else ''


def main():
    os.chdir(ROOT)
    gone = check.missing_inputs(compiler=False)
    if gone:
        print('NOT COMPARED, because an input is missing (README.md, "Installation"):', *gone, sep='\n  ')
        return 2
    exe, starts = relocs.Exe(relocs.EXE), extents.load()
    bad, faults, missed, n, stop = [], 0, [], 0, []
    for src in sorted(glob.glob('src/game/*.c')):
        obj = f'build/exe/obj/{os.path.basename(src)[:-2]}.obj'
        newest = max(os.path.getmtime(p) for p in (src, 'include/frogger.h'))
        if not os.path.exists(obj) or os.path.getmtime(obj) < newest:
            stop.append(f'{obj}: {"missing" if not os.path.exists(obj) else "older than its source"}')
            continue
        coff, rows = match.Coff(obj), []
        for m in check.ANNOT.finditer(open(src, encoding='latin1').read()):
            addr = int(m.group(1), 16)
            n += 1
            try:
                code, masks = coff.function(m.group(3))
            except Exception as e:
                bad.append((addr, f'{m.group(3)}: {e}'))
                continue
            x = extents.extent(exe, addr, starts[addr])
            orig = match.exe_bytes(relocs.EXE, addr, max(len(code), x.size) + 16)
            args = (addr, masks, x, coff.found_comdat, orig)
            why = compare(code, *args)
            if why:
                bad.append((addr, why))
            else:
                rows.append((addr, bytes(code), args))
        if '--fault' in sys.argv and rows:
            addr, code, args = rows[-1]
            k = next(i for i in range(len(code)) if i not in args[1])
            for what, c in (('byte', code[:k] + bytes([code[k] ^ 1]) + code[k + 1:]), ('size', code + b'\x90')):
                faults += 1
                if not compare(c, *args):
                    missed.append(f'{addr:#x} {what}')
    if stop:
        print('NOT COMPARED: run build.py first.', *stop[:5], sep='\n  ')
        return 2
    for addr, why in bad:
        print(f'{addr:#010x} {why}')
    print(f'{n} functions compared in the objects of build.py, {len(bad)} different')
    if '--fault' in sys.argv:
        print(f'planted faults: {faults - len(missed)} of {faults} found', *missed)
    return 1 if bad or missed or not n else 0


if __name__ == '__main__':
    sys.exit(main())
