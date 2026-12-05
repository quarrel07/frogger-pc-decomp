#!/usr/bin/env python3
"""Find which source file owns each of the game's variables, and write config/vars.tsv (layout facts only, no values).

Usage: own_vars.py [--src src/game] [--out config/vars.tsv] [--fault]
It reads the user's exe (which code uses which address, from .reloc), config/data_layout.tsv and config/files.tsv.
The rules, each measured with VC 4.2 and LINK 4.20:
- .data and .bss follow the order of the files. In an object: the literals of initializers, the variables in the order
  of their definitions (even "= 0" stays in .data), then the literals of the code. So the literals between two blocks
  of variables, and the file that is the first to use them, give borders that are certain.
- The literals of initializers are in the reverse order of their first use (154 of 154 in the exe). So everything from
  them to the last variable that points to them is one object, and what is before them is another one.
- COMMON: a variable gets its place from the first object that defines it (an extern does not count). LINK gives out
  the addresses from the last one to the first, in one group for the program and one for each library. So the
  files' blocks are in reverse order.
- In .data a variable of 8 bytes or more starts at a multiple of 8, any other at a multiple of 4. In COMMON the alignment is the
  size rounded up to a power of two, at most 16. A name at another place is inside the variable before it.
- An address without a name that only code uses is in the variable before it. But when a file has only the name of the variable
  behind it, it's an index with a bias (x[i - 1]): that file uses the one behind it. Each one found is printed.
- The code itself can prove that it never reaches the variable before it: when numbers in the same straight piece of code limit the
  index (reach()), like `and eax, 0x1f` and `add eax, 8`. Then it's no use of that variable, and when the whole range is in
  one other variable, it's a use of that one. Both are printed. Nothing is known at a jump target.
  A value from memory has only the limits that movzx and movsx give it.
- When neither rule can tell, it counts as a use of the variable before it, unless config/index_bases.tsv says which one is meant.
In these limits, the file of each variable is chosen so that as many variables as possible are used by the file that owns them.
In COMMON, neighbors of the same size (up to 4 bytes) with the same users can be one array, so together they count once.

config/vars_evidence.tsv can name the owner of a variable from another compiled build. It's outside evidence, so v3.0e's
own comes first, and own_vars.py stops when
- v3.0e has a user of the variable or a pointer to it (.reloc), or already says more than "guess" about its owner
- the rules above don't leave that file open, or the row would change any other variable's row
- the row doesn't say which build and which addresses there support it, or asks for more than "likely".
Such a row's owner is "likely" at most. own_vars.py doesn't read the other build: for press, dropped_check.py compares what it can.

config/index_bases.tsv names addresses that code uses only as the base of an index, in front of the table itself. A use of such
a base is a use of that table, not of the variable that the base falls into. That needs the lowest and the highest index, and
they're outside evidence too: the code can't show them when they depend on an argument. own_vars.py stops when
- the C has a name at the base, a pointer in the data goes there, or it isn't in front of the table and inside another variable
- any code outside the row's functions refers to the base, or one of them doesn't
- any use isn't [index * scale + base] with one register, or reads or writes more bytes than the scale
- the lowest index isn't the table's first element, or the highest one is behind the table (it can't reach the next variable)
- the row has no reason, or asks for more than "likely".
It doesn't check the range itself: the reason has to say what it rests on, and what speaks against it.
--fault plants faults in both files' rows, in memory: each one has to be refused for its own reason. It also checks, with copies in
a temporary folder, that the variable definitions in the source don't change what own_vars.py sees,
and it changes a copy of the code where reach() proves a range: each change has to give the right range, or none. It doesn't write config/vars.tsv.

Columns: name (the C's name, or empty), address, size (up to the next variable: it can include filler), owner (the file with this first function),
section, evidence, confidence. Confidence of the owner, not of the size:
  proven  the certain borders leave only this file, and it uses the variable, or variables on both sides in the same block
  likely  the borders leave only this file, or its code uses the variable and any other file costs more
  guess   the rest
An object without any code in the exe (a file of tables) can't be excluded anywhere: "proven" is for objects with code.
"(none)" rows are bytes that no name and no pointer reaches.
"""
import argparse
import bisect
import collections
import contextlib
import glob
import io
import os
import re
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import extract_data as ed  # noqa: E402
import gen_data  # noqa: E402
import x86len  # noqa: E402

EVIDENCE = os.path.join(ROOT, 'config/vars_evidence.tsv')
EVIDENCE_COLUMNS = ['address', 'name', 'owner', 'build', 'addresses', 'confidence', 'why']
BASES = os.path.join(ROOT, 'config/index_bases.tsv')
BASE_COLUMNS = ['base', 'address', 'name', 'low', 'high', 'functions', 'confidence', 'why']
CODE = (0x401000, 0x465f50)
# the most bytes that these instructions read or write in memory
SIZES = {0x88: 1, 0x8a: 1, 0x0fb6: 1, 0x0fbe: 1, 0x0fb7: 2, 0x0fbf: 2, 0x89: 4, 0x8b: 4, 0xc6: 1, 0xc7: 4}
CD_AUDIO, LIBRARY = 0x446540, 0x446b80
Unit = collections.namedtuple('Unit', 'addr size section lo hi')    # lo, hi: the first and the last file it can be in


