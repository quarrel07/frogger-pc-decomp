#!/usr/bin/env python3
"""Put the sections of one COFF object in front of another object's, so that LINK sees one object.

attach(code, extra) -> bytes. build.py uses it for variables that the C source does not define yet (none today): LINK places an
object's variables before its string literals, and it takes a library member as a whole, so the extracted variables
must be in the same object as the code that goes with them. The extra object's symbols come first in the symbol table,
because LINK orders COMMON variables by it. Nothing else of either object changes.
Usage: attach.py <code.obj> <extra.obj> <out.obj>
"""
import struct
import sys


def parse(b):
    _, nsec, stamp, symptr, nsym, opt, flags = struct.unpack_from('<HHIIIHH', b, 0)
    secs = []
    for i in range(nsec):
        o = 20 + opt + 40 * i
        name, vs, va, size, raw, rel, _, nrel, _, fl = struct.unpack_from('<8sIIIIIIHHI', b, o)
        data = b[raw:raw + size] if raw else None
        secs.append([name, size, data, [struct.unpack_from('<IIH', b, rel + 10 * k) for k in range(nrel)], fl])
    strtab = symptr + 18 * nsym
    syms = [b[symptr + 18 * i:symptr + 18 * (i + 1)] for i in range(nsym)]
    return secs, syms, b[strtab:] if len(b) > strtab else b'\4\0\0\0', stamp


def name_of(rec, strings):
    if rec[:4] == b'\0\0\0\0':
        o = struct.unpack_from('<I', rec, 4)[0]
        return strings[o:strings.index(b'\0', o)].decode('latin1')
    return rec[:8].rstrip(b'\0').decode('latin1')


def attach(code, extra):
    csecs, csyms, cstr, stamp = parse(code)
    esecs, esyms, estr, _ = parse(extra)
    n = len(esecs)
    ext, i = {}, 0                              # the code's external symbols
    while i < len(csyms):
        value, sec, _, cls, aux = struct.unpack_from('<IhHBB', csyms[i], 8)
        if cls == 2:
            ext[name_of(csyms[i], cstr)] = sec or value     # a COMMON variable is a definition too, and keeps its place
        i += 1 + aux
    out, strings, index = [], bytearray(cstr), {}
    for rec in esyms:                           # the extra object's symbols come first (COMMON depends on the order)
        name = name_of(rec, estr)
        value, sec, typ, cls, aux = struct.unpack_from('<IhHBB', rec, 8)
        if aux:
            raise SystemExit('attach: the extra object has auxiliary records')
        if ext.get(name):                       # the code defines it, so the extra object can only refer to it
            if sec or value:
                raise SystemExit(f'attach: {name} is defined in both objects')
            continue
        index[name] = len(out)
        raw = name.encode('latin1')
        if len(raw) <= 8:
            field = raw.ljust(8, b'\0')
        else:
            field = struct.pack('<II', 0, len(strings))
            strings += raw + b'\0'
        out.append(field + struct.pack('<IhHBB', value, sec, typ, cls, 0))
    moved, i = {}, 0                            # the code's symbols: every section number moves up by n
    while i < len(csyms):
        rec = bytearray(csyms[i])
        sec, _, cls, aux = struct.unpack_from('<hHBB', rec, 12)
        name = name_of(rec, cstr)
        if cls == 2 and name in index and not sec and not aux:
            if struct.unpack_from('<I', rec, 8)[0]:
                raise SystemExit(f'attach: {name} is COMMON in the code object and is also in the other one')
            moved[i] = index[name]
            i += 1
            continue
        moved[i] = len(out)
        if sec > 0:
            struct.pack_into('<h', rec, 12, sec + n)
        out.append(rec)
        if cls == 2:
            index.setdefault(name, moved[i])
        for k in range(aux):
            a = bytearray(csyms[i + 1 + k])
            if cls == 3 and sec > 0 and k == 0:         # a section's own record: the section a COMDAT goes with
                other = struct.unpack_from('<H', a, 12)[0]
                if other:
                    struct.pack_into('<H', a, 12, other + n)
            out.append(a)
        i += 1 + aux
    struct.pack_into('<I', strings, 0, len(strings))
    for s in esecs:
        s[3] = [(off, index[name_of(esyms[sym], estr)], typ) for off, sym, typ in s[3]]
    for s in csecs:
        s[3] = [(off, moved[sym], typ) for off, sym, typ in s[3]]
    secs = esecs + csecs
    pos, hdr, body = 20 + 40 * len(secs), b'', b''
    for name, size, data, rel, fl in secs:
        rawptr = pos + len(body) if data else 0
        body += data or b''
        relptr = pos + len(body) if rel else 0
        body += b''.join(struct.pack('<IIH', *r) for r in rel)
        hdr += struct.pack('<8sIIIIIIHHI', name, 0, 0, size, rawptr, relptr, 0, len(rel), 0, fl)
    head = struct.pack('<HHIIIHH', 0x14c, len(secs), stamp, pos + len(body), len(out), 0, 0)
    return head + hdr + body + b''.join(map(bytes, out)) + bytes(strings)


def rename(b, names):
    """The same object with some symbols called something else (names: {old: new}). Only for stand-ins."""
    _, _, _, symptr, nsym, _, _ = struct.unpack_from('<HHIIIHH', b, 0)
    end = symptr + 18 * nsym
    out, strings, i = bytearray(b[:end]), bytearray(b[end:] or b'\4\0\0\0'), 0
    while i < nsym:
        rec = b[symptr + 18 * i:symptr + 18 * (i + 1)]
        new = names.get(name_of(rec, b[end:]))
        if new:
            raw = new.encode()
            field = raw.ljust(8, b'\0') if len(raw) <= 8 else struct.pack('<II', 0, len(strings))
            if len(raw) > 8:
                strings += raw + b'\0'
            out[symptr + 18 * i:symptr + 18 * i + 8] = field
        i += 1 + rec[17]
    struct.pack_into('<I', strings, 0, len(strings))
    return bytes(out + strings)


if __name__ == '__main__':
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    result = attach(open(sys.argv[1], 'rb').read(), open(sys.argv[2], 'rb').read())
    with open(sys.argv[3], 'wb') as f:
        f.write(result)
