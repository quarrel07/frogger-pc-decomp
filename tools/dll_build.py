#!/usr/bin/env python3
"""Build a renderer DLL of the game from its own folder (MRGLD16R/, MRD3D/) and compare it with the user's own copy from the disc.

build.py --dll MRGLD16R runs this (it can run alone too: dll_build.py MRGLD16R [--changed] [--out DIR]); check.py --dll MRGLD16R
compares a built DLL again. Like FROGGER.EXE, with the same tools and limits (vctools):
  1. config/dlls/<NAME>_vars.tsv, "c" rows: the starting values of the variables that the C defines (#ifdef GAME_DATA), as
     include files written from the user's DLL (gen/; pointers as names and texts). Then compile each object's .c of
     <the DLL's folder> with the flags of check.py, its own CL_FLAGS line and /DGAME_DATA
  2. the variables that the C does not define yet. "copied" rows are taken from the user's DLL
     (game/disc/DLLS/<NAME>.DLL), and every pointer in them that the DLL's .reloc lists becomes a relocation to the function
     or variable at its target (config/dlls/<NAME>_functions.tsv). They go in front of their owner's object (attach.py),
     as the exe's extracted variables do. "common" rows are COMMON variables of an object of their own (no bytes).
     "rdata" rows (the DirectX SDK's GUIDs, from dxguid.lib) are one .rdata block copied from the user's DLL, linked after
     the objects. "alias" rows are a second name that the C uses for a variable at the same address: the build gives those
     references the first name in the objects (the link cannot alias a COMMON variable). "static" rows are copied rows
     whose name stays inside the owner's object (a static variable of that file: no public name in the DLL)
  3. the resources: copied from the user's DLL as a .res file, as the exe's are
  4. LIB /DEF makes the export object (.exp) from the objects (the native LINK cannot start LIB itself), with the name that
     the user's DLL's export directory has. LINK 4.20 /DLL links the objects in the release's order, the COMMON object, the
     .exp, the .res, LIBC and the import libraries (Direct3D: VC 4.2's DDRAW.LIB, KERNEL32, USER32, GDI32). MRD3D08R links
     with /DEBUG /DEBUGTYPE:CV for its CodeView information, which LINK has CVPACK pack (NB09; the native CVPACK comes
     from tools/native/setup.py). Its inputs then take the names that the user's DLL's CodeView records: the objects, .res
     and .exp at its relative paths, the libraries at its C:\ paths (a folder in the work folder stands for drive C:),
     dxguid.lib made of one member per GUID, the variables that the C does not define named as its publics, and the
     COMMON variables at the end of the last object instead of an object of their own (cv_layout). The time stamps are the user's DLL's, given to LIB and LINK as their clock: copied
  5. compare every byte with the user's DLL: each differing range with its section and the function or variable there
The result is build/dlls/<NAME>.DLL (and .map). Exit status: 0 identical, 1 it differs, 2 nothing was built.
--changed: for a DLL whose source you changed. The same build, but the end says how many functions differ (tools/dllmatch.py)
and where the DLL is, and the exit status is 0 unless something doesn't compile or link.
"""
import argparse
import contextlib
import hashlib
import os
import re
import shutil
import struct
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import attach  # noqa: E402
import changed  # noqa: E402
import check  # noqa: E402
import extract_data  # noqa: E402
import match  # noqa: E402
import vctools  # noqa: E402

VC = 'reference/msvc42/MSDEV/'
DLLS = {
    'MRGLD16R': dict(
        sha1='987ad92bcd358a9008e11983b348fb58baf5d283',
        src='MRGLD16R',
        # the release's order (the code's addresses; LIBC from 0x100069c0)
        objects=['mr_glide_clip', 'mr_gliderender', 'mr_glide', 'mr_glide_dll'],
        exports=['MRGlideSetupRenderer'],
        libs=['KERNEL32.LIB'],      # LIBC comes from the objects' -defaultlib (the import order needs KERNEL32 first)
    ),
    'MRD3D16R': dict(
        sha1='9482a4824d28b31e2b5e6d84c31c14b14cdc350c',
        src='MRD3D',
        objects=['mr_d3d_render2', 'mr_d3d', 'mr_d3d_clip', 'mr_d3d_dll'],     # LIBC from 0x10008550
        exports=['MRD3DSetupRenderer'],
        libs=['DDRAW.LIB', 'KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB'],
    ),
    'MRD3D08R': dict(
        sha1='c252e0684cfa41d319133797b0fe59e06c29cf51',
        src='MRD3D',
        defines=['/DD3D_RAMP'],
        link=['/DEBUG', '/DEBUGTYPE:CV', '/PDB:NONE'],     # its CodeView (NB09) debug info, in the DLL
        cv_names=True,      # the names that info records (objects, .res, .exp, libraries) are the user's DLL's
        objects=['mr_d3d_dll', 'mr_d3d', 'mr_d3d_ramprender', 'mr_d3d_clip'],  # LIBC from 0x10008ee0
        exports=['MRD3DSetupRenderer'],
        libs=['DDRAW.LIB', 'KERNEL32.LIB', 'USER32.LIB', 'GDI32.LIB'],
    ),
}
NEEDED = {
    VC + 'BIN/CL.EXE': '20eb3132e1f8ecea6e7ddc7f602b0ba5b3ac85e8',
    VC + 'BIN/LINK.EXE': 'cfaea7902c8299505f1b17a3e0b36bb34b2a77d7',
    VC + 'BIN/CVTRES.EXE': 'a1f7e44314b3fdccd3668a68467a368d702f8096',
    VC + 'LIB/LIBC.LIB': '03efc5b18a73efe1e05e529f9a5d20809ab3e757',
}


