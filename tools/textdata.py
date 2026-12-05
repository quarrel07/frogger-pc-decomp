#!/usr/bin/env python3
"""Is an address in the CODE section of FROGGER.EXE (.text) data and not code? Only the exe itself can say so.

A name that ends in its address (g_46cef0) is taken in .text only for one kind of data: DirectInput's DIDATAFORMAT, a
header with the array it describes. No list of addresses exists, and no config entry can make anything pass. Lists of
functions are only used to refuse. All of this must hold; everything else is refused, with the reason:
1. Shape. The address is the start of the header: size 24, entry size 16, flags 1 or 2, data size, count, and a
   pointer. The array is right in front of the header, starts on a 16-byte boundary, has exactly `count` entries, and
   has an int3 before it. Each entry is an axis, a button or a POV hat (4, 1 or 4 bytes). The entries fill the data
   size exactly, in order. Nothing in them may have a value outside the documented fields.
2. Addresses. Inside array and header, the exe's .reloc table has the header's pointer and each entry's pointer to a
   GUID, and no other address. Each GUID is 16 bytes in .rdata, without an address, and not all zero.
3. No way in. Read from EVERY byte position of .text (so no list of functions matters), no call or jump from outside
   leads into any such table. All tables with the right shape count together: what looks like a jump inside one of
   them can't run, because nothing outside leads into any of them.
4. References. Every address in .reloc that leads into the table is the header's own pointer, or the operand of a
   plain instruction (push or mov) in a game function that extents.py can read, with exactly the header's address.
   At least one is such an operand. No other 4 bytes in .text, .rdata or .data hold an address inside the table.
5. No function that extents.py can read, and no LIBC.LIB code that libmatch.py found, overlaps the table.

This does NOT prove which library the data comes from, or its name there. Flags 1 and 2 (absolute and relative axes)
are both possible, and the exe can't show which is right. A jump to an address that the code works out at run time
can't be seen. Usage: textdata.py [address ...]
"""
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import extents  # noqa: E402
import relocs  # noqa: E402
import x86len  # noqa: E402

START = struct.pack('<II', 24, 16)
SIZES = {0x03: 4, 0x0c: 1, 0x10: 4}         # axis, button, POV hat


def jumps(text, base):
    """(place, target) of every call or jump with a relative target, read from every byte position"""
    out = []
    for i in range(len(text) - 1):
        b = text[i]
        if b in (0xe8, 0xe9) and i + 5 <= len(text):
            out.append((base + i, base + i + 5 + struct.unpack_from('<i', text, i + 1)[0]))
        elif b == 0x0f and 0x80 <= text[i + 1] <= 0x8f and i + 6 <= len(text):
            out.append((base + i, base + i + 6 + struct.unpack_from('<i', text, i + 2)[0]))
        elif b == 0xeb or 0x70 <= b <= 0x7f or 0xe0 <= b <= 0xe3:
            out.append((base + i, base + i + 2 + struct.unpack_from('<b', text, i + 1)[0]))
    return out


