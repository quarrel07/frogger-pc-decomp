#!/usr/bin/env python3
"""Reads the CodeView (NB09) debug information of a Visual C++ 4.2 program or DLL.

  cvdump.py FILE.DLL                 modules, functions (address, size, name, type), locals and source lines
  cvdump.py FILE.DLL --types         every struct, union and enum, written as C
  cvdump.py FILE.DLL --functions     one line per function: address, size, module, name
  cvdump.py --compare WANT.DLL BUILT.DLL   which subsections differ (kind, module), and the publics only one of them has
  cvdump.py --test                   planted cases

Only what Visual C++ 4.2 writes is handled: CodeView 4 with 16-bit type indexes. Unknown records are skipped and counted.
Research tool: reads the user's own files, writes to stdout only.
"""
import struct
import sys
import collections

# Built-in type indexes (CV4 primitive types)
PRIM = {0x03: 'void', 0x10: 's8', 0x20: 'u8', 0x70: 'char', 0x11: 's16', 0x21: 'u16', 0x12: 's32', 0x22: 'u32',
        0x13: 's64', 0x23: 'u64', 0x72: 's16', 0x73: 'u16', 0x74: 's32', 0x75: 'u32', 0x76: 's64', 0x77: 'u64',
        0x40: 'float', 0x41: 'double', 0x42: 'long double', 0x30: 'BOOL8', 0x31: 'BOOL16', 0x32: 'BOOL32',
        0x68: 's8', 0x69: 'u8', 0x71: 'wchar_t'}


def prim_name(ti):
    mode = (ti >> 8) & 7
    base = PRIM.get(ti & 0xff, f'prim{ti & 0xff:#x}')
    return base + ' *' if mode else base


def numeric(d, o):
    """CV numeric leaf at o: returns (value, size)."""
    v = struct.unpack_from('<H', d, o)[0]
    if v < 0x8000:
        return v, 2
    fmt = {0x8000: ('<b', 1), 0x8001: ('<h', 2), 0x8002: ('<H', 2), 0x8003: ('<i', 4), 0x8004: ('<I', 4)}.get(v)
    if not fmt:
        return 0, 2
    return struct.unpack_from(fmt[0], d, o + 2)[0], 2 + fmt[1]


def pstr(d, o):
    n = d[o]
    return d[o + 1:o + 1 + n].decode('latin-1'), 1 + n