def evidence(path=EVIDENCE, columns=EVIDENCE_COLUMNS):
    """the rows of config/vars_evidence.tsv (or index_bases.tsv)"""
    if not os.path.exists(path):
        return []
    with open(path) as f:
        rows = [x.rstrip('\n').split('\t') for x in f if x.strip() and not x.startswith('#')]
    if not rows or rows[0] != columns or any(len(r) != len(columns) for r in rows):
        raise SystemExit(f'config/{os.path.basename(path)}: every row needs these columns: {" ".join(columns)}')
    return [dict(zip(columns, r)) for r in rows[1:]]


def access(code, at):
    """(scale, bytes) of the instruction whose 4-byte displacement is at code[at], when it is [index * scale + displacement] with
    one register and a size this knows. Otherwise None. code starts at the start of a function"""
    insns, _ = x86len.sweep(code, 0, at + 4)
    i = insns[-1] if insns else None
    if not i or i.disp != at or i.modrm is None or i.modrm & 0xc7 != 4:
        return None
    sib, small = code[at - 1], 0x66 in code[i.pos:at - 3 - (i.op > 0xff)]
    size = {0x88: 1, 0x8a: 1, 0x0fb6: 1, 0x0fbe: 1, 0x0fb7: 2, 0x0fbf: 2, 0x89: 2 if small else 4, 0x8b: 2 if small else 4}.get(i.op)
    return (1 << (sib >> 6), size) if sib & 7 == 5 and (sib >> 3) & 7 != 4 and size else None


ANY = -1 << 31, (1 << 31) - 1


def step(b, i, r):
    """The lowest and highest signed value of each register after one instruction. One that isn't listed here leaves none known"""
    reg, rm, mod = ((i.modrm >> 3) & 7, i.modrm & 7, i.modrm >> 6) if i.modrm is not None else (None, None, None)
    last = i.pos + i.size
    small, rep = b[i.pos] == 0x66, b[i.pos] in (0xf2, 0xf3)
    imm = int.from_bytes(b[last - 4:last], 'little', signed=True) if i.imm is not None else int.from_bytes(b[last - 1:last], 'little', signed=True)

    def put(n, low, high):
        ok = not small and ANY[0] <= low and high <= ANY[1]
        return [((low, high) if ok else ANY) if k == n else v for k, v in enumerate(r)]
    if rep or i.kind in ('jmp', 'ret', 'ijmp') or i.op in (0xe0, 0xe1, 0xe2):      # (the last three are loop, which counts ecx down)
        return [ANY] * 8
    if i.kind in ('call', 'icall'):                         # (the calling convention keeps ebx, esp, ebp, esi and edi)
        return [ANY if n < 3 else v for n, v in enumerate(r)]
    if i.kind == 'jcc' or i.op in (0x90, 0x68, 0x6a, 0x85, 0x84, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0xa8, 0xa9) or 0x50 <= i.op < 0x58:
        return r                                            # nop, push, test and cmp
    if i.op in (0x88, 0x89, 0xc6, 0xc7) and mod != 3:       # mov to memory
        return r
    if 0x40 <= i.op < 0x50:                                 # inc, dec
        n, one = i.op & 7, 1 if i.op < 0x48 else -1
        return put(n, r[n][0] + one, r[n][1] + one)
    if i.op in (0x81, 0x83) and mod == 3 and reg in (0, 4, 5, 7) or i.op in (0x05, 0x25, 0x2d):
        n, what = (rm, reg) if i.op in (0x81, 0x83) else (0, {0x05: 0, 0x25: 4, 0x2d: 5}[i.op])
        if what == 7:                                       # cmp
            return r
        if what == 4:                                       # and: a number that isn't negative limits it on both sides
            return put(n, *((0, imm) if imm >= 0 else ANY))
        return put(n, *(v + (imm if what == 0 else -imm) for v in r[n]))
    if i.op in (0x31, 0x33) and mod == 3 and reg == rm:     # xor with itself
        return put(reg, 0, 0)
    if 0xb8 <= i.op < 0xc0:                                 # mov of a number (an address is one, but .reloc could change it)
        return put(i.op & 7, *ANY)
    if i.op in (0x8b, 0x8d):                                # mov, lea
        return put(reg, *(r[rm] if i.op == 0x8b and mod == 3 else ANY))
    if i.op in (0x0fb6, 0x0fb7, 0x0fbe, 0x0fbf):            # movzx, movsx
        return put(reg, *{0x0fb6: (0, 255), 0x0fb7: (0, 65535), 0x0fbe: (-128, 127), 0x0fbf: (-32768, 32767)}[i.op])
    return [ANY] * 8


