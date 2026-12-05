"""Checks what a compiled function's relocated fields point at, against FROGGER.EXE.

The byte comparison masks the four bytes of every address the linker fills in; this checks each of them:
- a function must have a name the linker would find: the name of a function marked in src/game (and then that
  address), a C runtime function found by tools/libmatch.py under its exact name (_exit and __exit are two
  functions), or the import a `jmp [import]` stub goes to. A name that ends in an address proves nothing;
- a Win32 import (__imp__PostMessageA@16) must be that import. An import by number is named by the export table
  of the DLL on the game's disc;
- outside data must have a name ending in its address (g_4991c8) or a data name from config/symbols.tsv; the two
  must not disagree, and the address must be in the exe's data. In .text, only a name that ends in its address is
  taken, and only where the exe itself shows that a table starts there (textdata.py);
- outside data whose name a library of the link line has must be where that library's own data is in the exe
  (libdata.py), whatever any list says;
- a label in the function's own code (switch tables) must be the same place;
- data the object defines itself (strings, floating-point constants, tables) must have the same bytes there.
check() returns (verified, problems, unchecked) for one function; an unchecked field is not a match either.
places() compares WHERE the addresses are with the exe's own .reloc table: a number where the original has an
address, and an address where the original has a number, have the same bytes but are not the same code.
"""
import glob
import os
import re
import struct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x400000
EXE = os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE')
LIB_START = 0x465f50        # the C runtime; the same bytes before it are the game's own functions (or chance)
MARKER = re.compile(r'/\*\s*FUNCTION\s+0x([0-9a-fA-F]{8})\s*\*/\s*\n([^\n{;]*?)\b(?!__declspec\b)(\w+)\s*\(')


class Exe:
    def __init__(self, path):
        b = self.b = open(path, 'rb').read()
        pe = struct.unpack_from('<I', b, 0x3c)[0]
        ns = struct.unpack_from('<H', b, pe + 6)[0]
        oh = struct.unpack_from('<H', b, pe + 20)[0]
        self.secs = [struct.unpack_from('<8sIIII', b, pe + 24 + oh + 40 * i)[1:5] for i in range(ns)]
        # .reloc: every place in the exe that holds an absolute address
        self.fixups = set()
        rva, size = struct.unpack_from('<II', b, pe + 24 + 136)
        o = self.off(BASE + rva) if rva else 0
        end = o + size
        while rva and o < end:
            page, block = struct.unpack_from('<II', b, o)
            if not block:
                break
            for w in struct.unpack_from(f'<{(block - 8) // 2}H', b, o + 8):
                if w >> 12 == 3:
                    self.fixups.add(BASE + page + (w & 0xfff))
                elif w >> 12:
                    raise SystemExit(f'.reloc entry of type {w >> 12}: not known')
            o += block
        if not self.fixups:
            raise SystemExit('no .reloc table read from the exe')
        # import directory: IAT slot address -> function name
        self.imports, self.import_dll = {}, {}
        imp_rva = struct.unpack_from('<I', b, pe + 24 + 104)[0]
        d = imp_rva
        while imp_rva:
            ilt, _, _, nm, iat = struct.unpack_from('<IIIII', b, self.off(BASE + d))
            if not iat:
                break
            o = self.off(BASE + nm)
            dll = b[o:b.index(b'\0', o)].decode('latin1')
            k = 0
            while True:
                e = struct.unpack_from('<I', b, self.off(BASE + (ilt or iat) + 4 * k))[0]
                if not e:
                    break
                self.import_dll[BASE + iat + 4 * k] = dll
                if e & 0x80000000:
                    # imported by number: the DLL's own export table says which function that is
                    self.imports[BASE + iat + 4 * k] = (exports(dll).get(e & 0xffff)
                                                        or f'#ordinal {e & 0xffff}')
                else:
                    o = self.off(BASE + e + 2)
                    self.imports[BASE + iat + 4 * k] = b[o:b.index(b'\0', o)].decode('latin1')
                k += 1
            d += 20

    def off(self, va):
        for vsize, vaddr, rsize, rptr in self.secs:
            if BASE + vaddr <= va < BASE + vaddr + max(vsize, rsize):
                return va - BASE - vaddr + rptr if va - BASE - vaddr < rsize else None
        return None

    def u32(self, va):
        return struct.unpack_from('<I', self.b, self.off(va))[0]

    def bytes(self, va, n):
        o = self.off(va)
        return self.b[o:o + n] if o is not None else None

    def thunk_import(self, va):
        """Name of the import a `jmp dword ptr [slot]` thunk at va jumps through, if any."""
        o = self.off(va)
        if o is not None and self.b[o:o + 2] == b'\xff\x25':
            return self.imports.get(struct.unpack_from('<I', self.b, o + 2)[0])
        return None


