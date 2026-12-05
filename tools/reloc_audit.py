#!/usr/bin/env python3
"""Check every matching function's absolute addresses against FROGGER.EXE's own .reloc table.

The exe keeps its relocation table, which lists every 4-byte absolute address in code and data. So in a
matching function (its code and its switch tables) the DIR32 relocations in our object and the .reloc
entries must be the same set of places. A place only in the object means our C has an address where the
original has a number; a place only in .reloc means the reverse. Both are hidden errors.

Usage: reloc_audit.py [--all]     run check.py first: it reads build/check/*.obj.gz
       --all also audits functions whose bytes differ (only their counts of addresses, not places)
Exit status 1 if any matching function disagrees.
"""
import glob
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import check  # noqa: E402
import match  # noqa: E402
import relocs  # noqa: E402


def reloc_table(exe):
    """Addresses of every HIGHLOW entry in the base relocation directory, and any other entry types."""
    pe = struct.unpack_from('<I', exe.b, 0x3c)[0]
    rva, size = struct.unpack_from('<II', exe.b, pe + 24 + 96 + 8 * 5)
    o = exe.off(relocs.BASE + rva)
    end, places, other = o + size, [], []
    while o < end:
        page, n = struct.unpack_from('<II', exe.b, o)
        for e in struct.unpack_from(f'<{(n - 8) // 2}H', exe.b, o + 8):
            if e >> 12 == 3:
                places.append(relocs.BASE + page + (e & 0xfff))
            elif e:
                other.append((page, e))
        o += n
    return places, other


def main():
    exe = relocs.Exe(os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    places, other = reloc_table(exe)
    table = set(places)
    sizes = check.function_sizes()
    print(f'.reloc: {len(places)} addresses, {len(table)} different, {len(other)} entries of another type')
    n_match = n_field = n_bytes = rel32 = bad = 0
    differing = []
    for src in sorted(glob.glob(os.path.join(ROOT, 'src/game/*.c'))):
        coff = match.Coff(os.path.join(ROOT, 'build/check', os.path.basename(src)[:-2] + '.obj'))
        for m in check.ANNOT.finditer(open(src).read()):
            addr, name = int(m.group(1), 16), m.group(3)
            code, masks = coff.function(name)
            orig = exe.bytes(addr, len(code))
            ours = {addr + off for off, _, typ, _ in coff.found_relocs if typ == 6}
            theirs = {a for a in table if addr - 3 <= a < addr + max(len(code), sizes.get(addr, 0))}
            same = all(i in masks or code[i] == orig[i] for i in range(len(code))) and len(code) >= sizes.get(addr, 1 << 30)
            if not same or relocs.check(coff, exe, addr)[1]:
                differing.append((addr, name, len(ours), len(theirs)))
                continue
            n_match += 1
            n_bytes += len(code)
            n_field += len(ours)
            rel32 += sum(typ == 0x14 for _, _, typ, _ in coff.found_relocs)
            odd = {typ for _, _, typ, _ in coff.found_relocs} - {6, 0x14}
            if ours != theirs or odd:
                bad += 1
                print(f'{addr:#x} {name}: only in the object {[hex(a) for a in sorted(ours - theirs)]}, '
                      f'only in .reloc {[hex(a) for a in sorted(theirs - ours)]}, other types {odd}')
    print(f'{n_match} matching functions ({n_bytes} bytes): {n_field} absolute addresses, {rel32} relative calls; '
          f'{bad} functions disagree with .reloc')
    if '--all' in sys.argv[1:]:
        off = [d for d in differing if d[2] != d[3]]
        print(f'{len(differing)} functions do not match yet; {len(off)} of them have another number of addresses than the original')
        for addr, name, a, b in off:
            print(f'    {addr:#x} {name}: ours {a}, original {b}')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