def reach(code):
    """{offset of a 4-byte displacement: (lowest, highest) number that the instruction's registers add to it, then its size in
    bytes}, for what one straight piece of a whole function's code shows. Empty when it has a jump through a table or an
    instruction that x86len.py can't read (then a jump could lead to any place)"""
    insns, stop = x86len.sweep(code, 0, len(code))
    if stop is not None or any(i.kind == 'ijmp' for i in insns):
        return {}
    targets, r, out = {x86len.target(code, i, 0) for i in insns if i.kind in ('jmp', 'jcc')}, [ANY] * 8, {}
    for i in insns:
        if i.pos in targets:
            r = [ANY] * 8
        if i.disp is not None and i.modrm is not None and i.modrm >> 6 in (0, 2):
            mod, rm, sib = i.modrm >> 6, i.modrm & 7, code[i.disp - 1]
            used = [(rm, 1)] if rm != 4 else [(sib & 7, 1)] * (mod == 2 or sib & 7 != 5) + [((sib >> 3) & 7, 1 << (sib >> 6))] * ((sib >> 3) & 7 != 4)
            size = SIZES.get(i.op)
            if not (mod == 0 and rm == 5) and used and size and all(r[n] != ANY for n, _ in used):
                low, high = (sum(r[n][side] * k for n, k in used) for side in (0, 1))
                if ANY[0] < low and high < ANY[1] - size:
                    out[i.disp] = low, high, size
        r = step(code, i, r)
    return out