_exports = {}


def exports(dll):
    """{number: name} from the export table of the DLL on the game's disc, or {} when it is not there"""
    if dll not in _exports:
        out = _exports[dll] = {}
        found = [p for p in glob.glob(os.path.join(ROOT, 'game/disc/*/*')) if os.path.basename(p).lower() == dll.lower()]
        if len(found) == 1:
            b = open(found[0], 'rb').read()
            pe = struct.unpack_from('<I', b, 0x3c)[0]
            secs = [struct.unpack_from('<IIII', b, pe + 24 + struct.unpack_from('<H', b, pe + 20)[0] + 40 * i + 8)
                    for i in range(struct.unpack_from('<H', b, pe + 6)[0])]

            def off(rva):
                return next(rva - v + r for vs, v, rs, r in secs if v <= rva < v + max(vs, rs))
            e = off(struct.unpack_from('<I', b, pe + 24 + 96)[0])
            base, _, count, _, names_, numbers = struct.unpack_from('<IIIIII', b, e + 16)
            for k in range(count):
                o = off(struct.unpack_from('<I', b, off(names_) + 4 * k)[0])
                out[base + struct.unpack_from('<H', b, off(numbers) + 2 * k)[0]] = b[o:b.index(b'\0', o)].decode('latin1')
    return _exports[dll]


_names = None


def names():
    """(game functions {C name: address} from the FUNCTION markers in src/game, data {C name: address} from
    config/symbols.tsv, C runtime functions {exact object name: {addresses}})"""
    global _names
    if _names is None:
        game, data, lib = {}, {}, {}
        for src in glob.glob(os.path.join(ROOT, 'src/game/*.c')):
            for m in MARKER.finditer(open(src).read()):
                game.setdefault(m.group(3), int(m.group(1), 16))
        for line in open(os.path.join(ROOT, 'config/symbols.tsv')).read().splitlines()[1:]:
            w = line.split('\t')
            if len(w) > 2 and w[1] == 'data':
                data.setdefault(w[2], int(w[0], 16))
        for line in open(os.path.join(ROOT, 'config/lib_LIBC.tsv')).read().splitlines()[1:]:
            w = line.split('\t')
            if int(w[0], 16) >= LIB_START:
                lib.setdefault(w[1], set()).add(int(w[0], 16))
        if not (game and data and lib):
            raise SystemExit('relocs.py: no names read (src/game, config/symbols.tsv or config/lib_LIBC.tsv is empty)')
        _names = game, data, lib
    return _names


def plain(sym):
    return re.sub(r'@\d+$', '', sym.lstrip('_@'))


def cname(sym):
    """an object symbol (_f, _f@8, @f@8) as its C name: only ONE leading underscore belongs to the C compiler"""
    n = re.sub(r'@\d+$', '', sym)
    return n[1:] if n[:1] in ('_', '@') else n


def is_string(name):
    return name.startswith('$SG') or name.startswith('??_C@')


def places(coff, exe, addr, size):
    """compare our absolute address fields with the exe's .reloc table, for the last function found in coff.
    -> [(offset, symbol, why)]"""
    ours = {off: sym['name'] if sym else '?' for off, sym, typ, _ in coff.found_relocs if typ == 6}
    theirs = {f - addr for f in range(addr, addr + size) if f in exe.fixups}
    return ([(f, ours[f], 'an address in ours, a plain number in the original (not in its .reloc table)')
             for f in sorted(ours.keys() - theirs)] +
            [(f, '', f'a plain number in ours, an address ({exe.u32(addr + f):#x}) in the original (its .reloc table)')
             for f in sorted(theirs - ours.keys())])


