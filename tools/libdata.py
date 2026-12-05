#!/usr/bin/env python3
"""Where a library's own data (like UUID.LIB's GUID_NULL) is in FROGGER.EXE: proven from the library, never from a list.

There is no table of names, members or addresses. The link line and the SHA-1 of each library come from build.py.
A data name is proven only when ALL of this holds; everything else is refused, with the reason:
1. Exactly one library of the link line has the exact decorated name in its index. It is an original library, whose
   SHA-1 build.py checks. A library that the build makes never counts: dinput_formats.lib is a copy of the exe's own
   bytes, and comparing it with the exe would prove nothing.
2. Exactly one member defines the name, as data, and it is the member that the index gives. No source of ours has the
   name: not config/symbols.tsv, not config/vars.tsv, and (callproof.py) none of our objects.
3. The member's WHOLE section is in the exe, in the section of the same name and at its own alignment. All its bytes
   are there except the 4 of each address, and they are nowhere else in the exe. At least 32 of them are not zero.
   A section of code, or one that LINK may merge or leave out, is refused.
4. No other section in the libraries of the link line that VC 4.2 has has the same bytes.
5. The exe's .reloc table has an address exactly where the member's section has one. Each must be what the linker
   would write, and lead into that same section. An address of anything else is refused.
The address is the start of that place plus the name's offset in the section. The caller compares it with the exe's.

Usage: libdata.py [NAME ...]     (decorated names, like _GUID_NULL)
"""
import hashlib
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import relocs  # noqa: E402

ENOUGH = 32         # bytes that are not zero, and not part of an address
REFUSED_FLAGS = {0x20: 'code, where data cannot be told from instructions', 0x80: 'uninitialized', 0x200: 'a comment', 0x800: 'removed by the linker', 0x1000: 'COMDAT'}


def index(data):
    """a library's first index, as LINK reads it: [(name, offset of the member's header)], with every repeat"""
    size = int(data[56:66].decode().strip())
    if data[:8] != b'!<arch>\n' or data[8:24].decode('latin1').strip() != '/':
        raise ValueError('no symbol index')
    body = data[68:68 + size]
    n = struct.unpack_from('>I', body, 0)[0]
    return list(zip((x.decode('latin1') for x in body[4 + 4 * n:].split(b'\0')), struct.unpack_from('>%dI' % n, body, 4)))


class Lib:
    def __init__(self, name, path, sha1):
        import callproof
        from libmatch import ar_members
        self.name = name
        with open(path, 'rb') as f:
            data = f.read()
        # an original library: only one whose SHA-1 is known can prove something
        self.original = sha1 is not None
        self.right = self.original and hashlib.sha1(data).hexdigest() == sha1
        self.index = {}
        for n, o in index(data):
            self.index.setdefault(n, []).append(o)
        self.data, self.members = data, []
        for label, body in ar_members(path):
            o = callproof.Obj(body, label)
            if o.ok:
                self.members.append(o)

    def at(self, offset):
        return self.data[offset + 60:offset + 60 + int(self.data[offset + 48:offset + 58].decode().strip())]