class Owners:
    def __init__(self, d, outside=(), bases=()):
        self.d = d
        self.outside = {}                               # address -> (owner's number, evidence), from another build
        for r in outside:
            if not all(v.strip() for v in r.values()) or not re.fullmatch(r'0x[0-9a-f]{8}( 0x[0-9a-f]{8})*', r['addresses']):
                raise SystemExit(f'config/vars_evidence.tsv, {r["address"]}: it has to say which build and which addresses support it')
            if r['confidence'] != 'likely':
                raise SystemExit(f'config/vars_evidence.tsv, {r["address"]}: outside evidence is likely at most, not {r["confidence"]}')
            if int(r['address'], 16) in self.outside:
                raise SystemExit(f'config/vars_evidence.tsv, {r["address"]}: there twice')
            self.outside[int(r['address'], 16)] = int(r['owner'], 16), f'no code uses it; {r["build"]}: {r["addresses"]}', r['name']
        self.starts = sorted(int(r[0], 16) for r in ed.table('config/files.tsv'))
        ours = {int(r[0], 16): r[3] for r in ed.table('config/files.tsv')}
        self.words = [d.words.get(ours[a], set()) for a in self.starts]         # the names that each file has
        self.users = collections.defaultdict(set)       # address -> the files whose code refers to it
        self.from_data = collections.defaultdict(set)   # address -> the addresses of the pointers to it
        for p in d.places:
            t = d.exe.u32(p)
            if CODE[0] <= p < CODE[1]:
                self.users[t].add(self.file(p))
            elif p >= 0x46f000:
                self.from_data[t].add(p)
        self.ranges = collections.defaultdict(list)     # (address without a name, file) -> [(lowest, behind the highest) or None]
        shown, ends = {}, d.functions + [CODE[1]]
        for p in d.places:
            t = d.exe.u32(p)
            if CODE[0] <= p < CODE[1] and t >= 0x46f000 and t not in d.names:
                k = bisect.bisect_right(d.functions, p) - 1
                f = ends[k]
                if f not in shown:
                    shown[f] = reach(d.exe.bytes(f, ends[k + 1] - f))
                got = shown[f].get(p - f)
                self.ranges[t, self.file(p)].append(got and (t + got[0], t + got[1] + got[2]))
        self.based = collections.defaultdict(set)       # address of a table: the files that reach it from a base in front of it
        self.bases = {}                                 # base -> (start of its table, the end of what the index reaches)
        for r in bases:
            self.base(r)
        self.ncd = self.starts.index(CD_AUDIO)
        self.nlib = self.starts.index(LIBRARY)
        self.literals = set(gen_data.initializer_literals(d))
        self.together = []                              # (start, end): one object, from its literals to what points to them
        for lo, hi, _, kind, _ in d.layout:
            uses = [p for a in self.literals if lo <= a < hi for p in self.from_data[a]]
            if kind == 'vars' and uses:
                self.together.append((lo, max(uses)))
        self.borders = []                               # (address, text): where the file cuts and the exe disagree

    def base(self, r):
        """Give the uses of an index base to its table (a row of config/index_bases.tsv), if the code allows it"""
        def stop(text):
            raise SystemExit(f'config/index_bases.tsv, {r["base"]}: {text}')
        if not all(v.strip() for v in r.values()):
            stop('every column needs a value')
        if r['confidence'] != 'likely':
            stop(f'outside evidence is likely at most, not {r["confidence"]}')
        base, start, low, high = int(r['base'], 16), int(r['address'], 16), int(r['low']), int(r['high'])
        if base in self.bases:
            stop('there twice')
        if base in self.d.names:
            stop(f'our C has a name there ({self.d.names[base][0][1:]})')
        if base in self.from_data:
            stop('a pointer in the data goes there')
        if r['name'] not in {n[1:] for n in self.d.names.get(start, [])}:
            stop(f'our C has no variable {r["name"]} at {start:06x}')
        found, end = set(), 0
        for p in [p for p in self.d.places if CODE[0] <= p < CODE[1] and self.d.exe.u32(p) == base]:
            f = self.d.functions[bisect.bisect_right(self.d.functions, p) - 1]
            got = access(self.d.exe.bytes(f, p + 4 - f), p - f)
            if not got or got[1] > got[0]:
                stop(f'the use at {p:06x} is not [index * scale + base] with at most one element')
            if base + got[0] * low != start or low > high:
                stop(f'its lowest index reaches {base + got[0] * low:06x}, not {start:06x}')
            found.add(f)
            end = base + got[0] * high + got[1]
        if found != {int(f, 16) for f in r['functions'].split()}:
            stop('the functions that use it are ' + ' '.join(f'{f:08x}' for f in sorted(found)))
        self.bases[base] = start, end
        self.based[start] |= self.users.pop(base)

    def check_bases(self, units):
        for base, (start, end) in self.bases.items():
            holder = next((u for u in units if u.addr <= base < u.addr + u.size), None)
            table = next((u for u in units if u.addr == start), None)
            if not holder or not table or not holder.addr < base < start:
                raise SystemExit(f'config/index_bases.tsv, {base:06x}: it is not inside one variable and in front of another')
            if end > table.addr + table.size:
                raise SystemExit(f'config/index_bases.tsv, {base:06x}: its highest index reaches {end - 1:06x}, behind the table')

    def file(self, p):
        return bisect.bisect_right(self.starts, p) - 1

    def group(self, owner):
        n = len(self.starts)
        return {'game': (0, self.ncd - 1), 'cd audio': (self.ncd, self.ncd), 'library': (self.nlib, n - 1)}[owner]

    def data_blocks(self):
        """[(start, end, first possible file, last possible file)] for the blocks of variables in .data"""
        rows = [r for r in self.d.layout if r[2] == '.data' and r[3] != 'library']
        blocks, last, strict, waiting = [], 0, False, []

        def close(limit):
            # each block that waits starts a new object (its first bytes are literals of an initializer, or literals came before)
            for k, (lo, hi, low, group) in enumerate(waiting):
                top = limit - (len(waiting) - 1 - k)
                low = max(low + k, group[0])
                if low > top:
                    self.borders.append((lo, 'the file with function %06x has to be two files: the variables at %06x are behind literals of its '
                                         'code and in front of more of them' % (self.starts[limit], lo)))
                    low = top = limit
                blocks.append((lo, hi, low, min(top, group[1])))
            waiting.clear()
        for lo, hi, _, kind, owner in rows:
            if kind == 'vars':
                waiting.append((lo, hi, last + strict, self.group(owner)))
            else:
                first = [min(self.users[a]) for a in sorted(self.users) if lo <= a < hi]
                if first:
                    close(first[0])
                    last, strict = first[-1], True
        close(len(self.starts) - 1)
        return sorted(blocks)

    def units(self):
        d, out = self.d, []
        for lo, hi, low, top in self.data_blocks():
            out += self.split(lo, hi, '.data', low, top)
        for lo, hi, _, kind, owner in d.layout:
            if kind in ('bss', 'common'):
                out += self.split(lo, hi, '.bss' if kind == 'bss' else 'COMMON', *self.group(owner))
        return out

    def split(self, lo, hi, section, low, top):
        marks = [a for a in self.d.symbols if lo <= a < hi]
        starts = [a for a in marks if a % 4 == 0 or section == 'COMMON' and (a % 2 == 0 or a in self.d.names)]
        # the code reaches every place by a name and a number, so an address without a name is in the variable before it
        # when only code uses it
        if section == '.data':
            starts = [a for a in starts if a in self.d.names or a in self.from_data or a == marks[0]]
        while True:                                     # drop the unnamed starts that can't be a variable
            bad = None
            for a, b in zip(starts, starts[1:] + [hi]):
                if section != 'COMMON' and a not in self.d.names and a % 8 and b - a > 8 and a != starts[0] and \
                        a not in self.literals:
                    bad = a
                if section == 'COMMON' and a not in self.d.names and a != starts[0]:
                    bad = a
                if bad:
                    break
            if not bad:
                break
            starts.remove(bad)
        if not starts or starts[0] != lo:
            starts.insert(0, lo)
        return [Unit(a, b - a, section, low, top) for a, b in zip(starts, starts[1:] + [hi])]

    def choose(self, units):
        """The owner of each unit of one section and group: {address: (owner, confidence, evidence)}"""
        order = sorted(units, key=lambda u: u.addr, reverse=units[0].section == 'COMMON')
        n, files = len(order), range(len(self.starts))
        direct, soft = [], []
        ends = [u.addr + u.size for u in order]
        behind = {a.addr: b.addr for a, b in zip(sorted(units), sorted(units)[1:])}
        biased = collections.defaultdict(set)           # address of a variable: the files that reach it from in front of it
        where, past = {}, []
        for k, u in enumerate(order):
            got = set()
            mine = {n[1:] for a in self.marks_in(u.addr, ends[k]) for n in self.d.names.get(a, [])}
            follow = {n[1:] for n in self.d.names.get(behind.get(u.addr), [])}
            for a in self.marks_in(u.addr, ends[k]):
                for f in self.users.get(a, ()):
                    ranges = self.ranges.get((a, f), [None])
                    if all(x and x[0] >= ends[k] for x in ranges):      # the code itself proves that it never reaches this one
                        past += [(a, f, x) for x in ranges]
                        continue
                    # an index with a bias: the file has the name of the variable behind this one, and none of this one's
                    if a not in self.d.names and mine and not mine & self.words[f] and follow & self.words[f]:
                        biased[behind[u.addr]].add(f)
                    else:
                        got.add(f)
            direct.append(got)
            where[u.addr] = k
        for a, files_ in self.based.items():            # config/index_bases.tsv
            if a in where:
                direct[where[a]] |= files_
        for a, files_ in biased.items():
            direct[where[a]] |= files_
            print('%06x: an index with a bias reaches it from the variable in front of it, in %s'
                  % (a, ' '.join('%06x' % self.starts[f] for f in sorted(files_))))
        addrs = sorted(where)

        def unit_of(p):
            i = bisect.bisect_right(addrs, p) - 1
            return where[addrs[i]] if i >= 0 and p < ends[where[addrs[i]]] else None
        for a, f, (low, high) in past:
            k = unit_of(low)
            inside = k is not None and high <= ends[k]
            if inside:
                direct[k].add(f)
            print('%06x: its index goes from %06x to %06x in %06x, so it never reaches %06x%s' % (
                a, low, high - 1, self.starts[f], order[unit_of(a)].addr, ', and it is a use of %06x' % order[k].addr if inside else ''))
        for k, u in enumerate(order):                   # no code uses it: the files that use the tables that point to it
            got, seen, todo = set(), {k}, [k]
            while todo and not direct[k]:
                j = todo.pop()
                for a in self.marks_in(order[j].addr, ends[j]):
                    for p in self.from_data.get(a, ()):
                        i = unit_of(p)
                        if i is not None and i not in seen:
                            seen.add(i)
                            got |= direct[i]
                            if not direct[i]:
                                todo.append(i)
            soft.append(got)

        # neighbors of the same small size with the same users can be one array that has a name for each element. They are no
        # independent evidence, so together they count once
        again = [k > 0 and u.section == 'COMMON' and direct[k] == direct[k - 1] and u.size == order[k - 1].size <= 4 and
                 u.addr + u.size == order[k - 1].addr and order[k - 1].addr % 16 != 0 for k, u in enumerate(order)]

        def cost(k, f):
            if not order[k].lo <= f <= order[k].hi:
                return 1e6
            if again[k]:
                return 0
            return 4 * (f not in direct[k]) if direct[k] else 2 * (f not in soft[k]) if soft[k] else 0
        tied = [k and any(a < u.addr <= b for a, b in self.together) and u.section == '.data' for k, u in enumerate(order)]
        fresh = [k and any(a == u.addr for a, _ in self.together) and u.section == '.data' for k, u in enumerate(order)]
        inf = 1e9
        fore, back = [], [None] * n
        for k in range(n):
            best, row = inf, []
            for f in files:
                before, best = best, min(best, fore[-1][f] if k else 0)
                row.append((fore[-1][f] if tied[k] else before if fresh[k] else best) + cost(k, f))
            fore.append(row)
        for k in reversed(range(n)):
            best, row = inf, [0] * len(files)
            for f in reversed(files):
                behind, best = best, min(best, back[k + 1][f] if k + 1 < n else 0)
                row[f] = (back[k + 1][f] if k + 1 < n and tied[k + 1] else behind if k + 1 < n and fresh[k + 1] else best) + cost(k, f)
            back[k] = row
        total, out, prev = min(fore[-1]), {}, 0
        for k, u in enumerate(order):
            through = [fore[k][f] + back[k][f] - cost(k, f) for f in files]
            ok = [f for f in files if through[f] <= total and f >= prev + bool(fresh[k])]
            used = [f for f in ok if f in direct[k] or f in soft[k]]
            f = prev if tied[k] or not fresh[k] and prev in ok and (prev in used or not used) else (used or ok)[0]
            if u.addr in self.outside:
                f = self.from_outside(u, ok, direct[k] or soft[k] or u.addr in self.from_data or u.lo == u.hi or tied[k])
            others = min([through[g] for g in files if g != f] or [inf])
            prev = f
            if u.lo == u.hi:
                sure, why = 'likely', 'between literals of other files'
            elif others - total >= 4 and f in direct[k]:
                sure, why = 'likely', 'order of the users'
            else:
                sure, why = 'guess', 'order of the users'
            why += ', used here' if f in direct[k] else ', a table used here points to it' if f in soft[k] else \
                ', no code uses it' if not direct[k] else ', not used here'
            if len(direct[k]) == 1 and f in direct[k]:
                why += ' only'
            if u.addr in self.outside:
                if sure != 'guess':
                    raise SystemExit(f'config/vars_evidence.tsv, {u.addr:06x}: v3.0e already says who owns it ({sure}: {why})')
                sure, why = 'likely', self.outside[u.addr][1]
            out[u.addr] = (f, sure, why)
        for lo, hi in {(u.lo, u.hi) for u in order if u.lo == u.hi}:
            mine = [u.addr for k, u in enumerate(order) if (u.lo, u.hi) == (lo, hi) and lo in direct[k]]
            for u in order:
                if mine and (u.lo, u.hi) == (lo, hi) and min(mine) <= u.addr <= max(mine):
                    out[u.addr] = (out[u.addr][0], 'proven', out[u.addr][2])
        return out

    def from_outside(self, u, ok, v3):
        """The owner that another build's evidence names, if v3.0e's own evidence leaves it open"""
        owner, _, name = self.outside[u.addr]
        if v3 or any(self.users.get(a) or a in self.from_data for a in range(u.addr, u.addr + u.size)):
            raise SystemExit(f'config/vars_evidence.tsv, {u.addr:06x}: v3.0e has evidence of its own (a user, a pointer or its place)')
        if name not in {n[1:] for n in self.d.names.get(u.addr, [])}:
            raise SystemExit(f'config/vars_evidence.tsv, {u.addr:06x}: our C has no variable {name} there')
        if owner not in self.starts or self.starts.index(owner) not in ok:
            raise SystemExit(f'config/vars_evidence.tsv, {u.addr:06x}: v3.0e does not leave {owner:08x} open as its owner')
        return self.starts.index(owner)

    def marks_in(self, lo, hi):
        s = self.d.symbols
        return s[bisect.bisect_left(s, lo):bisect.bisect_left(s, hi)]