def check(coff, exe, addr):
    import libdata
    ok, bad, unchecked = 0, [], []
    library = libdata.of(exe)
    game, data, lib = names()
    for off, sym, typ, addend in coff.found_relocs:
        field = addr + off
        v = exe.u32(field)
        if typ == 0x14:            # REL32: call or jump target
            target = (field + 4 + struct.unpack('<i', struct.pack('<I', v))[0] - addend) & 0xffffffff
        elif typ == 0x06:          # DIR32: absolute address
            target = (v - addend) & 0xffffffff
        else:
            unchecked.append((off, sym and sym['name'], f'relocation type {typ:#x}'))
            continue
        if not sym:
            unchecked.append((off, '?', 'no symbol'))
            continue
        name = sym['name']
        c = cname(name)
        if name.startswith('__imp_'):
            got, want = exe.imports.get(target), cname(name[6:])
            if got and got.startswith('#'):
                unchecked.append((off, name, f'import by {got[1:]}, and no export table names it'))
            elif got == want:
                ok += 1
            else:
                bad.append((off, name, f'points at import {got}, expected {want}'))
            continue
        if sym['section'] == coff.found_section and name.startswith('$'):
            # a label in this function's own code (switch jump tables)
            want = addr + sym['value'] - coff.found_value
        elif sym['cls'] == 2 and sym['type'] != 0x20 and typ == 6 and c not in game and name not in lib and library.has(name):
            # a library's own data: its address comes from the library itself, and no list can change that
            if sym['section'] or sym['value']:
                bad.append((off, name, 'NAME: a library of the link line has this name, but our object defines it too'))
                continue
            want, why = library.find(name)
            if want is None:
                bad.append((off, name, f'NAME: the library data is not proven: {why}'))
                continue
        elif sym['section'] > 0 and not coff.sections[sym['section'] - 1]['flags'] & 0x20:
            # data defined in this object: compare its bytes
            sec = coff.sections[sym['section'] - 1]
            start = sym['value']
            nxt = [t['value'] for t in coff.symbols if t['section'] == sym['section'] and t['value'] > start]
            end = min(nxt) if nxt else sec['size']
            own = sec['raw'][start:end] if sec['raw'] else b''
            if is_string(name) and own.rstrip(b'\0'):
                own = own.rstrip(b'\0') + b'\0'
            if own and exe.bytes(target, len(own)) == own:
                ok += 1
            elif not own:
                unchecked.append((off, name, 'no bytes (uninitialized data)'))
            else:
                bad.append((off, name, f'bytes differ at {target:#x}'))
            continue
        elif c in game:
            want = game[c]
        elif sym['type'] == 0x20 or typ == 0x14 or name in lib:
            # a function this file does not define and no file marks: the C runtime or an import, by its exact name
            known = lib.get(name) or lib.get('_' + name)      # _open is __open, by OLDNAMES.LIB
            got = exe.thunk_import(target)
            if known and target in known:
                ok += 1
            elif known:
                bad.append((off, name, f'points at {target:#x}, expected ' + ' or '.join(f'{a:#x}' for a in sorted(known))))
            elif got is None:
                bad.append((off, name, f'NAME: the linker would find no function of this name (the original goes to {target:#x})'))
            elif got.startswith('#'):
                unchecked.append((off, name, f'import by {got[1:]}, and no export table names it'))
            elif got == c:
                ok += 1
            else:
                bad.append((off, name, f'calls import {got} through {target:#x}, expected {c}'))
            continue
        else:
            m = re.search(r'_(?:00)?([0-9a-f]{6})$', c)
            if not m and c not in data:
                unchecked.append((off, name, f'points at {target:#x}'))
                continue
            want = int(m.group(1), 16) if m else data[c]
            if c in data and data[c] != want:
                bad.append((off, name, f'NAME: the name says {want:#x}, config/symbols.tsv says {data[c]:#x}'))
                continue
            if not any(BASE + a <= want < BASE + a + max(vs, rs) for vs, a, rs, _ in exe.secs[1:3]):
                import textdata
                why = ('only an outside name that ends in its address can be one' if not m or sym['section'] or sym['value']
                       or sym['cls'] != 2 else textdata.of(exe).why_not(want))
                if why:
                    bad.append((off, name, f'NAME: the name only looks like an address: {want:#x} is not in the data of the exe ({why})'))
                    continue
        if want == target:
            ok += 1
        else:
            bad.append((off, name, f'points at {target:#x}, expected {want:#x}'))
    return ok, bad, unchecked
