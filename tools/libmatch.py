#!/usr/bin/env python3
"""Finds Microsoft library functions linked into FROGGER.EXE: every function in the given
.LIB files is compared byte for byte with each function of config/functions.tsv
(relocated fields masked: they hold addresses the linker fills in).
Prints entry<TAB>name<TAB>library(member) for every exe function whose bytes match one
library function exactly over the library function's full length.
Usage: libmatch.py <lib> [lib...] > config/lib_LIBC.tsv
       libmatch.py --check reference/msvc42/MSDEV/LIB/LIBC.LIB    (is the committed list what your library gives?)
(tools/relocs.py reads config/lib_LIBC.tsv to check calls into the C runtime.)
"""
import os
import struct
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE')
BASE = 0x400000
HEADER = 'address\tname\tmember\tsize'   # the first row of config/lib_LIBC.tsv


def ar_members(path):
    d = open(path, 'rb').read()
    assert d[:8] == b'!<arch>\n', path
    o = 8
    longnames = b''
    while o + 60 <= len(d):
        h = d[o:o + 60]
        name = h[:16].decode('latin1').strip()
        size = int(h[48:58].decode().strip())
        body = d[o + 60:o + 60 + size]
        if name == '//':
            longnames = body
        elif name not in ('/', ''):
            if name.startswith('/') and name[1:].isdigit():
                k = int(name[1:])
                name = longnames[k:longnames.index(b'\0', k) if b'\0' in longnames[k:] else longnames.index(b'\n', k)].decode('latin1')
            yield name.rstrip('/'), body
        o += 60 + size + (size & 1)


def coff_funcs(obj):
    if len(obj) < 20:
        return
    mach, nsec, _, symptr, nsym, opt, _ = struct.unpack_from('<HHIIIHH', obj, 0)
    if mach != 0x14c or symptr == 0:
        return
    secs = []
    for i in range(nsec):
        o = 20 + opt + 40 * i
        size, raw, rel, _, nrel, _, flags = struct.unpack_from('<IIIIHHI', obj, o + 16)
        relocs = [struct.unpack_from('<IIH', obj, rel + 10 * k)[0] for k in range(nrel)]
        secs.append((obj[raw:raw + size] if raw else b'', relocs, flags))
    strtab = symptr + 18 * nsym
    syms = []
    i = 0
    while i < nsym:
        o = symptr + 18 * i
        raw = obj[o:o + 8]
        if raw[:4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', raw, 4)[0]
            name = obj[so:obj.index(b'\0', so)].decode('latin1')
        else:
            name = raw.rstrip(b'\0').decode('latin1')
        value, sec, typ, cls, naux = struct.unpack_from('<IhHBB', obj, o + 8)
        if sec > 0 and (typ & 0x20 or cls in (2, 3)) and secs[sec - 1][2] & 0x20:  # code section
            syms.append((sec, value, name, typ & 0x20 != 0 or cls == 2))  # assembler objects mark functions as plain externals
        i += 1 + naux
    bysec = defaultdict(list)
    for s in syms:
        bysec[s[0]].append(s)
    for sec, lst in bysec.items():
        code, relocs, _ = secs[sec - 1]
        offs = sorted(set(v for _, v, _, _ in lst)) + [len(code)]
        for _, v, name, isfunc in lst:
            if not isfunc:
                continue
            end = min(x for x in offs if x > v)
            body = code[v:end]
            while len(body) > 1 and body[-1] in (0xCC, 0x90):
                body = body[:-1]
            mask = set()
            for r in relocs:
                if v <= r < end:
                    mask.update(range(r - v, r - v + 4))
            if len(body) - len(mask) >= 10:  # short all-address bodies match too many functions
                yield name, body, mask


def main():
    check = '--check' in sys.argv
    paths, out = [a for a in sys.argv[1:] if a != '--check'], []
    exe = open(EXE, 'rb').read()
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import relocs
    img = relocs.Exe(EXE)
    funcs = [l.split('\t') for l in open(os.path.join(ROOT, 'config/functions.tsv')).read().splitlines()[1:]]
    entries = [int(f[0], 16) for f in funcs]
    lib = []
    for path in paths:
        for mname, obj in ar_members(path):
            for name, body, mask in coff_funcs(obj):
                lib.append((name, body, mask, os.path.basename(path) + '(' + os.path.basename(mname) + ')'))
    print('library functions: %d' % len(lib), file=sys.stderr)
    byfirst = defaultdict(list)
    for item in lib:
        k = next((i for i in range(len(item[1])) if i not in item[2]), 0)
        byfirst[(k, item[1][k])].append(item)
    keys = set(byfirst)
    found = 0
    for e in entries:
        off = img.off(e)
        if off is None:
            continue
        best = None
        for (k, b), items in ((key, byfirst[key]) for key in keys if exe[off + key[0]] == key[1]):
            for name, body, mask, where in items:
                if all(exe[off + i] == body[i] for i in range(len(body)) if i not in mask):
                    if best is None or len(body) > len(best[1]):
                        best = (name, body, where)
        if best:
            found += 1
            out.append('%08x\t%s\t%s\t%d' % (e, best[0], best[2], len(best[1])))
    print('matched %d of %d functions' % (found, len(entries)), file=sys.stderr)
    out.insert(0, HEADER)
    if not check:
        print('\n'.join(out))
        return
    with open(os.path.join(ROOT, 'config/lib_LIBC.tsv')) as f:
        same = f.read().splitlines() == out
    print('config/lib_LIBC.tsv is ' + ('the same' if same else 'NOT the same'))
    sys.exit(not same)


if __name__ == '__main__':
    main()
