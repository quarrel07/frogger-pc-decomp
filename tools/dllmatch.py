#!/usr/bin/env python3
"""Compares the functions in a compiled object with a renderer DLL from the game disc, by name.

  dllmatch.py MRGLD16R FILE.obj [FILE.obj ...]      one line per function: MATCH, or where the first difference is
  dllmatch.py --test                                planted cases

The DLL is game/disc/DLLS/<name>.DLL; names and addresses come from config/dlls/<name>_functions.tsv. Bytes that the object
relocates (addresses of globals, calls, imports) are compared as "any value" here; the full DLL link checks them for real.
A function matches only if its length is the same and every other byte is equal. Padding after the function is not compared.
Compare the objects that build.py --dll <name> compiled (build/dlls/<name>/*.obj, with /DGAME_DATA and the values from the
user's DLL): some functions only match when the variables' initializers (texts included) are there.
"""
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def load_dll(name):
    d = open(os.path.join(ROOT, 'game/disc/DLLS', name + '.DLL'), 'rb').read()
    p = struct.unpack_from('<I', d, 0x3c)[0]
    opt, osz, n = p + 24, struct.unpack_from('<H', d, p + 20)[0], struct.unpack_from('<H', d, p + 6)[0]
    base = struct.unpack_from('<I', d, opt + 28)[0]
    secs = [struct.unpack_from('<8sIIII', d, opt + osz + 40 * i) for i in range(n)]
    funcs = {}
    for line in open(os.path.join(ROOT, 'config/dlls', name + '_functions.tsv')).readlines()[1:]:
        a, size, obj, fname, ev = line.rstrip('\n').split('\t')
        funcs[fname] = (int(a, 16), int(size))

    def at(va, size):
        rva = va - base
        for nm, vs, sva, rs, ro in secs:
            if sva <= rva < sva + vs:
                return d[ro + rva - sva:ro + rva - sva + size]
    return funcs, at


def coff_functions(path):
    """{name: (code bytes, set of relocated byte offsets)} for each function symbol in a COFF object."""
    d = open(path, 'rb').read()
    nsec = struct.unpack_from('<H', d, 2)[0]
    symoff, nsym = struct.unpack_from('<II', d, 8)
    strtab = symoff + 18 * nsym
    secs = [struct.unpack_from('<8sIIIIIIHHI', d, 20 + 40 * i) for i in range(nsec)]

    def sym_name(o):
        if d[o:o + 4] == b'\0\0\0\0':
            i = struct.unpack_from('<I', d, o + 4)[0]
            return d[strtab + i:d.index(b'\0', strtab + i)].decode()
        return d[o:o + 8].rstrip(b'\0').decode()
    syms, i = [], 0
    while i < nsym:
        o = symoff + 18 * i
        val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        syms.append((sym_name(o), val, sec, typ, cls))
        i += 1 + naux
    out = {}
    for name, val, sec, typ, cls in syms:
        if typ != 0x20 or sec <= 0:
            continue
        s = secs[sec - 1]
        # the function ends at the next function symbol in its section, or the section's end
        ends = [v for n2, v, s2, t2, c2 in syms if s2 == sec and t2 == 0x20 and v > val]
        end = min(ends) if ends else s[3]
        code = d[s[4] + val:s[4] + end]
        rel = set()
        for k in range(s[7]):
            va, si, rt = struct.unpack_from('<IIH', d, s[5] + 10 * k)
            if val <= va < end:
                rel.update(range(va - val, va - val + 4))
        out[clean(name)] = (code, rel)
    return out


def clean(name):
    """C name from a decorated one: _f, @f@4, _f@8 -> f."""
    if name.startswith('@'):
        return name[1:].split('@')[0]
    if name.startswith('_'):
        name = name[1:]
    return name.split('@')[0]


def compare(code, rel, orig):
    """None if they match, or the offset of the first difference."""
    n = len(code)
    # the compiler pads functions inside the object; trailing int3/nop padding is not the function
    while n and code[n - 1] in (0x90, 0xcc) and n - 1 not in rel:
        n -= 1
    for i in range(n):
        if i >= len(orig) or i not in rel and code[i] != orig[i]:
            return i
    if n < len(orig) and orig[n] not in (0xcc, 0x90):
        return n
    return None


def main(argv):
    if argv == ['--test']:
        return selftest()
    if len(argv) < 2:
        print(__doc__)
        return 2
    funcs, at = load_dll(argv[0])
    total = matched = 0
    for path in argv[1:]:
        for name, (code, rel) in sorted(coff_functions(path).items()):
            if name not in funcs:
                print(f'{name}: not in config/dlls/{argv[0]}_functions.tsv')
                continue
            va, size = funcs[name]
            total += 1
            diff = compare(code, rel, at(va, size))
            if diff is None:
                matched += 1
                print(f'MATCH {name} ({va:08x})')
            else:
                print(f'DIFF  {name} ({va:08x}) first difference at +{diff:#x}')
    print(f'{matched} of {total} match')
    return 0 if total and matched == total else 1


def selftest():
    cases = [
        (compare(b'\x6a\x01\xc3', set(), b'\x6a\x01\xc3\xcc'), None),
        (compare(b'\x6a\x02\xc3', set(), b'\x6a\x01\xc3\xcc'), 1),
        (compare(b'\xff\x15\x00\x00\x00\x00\xc3', {2, 3, 4, 5}, b'\xff\x15\x78\xfe\x00\x10\xc3\xcc'), None),
        (compare(b'\x6a\x01\xc3', set(), b'\x6a\x01\xc3\x90\xc3'), None),
        (compare(b'\x6a\x01', set(), b'\x6a\x01\xc3'), 2),
        (clean('@cliptest_y0@4'), 'cliptest_y0'), (clean('_MRGlideSwapBuffers'), 'MRGlideSwapBuffers'),
        (clean('_DllMain@12'), 'DllMain'),
    ]
    ok = sum(got == want for got, want in cases)
    for got, want in cases:
        if got != want:
            print('FAIL', got, want)
    print(f'{ok} of {len(cases)} right')
    return 0 if ok == len(cases) else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