class TextData:
    def __init__(self, exe):
        self.exe = exe
        self.ranges = [(relocs.BASE + va, relocs.BASE + va + min(vs, rs)) for vs, va, rs, _ in exe.secs[:3]]   # .text, .rdata, .data
        self.lo, self.hi = self.ranges[0]
        self.text = exe.bytes(self.lo, self.hi - self.lo)
        self.tables, k = {}, self.text.find(START)      # header -> (start of the array, end of the header)
        while k >= 0:
            lo, why = self.shape(self.lo + k)
            if why is None:
                self.tables[self.lo + k] = lo, self.lo + k + 24
            k = self.text.find(START, k + 1)
        with open(os.path.join(ROOT, 'config/lib_LIBC.tsv')) as f:
            rows = [x.split('\t') for x in f.read().splitlines()[1:]]
        self.libc = [(int(w[0], 16), int(w[0], 16) + int(w[3]), w[1]) for w in rows]
        self.into, self.known = None, {}

    def inside(self, a):
        return any(lo <= a < hi for lo, hi in self.tables.values())

    def shape(self, at):
        """rules 1 and 2 -> (start of the array, None) or (None, why not)"""
        exe = self.exe
        if not (self.lo <= at and at + 24 <= self.hi):
            return None, 'it is not in .text'
        size, entry, flags, data, count, array = struct.unpack('<6I', exe.bytes(at, 24))
        if (size, entry) != (24, 16) or flags not in (1, 2):
            return None, 'it is not the start of a data format header'
        if array + 16 * count != at or not self.lo < array < at or array % 16:
            return None, 'the array is not right in front of the header'
        if exe.bytes(array - 1, 1) != b'\xcc':
            return None, 'there is no int3 in front of the array'
        offset, fields = 0, {at + 20}
        for e in range(array, at, 16):
            guid, where, kind, more = struct.unpack('<4I', exe.bytes(e, 16))
            step = SIZES.get(kind & 0xff)
            instance = kind >> 8 & 0xffff
            if step is None or kind >> 24 not in (0, 0x80) or instance not in (0xffff, where) or more not in (0, 0x100) or (
                    more and kind & 0xff != 3):
                return None, f'the entry at {e:#x} has a field that no data format has'
            if where != offset:
                return None, f'the entry at {e:#x} does not follow the one before it'
            offset += step
            if guid:
                fields.add(e)
                lo, hi = self.ranges[1]
                if not (lo <= guid and guid + 16 <= hi) or not any(exe.bytes(guid, 16)) or any(
                        f in exe.fixups for f in range(guid - 3, guid + 16)):
                    return None, f'the entry at {e:#x} does not point at a GUID in .rdata'
        if offset != data:
            return None, f'the entries need {offset} bytes, and the header says {data}'
        got = {f for f in range(array - 3, at + 24) if f in exe.fixups}
        if got != fields:
            return None, f'at {min(got ^ fields):#x}, the .reloc table does not have what the table needs'
        return array, None

    def operand(self, place):
        """is the address at this place an operand of a plain instruction in a game function that can be read?"""
        starts = extents.load()
        a = max((s for s in starts if s <= place), default=0)
        if not extents.GAME_START <= a < extents.GAME_END or extents.stub(self.exe, a):
            return False
        x = extents.extent(self.exe, a, starts[a])
        if x.error or place + 4 > a + x.code:
            return False
        insns, stop = x86len.sweep(self.exe.bytes(a, x.size), 0, x.code)
        i = next((i for i in insns if i.imm == place - a), None)
        # push imm32, or mov register, imm32
        return stop is None and i is not None and not i.kind and (i.op == 0x68 or 0xb8 <= i.op <= 0xbf)

    def why_not(self, at):
        """None when the exe shows that a table starts at `at` (its header), or why it doesn't"""
        if at not in self.known:
            self.known[at] = self.prove(at)
        return self.known[at]

    def prove(self, at):
        _, why = self.shape(at)
        if why:
            return why
        if at not in self.tables:
            return 'no table was found there'
        lo, hi = self.tables[at]
        if self.into is None:
            self.into = [(a, t) for a, t in jumps(self.text, self.lo) if self.inside(t) and not self.inside(a)]
        if self.into:
            a, t = self.into[0]
            return f'the bytes at {a:#x} could be a call or jump to {t:#x}, in one of the tables'
        used = 0
        for f in sorted(self.exe.fixups):
            v = self.exe.u32(f)
            if not lo <= v < hi or f == at + 20:
                continue
            if v != at:
                return f'the address at {f:#x} leads into the table ({v:#x}), not to its start'
            if not self.operand(f):
                return f'the address at {f:#x} is not an operand of a plain instruction in a game function'
            used += 1
        if not used:
            return 'no instruction uses it'
        for a, b in self.ranges:
            raw = self.exe.bytes(a, b - a)
            for page in range(lo >> 16, (hi - 1 >> 16) + 1):
                k = raw.find(struct.pack('<H', page), 2)
                while k >= 0:
                    place = a + k - 2
                    if lo <= struct.unpack_from('<I', raw, k - 2)[0] < hi and place not in self.exe.fixups:
                        return f'the 4 bytes at {place:#x} hold an address in the table, but they are not in the .reloc table'
                    k = raw.find(struct.pack('<H', page), k + 1)
        starts = extents.load()
        for a, nxt in starts.items():
            if a < hi and nxt > lo:
                x = extents.extent(self.exe, a, nxt)
                if not x.error and a + x.size > lo:
                    return f'the function at {a:#x} overlaps the table'
        for a, b, name in self.libc:
            if a < hi and b > lo:
                return f"LIBC.LIB's {name} overlaps the table"
        return None


_all = {}


def of(exe):
    """one TextData for each exe read into memory (a test can change its bytes)"""
    key = id(exe), id(exe.b), id(exe.fixups)
    if key not in _all:
        _all[key] = TextData(exe), exe, exe.b, exe.fixups       # kept, so that no other object can get their ids
    return _all[key][0]


def named(name):
    """the address that a C name ends in (g_46cef0), as relocs.py reads it, or None"""
    m = re.search(r'_(?:00)?([0-9a-f]{6})$', name)
    return int(m.group(1), 16) if m else None


if __name__ == '__main__':
    t = of(relocs.Exe(relocs.EXE))
    for a in [int(x, 16) for x in sys.argv[1:]] or sorted(t.tables):
        why = t.why_not(a)
        print(f'{a:#x}: ' + (f'REFUSED: {why}' if why else f'data, {t.tables[a][0]:#x} to {t.tables[a][1]:#x}'))