class LibData:
    def __init__(self, exe):
        import build
        import callproof
        import mklibs
        self.exe, self.known = exe, {}
        made = {d[:-4].lower() + '.lib' for d in mklibs.DLLS} | {'cdaudio.lib', 'game.lib', 'dinput_formats.lib'}
        self.exports = {n for d in mklibs.DLLS for n in relocs.exports(d).values()}
        sums = {os.path.basename(p): s for p, s in build.NEEDED.items() if p.startswith(build.VC + 'LIB/')}
        # LIBC.LIB and OLDNAMES.LIB: the default libraries that VC 4.2 writes into every object
        self.line = [Lib(n, os.path.join(callproof.LIB, n), sums.get(n))
                     for n in build.BEFORE + ['LIBC.LIB', 'OLDNAMES.LIB'] if n not in made]
        # not pooled strings (??_C@...): the compiler makes these names, and LINK merges every object's copy. C cannot
        # spell them, and relocs.py and callproof.py compare their text
        self.names = {n for lib in self.line for n in lib.index if not relocs.is_string(n)}
        with open(os.path.join(ROOT, 'config/vars.tsv')) as f:
            self.ours = {w.split('\t')[0] for w in f.read().splitlines()[1:]} - {''}
        self.ours |= set(relocs.names()[1])
        pe = struct.unpack_from('<I', exe.b, 0x3c)[0]
        first = pe + 24 + struct.unpack_from('<H', exe.b, pe + 20)[0]
        self.sections = [exe.b[first + 40 * i:first + 40 * i + 8].rstrip(b'\0').decode('latin1') for i in range(len(exe.secs))]

    def has(self, name):
        """does a library of the link line have this exact name (so that these rules decide, and no other)?"""
        return name in self.names

    def find(self, name):
        """-> (address, 'UUID.LIB(cguid_i.obj)+0x0') or (None, why it is refused)"""
        if name not in self.known:
            self.known[name] = self.prove(name)
        return self.known[name]

    def prove(self, name):
        libs = [lib for lib in self.line if name in lib.index]
        if not libs:
            return None, f'no library of the link line has {name}'
        if len(libs) > 1:
            return None, f'{name} is in {" and ".join(lib.name for lib in libs)}: not one library only'
        lib = libs[0]
        if not lib.original:
            return None, f'{name} is in {lib.name}, but build.py checks no SHA-1 of it'
        if not lib.right:
            return None, f'{name} is in {lib.name}, but this is not the library that build.py checks (its SHA-1 differs)'
        c = relocs.cname(name)
        if c in self.ours:
            return None, f'{c} is a name of the game (config/symbols.tsv or config/vars.tsv), and {lib.name} has it too'
        if c in self.exports:
            return None, f'{c} is also exported by a DLL on the disc, whose import library is in the link line'
        defines = [(o, s) for o in lib.members for s in o.syms.values()
                   if s[0] == name and s[4] == 2 and (s[2] > 0 or s[2] == 0 and s[1])]
        if len(lib.index[name]) != 1 or len(defines) != 1 or lib.at(lib.index[name][0]) != defines[0][0].data:
            return None, f'{lib.name} does not define {name} in one member only'
        o, (_, value, sec, typ, _) = defines[0]
        label = f'{lib.name}({o.label.replace(chr(92), "/").split("/")[-1]})'
        if sec <= 0 or typ == 0x20:
            return None, f'{label} defines {name}, but not as data with bytes'
        if value >= o.secs[sec - 1][3]:
            return None, f'{label}: {name} is not inside its section'
        place, why = self.section(o, sec, label)
        return (None, why) if place is None else (place + value, f'{label}+{value:#x}')

    def section(self, o, sec, label):
        """the one place where the exe has the member's whole section -> (address, None) or (None, why not)"""
        key = id(o), sec
        if key not in self.known:
            self.known[key] = self.prove_section(o, sec, label)
        return self.known[key]

    def places(self, raw, spots):
        """every address in the file part of the exe's sections with these bytes; the address fields can be anything"""
        pattern, end = b'', 0
        for r in spots:
            pattern += re.escape(raw[end:r]) + b'.{4}'
            end = r + 4
        pattern = re.compile(b'(?=' + pattern + re.escape(raw[end:]) + b')', re.S)
        return [(relocs.BASE + vaddr + m.start(), n) for n, (_, vaddr, rsize, rptr) in zip(self.sections, self.exe.secs)
                for m in pattern.finditer(self.exe.b[rptr:rptr + rsize])]

    def prove_section(self, o, sec, label):
        raw, rels, flags, size = o.secs[sec - 1]
        for bit, what in REFUSED_FLAGS.items():
            if flags & bit:
                return None, f'{label}: the section is {what}'
        spots = sorted(r for r, _, _ in rels)
        if len(raw) != size or any(b < a + 4 for a, b in zip(spots, spots[1:] + [size])):
            return None, f'{label}: the section cannot be read whole'
        if any(t != 6 for _, _, t in rels):
            return None, f'{label}: the section has a relocation that is not an absolute address'
        masked = {r + k for r in spots for k in range(4)}
        enough = sum(1 for i, b in enumerate(raw) if b and i not in masked)
        if enough < ENOUGH:
            return None, f'{label}: only {enough} bytes of the section are neither zero nor part of an address, too few to prove a place'
        found = self.places(raw, spots)
        if len(found) != 1:
            return None, f"{label}: the section's {size} bytes are in the exe at {len(found)} places, not one"
        place, where = found[0]
        head = struct.unpack_from('<H', o.data, 16)[0]
        own = o.data[20 + head + 40 * (sec - 1):][:8].rstrip(b'\0').decode('latin1').split('$')[0]
        if where != own:
            return None, f'{label}: its section is {own}, but the bytes are in {where} ({place:#x})'
        align = flags >> 20 & 15
        if not align or place % (1 << align - 1):
            return None, f'{label}: {place:#x} does not have the alignment of the section'

        # the same bytes in another section: then the bytes don't say which member was linked
        shape = [b for i, b in enumerate(raw) if i not in masked], spots
        for lib in self.line:
            for x in lib.members:
                for k, (raw2, rels2, _, size2) in enumerate(x.secs, 1):
                    if size2 != size or len(raw2) != size or x is o and k == sec:
                        continue
                    spots2 = sorted(r for r, _, _ in rels2)
                    if spots2 == spots and [b for i, b in enumerate(raw2) if i not in masked] == shape[0]:
                        return None, f'{label}: {lib.name}({x.label}) has a section with the same bytes'

        # the addresses: exactly where the exe's .reloc table has them, and each one what the linker would write
        theirs = {f - place for f in range(place - 3, place + size) if f in self.exe.fixups}
        if theirs != set(spots):
            odd = min(theirs ^ set(spots))
            return None, f"{label}: at {odd:+#x} only {'the exe' if odd in theirs else 'the member'} has an address (.reloc table)"
        for r, s, _ in rels:
            n, value, ss, _, _ = o.syms[s]
            if ss != sec:
                return None, f'{label}: the address at +{r:#x} ({n}) is not in the same section: it cannot be proven'
            want, got = place + value + struct.unpack_from('<I', raw, r)[0] & 0xffffffff, self.exe.u32(place + r)
            if want != got:
                return None, f'{label}: the address at +{r:#x} ({n}) must be {want:#x}, but the exe has {got:#x}'
        return place, None


_all = {}


def of(exe):
    """one LibData for each exe read into memory (a test can change its bytes)"""
    key = id(exe), id(exe.b), id(exe.fixups)
    if key not in _all:
        _all[key] = LibData(exe), exe, exe.b, exe.fixups        # kept, so that no other object can get their ids
    return _all[key][0]


if __name__ == '__main__':
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    L = LibData(relocs.Exe(relocs.EXE))
    bad = 0
    for sym in sys.argv[1:]:
        at, what = L.find(sym)
        bad += at is None
        print(f'{sym}: {"REFUSED: " + what if at is None else f"{at:#x}, {what}"}')
    sys.exit(1 if bad else 0)
