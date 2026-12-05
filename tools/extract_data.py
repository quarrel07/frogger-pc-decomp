#!/usr/bin/env python3
"""Take the game's data out of the user's own FROGGER.EXE (v3.0e) for a full build.

Usage: extract_data.py [FROGGER.EXE] [--out build/data] [--check]
It stops on any other file (SHA-1) and on an output folder git would track: nothing it writes may be committed.
It reads only layout facts from the repository, no game bytes: config/data_layout.tsv (which address ranges are
which), config/symbols.tsv and the names in src/game. Where the pointers are comes from the exe's .reloc table.

It writes i386 COFF objects and tables. A pointer is always a relocation against a symbol, never a raw number:
  vars_<address>.obj      an object file's initialized variables and the literals its initializers use
  literals_<address>.obj  the string literals its code uses (the rewritten C brings its own; not for linking with it)
  const_<address>.obj     the GUIDs and tables in .rdata; dinput_formats.obj: DINPUT.LIB's data formats (in .text)
  bss_<address>.obj       zero-filled static variables
  common_<owner>.obj      COMMON variables, in the symbol order LINK needs (it gives out addresses from last to first)
  inside.tsv              names in the C source that are parts of a bigger COMMON variable
  rsrc.obj, frogger.res   the resources as CVTRES writes them, and the same as a .RES file
  imports.tsv             every import: DLL, name or ordinal, hint, IAT slot, and the order the link found them in
--check rebuilds .rdata, .data, .idata, .rsrc, .reloc and the headers from those files (with the C runtime's parts
taken from reference/msvc42's LIBC.LIB and UUID.LIB) and compares them with the exe.
"""
import argparse
import bisect
import collections
import glob
import hashlib
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import libmatch  # noqa: E402
import match  # noqa: E402
import reloc_audit  # noqa: E402
import relocs  # noqa: E402

BLOCK = '/* ---- Variables ---- */\n'      # where the variable definitions at the end of a file start
PART = re.compile(r'/\* ---- Variables in front of 0x[0-9a-f]{8} ----\n.*?'
                  r'/\* ---- end of the variables in front of 0x[0-9a-f]{8} ---- \*/\n\n', re.S)      # what it puts in front of a function
SHA1 = 'dc117edddb5a161e5704173ddec1777f5a672f17'
BASE = 0x400000
DATA_END, IMAGE_DATA_END = 0x48a5c0, 0x4ac864       # end of the initialized data, end of .data in memory
INIT, CONST, TEXT, BSS = 0xc0000040, 0x40000040, 0x60000020, 0xc0000080      # section flags without the alignment