class Failed(Exception):
    pass


def sha1(data):
    return hashlib.sha1(data).hexdigest()


class PE:
    """The parts of a PE file that the build and the comparison need"""

    def __init__(self, raw):
        self.raw = raw
        p = struct.unpack_from('<I', raw, 0x3c)[0]
        self.stamp = struct.unpack_from('<I', raw, p + 8)[0]
        opt, osz, n = p + 24, struct.unpack_from('<H', raw, p + 20)[0], struct.unpack_from('<H', raw, p + 6)[0]
        self.base = struct.unpack_from('<I', raw, opt + 28)[0]
        self.dirs = [struct.unpack_from('<II', raw, opt + 96 + 8 * i) for i in range(16)]
        self.sections = []          # (name, rva, virtual size, file offset, raw size)
        for i in range(n):
            nm, vs, va, rs, ro = struct.unpack_from('<8sIIII', raw, opt + osz + 40 * i)
            self.sections.append((nm.rstrip(b'\0').decode('latin1'), va, vs, ro, rs))
        self.headers = self.sections[0][3] if self.sections else len(raw)

    def off(self, va):
        rva = va - self.base
        for _, sva, vs, ro, rs in self.sections:
            if sva <= rva < sva + max(vs, rs):
                return ro + rva - sva
        raise KeyError(hex(va))

    def u32(self, va):
        return struct.unpack_from('<I', self.raw, self.off(va))[0]

    def bytes(self, va, size):
        o = self.off(va)
        return self.raw[o:o + size]

    def export_name(self):
        """The DLL's name as its export directory spells it"""
        o = self.off(self.base + struct.unpack_from('<I', self.raw, self.off(self.base + self.dirs[0][0]) + 12)[0])
        return self.raw[o:self.raw.index(b'\0', o)].decode('latin1')

    def relocated(self):
        """The addresses of every HIGHLOW place that .reloc lists"""
        rva, size = self.dirs[5]
        out, o, end = set(), self.off(self.base + rva), self.off(self.base + rva) + size
        while o < end:
            page, n = struct.unpack_from('<II', self.raw, o)
            if not n:
                break
            for k in range((n - 8) // 2):
                e = struct.unpack_from('<H', self.raw, o + 8 + 2 * k)[0]
                if e >> 12 == 3:
                    out.add(self.base + page + (e & 0xfff))
            o += n
        return out

    def section_at(self, offset):
        """(section name, its address of this file offset) or ('headers', None)"""
        for nm, va, _, ro, rs in self.sections:
            if ro <= offset < ro + rs:
                return nm, self.base + va + offset - ro
        return ('headers' if offset < self.headers else 'after the sections'), None


def read_tsv(path):
    with open(path) as f:
        lines = [x.rstrip('\n') for x in f if not x.startswith('#') and x.strip()]
    head = lines[0].split('\t')
    return [dict(zip(head, x.split('\t'))) for x in lines[1:]]


def functions(name):
    return {r['name']: int(r['address'], 16) for r in read_tsv(os.path.join(ROOT, 'config/dlls', name + '_functions.tsv'))}


def public_names(objs):
    """{C name: the object's own name for it}, for every function and variable that objects define"""
    out = {}
    for o in objs:
        for s in match.Coff(o).symbols:
            if s['cls'] == 2 and (s['section'] > 0 or s['value']):
                out[re.sub(r'^[_@]|@\d+$', '', s['name'])] = s['name']
    return out


def resources(dll):
    """The resources of the user's DLL as a .RES file (extract_data.py's way for the exe), and their time stamp"""
    rva, size = dll.dirs[2]
    raw = dll.bytes(dll.base + rva, size)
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
                entries.append((tuple(path + [name]), struct.unpack_from('<IIII', raw, to)))
    walk(0, [])
    res = struct.pack('<8I', 0, 32, 0xffff, 0xffff, 0, 0, 0, 0)
    for path, (data_rva, n, _, _) in sorted(entries, key=lambda e: e[1][0]):
        ids = [struct.pack('<HH', 0xffff, v) if isinstance(v, int) else v + b'\0\0' for v in path[:2]]
        h = b''.join(ids)
        h += b'\0' * (-len(h) % 4) + struct.pack('<IHHII', 0, 0x1030, path[2], 0, 0)
        res += struct.pack('<II', n, len(h) + 8) + h + raw[data_rva - rva:][:n] + b'\0' * (-n % 4)
    return res, struct.unpack_from('<I', raw, 4)[0], len(entries)


def copied_vars(dll, rows, names, where):
    """{owner: COFF object} with the "copied" rows, each block's bytes from the user's DLL and its pointers as relocations"""
    places, by_addr = dll.relocated(), {a: n for n, a in where.items()}
    out, count, pointers = {}, 0, 0
    for owner in sorted({r['owner'] for r in rows}):
        mine = sorted((int(r['address'], 16), int(r['size']), r['name']) for r in rows if r['owner'] == owner)
        lo = mine[0][0]
        for (a, n, v), (b, _, _) in zip(mine, mine[1:]):
            if a + n > b:
                raise Failed(f'{v}: it overlaps the next variable')
        data, rel, syms = bytearray(), [], []
        for a, n, v in mine:
            data += bytes(a - lo - len(data))
            if v != '-':                                # '-': bytes whose variable has no known name
                syms.append(('_' + v, a - lo, 1, 2))
            data += dll.bytes(a, n)
            for p in range(a, a + n, 4):
                if p not in places:
                    continue
                target = dll.u32(p)
                if target not in by_addr or by_addr[target] not in names:
                    raise Failed(f'{v}: the pointer at {p:08x} goes to {target:08x}, and no object defines a name there')
                struct.pack_into('<I', data, p - lo, 0)
                rel.append((p - lo, names[by_addr[target]], 6))
                pointers += 1
            count += n
        externs = [(s, 0, 0, 2) for s in sorted({r[1] for r in rel})]
        # .data, 8-byte alignment (as the compiler gives an object's .data with an 8-byte variable)
        out[owner] = extract_data.coff([('.data', bytes(data), 0xc0400040, rel)], [('.data', 0, 1, 3)] + syms + externs)
    return out, count, pointers


def make_static(raw, names):
    """The object with these defined external symbols made static ("static" rows: a copied variable that only its owner's
    C uses, declared extern there; the DLL's debug information has no public for it)"""
    raw = bytearray(raw)
    symptr, nsym = struct.unpack_from('<II', raw, 8)
    strtab, i, left = symptr + 18 * nsym, 0, set(names)
    while i < nsym:
        o = symptr + 18 * i
        if raw[o:o + 4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', raw, o + 4)[0]
            name = raw[so:raw.index(b'\0', so)].decode('latin1')
        else:
            name = raw[o:o + 8].rstrip(b'\0').decode('latin1')
        sec, cls, aux = struct.unpack_from('<h', raw, o + 12)[0], raw[o + 16], raw[o + 17]
        if name in left and cls == 2 and sec > 0:
            raw[o + 16] = 3
            left.discard(name)
        i += 1 + aux
    if left:
        raise Failed(f'static rows that no object defines: {sorted(left)}')
    return bytes(raw)


def c_text(raw):
    """A C string literal for these bytes"""
    out = ''
    for c in raw:
        out += chr(c) if 32 <= c < 127 and chr(c) not in '"\\?' else '\\%03o' % c
    return '"' + out + '"'


def gen_values(dll, rows, funcs, out):
    """Write <address>.h for each "c" row: its 4-byte fields as numbers, or as the name or text that a relocated field points
    to (functions by their names, variables as (void *)&name, texts as literals). Returns the bytes written."""
    os.makedirs(out)
    if vctools.limited_run(['git', '-C', ROOT, 'check-ignore', '-q', os.path.join(out, 'x.h')], timeout=60).returncode:
        raise Failed(f'git does not ignore {out}: values from your DLL never go into git')
    places = dll.relocated()
    named = {a: ('f', n) for n, a in funcs.items()}
    named.update({int(r['address'], 16): ('v', r['name']) for r in rows if r['address'] and r['name'] != '-'})
    total = 0
    for r in [r for r in rows if r['kind'] == 'c']:
        a, n = int(r['address'], 16), int(r['size'])
        if n % 4:
            raise Failed(f'{r["name"]}: only variables of 4-byte fields are written')
        fields = []
        for p in range(a, a + n, 4):
            v = dll.u32(p)
            if p not in places:
                fields.append('%#x' % v if v else '0')
            elif v in named:
                kind, what = named[v]
                fields.append(what if kind == 'f' else f'(void *)&{what}')
            else:
                o = dll.off(v)
                end = dll.raw.index(b'\0', o)
                if not 0 < end - o < 256:
                    raise Failed(f'{r["name"]}: the pointer at {p:08x} goes to {v:08x}, which is no name and no text')
                fields.append(c_text(dll.raw[o:end]))
        with open(os.path.join(out, '%08x.h' % a), 'w') as f:
            f.write(',\n'.join(fields) + '\n')
        total += n
    return total


def rename_symbols(raw, names):
    """The object with its external names changed ({old: new}): the "alias" rows, a second name that the C uses for a variable
    that starts at the same address (the link cannot alias a COMMON variable)"""
    raw = bytearray(raw)
    symptr, nsym = struct.unpack_from('<II', raw, 8)
    strtab = symptr + 18 * nsym
    extra, i, done = b'', 0, 0
    size = struct.unpack_from('<I', raw, strtab)[0]
    while i < nsym:
        o = symptr + 18 * i
        if raw[o:o + 4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', raw, o + 4)[0]
            name = raw[so:raw.index(b'\0', so)].decode('latin1')
        else:
            name = raw[o:o + 8].rstrip(b'\0').decode('latin1')
        if name in names and raw[o + 16] == 2 and struct.unpack_from('<h', raw, o + 12)[0] == 0:
            new = names[name].encode()
            if len(new) <= 8:
                raw[o:o + 8] = new.ljust(8, b'\0')
            else:
                struct.pack_into('<II', raw, o, 0, size + len(extra))
                extra += new + b'\0'
            done += 1
        i += 1 + raw[o + 17]
    struct.pack_into('<I', raw, strtab, size + len(extra))
    return bytes(raw[:strtab + size]) + extra, done


def append_commons(raw, syms):
    """The object with COMMON definitions [(name, size)] added after its own symbols (the indexes that its relocations
    use stay the same), in the order given, as common.obj would have them"""
    raw = bytearray(raw)
    symptr, nsym = struct.unpack_from('<II', raw, 8)
    strtab = symptr + 18 * nsym
    size = struct.unpack_from('<I', raw, strtab)[0]
    strings = bytearray(raw[strtab + 4:strtab + size])
    table = bytearray()
    for name, n in syms:
        b = name.encode()
        if len(b) <= 8:
            head = b.ljust(8, b'\0')
        else:
            head = struct.pack('<II', 0, 4 + len(strings))
            strings += b + b'\0'
        table += head + struct.pack('<IhHBB', n, 0, 0, 2, 0)
    struct.pack_into('<I', raw, 12, nsym + len(syms))
    return bytes(raw[:strtab]) + bytes(table) + struct.pack('<I', 4 + len(strings)) + bytes(strings)


def rdata_object(dll, rows):
    """The "rdata" rows (read-only constants of the SDK's libraries, the GUIDs): one .rdata block copied from the user's DLL"""
    rows = sorted(rows, key=lambda r: int(r['address'], 16))
    lo = int(rows[0]['address'], 16)
    hi = max(int(r['address'], 16) + int(r['size']) for r in rows)
    syms = [('_' + r['name'], int(r['address'], 16) - lo, 1, 2) for r in rows]
    return extract_data.coff([('.rdata', dll.bytes(lo, hi - lo), 0x40400040, [])], [('.rdata', 0, 1, 3)] + syms)


def cv_names(raw):
    """The user's DLL's CodeView (NB09): its libraries (sstLibraries) and modules (sstModule: library index, name, the
    .rdata offsets of its contributions)"""
    pe = struct.unpack_from('<I', raw, 0x3c)[0]
    opt = pe + 24
    rva, size = struct.unpack_from('<II', raw, opt + 96 + 6 * 8)
    sh = opt + struct.unpack_from('<H', raw, pe + 20)[0]
    off = None
    for i in range(struct.unpack_from('<H', raw, pe + 6)[0]):
        vs, va, rs, rp = struct.unpack_from('<IIII', raw, sh + 40 * i + 8)
        if va <= rva < va + max(vs, rs):
            off = rp + rva - va
    base = [struct.unpack_from('<I', raw, off + 28 * k + 24)[0] for k in range(size // 28)
            if struct.unpack_from('<I', raw, off + 28 * k + 12)[0] == 2][0]
    if raw[base:base + 4] != b'NB09':
        raise Failed('the user\'s DLL has no NB09 CodeView information')
    d = base + struct.unpack_from('<I', raw, base + 4)[0]
    hdr, ent, n = struct.unpack_from('<HHI', raw, d)
    libs, mods, pubs = [], [], {}
    for i in range(n):
        kind, imod, lo, cb = struct.unpack_from('<HHII', raw, d + hdr + ent * i)
        v = raw[base + lo:base + lo + cb]
        if kind == 0x12a:       # sstGlobalPub: S_PUB32 records (segment, offset, name)
            o, end = 16, 16 + struct.unpack_from('<I', v, 4)[0]
            while o < end:
                size, rec = struct.unpack_from('<HH', v, o)
                if rec == 0x203:
                    off, seg = struct.unpack_from('<IH', v, o + 4)
                    pubs[(seg, off)] = v[o + 13:o + 13 + v[o + 12]].decode('latin1')
                o += size + 2
        elif kind == 0x128:
            o = 0
            while o < len(v):
                libs.append(v[o + 1:o + 1 + v[o]].decode('latin1'))
                o += 1 + v[o]
        elif kind == 0x120:
            ilib, nseg = struct.unpack_from('<HH', v, 2)
            segs = [struct.unpack_from('<HHII', v, 8 + 12 * k) for k in range(nseg)]
            k = 8 + 12 * nseg
            mods.append((ilib, v[k + 1:k + 1 + v[k]].decode('latin1'), [(sg, o) for sg, _, o, _ in segs]))
    return libs, mods, pubs


def cv_rows(dll, raw, rows):
    """The variables that the C does not define (copied, common and rdata rows) get the names that the user's DLL's
    publics give at their addresses; the C's own name becomes an alias row (its references take the new name)"""
    pubs = cv_names(raw)[2]
    at = {}
    for (seg, off), pub in pubs.items():
        if 0 < seg <= len(dll.sections) and pub.startswith('_') and '@' not in pub:
            at[dll.base + dll.sections[seg - 1][1] + off] = pub[1:]
    out, n = [], 0
    for r in rows:
        new = at.get(int(r['address'], 16)) if r['kind'] in ('copied', 'common', 'rdata') else None
        if new and new != r['name']:
            out.append(dict(r, name=new))
            if r['name'] != '-':        # a row without a name had no references
                out.append(dict(r, name=r['name'], kind='alias', size='0'))
            n += 1
        else:
            out.append(r)
    return out, n


def sdk_import_lib(data):
    """VC 4.2's own import library as the DirectX SDK's looks to LINK: the SDK's members carry no debug symbols, so each
    member's .debug$S section is marked to be left out (same size, same offsets)"""
    out = bytearray(data)
    o = 8
    while o + 60 <= len(out):
        size = int(out[o + 48:o + 58].decode().strip())
        m = o + 60
        if out[o:o + 16].strip() not in (b'/', b'//') and struct.unpack_from('<H', out, m)[0] == 0x14c:
            nsec, opt = struct.unpack_from('<H', out, m + 2)[0], struct.unpack_from('<H', out, m + 16)[0]
            for k in range(nsec):
                h = m + 20 + opt + 40 * k
                if out[h:h + 8] == b'.debug$S':
                    out[h:h + 8] = b'.nodebug'
                    struct.pack_into('<I', out, h + 36, struct.unpack_from('<I', out, h + 36)[0] | 0x800)
        o = m + size + (size & 1)
    return bytes(out)


def cv_layout(name, cfg, dll, raw, rows, work):
    """Lay out the inputs as the user's DLL's CodeView names them: the objects, .res and .exp at its relative paths, the
    libraries under a folder that stands for drive C: (links to VC 4.2's own; for the SDK's ddraw.lib, VC 4.2's DDRAW.LIB
    without its debug symbols), and
    dxguid.lib made of one object per GUID named as the user's DLL's modules (the GUIDs copied from it, as rdata rows).
    -> (objects, .res, .exp, libraries) as LINK must be given them, and the extra environment"""
    libs, mods, _ = cv_names(raw)
    own = {m[1].replace('/', '\\').split('\\')[-1].lower(): m[1] for m in mods if m[0] == 0}
    def place(src, rec):
        dst = os.path.join(work, *rec.replace('\\', '/').split('/'))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copy(src, dst)
        return rec
    objs = [place(os.path.join(work, o + '.obj'), own[o.lower() + '.obj']) for o in cfg['objects']]
    res = place(os.path.join(work, name + '.res'), [v for k, v in own.items() if k.endswith('.res')][0])
    exp = [v for k, v in own.items() if k.endswith('.exp')][0]
    drive = os.path.join(work, 'drive_c')
    vclib = os.path.join(ROOT, VC, 'LIB')
    have = {f.lower(): f for f in os.listdir(vclib)}
    guid_lib = None
    for lib in libs[1:]:
        if not lib.lower().startswith('c:\\'):
            raise Failed(f'{lib}: not on drive C:')
        dst = os.path.join(drive, *lib[3:].split('\\'))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        base = lib.split('\\')[-1].lower()
        if base == 'dxguid.lib':
            guid_lib = (lib, dst)
        elif base in have and lib.lower().startswith('c:\\dxsdk\\'):
            with open(os.path.join(vclib, have[base]), 'rb') as f:
                data = f.read()
            with open(dst, 'wb') as f:
                f.write(sdk_import_lib(data))
        elif base in have and os.name == 'nt':
            shutil.copy(os.path.join(vclib, have[base]), dst)     # links need extra rights on Windows
        elif base in have:
            os.symlink(os.path.join(vclib, have[base]), dst)
        else:
            raise Failed(f'{lib}: VC 4.2 has no {base}')
    if guid_lib:
        gl = libs.index(guid_lib[0])
        at = {int(r['address'], 16) - dll.base: r for r in rows if r['kind'] == 'rdata'}
        rdata = [s for s in dll.sections if s[0] == '.rdata'][0][1]
        members = []
        for ilib, mname, segs in reversed(mods):       # the order the link took them, so LIB lists them the same way
            if ilib != gl:
                continue
            r = at[rdata + segs[0][1]]
            with open(os.path.join(os.path.dirname(guid_lib[1]), mname), 'wb') as f:
                f.write(rdata_object(dll, [r]))
            members.append(mname)
        code, text = run('linknative.sh', ['LIB.EXE', '/NOLOGO', '/MACHINE:IX86', '/OUT:dxguid.lib', *members],
                         os.path.dirname(guid_lib[1]))
        if code:
            raise Failed(f'LIB could not make dxguid.lib:\n{text}')
    os.makedirs(os.path.join(drive, 'WINDOWS', 'TEMP'))     # CVTRES's object for the .res is named there
    env = {'LINKNATIVE_DRIVE_C': drive, 'LINKNATIVE_TMP': 'C:\\WINDOWS\\TEMP', 'LINKNATIVE_LIB': 'C:\\' + '\\'.join(libs[-1].split('\\')[1:-1])}
    return objs, res, exp, [x for x in libs[1:] if x.split('\\')[-1].lower() not in ('libc.lib', 'oldnames.lib')], env


def common_object(rows):
    return extract_data.coff([], [('_' + r['name'], int(r['size']), 0, 2) for r in reversed(rows)])


def compare(built, want, map_path=None):
    """The differing ranges, one line each: file offsets, section, address, and the names there (from the map)"""
    got, orig = PE(built), PE(want)
    publics = []
    if map_path and os.path.exists(map_path):
        with open(map_path, encoding='latin1') as f:
            for line in f:
                m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(\S+)?', line)
                if m:
                    publics.append((int(m.group(2), 16), m.group(1), m.group(4) or ''))
    publics.sort()
    import bisect
    keys = [p[0] for p in publics]

    def name_at(va):
        i = bisect.bisect_right(keys, va) - 1
        if i < 0:
            return ''
        a, n, obj = publics[i]
        return f'{n}+{va - a:#x}' + (f' ({obj})' if obj else '')
    ranges, i, n = [], 0, max(len(built), len(want))
    while i < n:
        if i < len(built) and i < len(want) and built[i] == want[i]:
            i += 1
            continue
        j = i
        while j < n and not (j < len(built) and j < len(want) and built[j] == want[j]):
            j += 1
        # join ranges that are close together in the same section
        if ranges and i - ranges[-1][1] <= 8 and got.section_at(i)[0] == got.section_at(ranges[-1][0])[0]:
            ranges[-1][1] = j
        else:
            ranges.append([i, j])
        i = j
    lines = []
    for lo, hi in ranges:
        sec, va = got.section_at(lo)
        where = f'{sec} {va:08x}' if va is not None else sec
        named = name_at(va) if va is not None and sec in ('.text', '.data', '.rdata') else ''
        lines.append(f'{lo:06x}-{hi:06x} {hi - lo:5} bytes  {where:16} {named}')
    return lines, sum(1 for a, b in zip(built, want) if a != b) + abs(len(built) - len(want))


def run(tool, args, cwd, env=None):
    """One tool. On the microsoft route LINKNATIVE_TMP and LINKNATIVE_LIB become TMP, TEMP and LIB, as linknative.sh does"""
    if vctools.route() == 'native':
        r = vctools.run(tool, args, cwd, env=env, nice=True)
    else:
        argv, e = vctools.command(tool, args, env, nice=True)
        env = env or {}
        if env.get('LINKNATIVE_TMP'):
            t = e['TMP'] = e['TEMP'] = env['LINKNATIVE_TMP']
            if os.name != 'nt' and args[0].upper() == 'LINK.EXE':
                # Wine gives its first program the prefix's TMP and TEMP, not these: cmd sets them for LINK (and so CVTRES)
                i = argv.index(vctools.wine()[0]) + 1
                argv = argv[:i] + ['cmd', '/c', 'set', f'TMP={t}&&', 'set', f'TEMP={t}&&'] + argv[i:]
        if env.get('LINKNATIVE_LIB'):
            e['LIB'] = env['LINKNATIVE_LIB']
        r = vctools.limited_run(argv, cwd=cwd, env=e, timeout=vctools.TIMEOUT, stopped=124)
    return r.returncode, (r.stdout + r.stderr).strip()


MARK = 'frogger-decomp-dll_build.txt'       # in a folder that real_drive_c copied to C:\ (Windows)


@contextlib.contextmanager
def real_drive_c(env):
    """The microsoft route has no folder that stands for drive C:, so for the length of the link the folders of
    LINKNATIVE_DRIVE_C are put on the real drive C: and removed afterwards, also when the link fails. Under Wine: links
    in the prefix's drive_c. On Windows: copies in C:\ (with MARK in them). A folder that is already there is never
    touched (C:\WINDOWS only has to have TEMP); a leftover of an earlier run that was killed is recognized and removed."""
    drive = (env or {}).get('LINKNATIVE_DRIVE_C')
    if not drive or vctools.route() == 'native':
        yield
        return
    if os.name == 'nt':
        c = 'C:\\'
    else:
        prefix = vctools.wine()[1]
        if not prefix:
            raise Failed('the microsoft route needs a Wine prefix (WINEPREFIX or CX_BOTTLE) to put the libraries on drive C:')
        c = os.path.join(prefix, 'drive_c')
    drive = os.path.abspath(drive)
    ours = lambda p: (os.path.islink(p) and os.path.basename(os.path.dirname(os.readlink(p))) == 'drive_c') or \
        (os.name == 'nt' and os.path.isfile(os.path.join(p, MARK)))
    made = []
    try:
        for top in sorted(os.listdir(drive)):
            there = {f.lower(): f for f in os.listdir(c)}.get(top.lower())
            if there and ours(os.path.join(c, there)):
                remove = os.path.join(c, there)
                os.unlink(remove) if os.path.islink(remove) else shutil.rmtree(remove)
                there = None
            if there and top.lower() == 'windows':
                if not os.path.isdir(os.path.join(c, there, 'temp')) and not os.path.isdir(os.path.join(c, there, 'TEMP')):
                    raise Failed(f'{os.path.join(c, there)} has no TEMP folder')
                continue
            if there:
                raise Failed(f'{os.path.join(c, there)} is already there; the link needs that name on drive C: for '
                             'the paths its debug information records. Move it away and build again')
            dst = os.path.join(c, top)
            made.append(dst)
            if os.name == 'nt':
                shutil.copytree(drive + os.sep + top, dst)
                with open(os.path.join(dst, MARK), 'w') as f:
                    f.write('Made by tools/dll_build.py for one link; it removes this folder afterwards.\n')
            else:
                os.symlink(os.path.join(drive, top), dst)
        yield
    finally:
        for dst in reversed(made):
            if os.path.islink(dst):
                os.unlink(dst)
            elif os.path.isdir(dst):
                shutil.rmtree(dst)


def build(name, out, say=print, is_changed=False):
    """-> exit status, as the docstring says"""
    cfg = DLLS[name]
    t0 = time.time()

    def step(what):
        say(f'{time.time() - t0:6.1f} s  {what}')
    disc = os.path.join(ROOT, 'game/disc/DLLS', name + '.DLL')
    bad = [f'  {p}: not there' for p in NEEDED if not os.path.exists(os.path.join(ROOT, p))]
    bad += [f'  {p}: not the right one' for p, h in NEEDED.items() if os.path.exists(os.path.join(ROOT, p))
            and vctools.sha1(os.path.join(ROOT, p)) != h]
    if not os.path.exists(disc):
        bad.append(f'  game/disc/DLLS/{name}.DLL: not there. Copy your whole disc to game/disc')
    elif vctools.sha1(disc) != cfg['sha1']:
        bad.append(f'  game/disc/DLLS/{name}.DLL: SHA-1 {vctools.sha1(disc)}, it must be {cfg["sha1"]}')
    bad += ['  ' + x for x in vctools.route_problems(vctools.route())]
    if bad:
        raise Failed('These inputs are missing or not the right ones:\n' + '\n'.join(bad))
    with open(disc, 'rb') as f:
        want = f.read()
    dll = PE(want)
    work = os.path.join(out, name)
    if os.path.exists(work):
        if not os.path.exists(os.path.join(work, '.made_by_build')):
            raise Failed(f'{work} was not made by build.py, so it is left alone')
        shutil.rmtree(work)
    os.makedirs(work)
    open(os.path.join(work, '.made_by_build'), 'w').close()
    if vctools.limited_run(['git', '-C', ROOT, 'check-ignore', '-q', os.path.join(work, 'x')], timeout=60).returncode:
        raise Failed(f'git does not ignore {work}')
    # 1. the values of the variables that the C defines, from the user's DLL; then compile
    rows = read_tsv(os.path.join(ROOT, 'config/dlls', name + '_vars.tsv'))
    if cfg.get('cv_names'):
        rows, n = cv_rows(dll, want, rows)
        step(f'{n} variables that the C does not define given the names of your DLL\'s debug information')
    gen = os.path.join(work, 'gen')
    values = gen_values(dll, rows, functions(name), gen)
    step(f'values written for {len([r for r in rows if r["kind"] == "c"])} variables that the C defines: {values} bytes')
    inc = '/I' + vctools.winpath(os.path.join(ROOT, cfg['src']))
    objs = []
    for o in cfg['objects']:
        src = os.path.join(ROOT, cfg['src'], o + '.c')
        obj = os.path.join(work, o + '.obj')
        code, text = run('vcnative.sh', ['CL.EXE', *check.FLAGS, *check.file_flags(src), *cfg.get('defines', []), '/DGAME_DATA', inc, '/I' + vctools.winpath(gen),
                                          '/Fo' + vctools.winpath(obj), vctools.winpath(src)], work)
        if code or not os.path.exists(obj):
            raise Failed(f'{os.path.relpath(src, ROOT)} does not compile:\n{text}')
        objs.append(obj)
    step(f'compiled {len(objs)} files')
    # 2. the variables the C does not define yet
    names = public_names(objs)
    where = functions(name)
    for r in rows:      # the variables that the link defines from the rows below: pointers in copied blocks may go to them
        if r['kind'] in ('common', 'rdata') and r['name'] != '-':
            names.setdefault(r['name'], '_' + r['name'])
            where.setdefault(r['name'], int(r['address'], 16))
    blocks, copied, pointers = copied_vars(dll, [r for r in rows if r['kind'] in ('copied', 'static')], names, where)
    for owner, raw in blocks.items():
        path = os.path.join(work, owner + '.obj')
        with open(path, 'rb') as f:
            merged = attach.attach(f.read(), raw)
        merged = make_static(merged, {'_' + r['name'] for r in rows if r['kind'] == 'static' and r['owner'] == owner})
        with open(path, 'wb') as f:
            f.write(merged)
    common = [r for r in rows if r['kind'] == 'common']
    with open(os.path.join(work, 'common.obj'), 'wb') as f:
        f.write(common_object(common))
    extra = []
    if any(r['kind'] == 'rdata' for r in rows):
        with open(os.path.join(work, 'rdata.obj'), 'wb') as f:
            f.write(rdata_object(dll, [r for r in rows if r['kind'] == 'rdata']))
        extra.append('rdata.obj')
    at, renamed = {}, {}
    for r in rows:
        if r['kind'] in ('c', 'copied', 'static', 'common', 'rdata') and r['name'] != '-' and int(r['size']):
            at.setdefault(int(r['address'], 16), r['name'])
    for r in [r for r in rows if r['kind'] == 'alias']:
        if int(r['address'], 16) not in at:
            raise Failed(f'{r["name"]}: no variable starts at {r["address"]}')
        renamed['_' + r['name']] = '_' + at[int(r['address'], 16)]
    if renamed:
        n = 0
        for o in objs:
            with open(o, 'rb') as f:
                new, k = rename_symbols(f.read(), renamed)
            with open(o, 'wb') as f:
                f.write(new)
            n += k
        step(f'{n} references to {len(renamed)} second names of variables given the first name (alias rows)')
    if cfg.get('cv_names'):     # common.obj's symbols at the end of the last object instead: no module of its own
        last = os.path.join(work, cfg['objects'][-1] + '.obj')
        with open(last, 'rb') as f:
            new = append_commons(f.read(), [('_' + r['name'], int(r['size'])) for r in reversed(common)])
        with open(last, 'wb') as f:
            f.write(new)
    step(f'variables copied from your DLL: {copied} bytes, {pointers} of them pointers made relocations; '
         f'{len(common)} COMMON variables')
    # 3. resources
    res, res_stamp, nres = resources(dll)
    with open(os.path.join(work, name + '.res'), 'wb') as f:
        f.write(res)
    # 4. export object and link. The name in the export directory is the user's DLL's (its own spelling), and so are the
    #    time stamps of the export object, the link and the resources
    env = {'LINKNATIVE_TIME': hex(dll.stamp), 'LINKNATIVE_RESTIME': hex(res_stamp)}
    export_name = dll.export_name()
    with open(os.path.join(work, name + '.def'), 'w') as f:
        f.write(f'LIBRARY "{export_name}"\nEXPORTS\n' + ''.join(f'\t{e}\n' for e in cfg['exports']))
    objs, res_in, exp, libs = [o + '.obj' for o in cfg['objects']], name + '.res', name + '.exp', cfg['libs']
    if cfg.get('cv_names'):
        objs, res_in, exp, libs, more = cv_layout(name, cfg, dll, want, rows, work)
        env.update(more)
        extra = [x for x in extra if x != 'rdata.obj']      # the GUIDs come from dxguid.lib, as in the user's DLL
    with real_drive_c(env):         # its LIB path is on drive C: too
        code, text = run('linknative.sh', ['LIB.EXE', '/NOLOGO', '/MACHINE:IX86', f'/DEF:{name}.def', f'/OUT:{exp[:-4]}.lib',
                                             *[o + '.obj' for o in cfg['objects']]], work, env=env)
    if code or not os.path.exists(os.path.join(work, *exp.replace(chr(92), '/').split('/'))):
        raise Failed(f'LIB could not make {exp}:\n{text}')
    q = lambda x: f'"{x}"' if ' ' in x else x
    rsp = ['/NOLOGO', '/DLL', '/INCREMENTAL:NO', '/MACHINE:IX86', f'/OUT:{name}.DLL', f'/MAP:{name}.map', *cfg.get('link', []),
           *map(q, objs), *extra, *(['common.obj'] if not cfg.get('cv_names') else []), *map(q, [res_in, exp]), *libs]
    with open(os.path.join(work, 'link.rsp'), 'w') as f:
        f.write('\n'.join(rsp) + '\n')
    with real_drive_c(env):
        code, text = run('linknative.sh', ['LINK.EXE', '@link.rsp'], work, env=env)
    with open(os.path.join(work, 'link.txt'), 'w') as f:
        f.write(text + '\n')
    step(f'LINK: exit status {code}')
    if text:
        say('\n'.join(text.splitlines()[:30]))
    built = os.path.join(work, name + '.DLL')
    cvpack = 'LNK4027' in text and not re.search(r'error LNK|fatal error', text)
    if cvpack and os.path.exists(built):
        # LINK starts CVPACK.EXE to pack the CodeView information (NB05 to NB09); without a native CVPACK (a build made
        # before setup.py had it: setup.py --add cvpack) the debug information stays unpacked and differs.
        say('LINK could not start CVPACK: the CodeView information after the sections is left unpacked (NB05). '
            'Run: python3 tools/native/setup.py --add cvpack')
        code = 0
    if code or not os.path.exists(built):
        raise Failed('The link failed, so there is no DLL to compare.')
    for ext in ('.DLL', '.map'):
        shutil.copy(os.path.join(work, name + ext), os.path.join(out, name + ext))
    # every COMMON variable where the table (and the disc DLL's code) has it
    placed = {}
    with open(os.path.join(work, name + '.map'), encoding='latin1') as f:
        for line in f:
            m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+_(\S+)\s+([0-9a-f]{8})\s+<common>', line)
            if m:
                placed[m.group(1)] = int(m.group(2), 16)
    wrong = [r['name'] for r in common if placed.get(r['name']) != int(r['address'], 16)]
    say(f'COMMON variables at the addresses of config/dlls/{name}_vars.tsv: {len(common) - len(wrong)} of {len(common)}'
        + (' (not: ' + ', '.join(wrong) + ')' if wrong else ''))
    say(f'\nCopied from your DLL, not from the C:\n  {values:7} bytes  starting values of variables that the C defines (gen/)'
        f'\n  {copied:7} bytes  variables with starting values, as an object in front of their owner\'s ({pointers} pointers '
        f'in them made relocations)\n  {len(res):7} bytes  resources as a .res file ({nres} resource{"s" * (nres != 1)})\n'
        f'        1 text   the DLL\'s name in its export directory ({export_name})\n'
        '        2 values the time stamps of the link (and of the export object) and of the resources, given to LIB, LINK and '
        'CVTRES as their clock')
    result = os.path.join(out, name + '.DLL')
    with open(result, 'rb') as f:
        same = f.read() == want
    r = vctools.limited_run([sys.executable, os.path.join(ROOT, 'tools/dllmatch.py'), name,
                             *[os.path.join(work, o + '.obj') for o in cfg['objects']]], timeout=600)
    found = changed.functions('dllmatch.py', r.stdout)
    if is_changed:
        if not found:
            raise Failed(f'tools/dllmatch.py could not compare the functions (the DLL is there: {result}):\n{r.stdout[-2000:]}{r.stderr[-2000:]}')
        say(changed.finished(result, found, same))
        return 0
    if not same:
        say('\n' + changed.refused(found[0] if found else [], f'tools/build.py --dll {name}'))
    return report(name, result, say)


def report(name, path, say=print):
    disc = os.path.join(ROOT, 'game/disc/DLLS', name + '.DLL')
    with open(path, 'rb') as f:
        got = f.read()
    with open(disc, 'rb') as f:
        want = f.read()
    say(f'\noriginal  {sha1(want)}  {len(want)} bytes\nbuilt     {sha1(got)}  {len(got)} bytes')
    if got == want:
        say(f'\n{name}.DLL matches the original byte for byte')
        return 0
    lines, n = compare(got, want, path[:-4] + '.map')
    say(f'\nThe differing ranges (file offsets, section and address in the built DLL, the name there in its map):')
    say('\n'.join(lines))
    say(f"\n{name}.DLL doesn't match the original: {n} bytes differ, in {len(lines)} range{'s' * (len(lines) != 1)}")
    return 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('name', choices=sorted(DLLS))
    ap.add_argument('--out', default=os.path.join(ROOT, 'build/dlls'))
    ap.add_argument('--changed', action='store_true')
    a = ap.parse_args(argv)
    try:
        return build(a.name, os.path.abspath(a.out), lambda s: print(s, flush=True), a.changed)
    except (Failed, vctools.Refused) as e:
        print(f'{e}\n\n{a.name}.DLL was not built.', flush=True)
        return 2


if __name__ == '__main__':
    vctools.utf8_again()
    sys.exit(main())
