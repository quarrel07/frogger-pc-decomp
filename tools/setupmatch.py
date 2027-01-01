#!/usr/bin/env python3
"""Compare the functions of the setup programs (FROGNUKE, SCEEUNIN, VIDSETUP) with the user's exe, function by function.

Usage: setupmatch.py PROGRAM OBJ... [-v]
config/setup/<PROGRAM>_names.tsv gives, for each address of config/setup/<PROGRAM>_functions.tsv, the object's symbol
(the decorated C++ name). Each function's bytes come from its object (its own COMDAT section, or its range of .text);
the 4 bytes of every relocation are left out on both sides. A function matches when the rest is the same and so is the size.
-v prints the first differing offset and both byte strings around it.
"""
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = {'FROGNUKE': 'FROGNUKE.EXE', 'SCEEUNIN': 'SCEEUNIN.EXE', 'VIDSETUP': 'VIDSETUP.EXE'}


class Exe:
    def __init__(self, path):
        self.b = b = open(path, 'rb').read()
        pe = struct.unpack_from('<I', b, 0x3c)[0]
        n = struct.unpack_from('<H', b, pe + 6)[0]
        opt = struct.unpack_from('<H', b, pe + 20)[0]
        self.base = struct.unpack_from('<I', b, pe + 24 + 28)[0]
        self.secs = [struct.unpack_from('<8sIIII', b, pe + 24 + opt + i * 40) for i in range(n)]

    def read(self, va, size):
        rva = va - self.base
        for _, vsize, vaddr, rsize, raw in self.secs:
            if vaddr <= rva < vaddr + max(vsize, rsize):
                o = rva - vaddr + raw
                return self.b[o:o + size]
        raise ValueError(hex(va))


def coff_functions(path):
    """{symbol: (bytes, set of relocated offsets)} for every function symbol in the object"""
    b = open(path, 'rb').read()
    nsec, _, symptr, nsym, opt = struct.unpack_from('<HIIIH', b, 2)
    secs = []
    for i in range(nsec):
        name, vsize, va, rsize, raw, relptr, _, nrel, _, flags = struct.unpack_from('<8sIIIIIIHHI', b, 20 + opt + i * 40)
        relocs = {struct.unpack_from('<I', b, relptr + 10 * k)[0] for k in range(nrel)}
        secs.append((name.rstrip(b'\0'), b[raw:raw + rsize] if raw else b'', relocs, flags))
    strtab = symptr + 18 * nsym
    syms, i = [], 0
    while i < nsym:
        o = symptr + 18 * i
        raw = b[o:o + 8]
        if raw[:4] == b'\0\0\0\0':
            s = struct.unpack_from('<I', raw, 4)[0]
            name = b[strtab + s:b.index(b'\0', strtab + s)].decode('latin1')
        else:
            name = raw.rstrip(b'\0').decode('latin1')
        value, sec, typ, cls, aux = struct.unpack_from('<IhHBB', b, o + 8)
        if typ == 0x20 and sec > 0 and cls in (2, 3):
            syms.append((sec - 1, value, name))
        i += 1 + aux
    out = {}
    for sec in {s for s, _, _ in syms}:
        here = sorted((v, n) for s, v, n in syms if s == sec)
        data, relocs = secs[sec][1], secs[sec][2]
        def after_ret(o):
            return data[o - 1:o] == b'\xc3' or (o >= 3 and data[o - 3] == 0xc2 and data[o - 1] == 0)
        for k, (v, n) in enumerate(here):
            if n.startswith('$L'):
                continue
            # a $L label inside a function (the code after a catch or try block) does not end it; a funclet that follows a ret does
            j = k + 1
            while j < len(here) and here[j][1].startswith('$L') and not after_ret(here[j][0]):
                j += 1
            end = here[j][0] if j < len(here) else len(data)
            out[n] = (data[v:end], {r - v for r in relocs if v <= r < end})
    return out


def masked(data, relocs):
    m = bytearray(data)
    for r in relocs:
        m[r:r + 4] = b'\0\0\0\0'
    return bytes(m[:len(data)])


def main():
    args = [a for a in sys.argv[1:] if a != '-v']
    verbose = '-v' in sys.argv
    if len(args) < 2:
        sys.exit(__doc__)
    prog = args[0].upper()
    exe = Exe(os.path.join(ROOT, 'game', 'disc', 'FROGGER', EXE[prog]))
    funcs = {}
    for obj in args[1:]:
        funcs.update(coff_functions(obj))
    sizes = {}
    for line in open(os.path.join(ROOT, 'config', 'setup', prog + '_functions.tsv'), encoding='utf-8').read().splitlines()[1:]:
        f = line.split('\t')
        sizes[int(f[0], 16)] = (int(f[1]), f[3])
    names, spans, status = {}, {}, {}
    for line in open(os.path.join(ROOT, 'config', 'setup', prog + '_names.tsv'), encoding='utf-8').read().splitlines()[1:]:
        if line:
            a, sym, span = (line.split('\t') + ['', ''])[:3]
            names[int(a, 16)] = sym
            if span:
                spans[int(a, 16)] = int(span)
    good = total = good_bytes = all_bytes = 0
    # a third column in the names file: the function is split by the table into several entries; compare the whole span
    for a, span in spans.items():
        if names[a] in funcs:
            data, relocs = funcs[names[a]]
            mine = data.rstrip(b'\x90') if len(data) != span else data
            ok = len(mine) == span and masked(mine, relocs) == masked(exe.read(a, span), relocs)
            for k in sizes:
                if a <= k < a + span:
                    status[k] = ok
    for addr in sorted(sizes):
        size, label = sizes[addr]
        if label.startswith('MFC_inline::'):
            continue
        total += 1
        all_bytes += size
        sym = names.get(addr)
        if addr in status or any(a < addr < a + sp for a, sp in spans.items()) and sym is None:
            ok = status.get(addr, False)
            good += ok
            good_bytes += size if ok else 0
            print(f'{addr:08x} {size:5} {"match   " if ok else "DIFF    "} {label} (part of a longer function)')
            continue
        if sym not in funcs:
            print(f'{addr:08x} {size:5} MISSING  {label}' + (f' ({sym})' if sym else ''))
            continue
        data, relocs = funcs[sym]
        mine = data.rstrip(b'\x90') if len(data) != size else data
        if len(mine) > size and (mine[size - 1:size] == b'\xc3' or mine[size - 3:size - 2] == b'\xc2' and mine[size - 1:size] == b'\0'):
            mine = mine[:size]    # the catch funclets that follow a function are not part of it
        target = exe.read(addr, size)
        ok = len(mine) == size and masked(mine, relocs) == masked(target, relocs)
        if ok:
            good += 1
            good_bytes += size
        print(f'{addr:08x} {size:5} {"match   " if ok else "DIFF    "} {label}' + ('' if ok else f'  (ours {len(mine)} B) {sym}'))
        if not ok and verbose:
            a, t = masked(mine, relocs), masked(target, relocs)
            d = next((i for i in range(min(len(a), len(t))) if a[i] != t[i]), min(len(a), len(t)))
            print(f'    first difference at +0x{d:x}\n    ours   {a[max(0, d - 8):d + 24].hex(" ")}\n    target {t[max(0, d - 8):d + 24].hex(" ")}')
    print(f'{prog}: {good} of {total} functions match, {good_bytes} of {all_bytes} bytes')
    return 0 if good == total else 1


if __name__ == '__main__':
    sys.exit(main())