def build(d, outside=None, bases=None):
    """-> (rows, Owners): rows are (name, address, size, owner's first function, section, evidence, confidence)"""
    outside = evidence() if outside is None else outside
    bases = evidence(BASES, BASE_COLUMNS) if bases is None else bases
    rows, o = choose_all(d, (), bases)
    if outside:
        with contextlib.redirect_stdout(io.StringIO()):     # it has printed its notes already
            before, (rows, o) = rows, choose_all(d, outside, bases)
        missing = set(o.outside) - {r[1] for r in rows}
        if missing:
            raise SystemExit('config/vars_evidence.tsv: no variable starts at ' + ' '.join(f'{a:06x}' for a in sorted(missing)))
        others = [a[1] for a, b in zip(before, rows) if a != b and a[1] not in o.outside]
        if others or len(before) != len(rows):
            raise SystemExit('config/vars_evidence.tsv: it would change other variables too: ' + ' '.join(f'{a:06x}' for a in others[:6]))
    return rows, o


def choose_all(d, outside, bases):
    o = Owners(d, outside, bases)
    units, rows = o.units(), []
    o.check_bases(units)
    groups = collections.defaultdict(list)
    for u in units:
        kind = next(r[4] for r in d.layout if r[0] <= u.addr < r[1])
        groups[u.section, kind if u.section != '.data' else ''].append(u)
    for key in sorted(groups):
        got = o.choose(groups[key])
        for u in groups[key]:
            f, sure, why = got[u.addr]
            if u.addr in o.literals:
                why = 'literal of an initializer'
            name = d.names[u.addr][0][1:] if u.addr in d.names else '' if u.addr in d.symbols else '(none)'
            rows.append((name, u.addr, u.size, o.starts[f], u.section, why, sure))
    return sorted(rows, key=lambda r: r[1]), o