def coff(sections, symbols):
    """sections: (name, bytes or size, flags, [(offset, symbol, type)]); symbols: (name, value, section, class)."""
    syms, index, strtab = b'', {}, b''
    for name, value, sec, cls in symbols:
        index.setdefault(name, len(syms) // 18)
        raw = name.encode()
        if len(raw) <= 8:
            field = raw.ljust(8, b'\0')
        else:
            field = struct.pack('<II', 0, 4 + len(strtab))
            strtab += raw + b'\0'
        syms += field + struct.pack('<IhHBB', value, sec, 0, cls, 0)
    pos, hdr, body = 20 + 40 * len(sections), b'', b''
    for name, data, flags, rel in sections:
        size, raw = (data, b'') if isinstance(data, int) else (len(data), data)
        if len(rel) > 0xfffe:
            raise SystemExit('too many relocations in one section')
        rawptr = pos + len(body) if raw else 0
        body += raw
        relptr = pos + len(body) if rel else 0
        for off, sym, typ in rel:
            body += struct.pack('<IIH', off, index[sym], typ)
        hdr += struct.pack('<8sIIIIIIHHI', name.encode(), 0, 0, size, rawptr, relptr, 0, len(rel), 0, flags)
    head = struct.pack('<HHIIIHH', 0x14c, len(sections), 0, pos + len(body), len(syms) // 18, 0, 0)
    return head + hdr + body + syms + struct.pack('<I', 4 + len(strtab)) + strtab


def align_flag(prev_end, start):
    """The alignment bits that make LINK put a section at start when the one before it ends at prev_end."""
    for n, flag in ((8, 0x400000), (4, 0x300000)):        # what VC 4.2 gives .data, .rdata and .bss
        if prev_end is None and start % n == 0 or prev_end is not None and -(-prev_end // n) * n == start:
            return flag
    raise SystemExit('no section alignment puts anything at %06x after %06x' % (start, prev_end))


def common_align(size):
    """LINK 4.20's rule: the size rounded up to a power of two, at most 16 (0 of 82 sizes wrong in a test link)."""
    return min(16, 1 << max(size - 1, 0).bit_length())


def table(path):
    with open(os.path.join(ROOT, path)) as f:
        return [line.rstrip('\n').split('\t') for line in f][1:]


def without_definitions(text):
    """A C file without its block and parts of variable definitions"""
    return PART.sub('', text.split(BLOCK)[0])


def link_names(src):
    """{name in the C: name in the objects}, from the frogger.h that these sources use"""
    header = os.path.join(src, 'frogger.h')
    with open(header if os.path.exists(header) else os.path.join(ROOT, 'include/frogger.h')) as f:
        return dict(re.findall(r'^#define (\w+) (\w+_(?:00)?4[0-9a-f]{5})$', f.read(), re.M))


class Data:
    def __init__(self, path, src=None, plain=False):
        """src: the folder of C files whose names are used (default: src/game). plain: without the names that only
        the blocks and parts of variable definitions have, and without link names"""
        src = src or os.path.join(ROOT, 'src/game')
        raw = open(path, 'rb').read()
        if hashlib.sha1(raw).hexdigest() != SHA1:
            raise SystemExit('this is not the FROGGER.EXE the sources were made for (v3.0e, 748,544 bytes)')
        self.exe = relocs.Exe(path)
        self.raw = raw
        self.places, _ = reloc_audit.reloc_table(self.exe)
        self.placeset = set(self.places)
        # for a real link (build.py): the COMMON addresses it refers to, the names our objects use, and the gaps left over
        self.keep, self.used, self.unexplained = None, set(), []
        # also for build.py, when the C defines variables: what is left of each block of variables {its start: [(start, end)]}, the
        # variables in the C [(start, end, symbol)], and the COMMON ones [(start, end)] (None: no block in the C)
        self.pieces, self.in_c, self.common_in_c = {}, [], None
        self.common_owner, self.common_files = {}, {}       # {address: its owner's first function}, {owner: the file with the rest}
        self.layout = [(int(a, 16), int(b, 16), s, k, o) for a, b, s, k, o in table('config/data_layout.tsv')]
        # names: what the rewritten C calls each address, then config/symbols.tsv
        self.names = collections.defaultdict(list)
        paths = sorted(glob.glob(os.path.join(src, '*.c')))
        text = [open(f, encoding='latin1').read() for f in paths]
        # where each function starts (own_vars.py)
        self.functions = sorted({int(a, 16) for t in text for a in re.findall(r'^/\* FUNCTION 0x(\w+) \*/', t, re.M)})
        text = [re.sub(r'/\*.*?\*/', '', without_definitions(t) if plain else t, flags=re.S) for t in text]
        self.words = {os.path.basename(f): set(re.findall(r'\w+', t)) for f, t in zip(paths, text)}    # (own_vars.py)
        text = ''.join(text)
        self.link_names = {} if plain else link_names(src)
        known = {}
        for row in table('config/symbols.tsv'):         # only committed files: a fresh clone must be able to build
            a = int(row[0], 16)
            if row[1] == 'data' and (0x46e000 <= a < IMAGE_DATA_END or 0x46bef0 <= a < 0x46d278):
                known.setdefault(row[2], a)
        for n in sorted(set(re.findall(r'\b[A-Za-z]\w*\b', text))):
            m = re.search(r'_(?:00)?(4[6-9a][0-9a-f]{4})$', n)
            a = int(m.group(1), 16) if m else known.get(n)
            if m and re.fullmatch('[A-Z0-9_]+', n[:m.start()]):
                continue                                # a type that is named after a variable (PATH_473000)
            if a and (0x46e000 <= a < IMAGE_DATA_END or 0x46bef0 <= a < 0x46d278):
                self.names[a].append('_' + self.link_names.get(n, n))
        self.targets = sorted({self.exe.u32(p) for p in self.places})
        owned = [r for r in self.layout if r[3] != 'library']
        self.symbols = sorted(a for a in set(self.targets) | set(self.names)
                              if any(r[0] <= a < r[1] for r in owned))

    def sym(self, a):
        return self.names[a][0] if a in self.names else '_d_%06x' % a

    def section(self, lo, hi):
        """The bytes of [lo, hi) with pointer fields turned into (offset, target symbol, addend)."""
        data, rel = bytearray(self.exe.bytes(lo, hi - lo)), []
        i = bisect.bisect_left(self.places, lo)
        while i < len(self.places) and self.places[i] < hi:
            place = self.places[i]
            target = self.exe.u32(place)
            if target < 0x46e000 and not 0x46bef0 <= target < 0x46d278:
                name, add = '_f_%06x' % target, 0          # a function: the build maps _f_<address> to its C name
            else:
                name, add = self.sym(target), 0
                k = bisect.bisect_right([u[0] for u in self.in_c], target) - 1
                if k >= 0 and target < self.in_c[k][1]:     # in a variable that the C defines: its name and an offset
                    name, add = self.in_c[k][2], target - self.in_c[k][0]
            struct.pack_into('<I', data, place - lo, add)
            rel.append((place - lo, name, 6))
            i += 1
        return bytes(data), rel

    def obj(self, lo, hi, name, flags):
        data, rel = self.section(lo, hi)
        syms = [(n, a - lo, 1, 2) for a in self.symbols if lo <= a < hi for n in (self.names.get(a) or [self.sym(a)])]
        have = {s[0] for s in syms}
        need = sorted({r[1] for r in rel} - have)
        return coff([(name, data, flags, rel)], syms + [(n, 0, 0, 2) for n in need])


def declared_sizes():
    """Sizes from the notes next to names would be guesses; the only ones used are the COMMON symbols our objects define."""
    sizes = {}
    ours = {os.path.basename(f)[:-2] + '.obj.gz' for f in glob.glob(os.path.join(ROOT, 'src/game/*.c'))}
    for f in glob.glob(os.path.join(ROOT, 'build/check/u*.obj.gz')):
        if os.path.basename(f) not in ours:             # check.py's object of a copy that is somewhere else
            continue
        for s in match.Coff(f[:-3]).symbols:
            m = re.search(r'_(4[6-9a][0-9a-f]{4})$', s['name'])
            if m and s['section'] == 0 and s['value'] > 0:
                sizes[int(m.group(1), 16)] = s['value']
    return sizes


def filler(pos, end):
    return end - pos if pos % 16 == 0 and end - pos >= 16 else next(k for k in (8, 4, 2, 1) if pos % k == 0 and pos + k <= end)


def commons(d, lo, hi, sizes):
    """Split [lo, hi) into COMMON symbols that LINK's rules put back at their addresses.

    LINK drops a COMMON symbol that nothing refers to, so bytes that no one names have to be the end of the variable
    before them, or the alignment of the one behind them. d.keep (or None for all) says which addresses the link
    refers to. Returns (symbols from first to last address, names that are inside another symbol, [the addresses where
    neither explains the gap: they get filler symbols, which a link drops])."""
    inside, starts, end_of = [], [], lo
    for a in [a for a in d.symbols if lo <= a < hi]:
        if (a < end_of and starts) or (d.keep is not None and a not in d.keep):
            if starts and (d.keep is None or any(n in d.used for n in d.names.get(a, []))):
                inside.append((a, starts[-1]))
            continue
        starts.append(a)
        end_of = a + sizes.get(a, 0)
    out, bad, next_align = [], [], 1
    for a, nxt in reversed(list(zip(starts, starts[1:] + [hi]))):
        n = nxt - a
        want = range(n, max(n - next_align, sizes.get(a, 1) - 1, 0), -1)
        fits = [k for k in want if a % common_align(k) == 0]
        if fits:
            parts = [(d.sym(a), a, fits[0])]
        else:
            k = next((k for k in range(n, 0, -1) if a % common_align(k) == 0))
            parts, pos = [(d.sym(a), a, k)], a + k
            bad.append(a)
            while pos < nxt:
                parts.append(('_fill_%06x' % pos, pos, filler(pos, nxt)))
                pos += parts[-1][2]
        if parts[0][2] < sizes.get(a, 0):
            raise SystemExit('%06x: declared size %d does not fit' % (a, sizes[a]))
        out[:0] = parts
        next_align = common_align(parts[0][2])
    pos, first = lo, []
    while starts and pos < starts[0] and -(-pos // next_align) * next_align != starts[0]:
        first.append(('_fill_%06x' % pos, pos, filler(pos, starts[0])))
        pos += first[-1][2]
    return first + out, inside, bad + [lo] * bool(first)


def resources(d):
    """Directory entries [(offset of the data entry, (type, name, language), (rva, size, code page, 0))], and the raw section."""
    pe = struct.unpack_from('<I', d.raw, 0x3c)[0]
    rva, size = struct.unpack_from('<II', d.raw, pe + 24 + 96 + 8 * 2)
    raw = d.exe.bytes(BASE + rva, size)
    entries = []

    def walk(off, path):
        named, ids = struct.unpack_from('<HH', raw, off + 12)
        for j in range(named + ids):
            name, to = struct.unpack_from('<II', raw, off + 16 + 8 * j)
            if name & 0x80000000:
                p = name & 0x7fffffff
                name = raw[p + 2:p + 2 + 2 * struct.unpack_from('<H', raw, p)[0]]
            if to & 0x80000000:
                walk(to & 0x7fffffff, path + [name])
            else:
                entries.append((to, tuple(path + [name]), struct.unpack_from('<IIII', raw, to)))
    walk(0, [])
    return entries, raw, rva


def imports(d):
    """[(DLL, name's address, [(IAT slot, name or None, hint or ordinal, address of the hint and name)])] in directory order."""
    pe = struct.unpack_from('<I', d.raw, 0x3c)[0]
    at = BASE + struct.unpack_from('<I', d.raw, pe + 24 + 104)[0]
    out = []

    def text(a):
        o = d.exe.off(a)
        return d.raw[o:d.raw.index(b'\0', o)].decode('latin1')
    while True:
        ilt, _, _, name, iat = struct.unpack('<5I', d.exe.bytes(at, 20))
        if not iat:
            return out
        rows, k = [], 0
        while True:
            e = d.exe.u32(BASE + ilt + 4 * k)
            if not e:
                break
            if e >> 31:
                rows.append((BASE + iat + 4 * k, None, e & 0xffff, 0))
            else:
                rows.append((BASE + iat + 4 * k, text(BASE + e + 2), struct.unpack('<H', d.exe.bytes(BASE + e, 2))[0], BASE + e))
            k += 1
        out.append((text(BASE + name), BASE + name, rows))
        at += 20


def extract(d, out):
    put = lambda name, data: open(os.path.join(out, name), 'wb').write(data)  # noqa: E731
    count = collections.Counter()
    sizes = declared_sizes() if d.common_in_c is None else {}
    with open(os.path.join(out, 'inside.tsv'), 'w') as f:
        f.write('name\taddress\tparent\toffset\n')
        ends = {}
        for lo, hi, sec, kind, owner in d.layout:
            count[kind] += 1
            if kind not in ('common', 'library'):
                al = 0x500000 if kind == 'dinput' else align_flag(ends.get(sec), lo)
            ends[sec] = hi
            if kind == 'vars':
                for start, end in d.pieces.get(lo, [(lo, hi)]):
                    put('vars_%06x.obj' % start, d.obj(start, end, '.data', INIT | (al if start == lo else align_flag(start, start))))
            elif kind == 'literals':
                put('literals_%06x.obj' % lo, d.obj(lo, hi, '.data', INIT | al))
            elif kind == 'const':
                put('const_%06x.obj' % lo, d.obj(lo, hi, '.rdata', CONST | al))
            elif kind == 'dinput':
                put('dinput_formats.obj', d.obj(lo, hi, '.text', TEXT | al))
            elif kind == 'bss':
                syms = [(n, a - lo, 1, 2) for a in d.symbols if lo <= a < hi for n in (d.names.get(a) or [d.sym(a)])]
                put('bss_%06x.obj' % lo, coff([('.bss', hi - lo, BSS | al, [])], syms))
            elif kind == 'common':
                table_, inside, bad = commons(d, lo, hi, sizes)
                count['COMMON gaps not explained'] += len(bad)
                d.unexplained += bad
                pos = lo
                for name, a, n in table_:
                    pos = -(-pos // common_align(n)) * common_align(n)
                    if pos != a:
                        raise SystemExit('COMMON %s would land at %06x, not %06x' % (name, pos, a))
                    pos += n
                if d.common_in_c is not None:
                    table_ = [t for t in table_ if not any(a <= t[1] < b for a, b in d.common_in_c) and not t[0].startswith('_fill_')]
                    for first in {d.common_owner[a] for _, a, _ in table_}:
                        d.common_files[first] = 'common_%06x.obj' % first
                        put(d.common_files[first], coff([], [(n, s, 0, 2) for n, a, s in reversed(table_) if d.common_owner[a] == first]))
                count['common symbols'] += len(table_)
                count['common fillers'] += sum(t[0].startswith('_fill_') for t in table_)
                if d.common_in_c is None:
                    put('common_%s.obj' % owner.replace(' ', '_'), coff([], [(n, s, 0, 2) for n, _, s in reversed(table_)]))
                for a, parent in inside:
                    for n in d.names.get(a) or [d.sym(a)]:
                        f.write('%s\t%06x\t%s\t%d\n' % (n, a, d.sym(parent), a - parent))
                        count['names inside another COMMON symbol'] += 1
    # resources
    entries, raw, rva = resources(d)
    first = min(e[2][0] for e in entries) - rva
    head, rel = bytearray(raw[:first]), []
    for off, _, (data_rva, _, _, _) in entries:
        struct.pack_into('<I', head, off, data_rva - rva - first)
        rel.append((off, '.rsrc$02', 7))
    put('rsrc.obj', coff([('.rsrc$01', bytes(head), 0x40000040, sorted(rel)), ('.rsrc$02', raw[first:], 0x40000040, [])],
                         [('.rsrc$01', 0, 1, 3), ('.rsrc$02', 0, 2, 3)]))
    res = struct.pack('<8I', 0, 32, 0xffff, 0xffff, 0, 0, 0, 0)
    for _, path, (data_rva, size, _, _) in sorted(entries, key=lambda e: e[2][0]):     # the order RC wrote them in
        ids = [struct.pack('<HH', 0xffff, v) if isinstance(v, int) else v + b'\0\0' for v in path[:2]]
        h = b''.join(ids)
        h += b'\0' * (-len(h) % 4) + struct.pack('<IHHII', 0, 0x1030, path[2], 0, 0)
        body = raw[data_rva - rva:][:size]
        res += struct.pack('<II', size, len(h) + 8) + h + body + b'\0' * (-size % 4)
    put('frogger.res', res)
    # imports
    imps = imports(d)
    found = sorted([(a, dll, name) for dll, _, rows in imps for _, name, _, a in rows if a] + [(a, dll, '') for dll, a, _ in imps])
    order = {(dll, name): i for i, (_, dll, name) in enumerate(found)}
    with open(os.path.join(out, 'imports.tsv'), 'w') as f:
        f.write('dll\tdirectory_order\tname\tordinal\thint\tiat_slot\tfound_order\n')
        for i, (dll, _, rows) in enumerate(imps):
            f.write(f'{dll}\t{i}\t\t\t\t\t{order[dll, ""]}\n')
            for slot, name, num, _ in rows:
                f.write(f'{dll}\t{i}\t{name or ""}\t{"" if name else num}\t{num if name else ""}\t{slot:06x}\t{order.get((dll, name), "")}\n')
                count['imports'] += 1
    count['resources'] = len(entries)
    print('; '.join(f'{v} {k}' for k, v in count.items()), '->', out)


def build_idata(path, start):
    """The .idata section from imports.tsv alone (LINK's layout)."""
    rows = [line.rstrip('\n').split('\t') for line in open(path)][1:]
    dlls = sorted({(int(r[1]), r[0]) for r in rows})
    by = collections.defaultdict(list)
    for r in rows:
        if r[2] or r[3]:
            by[r[0]].append(r)
    for v in by.values():
        v.sort(key=lambda r: int(r[5], 16))
    alphabetical = sorted(n for _, n in dlls)
    pos, ilt, iat = 20 * (len(dlls) + 1), {}, {}
    for where in (ilt, iat):
        for n in alphabetical:
            where[n] = pos
            pos += 4 * (len(by[n]) + 1)
    text, strings, blob = {}, sorted((int(r[6]), r[0], r[2], r[4]) for r in rows if r[6] != ''), b''
    for _, dll, name, hint in strings:
        text[dll, name] = pos + len(blob)
        item = (struct.pack('<H', int(hint)) + name.encode() if name else dll.encode()) + b'\0'
        blob += item + b'\0' * (len(item) & 1)
    rva = start - BASE
    out = bytearray(pos)
    for i, n in dlls:
        struct.pack_into('<5I', out, 20 * i, rva + ilt[n], 0, 0, rva + text[n, ''], rva + iat[n])
        for k, r in enumerate(by[n]):
            v = rva + text[n, r[2]] if r[2] else 0x80000000 | int(r[3])
            for where in (ilt, iat):
                struct.pack_into('<I', out, where[n] + 4 * k, v)
    return bytes(out) + blob


def build_reloc(places):
    out = b''
    for page, group in __import__('itertools').groupby(sorted(places), key=lambda a: a & ~0xfff):
        entries = [0x3000 | (a & 0xfff) for a in group]
        if len(entries) & 1:
            entries.append(0)
        out += struct.pack('<II', page - BASE, 8 + 2 * len(entries)) + struct.pack('<%dH' % len(entries), *entries)
    return out


def build_headers(stub):
    """The 0x400 header bytes: every field from the link's settings and the sections' sizes (LINK 4.20)."""
    up = lambda v, n: -(-v // n) * n  # noqa: E731
    # name, size in memory, bytes in the file, flags. LINK 4.20 puts .bss and COMMON at the end of .data. The size of
    # .reloc is LINK's estimate (44,194), larger than the 41,752 bytes in use: how it counts is not known yet.
    secs = [('.text', 0x6cbe0, 0x6cbe0, 0x60000020), ('.rdata', 0xe5b, 0xe5b, 0x40000040),
            ('.data', 0x3d864, 0x1b5c0, 0xc0000040), ('.idata', 0x1262, 0x1262, 0xc0000040),
            ('.rsrc', 0x212dc, 0x212dc, 0x40000040), ('.reloc', 0xaca2, 0xaca2, 0x42000040)]
    rva, at, rows = 0x1000, 0x400, []
    for name, vsize, size, flags in secs:
        rows.append((name, vsize, rva, up(size, 0x200), at, flags))
        rva, at = rva + up(vsize, 0x1000), at + up(size, 0x200)
    where = {r[0]: r[2] for r in rows}
    dirs = [(0, 0)] * 16
    dirs[1], dirs[2] = (where['.idata'], 20 * 11), (where['.rsrc'], 0x212dc)
    dirs[5], dirs[12] = (where['.reloc'], 41752), (where['.idata'] + 0x390, 4 * (163 + 10))
    out = stub + b'PE\0\0' + struct.pack('<HHIIIHH', 0x14c, len(rows), 0x350553ce, 0, 0, 0xe0, 0x10e)
    out += struct.pack('<HBBIIIIII', 0x10b, 4, 20, up(secs[0][1], 0x200), sum(up(s[1], 0x200) for s in secs[1:]), 0,
                       0x66120, where['.text'], where['.rdata'])
    out += struct.pack('<III6HIIIIHH', BASE, 0x1000, 0x200, 4, 0, 0, 0, 4, 0, 0, rva, 0x400, 0, 2, 0)
    out += struct.pack('<6I', 0x100000, 0x1000, 0x100000, 0x1000, 0, 16) + b''.join(struct.pack('<II', *x) for x in dirs)
    for name, vsize, va, size, at, flags in rows:
        out += struct.pack('<8sIIIIIIHHI', name.encode(), vsize, va, size, at, 0, 0, 0, 0, flags)
    return out.ljust(0x400, b'\0')


def check_rebuild(d, out):
    """Put every extracted object and the runtime library's own sections at their addresses, and compare."""
    image, place, used = bytearray(IMAGE_DATA_END - BASE), {}, bytearray(IMAGE_DATA_END - BASE)
    fields = set()
    lib = {}
    for name in ('LIBC.LIB', 'UUID.LIB'):
        for member, body in libmatch.ar_members(os.path.join(ROOT, 'reference/msvc42/MSDEV/LIB', name)):
            if body[:2] == b'\x4c\x01':
                lib.setdefault((name, member.split('\\')[-1]), body)
    tmp = os.path.join(out, 'member.tmp')
    sections, member_at, members = [], {}, {}           # (address, Coff, section index)
    for a, size, sec, name, member, index in table('config/libc_layout.tsv'):
        if sec == 'common':                             # the last column is the variable's name
            place[index] = int(a, 16)
            continue
        if member not in members:
            with open(tmp, 'wb') as f:
                f.write(lib[name, member])
            members[member] = match.Coff(tmp)
        member_at[member, int(index)] = int(a, 16)
        if sec != '.text':
            sections.append((int(a, 16), members[member], int(index) - 1))
        for s in members[member].symbols:
            if s['section'] == int(index) and s['cls'] == 2:
                place[s['name']] = int(a, 16) + s['value']
    if os.path.exists(tmp):
        os.remove(tmp)
    nlib = len(sections)
    for lo, hi, sec, kind, owner in d.layout:
        name = {'vars': 'vars_%06x', 'literals': 'literals_%06x', 'const': 'const_%06x', 'bss': 'bss_%06x'}.get(kind)
        if name or kind == 'dinput':
            sections.append((lo, match.Coff(os.path.join(out, (name % lo if name else 'dinput_formats') + '.obj')), 0))
        elif kind == 'common':
            pos = lo
            for s in reversed(match.Coff(os.path.join(out, 'common_%s.obj' % owner.replace(' ', '_'))).symbols):
                n = s['value']
                pos = -(-pos // common_align(n)) * common_align(n)
                place[s['name']] = pos
                pos += n
            if pos > hi or hi - pos >= 16:
                raise SystemExit('COMMON block %06x ends at %06x' % (lo, pos))
    for a, c, i in sections:
        for s in c.symbols:
            if s['section'] == i + 1 and s['cls'] == 2:
                place[s['name']] = a + s['value']
    for line in open(os.path.join(out, 'inside.tsv')).read().splitlines()[1:]:
        n, _, parent, off = line.split('\t')
        place[n] = place[parent] + int(off)
    name_of = {id(c): m for m, c in members.items()}
    unresolved = 0
    for n, (a, c, i) in enumerate(sections):
        raw = c.sections[i]['raw']
        if not raw:
            continue
        data = bytearray(raw)
        for off, symi, typ in c.sections[i]['relocs']:
            s = c.by_index[symi]
            add = struct.unpack_from('<I', raw, off)[0]
            if typ != 6:
                raise SystemExit('unexpected relocation type %d' % typ)
            if s['name'].startswith('_f_'):
                t = int(s['name'][3:], 16)
            elif n >= nlib:
                t = place.get(s['name'])
            elif s['section'] > 0:                      # inside the runtime library's own object
                t = member_at.get((name_of[id(c)], s['section']))
                t = None if t is None else t + s['value']
            else:
                t = place.get(s['name'])
            if t is None:
                print(f'  {a + off:#x}: no address for {s["name"]}')
                t, unresolved = 0, unresolved + 1
            struct.pack_into('<I', data, off, (t + add) & 0xffffffff)
            fields.add(a + off)
        image[a - BASE:a - BASE + len(data)] = data
        for k in range(a - BASE, a - BASE + len(data)):
            used[k] += 1
    ok = True

    def compare(what, built, lo, size):
        nonlocal ok
        want = d.exe.bytes(lo, size)
        built = built.ljust(size, b'\0')
        bad = [k for k in range(size) if built[k] != want[k]]
        ok &= not bad and len(built) == size
        print(f'{what:34} {size:7} bytes, {len(bad)} differ' + (f', first at {lo + bad[0]:#x}' if bad else ''))
    compare('.rdata', bytes(image[0x6e000:0x6f000]), 0x46e000, 0x1000)
    compare('.data (initialized part)', bytes(image[0x6f000:0x8a600]), 0x46f000, 0x1b600)
    compare('DINPUT.LIB data formats in .text', bytes(image[0x6bef0:0x6d278]), 0x46bef0, 0x1388)
    compare('.idata', build_idata(os.path.join(out, 'imports.tsv'), 0x4ad000), 0x4ad000, 0x1400)
    c = match.Coff(os.path.join(out, 'rsrc.obj'))
    head = bytearray(c.sections[0]['raw'])
    for off, symi, typ in c.sections[0]['relocs']:
        struct.pack_into('<I', head, off, struct.unpack_from('<I', head, off)[0] + 0xaf000 + len(head))
    compare('.rsrc', bytes(head) + c.sections[1]['raw'], 0x4af000, 0x21400)
    data_fields = {p for p in d.places if 0x46e000 <= p or 0x46bef0 <= p < 0x46d278}
    print(f'pointers: {len(fields)} from the objects, {len(data_fields)} in .reloc, {len(fields ^ data_fields)} different; '
          f'{unresolved} pointers with no known target; {sum(x > 1 for x in used)} bytes have two owners')
    ok &= fields == data_fields and not any(x > 1 for x in used)
    text = [p for p in d.places if p < 0x46e000 and p not in fields]
    compare('.reloc (code places from the exe)', build_reloc(set(text) | fields), 0x4d1000, 0xae00)
    built = build_headers(d.raw[:0x80])
    print(f'headers (stub as LINK.EXE holds it)   1024 bytes, {sum(x != y for x, y in zip(built, d.raw))} differ')
    ok &= built == d.raw[:0x400]
    print('OK: every section rebuilt' if ok else 'DIFFERENT')
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('exe', nargs='?', default=os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    ap.add_argument('--out', default=os.path.join(ROOT, 'build/data'))
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    d = Data(a.exe)
    out = os.path.abspath(a.out)
    up = out
    while not os.path.isdir(up):
        up = os.path.dirname(up)
    if subprocess.run(['git', '-C', up, 'check-ignore', '-q', os.path.join(out, 'x')]).returncode != 0:
        raise SystemExit(f'git does not ignore {out}: refusing to write game data there')
    os.makedirs(out, exist_ok=True)
    extract(d, out)
    sys.exit(0 if not a.check or check_rebuild(d, out) else 1)


if __name__ == '__main__':
    main()