class CV:
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        p = struct.unpack_from('<I', d, 0x3c)[0]
        opt = p + 24
        osz = struct.unpack_from('<H', d, p + 20)[0]
        nsec = struct.unpack_from('<H', d, p + 6)[0]
        self.imagebase = struct.unpack_from('<I', d, opt + 28)[0]
        self.secs = [struct.unpack_from('<8sIIII', d, opt + osz + 40 * i) for i in range(nsec)]
        drva, dsz = struct.unpack_from('<II', d, opt + 96 + 8 * 6)
        self.base = None
        if drva:
            o = self.off(drva)
            for i in range(dsz // 28):
                ptr = struct.unpack_from('<I', d, o + 28 * i + 24)[0]
                if d[ptr:ptr + 4] == b'NB09':
                    self.base = ptr
        if self.base is None:
            raise SystemExit(f'{path}: no CodeView NB09 information')
        self.skipped = collections.Counter()
        self.libs, self.mods, self.procs, self.datas, self.lines, self.types = [], {}, [], [], {}, {}
        self._read()

    def off(self, rva):
        for nm, vs, va, rs, ro in self.secs:
            if va <= rva < va + max(vs, rs):
                return rva - va + ro

    def seg_va(self, seg, offset):
        return self.imagebase + self.secs[seg - 1][2] + offset

    def _read(self):
        d, b = self.d, self.base
        h = b + struct.unpack_from('<I', d, b + 4)[0]
        cbh, cbe, n = struct.unpack_from('<HHI', d, h)
        ents = [struct.unpack_from('<HHII', d, h + cbh + cbe * i) for i in range(n)]
        for sst, imod, lfo, cb in ents:
            if sst == 0x128:
                q = b + lfo
                while q < b + lfo + cb:
                    s, n1 = pstr(d, q)
                    self.libs.append(s)
                    q += n1
            elif sst == 0x12b:
                self._types(b + lfo, cb)
        for sst, imod, lfo, cb in ents:
            s = b + lfo
            if sst == 0x120:
                ovl, ilib, cseg, style = struct.unpack_from('<HHHH', d, s)
                segs = [struct.unpack_from('<HHII', d, s + 8 + 12 * k) for k in range(cseg)]
                name, _ = pstr(d, s + 8 + 12 * cseg)
                lib = self.libs[ilib] if 0 < ilib < len(self.libs) else ''
                self.mods[imod] = {'name': name, 'lib': lib, 'segs': segs}
            elif sst == 0x125:
                self._syms(imod, s, cb)
            elif sst == 0x127:
                self._srclines(imod, s)
            elif sst == 0x129:
                self._globals(s)

    def _syms(self, imod, s, cb):
        d = self.d
        q, end = s + 4, s + cb
        cur = None
        while q < end:
            rl, rt = struct.unpack_from('<HH', d, q)
            if rl == 0:
                break
            if rt in (0x204, 0x205):
                parent, pend, pnext, ln, dbs, dbe, off, seg, ti, flags = struct.unpack_from('<IIIIIIIHHB', d, q + 4)
                name, _ = pstr(d, q + 37)
                cur = {'mod': imod, 'name': name, 'va': self.seg_va(seg, off), 'size': ln, 'type': ti,
                       'global': rt == 0x205, 'locals': []}
                self.procs.append(cur)
            elif rt == 0x200 and cur:
                off, ti = struct.unpack_from('<iH', d, q + 4)
                name, _ = pstr(d, q + 10)
                cur['locals'].append(('bp', off, ti, name))
            elif rt == 0x0002 and cur:
                ti, reg = struct.unpack_from('<HH', d, q + 4)
                name, _ = pstr(d, q + 8)
                cur['locals'].append(('reg', reg, ti, name))
            elif rt in (0x201, 0x202):
                off, seg, ti = struct.unpack_from('<IHH', d, q + 4)
                name, _ = pstr(d, q + 12)
                rec = {'mod': imod, 'name': name, 'va': self.seg_va(seg, off), 'type': ti, 'global': rt == 0x202}
                if cur and rt == 0x201:
                    cur['locals'].append(('static', rec['va'], ti, name))
                else:
                    self.datas.append(rec)
            elif rt == 0x0006:
                pass
            elif rt in (0x0001, 0x0005, 0x0008, 0x0009, 0x207, 0x209):
                pass
            else:
                self.skipped[f'sym {rt:#x}'] += 1
            q += rl + 2

    def _globals(self, s):
        """sstGlobalSym: every global variable, with its type (the module isn't recorded here)."""
        d = self.d
        cb = struct.unpack_from('<I', d, s + 4)[0]
        q, end = s + 16, s + 16 + cb
        while q < end:
            rl, rt = struct.unpack_from('<HH', d, q)
            if rl == 0:
                break
            if rt in (0x201, 0x202):
                off, seg, ti = struct.unpack_from('<IHH', d, q + 4)
                name, _ = pstr(d, q + 12)
                va = self.seg_va(seg, off)
                if not any(r['va'] == va and r['name'] == name for r in self.datas):
                    self.datas.append({'mod': None, 'name': name, 'va': va, 'type': ti, 'global': rt == 0x202})
            q += rl + 2

    def _srclines(self, imod, s):
        d = self.d
        cfile, cseg = struct.unpack_from('<HH', d, s)
        for i in range(cfile):
            fo = s + struct.unpack_from('<I', d, s + 4 + 4 * i)[0]
            cseg_f = struct.unpack_from('<H', d, fo)[0]
            name, _ = pstr(d, fo + 4 + 12 * cseg_f)
            for k in range(cseg_f):
                lo = s + struct.unpack_from('<I', d, fo + 4 + 4 * k)[0]
                seg, cpair = struct.unpack_from('<HH', d, lo)
                offs = struct.unpack_from(f'<{cpair}I', d, lo + 4)
                nums = struct.unpack_from(f'<{cpair}H', d, lo + 4 + 4 * cpair)
                for o, ln in zip(offs, nums):
                    self.lines.setdefault(imod, []).append((self.seg_va(seg, o), name, ln))

    def _types(self, s, cb):
        d = self.d
        flags, n = struct.unpack_from('<II', d, s)
        offs = struct.unpack_from(f'<{n}I', d, s + 8)
        start = s + 8 + 4 * n
        for i, o in enumerate(offs):
            q = start + o
            ln, leaf = struct.unpack_from('<HH', d, q)
            self.types[0x1000 + i] = (leaf, q + 4, q + 2 + ln)

    # ---- type names ----
    def tname(self, ti, depth=0):
        if ti < 0x1000:
            return prim_name(ti)
        if ti not in self.types or depth > 8:
            return f'T{ti:#x}'
        leaf, q, end = self.types[ti]
        d = self.d
        if leaf == 0x0001:  # modifier
            attr, t = struct.unpack_from('<HH', d, q)
            return ('const ' if attr & 1 else '') + ('volatile ' if attr & 2 else '') + self.tname(t, depth + 1)
        if leaf == 0x0002:  # pointer
            attr, t = struct.unpack_from('<HH', d, q)
            return self.tname(t, depth + 1) + ' *'
        if leaf == 0x0003:  # array
            et, it = struct.unpack_from('<HH', d, q)
            size, _ = numeric(d, q + 4)
            return f'{self.tname(et, depth + 1)}[{size}B]'
        if leaf in (0x0005, 0x0006):  # struct / union
            name = self._aggname(leaf, q)
            return ('struct ' if leaf == 5 else 'union ') + name
        if leaf == 0x0007:
            cnt, ut, fl, prop = struct.unpack_from('<HHHH', d, q)
            name, _ = pstr(d, q + 8)
            return 'enum ' + name
        if leaf == 0x0008:
            rt, cc, _, np, al = struct.unpack_from('<HBBHH', d, q)
            return f'{self.tname(rt, depth + 1)} (*)({self.arglist(al)})'
        if leaf == 0x0206:
            ln, pos, t = struct.unpack_from('<BBH', d, q)
            return f'{self.tname(t, depth + 1)} :{ln}'
        return f'leaf{leaf:#x}'

    def _aggname(self, leaf, q):
        d = self.d
        if leaf == 0x0005:
            cnt, fl, prop, dl, vs = struct.unpack_from('<HHHHH', d, q)
            size, ns = numeric(d, q + 10)
            name, _ = pstr(d, q + 10 + ns)
        else:
            cnt, fl, prop = struct.unpack_from('<HHH', d, q)
            size, ns = numeric(d, q + 6)
            name, _ = pstr(d, q + 6 + ns)
        return name

    def arglist(self, ti):
        if ti not in self.types:
            return ''
        leaf, q, end = self.types[ti]
        n = struct.unpack_from('<H', self.d, q)[0]
        return ', '.join(self.tname(t) for t in struct.unpack_from(f'<{n}H', self.d, q + 2)) or 'void'

    def struct_c(self, ti):
        leaf, q, end = self.types[ti]
        d = self.d
        if leaf == 0x0005:
            cnt, fl, prop, dl, vs = struct.unpack_from('<HHHHH', d, q)
            size, ns = numeric(d, q + 10)
            name, _ = pstr(d, q + 10 + ns)
        elif leaf == 0x0006:
            cnt, fl, prop = struct.unpack_from('<HHH', d, q)
            size, ns = numeric(d, q + 6)
            name, _ = pstr(d, q + 6 + ns)
        else:
            return None
        if prop & 0x80 or not fl:  # forward reference
            return None
        out = [f"{'struct' if leaf == 5 else 'union'} {name} {{  /* {size:#x} bytes */"]
        for kind, a, b, c in self.fields(fl):
            if kind == 'member':
                out.append(f'    /* {a:#05x} */ {self.tname(b)} {c};')
        out.append('};')
        return '\n'.join(out)

    def fields(self, fl):
        d = self.d
        if fl not in self.types:
            return []
        leaf, q, end = self.types[fl]
        res = []
        while q < end:
            if d[q] >= 0xf0:  # padding byte
                q += 1
                continue
            lf = struct.unpack_from('<H', d, q)[0]
            if lf == 0x0406:  # member: type, attr, offset, name
                t, attr = struct.unpack_from('<HH', d, q + 2)
                val, ns = numeric(d, q + 6)
                name, nl = pstr(d, q + 6 + ns)
                res.append(('member', val, t, name))
                q += 6 + ns + nl
            elif lf == 0x0403:  # enumerate: attr, value, name
                val, ns = numeric(d, q + 4)
                name, nl = pstr(d, q + 4 + ns)
                res.append(('enum', val, 0, name))
                q += 4 + ns + nl
            else:
                self.skipped[f'field {lf:#x}'] += 1
                break
            while q < end and d[q] >= 0xf0:
                q += d[q] & 0x0f
        return res

    def enum_c(self, ti):
        leaf, q, end = self.types[ti]
        cnt, ut, fl, prop = struct.unpack_from('<HHHH', self.d, q)
        name, _ = pstr(self.d, q + 8)
        if prop & 0x80:
            return None
        body = ', '.join(f'{c} = {a}' for k, a, b, c in self.fields(fl))
        return f'enum {name} {{ {body} }};'


SST = {0x120: 'Module', 0x121: 'Types', 0x122: 'Public', 0x123: 'PublicSym', 0x124: 'Symbols', 0x125: 'AlignSym',
       0x126: 'SrcLnSeg', 0x127: 'SrcModule', 0x128: 'Libraries', 0x129: 'GlobalSym', 0x12a: 'GlobalPub',
       0x12b: 'GlobalTypes', 0x12c: 'MPC', 0x12d: 'SegMap', 0x12e: 'SegName', 0x12f: 'PreComp', 0x133: 'FileIndex',
       0x134: 'StaticSym'}


def subsections(cv):
    """[(kind, module, bytes)] in the directory's order"""
    d, b = cv.d, cv.base
    o = b + struct.unpack_from('<I', d, b + 4)[0]
    hdr, ent, n = struct.unpack_from('<HHI', d, o)
    out = []
    for i in range(n):
        kind, imod, lo, cb = struct.unpack_from('<HHII', d, o + hdr + ent * i)
        out.append((kind, imod, d[b + lo:b + lo + cb]))
    return out


def publics(raw):
    """sstGlobalPub: {name: (segment, offset)}"""
    o, end, out = 16, 16 + struct.unpack_from('<I', raw, 4)[0], {}
    while o < end:
        size, rec = struct.unpack_from('<HH', raw, o)
        if rec == 0x203:
            off, seg = struct.unpack_from('<IH', raw, o + 4)
            out[pstr(raw, o + 12)[0]] = (seg, off)
        o += size + 2
    return out


def compare(want_path, built_path):
    want, built = subsections(CV(want_path)), subsections(CV(built_path))
    a, b = {(k, m): x for k, m, x in want}, {(k, m): x for k, m, x in built}
    print(f'{len(a)} and {len(b)} subsections; directory order ' +
          ('the same' if [x[:2] for x in want] == [x[:2] for x in built] else 'differs'))
    bad = 0
    for key in sorted(set(a) | set(b)):
        x, y = a.get(key), b.get(key)
        if x != y:
            bad += 1
            mod = 'all' if key[1] == 0xffff else f'module {key[1]}'
            print(f'  {SST.get(key[0], hex(key[0])):12} {mod:11} {len(x) if x else "none"} and {len(y) if y else "none"} bytes')
            if key[0] == 0x12a and x and y:
                pa, pb = publics(x), publics(y)
                print('      only in the first: ' + ' '.join(sorted(set(pa) - set(pb))))
                print('      only in the second: ' + ' '.join(sorted(set(pb) - set(pa))))
    print(f'{bad} subsections differ')
    return 1 if bad else 0


def main(argv):
    if argv == ['--test']:
        return selftest()
    if len(argv) == 3 and argv[0] == '--compare':
        return compare(argv[1], argv[2])
    if not argv:
        print(__doc__)
        return 2
    cv = CV(argv[0])
    mods = cv.mods
    if '--types' in argv:
        seen = set()
        for ti in sorted(cv.types):
            leaf = cv.types[ti][0]
            c = cv.struct_c(ti) if leaf in (5, 6) else cv.enum_c(ti) if leaf == 7 else None
            if c and c not in seen:
                seen.add(c)
                print(c, '\n')
        return 0
    procs = sorted(cv.procs, key=lambda p: p['va'])
    if '--functions' in argv:
        for p in procs:
            m = mods.get(p['mod'], {})
            print(f"{p['va']:08x}\t{p['size']}\t{m.get('lib') and 'LIB' or m.get('name', '?')}\t{p['name']}")
        return 0
    for imod in sorted(mods):
        m = mods[imod]
        code = sum(s[3] for s in m['segs'] if s[0] == 1)
        print(f"module {imod}: {m['name']}  {m['lib']}  code {code}")
    for p in procs:
        m = mods.get(p['mod'], {})
        if m.get('lib'):
            continue
        print(f"\n{p['va']:08x} {p['size']:5} {m['name']}: {'' if p['global'] else 'static '}{cv.tname(p['type'])}  {p['name']}")
        for kind, a, t, name in p['locals']:
            where = f'[ebp{a:+#x}]' if kind == 'bp' else f'reg{a}' if kind == 'reg' else f'static {a:08x}'
            print(f'    {where:14} {cv.tname(t)} {name}')
    for r in sorted(cv.datas, key=lambda r: r['va']):
        m = mods.get(r['mod'], {}) if r['mod'] is not None else {}
        if not m.get('lib') and not r['name'].startswith(('_', '?')):
            print(f"data {r['va']:08x} {'' if r['global'] else 'static '}{cv.tname(r['type'])} {r['name']}  ({m.get('name', '')})")
    if cv.skipped:
        print('\nskipped:', dict(cv.skipped), file=sys.stderr)
    return 0


def selftest():
    ok = 0
    cases = [(numeric(b'\x05\x00', 0), (5, 2)), (numeric(b'\x02\x80\x34\x12', 0), (0x1234, 4)),
             (numeric(b'\x03\x80\xff\xff\xff\xff', 0), (-1, 6)), (prim_name(0x74), 's32'), (prim_name(0x474), 's32 *'),
             (pstr(b'\x03abcd', 0), ('abc', 4))]
    for got, want in cases:
        ok += got == want
        if got != want:
            print('FAIL', got, want)
    print(f'{ok} of {len(cases)} right')
    return 0 if ok == len(cases) else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
