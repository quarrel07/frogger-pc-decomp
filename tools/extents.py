#!/usr/bin/env python3
"""Where each function of FROGGER.EXE really ends, read from its own machine code.

config/functions.tsv gives each function's start. Its ends are not all measured the same way: most leave out
the switch tables behind the code and a few include them. Here the code is decoded from the start (x86len.py),
following every jump and every switch table (the .reloc table says which 4 bytes are addresses), to the last
instruction anything reaches; the function's switch tables come after that. What is left before the next
function must be filler:
- int3 bytes: the linker's filler between sections (each function in its own section, as /Gy or /O2 gives);
- the compiler's own filler (npad in VC 4.2's listing.inc: 90, 8bff, 8d4900, ...): the function was in one
  section with the others of its file, so that file was compiled without /Gy (with /Ox, for example; VC 4.2
  then fills behind the last function too, so the filler also shows where that object ends);
- anything else is code or data that no listed function claims.

Usage: extents.py          prints the totals, the functions with compiler filler, and unclaimed bytes
"""
import bisect
import collections
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import x86len  # noqa: E402

GAME_START, GAME_END = 0x401000, 0x465f50      # the C runtime starts at GAME_END
Extent = collections.namedtuple('Extent', 'size code tables fill rest error')
# size: code and switch tables; code: bytes of code (with filler before the tables); tables: [(offset, 'jump'|'bytes')]
# fill: '', 'int3', 'npad'; rest: offset of unclaimed bytes or None; error: why it could not be read, or None

NPAD = [bytes.fromhex(x) for x in ('8da42400000000', '8d9b00000000', '0500000000', '8d642400', '8d4900', '8bff', '90')]


def npad(b):
    """how many bytes at the start of b are compiler filler, as far as it goes"""
    p = 0
    while True:
        for n in NPAD:
            if b.startswith(n, p):
                p += len(n)
                break
        else:
            return p


def extent(exe, addr, nxt):
    """the function at addr; nxt: the start of the next listed function"""
    b = exe.bytes(addr, nxt - addr)
    n = len(b)
    if b[:2] == b'\xff\x25':      # an import stub
        return Extent(6, 6, [], '', None, None)
    pos, pending, tables = 0, 0, {}
    last = None
    while True:
        if tables and pos >= min(tables):
            if pos > min(tables):
                return Extent(0, 0, [], '', None, f'code runs into a table at +{min(tables):#x}')
            break
        if last in ('ret', 'jmp', 'ijmp') and pending < pos:
            break
        if pos >= n:
            return Extent(0, 0, [], '', None, 'the code runs into the next function')
        i = x86len.decode(b, pos)
        if i is None:
            return Extent(0, 0, [], '', None, f'unknown instruction at +{pos:#x}: {b[pos:pos + 6].hex()}')
        if i.kind in ('jmp', 'jcc'):
            t = x86len.target(b, i, addr) - addr
            if 0 <= t < n and not (i.relsize == 4 and t != 0 and exe_is_function(exe, addr + t)):
                pending = max(pending, t)
        for f in (i.disp, i.imm):
            if f is not None and addr + f in exe.fixups:
                v = struct.unpack_from('<I', b, f)[0] - addr
                if 0 < v < n and f == i.disp:
                    tables[v] = 'jump' if i.kind == 'ijmp' else 'bytes'
                    if i.kind == 'ijmp':
                        k = v
                        while addr + k in exe.fixups and k + 4 <= n and (k == v or k not in tables):
                            t = struct.unpack_from('<I', b, k)[0] - addr
                            if not 0 <= t < n:
                                return Extent(0, 0, [], '', None, f'the table at +{v:#x} points outside the function')
                            pending = max(pending, t)
                            k += 4
        pos += i.size
        last = i.kind
    code = pos
    if tables:
        # filler may stand between the last instruction and the first table
        first = min(tables)
        if pos + npad(b[pos:first]) != first:
            return Extent(0, 0, [], '', None, f'bytes between the code and the table at +{first:#x}')
        code = first
        end = n
        while end and b[end - 1] == 0xcc:
            end -= 1
        # every table byte must belong to a table: jump tables are runs of addresses, byte tables hold small numbers
        marks = sorted(tables) + [end]
        for s, e in zip(marks, marks[1:]):
            if tables[s] == 'jump':
                k = s
                while k + 4 <= e and addr + k in exe.fixups:
                    k += 4
                if k + npad(b[k:e]) != e:
                    return Extent(0, 0, [], '', None, f'the jump table at +{s:#x} is followed by something else at +{k:#x}')
            elif any(addr + k in exe.fixups for k in range(s, e)):
                return Extent(0, 0, [], '', None, f'the byte table at +{s:#x} holds an address')
        return Extent(end, code, sorted(tables.items()), 'int3' if end < n else '', None, None)
    rest = b[pos:]
    if not rest:
        return Extent(pos, code, [], '', None, None)
    if not rest.strip(b'\xcc'):
        return Extent(pos, code, [], 'int3', None, None)
    k = npad(rest)
    kind = 'npad' if k and (addr + pos + k) % 16 == 0 else ''
    if kind and k == len(rest):
        return Extent(pos, code, [], 'npad', None, None)
    return Extent(pos, code, [], kind, pos + (k if kind else 0), None)


_starts = {}


def exe_is_function(exe, va):
    return va in _starts


def load():
    """{start: next start} for every listed function"""
    if not _starts:
        a = sorted(int(x.split('\t')[0], 16) for x in
                   open(os.path.join(ROOT, 'config/functions.tsv')).read().splitlines()[1:])
        for x, y in zip(a, a[1:]):
            _starts[x] = y
        _starts[a[-1]] = a[-1]
    return _starts


def stub(exe, va):
    """is this one of the linker's import stubs (jmp [import slot])? They come from import libraries"""
    b = exe.bytes(va, 6)
    return bool(b) and b[:2] == b'\xff\x25' and struct.unpack_from('<I', b, 2)[0] in exe.imports


def game_functions(exe):
    """{start: Extent} for the functions the game's source must provide (no import stubs, no C runtime)"""
    s = load()
    return {a: extent(exe, a, s[a]) for a in sorted(s) if GAME_START <= a < GAME_END and not stub(exe, a)}


def main():
    import relocs
    exe = relocs.Exe(os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    g = game_functions(exe)
    bad = 0
    for a, x in g.items():
        if x.error:
            print(f'{a:#010x} cannot be read: {x.error}')
            bad += 1
    print(f'{len(g)} game functions: {sum(x.size for x in g.values())} bytes, of them '
          f'{sum(x.size - x.code for x in g.values())} in switch tables; filler after them: '
          f'{dict(collections.Counter(x.fill or "none" for x in g.values()))}')
    for a, x in g.items():
        if x.fill == 'npad':
            print(f'{a:#010x} +{x.size:#x}: compiler filler, so its file has one section for all its functions')
        if x.rest is not None:
            print(f'{a:#010x}: {load()[a] - a - x.rest} unclaimed bytes from {a + x.rest:#x} to {load()[a]:#x}')
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