def read(path=None):
    with open(path or os.path.join(ROOT, 'config/vars.tsv')) as f:
        rows = [x.rstrip('\n').split('\t') for x in f if not x.startswith('#')][1:]
    return [(n, int(a, 16), int(s), int(f, 16), sec, why, sure) for n, a, s, f, sec, why, sure in rows]


def faults(d, exe, src):
    """Plant faults in the outside evidence: the owners, then the index bases"""
    real, missed = evidence(), []
    bases = evidence(BASES, BASE_COLUMNS)
    if not real or not bases:
        print('config/vars_evidence.tsv or config/index_bases.tsv has no rows')
        return 1
    plain, _ = choose_all(d, (), bases)
    used = next(r for r in plain if r[0] == 'g_485a18')
    pointed = next(r for r in plain if 'a table used here points to it' in r[5])
    placed = next(r for r in plain if r[5] == 'between literals of other files, no code uses it')
    row = real[-1]

    def other(r):
        return dict(row, address=f'{r[1]:06x}', name=r[0] or 'none', owner=f'{r[3]:08x}')
    own = 'v3.0e has evidence of its own'
    cases = [('a variable that v3.0e uses', [other(used)], own), ('the same, with another owner', [dict(other(used), owner='0045b0d0')], own),
             ('a variable that a used table points to', [other(pointed)], own), ('an owner that the order already gives', [other(placed)], own),
             ('an owner that the order excludes', [dict(row, owner='00401000')], 'does not leave 00401000 open'),
             ('no file starts there', [dict(row, owner='0045b0d4')], 'does not leave 0045b0d4 open'),
             ('no variable there', [dict(row, address=f'{int(row["address"], 16) + 2:06x}')], 'no variable starts at'),
             ('another name', [dict(row, name='g_485a18')], 'our C has no variable g_485a18 there'),
             ('too sure', [dict(row, confidence='proven')], 'likely at most'), ('no build', [dict(row, build='')], 'which build'),
             ('no addresses', [dict(row, addresses='press')], 'which build'), ('the same row twice', [row, row], 'there twice')]
    first, rest = bases[0], bases[1:]
    plain_base = next(r for r in plain if r[0] == 'g_46f030')
    single = next(t for t in sorted({d.exe.u32(p) for p in d.places if CODE[0] <= p < CODE[1]}) if t not in d.names and any(
        r[0] and r[1] < t < r[1] + r[2] for r in plain if r[4] == '.data') and not any(d.exe.u32(q) == t for q in d.places if q >= 0x46f000))
    single_at = next(r for r in plain if r[0] and r[1] > single)
    target = next(t for t in sorted({d.exe.u32(p) for p in d.places if p >= 0x46f000}) if any(r[1] <= t < r[1] + r[2] for r in plain)
                  and t not in d.names)
    cases = [(what, rows, None, reason) for what, rows, reason in cases]
    cases += [(what, None, [dict(first, **change)] + rest, reason) for what, change, reason in [
        ('a base that has a name in the C', {'base': f'{plain_base[1]:06x}'}, 'our C has a name there'),
        ('a base that a pointer in the data goes to', {'base': f'{target:06x}'}, 'a pointer in the data goes there'),
        ('a base that nothing uses', {'base': '4881a2'}, 'the functions that use it are'),
        ('a use that is no index', {'base': f'{single:06x}', 'address': f'{single_at[1]:06x}', 'name': single_at[0]}, 'is not [index * scale + base]'),
        ('another function', {'functions': '00446fb0'}, 'the functions that use it are 00446f60'),
        ('one function too many', {'functions': '00446f60 00446fb0'}, 'the functions that use it are 00446f60'),
        ('the next table', {'address': '4883a0', 'name': 'g_4883a0'}, 'its lowest index reaches 488220, not 4883a0'),
        ('another name', {'name': 'g_4883a0'}, 'our C has no variable g_4883a0 at 488220'),
        ('the table in front of it', {'address': '487a18', 'name': 'g_487a18'}, 'its lowest index reaches 488220, not 487a18'),
        ('a lower index', {'low': '63'}, 'its lowest index reaches 48821e, not 488220'),
        ('a higher index', {'high': '256'}, 'its highest index reaches 4883a1, behind the table'),
        ('too sure', {'confidence': 'proven'}, 'likely at most'), ('no reason', {'why': ''}, 'every column needs a value')]]
    cases += [('the same base twice', None, [first, *bases], 'there twice'),
              ('without the base of 0x487a18', None, rest, "487a18: v3.0e has evidence of its own"),
              ('without any base', None, [], "487a18: v3.0e has evidence of its own")]
    for what, rows, base_rows, reason in cases:
        try:
            with contextlib.redirect_stdout(io.StringIO()):
                build(d, rows, base_rows)
            missed.append(f'{what}: not refused')
        except SystemExit as e:
            if reason not in str(e):
                missed.append(f'{what}: {e}')
    rows, _ = build(d, real)
    changed = {f'{b[1]:06x}': b for a, b in zip(plain, rows) if a != b}
    if set(changed) != {r['address'] for r in real} or any(b[6] != 'likely' or f'{b[3]:08x}' != r['owner'] for r in real
                                                          for b in [changed[r['address']]]):
        missed.append('control: the real rows give their variables another owner or confidence, or change others')
    with contextlib.redirect_stdout(io.StringIO()):
        without = {r[1]: r for r in choose_all(d, (), ())[0]}
    changed = {a[1] for a in plain if a != without.get(a[1])}
    may = {int(b['address'], 16) for b in bases} | {r[1] for r in plain for b in bases if r[1] <= int(b['base'], 16) < r[1] + r[2]}
    if not changed or not changed <= may:               # the tables, and the variables that the bases fall into
        missed.append('control: the bases change ' + ' '.join(f'{a:06x}' for a in sorted(changed)))
    with tempfile.TemporaryDirectory() as tmp:          # the plain view is the same with one more part and one more block
        for path in glob.glob(os.path.join(src, '*.c')):
            with open(path, encoding='latin1') as f:
                text = f.read()
            at = text.find('/* FUNCTION 0x')
            if at > 0:
                text = text[:at] + '/* ---- Variables in front of 0x00400000 ----\n*/\nu8 g_planted_46f031;\n' \
                    '/* ---- end of the variables in front of 0x00400000 ---- */\n\n' + text[at:]
            with open(os.path.join(tmp, os.path.basename(path)), 'w', encoding='latin1') as f:
                f.write(text + ed.BLOCK * (ed.BLOCK not in text) + 'u8 g_planted_46f032;\n')
        views = [ed.Data(exe, tmp, plain=p) for p in (True, False)]
    if any(getattr(views[0], x) != getattr(d, x) for x in ('names', 'words', 'symbols', 'functions')):
        missed.append('control: a part or a block changes what the plain view has')
    if not {0x46f031, 0x46f032} <= set(views[1].names):
        missed.append("control: the full view doesn't have the planted names")
    n, wrong = range_faults(d)
    missed += wrong
    total = len(cases) + 4 + n
    print(f'planted faults and five controls: {total - len(missed)} of {total} right', *missed, sep='\n  ')
    return 1 if missed else 0


def range_faults(d):
    """Plant faults in a copy of the code of 0x427c80, where reach() proves a range -> (how many, what is wrong)"""
    start, at = 0x427c80, 0x427ca6 - 0x427c80          # and eax, 0x1f; inc edi; add eax, 8; add ecx, 4; movsx si, [eax + 0x496f38]
    code = d.exe.bytes(start, d.functions[d.functions.index(start) + 1] - start)
    real = 8, 39, 1
    cases = [('control: the code as it is', '', '', real), ('add 7 and not 8', '83c008', '83c007', (7, 38, 1)), ('no add', '83c008', '909090', (0, 31, 1)),
             ('add -128', '83c008', '83c080', (-128, -97, 1)), ('and with 0x3f', '83e01f47', '83e03f47', (8, 71, 1)),
             ('and with -1', '83e01f47', '83e0ff47', None), ('or and not and', '83e01f47', '83c81f47', None),
             ('a 16-bit add', '83c00883c104', '6683c0089090', None), ('a new value from another register', '83c104', '8bc790', None),
             ('a new value from memory', '83c104', '8b4104', None), ('a call in between', '83e01f4783c00883c104', '83e01fe8000000009090', None),
             ('an unknown instruction in between', '83c104', '0fafc0', None), ('a jump into the middle', '742f', '740b', None),
             ('a jump through a table', '83c104', 'ffe190', None), ('code that can not be read', '83c104', '0f0b0f', None),
             ('movsx from 4 bytes', '660fbeb0', '90908bb0', (8, 39, 4))]
    wrong = []
    for what, old, new, want in cases:
        old, new = bytes.fromhex(old), bytes.fromhex(new)
        k = code.find(old, 0)
        if len(old) != len(new) or old and k < 0:
            wrong.append(f'range, {what}: it can not be planted')
            continue
        got = reach(code[:k] + new + code[k + len(old):]).get(at)
        if got != want:
            wrong.append(f'range, {what}: {got}, not {want}')
    return len(cases), wrong


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('exe', nargs='?', default=os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    ap.add_argument('--src', default=os.path.join(ROOT, 'src/game'), help='the C files whose names are used')
    ap.add_argument('--out', default=os.path.join(ROOT, 'config/vars.tsv'))
    ap.add_argument('--fault', action='store_true')
    a = ap.parse_args()
    if a.fault:
        sys.exit(faults(ed.Data(a.exe, a.src, plain=True), a.exe, a.src))
    rows, o = build(ed.Data(a.exe, a.src, plain=True))
    with open(a.out, 'w') as f:
        f.write('name\taddress\tsize\towner\tsection\tevidence\tconfidence\n')
        for n, addr, size, first, sec, why, sure in rows:
            f.write(f'{n}\t{addr:06x}\t{size}\t{first:08x}\t{sec}\t{why}\t{sure}\n')
    count = collections.Counter()
    for n, addr, size, first, sec, why, sure in rows:
        count[sec, sure, 'variables'] += 1
        count[sec, sure, 'bytes'] += size
        if n == '(none)':
            count[sec, 'no name', 'bytes'] += size
    for (sec, sure, what), v in sorted(count.items()):
        print(f'{sec:7} {sure:8} {what:10} {v}')
    for addr, text in o.borders:
        print(f'{addr:06x}: {text}')


if __name__ == '__main__':
    main()
