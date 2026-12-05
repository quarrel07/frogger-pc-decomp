#!/usr/bin/env python3
"""Name every difference between a built FROGGER.EXE and the original.

Usage: firstdiff.py BUILT.EXE BUILT.MAP [--original FILE] [--first N] [--all] [--tsv FILE]
It reads both exes, the built one's map and the layout tables in config/, and changes nothing. It pairs the items of
the two exes by name: functions (FUNCTION markers in src/game, config/libc_layout.tsv), import stubs (the import
they jump to), variables (the address in the name, or config/symbols.tsv) and C runtime variables. String literals
and the texts of initializers are paired by the code and data that use them. An address inside a variable has no name:
it is paired by its place in the variable, when the linked object (it has to be next to the map) and the map both say
that the built variable reaches that far. Two items are the same when their bytes are, after every address in them is
resolved through both exes: it must point to the same place in the paired item. So an item that only moved is one
difference, not hundreds. What can't be paired is NOT COMPARED. It is counted on its own and never counts as equal.

Kinds: header; function different, size, order, missing, extra, target; import dll, slot, name, hint, names order;
data different, order, missing, target, twice; literal different; filler; resource; reloc; NOT COMPARED; unnamed.
An index with a bias (x[i - 256]) is compared by the variable and the number in our own object (it has to be next to the map).
"order" means that the item is not in the place the items around it have (the fewest items whose moves explain the
order are named). A shift by itself is in the totals, not a difference: its cause is.
"unnamed": the files differ, but no check above says why, so this tool has a gap.
Exit status: 0 the files are identical, 1 they differ, 2 something can't be read.
"""
import argparse
import bisect
import collections
import hashlib
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import extents  # noqa: E402
import extract_data  # noqa: E402
import gen_data  # noqa: E402
import libmatch  # noqa: E402
import match  # noqa: E402
import relocs  # noqa: E402
import x86len  # noqa: E402

BASE = 0x400000
TEXT, LIBC = 0x401000, 0x465f50


_cache = {}


def once(key, make):
    """What depends only on the original is worked out once (firstdiff_test.py compares many exes)."""
    if key not in _cache:
        _cache[key] = make()
    return _cache[key]


class Pe:
    """What this tool needs of an exe. Unlike relocs.Exe, it reads a damaged header without stopping."""
    def __init__(self, path):
        self.exe = relocs.Exe(path)
        b = self.b = self.exe.b
        pe = self.pe = struct.unpack_from('<I', b, 0x3c)[0]
        self.nsec, opt = struct.unpack_from('<H', b, pe + 6)[0], struct.unpack_from('<H', b, pe + 20)[0]
        self.secs = []
        for i in range(self.nsec):
            name, vs, va, rs, rp, _, _, _, _, fl = struct.unpack_from('<8sIIIIIIHHI', b, pe + 24 + opt + 40 * i)
            self.secs.append((name.rstrip(b'\0').decode('latin1'), BASE + va, vs, rp, rs, fl))

    def fields(self):
        b, pe = self.b, self.pe
        out = [('DOS header and stub', bytes(b[:pe]))]
        out += [('PE signature', bytes(b[pe:pe + 4]))]
        names = ('machine', 'number of sections', 'time stamp', 'symbol table', 'number of symbols', 'optional header size', 'characteristics')
        out += list(zip(names, struct.unpack_from('<HHIIIHH', b, pe + 4)))
        names = ('magic', 'linker major', 'linker minor', 'size of code', 'size of initialized data', 'size of uninitialized data',
                 'entry point', 'base of code', 'base of data', 'image base', 'section alignment', 'file alignment', 'OS major',
                 'OS minor', 'image major', 'image minor', 'subsystem major', 'subsystem minor', 'reserved', 'size of image',
                 'size of headers', 'checksum', 'subsystem', 'DLL characteristics', 'stack reserve', 'stack commit',
                 'heap reserve', 'heap commit', 'loader flags', 'number of directories')
        out += list(zip(names, struct.unpack_from('<HBBIIIIIIIIIHHHHHHIIIIHHIIIIII', b, pe + 24)))
        for i in range(16):
            out.append((f'directory {i}', struct.unpack_from('<II', b, pe + 24 + 96 + 8 * i)))
        for i, s in enumerate(self.secs):
            out += [(f'section {i + 1} {what}', v) for what, v in zip(('name', 'address', 'size in memory', 'file offset', 'file size', 'flags'), s)]
        return out

    def where(self, va):
        return next((s[0] for s in self.secs if s[1] <= va < s[1] + max(s[2], s[4])), None)

    def data(self, va, n):
        """n bytes at va as they are in memory: zeros behind the file's part of a section"""
        s = next((s for s in self.secs if s[1] <= va < s[1] + max(s[2], s[4])), None)
        if s is None:
            return b''
        at = va - s[1]
        n = min(n, max(s[2], s[4]) - at)
        have = self.b[s[3] + at:s[3] + min(at + n, s[4])] if at < s[4] else b''
        return bytes(have).ljust(n, b'\0')


def read_map(path):
    """[(address, name, module, is code)], lowest address first"""
    rows = []
    for line in open(path, encoding='latin1'):
        m = re.match(r' [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) (f| )\s*(?:i )?\s*(\S*)\s*$', line)
        if m:
            rows.append((int(m.group(2), 16), m.group(1), m.group(4), m.group(3) == 'f'))
    if not rows:
        print(f'{path}: no symbols read')
        sys.exit(2)
    return sorted(rows)


def plain(name):
    """the C name in a decorated one"""
    return re.sub(r'^[_@]|@\d+$', '', name)


def out_of_order(seq):
    """positions in seq that are not in its longest rising part"""
    tails, at, prev = [], [], [None] * len(seq)
    for i, v in enumerate(seq):
        k = bisect.bisect_left(tails, v)
        prev[i] = at[k - 1] if k else None
        tails[k:k + 1] = [v]
        at[k:k + 1] = [i]
    keep, i = set(), at[-1] if at else None
    while i is not None:
        keep.add(i)
        i = prev[i]
    return [i for i in range(len(seq)) if i not in keep]


def runtime_members():
    bodies = {}
    for lib in ('LIBC.LIB', 'UUID.LIB'):
        for member, body in libmatch.ar_members(os.path.join(ROOT, 'reference/msvc42/MSDEV/LIB', lib)):
            if body[:2] == b'\x4c\x01':
                bodies.setdefault((lib, member.split('\\')[-1]), body)
    return bodies


class Diff:
    def __init__(self, original, built, map_path):
        self.o, self.b = Pe(original), Pe(built)
        self.map = read_map(map_path)
        self.folder, self.objects = os.path.dirname(os.path.abspath(map_path)), {}      # the linked objects, next to the map
        self.biases = []                # (function, offset) of the indexes with a bias that only the object explains
        self.found = []                 # (original address or file position, section, kind, text)
        self.same = collections.Counter()
        self.covered = []               # (start, end, compared) of original bytes
        self.pair = {}                  # original item address -> built item address
        self.size = {}                  # original item address -> size
        self.label = {}

    def add(self, at, sec, kind, text):
        self.found.append((at, sec, kind, text))

    # ---- the items of the original, and where the built exe has them ----
    def items(self):
        d = once('data', lambda: extract_data.Data(os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE')))
        game = {}
        for src in sorted(os.listdir(os.path.join(ROOT, 'src/game'))):
            if src.endswith('.c'):
                with open(os.path.join(ROOT, 'src/game', src), encoding='latin1') as f:
                    game.update((m.group(3), int(m.group(1), 16)) for m in relocs.MARKER.finditer(f.read()))
        self.layout = d.layout
        self.at = {n: a for a, names in d.names.items() for n in names}
        self.public = collections.defaultdict(list)
        for va, name, module, code in self.map:
            self.public[name].append((va, module))
        by_plain = collections.defaultdict(list)
        self.code_at = {}
        for va, name, module, code in self.map:
            if code or not module.startswith('LIBC') and self.b.where(va) == '.text':
                by_plain[plain(name)].append((va, module))
                self.code_at.setdefault(va, (name, module))
        rows = extract_data.table('config/libc_layout.tsv')
        bodies = once('bodies', runtime_members)
        starts = {a: n for n, a in game.items()}
        ends = sorted(set(starts) | {int(r[0], 16) for r in rows if r[2] == '.text'} | {0x44648a, 0x46bee0})     # and the import stubs
        # game functions
        self.functions = {}             # original address -> (name, size)
        for a, name in starts.items():
            nxt = ends[bisect.bisect_right(ends, a)]
            x = once(('extent', a, nxt), lambda: extents.extent(self.o.exe, a, nxt))
            self.functions[a] = (name, x.size or nxt - a)
            where = [v for v, m in by_plain[name] if not m.startswith(('LIBC:', 'standins'))]
            # WinMain is the C name of one function that src/game may still call Func_4231e0
            if name == 'Func_4231e0' and not where:
                where = [v for v, m in by_plain['WinMain']]
            if len(where) == 1:
                self.pair[a] = where[0]
            self.label[a] = name
        # the C runtime: each placed section, by the names its member defines in it
        parsed = once('parsed', dict)
        self.libc_data = {}
        for a, size, sec, lib, member, index in rows:
            a, size = int(a, 16), int(size)
            if sec == 'common':
                self.libc_data[a] = (index, size)
                where = self.public.get(index, [])
            else:
                if (lib, member) not in parsed:
                    tmp = os.path.join(ROOT, 'out', 'firstdiff.tmp')
                    os.makedirs(os.path.dirname(tmp), exist_ok=True)
                    with open(tmp, 'wb') as f:
                        f.write(bodies[lib, member])
                    parsed[lib, member] = match.Coff(tmp)
                    os.remove(tmp)
                mine = [s for s in parsed[lib, member].symbols if s['section'] == int(index) and not s['name'].startswith(('.', '$'))]
                where, name = [], member
                for s in mine:
                    hit = [v - s['value'] for v, m in self.public.get(s['name'], []) if m.lower().endswith(':' + member.lower())]
                    if len(hit) == 1:
                        where, name = [(hit[0], '')], s['name']
                        break
                if sec == '.text':
                    self.functions[a] = (name, size)
                else:
                    self.libc_data[a] = (f'{member} section {index} ({name})', size)
            if len(where) == 1:
                self.pair[a] = where[0][0]
            self.label[a] = self.functions[a][0] if a in self.functions else self.libc_data[a][0]
        # import stubs
        self.stubs = {}
        built_stubs = {}
        for va, (name, module) in self.code_at.items():
            t = self.b.exe.thunk_import(va)
            if t:
                built_stubs[t] = va
        blob = self.o.data(TEXT, 0x6cbe0)
        for m in re.finditer(rb'\xff\x25', blob):
            t = self.o.exe.thunk_import(TEXT + m.start())
            if t and not any(f <= TEXT + m.start() < f + n for f, (_, n) in self.functions.items()):
                self.stubs[TEXT + m.start()] = t
        for a, t in self.stubs.items():
            self.functions[a] = (f'stub for {t}', 6)
            self.label[a] = f'stub for {t}'
            if t in built_stubs:
                self.pair[a] = built_stubs[t]
        # variables
        self.vars, self.nameless = {}, set()
        texts = once('texts', lambda: set(gen_data.initializer_literals(d)))
        self.texts = {}                 # texts of initializers: original address -> size. Only an address in the data leads to them
        self.inside = {}                # an address inside a variable -> the variable's
        self.lost = {}                  # what has no pair -> (kind, why)
        for lo, hi, sec, kind, owner in d.layout:
            if kind in ('literals', 'library'):
                continue
            inside = [x for x in d.symbols if lo <= x < hi]
            if kind == 'common':            # an address with no name of its own is inside the variable before it
                inside = [x for x in inside if d.names.get(x) or d.sym(x) in self.public]
            marks, owner = sorted({lo, *inside, hi}), None
            for x, y in zip(marks, marks[1:]):
                if x in texts:
                    self.texts[x], owner = y - x, None
                    continue
                self.vars[x] = y - x
                if x not in d.symbols:          # the start of a range that neither the C nor the exe refers to
                    self.nameless.add(x)
                names = d.names.get(x) or [d.sym(x)]
                self.label[x] = names[0][1:]
                where = {v for n in names for v, m in self.public.get(n, []) if m != 'standins.obj'}
                if len(where) > 1:
                    self.add(x, sec, 'data twice', f'{" and ".join(n[1:] for n in names if n in self.public)}: one variable in the '
                             f'original, {len(where)} in the built exe ({", ".join(map(hex, sorted(where)))})')
                if len(where) == 1:
                    self.pair[x] = where.pop()
                if d.names.get(x) or x in self.pair:
                    owner = x
                elif owner is not None and x in d.symbols and not where:
                    self.inside[x] = owner
                    self.label[x] = f'{self.label[owner]}+{x - owner:#x}'
                    self.pair_inside(x, owner)
        for a, (_, n) in self.functions.items():
            self.size[a] = n
        for a, n in self.vars.items():
            self.size[a] = n
        for a, (_, n) in self.libc_data.items():
            self.size[a] = n
        # import slots: the same import in both
        mine = {(self.b.exe.import_dll[s].lower(), n): s for s, n in self.b.exe.imports.items()}
        for s, n in self.o.exe.imports.items():
            self.size[s], self.label[s] = 4, f'import {n}'
            hit = mine.get((self.o.exe.import_dll[s].lower(), n))
            if hit:
                self.pair[s] = hit
        self.starts, self.text_starts = sorted(self.size), sorted(self.texts)
        self.literals = {}              # original address of a literal -> {built address: how many uses}

    def pair_inside(self, x, owner):
        """Pair x, an address inside the variable owner, by its place in it. The linked object says where the variable ends at the
        latest (its next symbol, or its section's end), and no name of the map may be in between."""
        if owner not in self.pair:
            self.lost[x] = 'data missing', f'{self.label[owner]} is not in the built exe'
            return
        u, end = self.pair[owner], x + self.vars[x] - owner
        rooms = set()
        for name, module in {(n, m) for v, n, m, _ in self.map if v == u}:
            c = self.object(module)
            for s in c.symbols if c else []:
                if s['name'] == name and s['section'] > 0:
                    after = [q['value'] for q in c.symbols if q['section'] == s['section'] and q['value'] > s['value']]
                    rooms.add(min(after + [c.sections[s['section'] - 1]['size']]) - s['value'])
        if len(rooms) != 1:
            self.lost[x] = 'NOT COMPARED', f'{self.vars[x]} bytes: no linked object says how long {self.label[owner]} is'
            return
        k = bisect.bisect_right(self.map, (u, '\uffff'))
        room = min([rooms.pop()] + [v - u for v, _, _, _ in self.map[k:k + 1]])
        if end > room:
            self.lost[x] = 'data missing', f'{self.vars[x]} bytes up to +{end:#x}, but {self.label[owner]} has at most {room:#x} bytes in the built exe'
        else:
            self.pair[x] = u + x - owner

    def object(self, module):
        """the linked object of a module in the map, or None"""
        path = os.path.join(self.folder, module.split(':')[-1])
        if not module.endswith('.obj') or not os.path.exists(path):
            return None
        if path not in self.objects:
            self.objects[path] = match.Coff(path)
        return self.objects[path]

    def resolve(self, t, literal_from=None):
        """where the built exe should have what the original has at t, or None when that is not known"""
        i = bisect.bisect_right(self.starts, t) - 1
        if i >= 0:
            a = self.starts[i]
            if t < a + self.size[a] or t == a:
                return self.pair[a] + t - a if a in self.pair else None
        return None

    def string(self, pe, a):
        s = pe.data(a, 400)
        return s[:s.index(b'\0')] if b'\0' in s else s

    def same_place(self, t, u):
        """'' when t in the original and u in the built exe are the same place, else why not"""
        want = self.resolve(t)
        if want is not None:
            return '' if want == u else f'{self.say(t)} is at {want:#x} in the built exe, not {u:#x}'
        k = bisect.bisect_right(self.text_starts, t) - 1
        if k >= 0 and t < self.text_starts[k] + self.texts[self.text_starts[k]] or \
                any(lo <= t < hi and kind == 'literals' for lo, hi, _, kind, _ in self.layout):
            self.literals.setdefault(t, collections.Counter())[u] += 1
            return '' if self.string(self.o, t) == self.string(self.b, u) else f'the literal at {t:#x} is not the same'
        return None

    def biased(self, u, k, t, v):
        """An index with a bias (x[i - 256]) points to a place in front of its variable, so by its address it belongs to another one.
        Our object says which variable the field at u + k (built) is for, and the number that is added. It is the same place only
        when variable + number is t in the original and v in the built exe. Without the object, it stays a difference."""
        name, module = self.code_at.get(u, ('', ''))
        c = self.object(module)
        for f in c.symbols if c else []:
            if f['name'] == name and f['section'] > 0:
                section = c.sections[f['section'] - 1]
                for off, sym, kind in section['relocs']:
                    s = c.by_index[sym]
                    if off == f['value'] + k and kind == 6 and s['name'] in self.at and len({x for x, _ in self.public.get(s['name'], [])}) == 1:
                        add = struct.unpack_from('<i', section['raw'], off)[0]
                        return add < 0 and self.at[s['name']] + add == t and self.public[s['name']][0][0] + add == v
        return False

    def say(self, t):
        i = bisect.bisect_right(self.starts, t) - 1
        a = self.starts[i] if i >= 0 else 0
        return self.label.get(a, hex(a)) + (f'+{t - a:#x}' if t != a else '') if a and t - a < max(self.size[a], 1) else hex(t)

    def unknown(self, t):
        said = self.say(t)
        return f'nothing is known about the address {t:#x}' if said == hex(t) else f'it points at {said}, which is not found in the built exe'

    def branches(self, pe, a, n, stop):
        """offsets of the relative operands in n bytes of code at a"""
        blob, pos, out = pe.data(a, n), 0, {}
        while pos < min(n, stop):
            i = x86len.decode(blob, pos)
            if i is None or pos + i.size > n:
                return None
            if i.rel is not None and i.relsize == 4:
                out[i.rel] = x86len.target(blob, i, a)
            pos += i.size
        return out

    def compare(self, a, n, sec, what, code):
        """Compare one paired item. Returns True when it is the same."""
        u = self.pair[a]
        x, y = self.o.data(a, n), self.b.data(u, n)
        name = self.label[a]
        if len(y) < n:
            self.add(a, sec, f'{what} size', f'{name}: the built exe ends inside it')
            return False
        fo = {p - a for p in range(a, a + n) if p in self.o.exe.fixups} if n < 64 else \
             {p - a for p in self.fixo[bisect.bisect_left(self.fixo, a):bisect.bisect_left(self.fixo, a + n)]}
        fb = {p - u for p in self.fixb[bisect.bisect_left(self.fixb, u):bisect.bisect_left(self.fixb, u + n)]}
        masked = {k + i for k in fo & fb for i in range(4)}
        rel = {}
        if code:
            stop = min([n] + [struct.unpack_from('<I', x, k)[0] - a for k in fo
                              if k + 4 <= n and a < struct.unpack_from('<I', x, k)[0] < a + n and x[max(0, k - 3):k - 1] == b'\xff\x24'])
            rel = self.branches(self.o, a, n, stop) or {}
            masked |= {k + i for k in rel for i in range(4)}
        bad = [i for i in range(n) if x[i] != y[i] and i not in masked]
        if fo ^ fb:
            bad = sorted(set(bad) | (fo ^ fb))
        if bad:
            self.add(a, sec, f'{what} different', f'{name}: {len(bad)} bytes differ, first at {a + bad[0]:#x} (+{bad[0]:#x}), not counting addresses')
            return False
        good = True
        for k in sorted(fo):
            if k + 4 > n:
                continue
            t, v = struct.unpack_from('<I', x, k)[0], struct.unpack_from('<I', y, k)[0]
            why = self.same_place(t, v)
            if why and code and self.biased(u, k, t, v):
                self.same['indexes with a bias'] += 1
                self.biases.append((a, k))
                why = ''
            if why is None:
                self.add(a + k, sec, 'NOT COMPARED', f'{name}+{k:#x}: {self.unknown(t)}')
            elif why:
                self.add(a + k, sec, f'{what} target', f'{name}+{k:#x}: {why}')
            good &= why == ''
        for k, t in rel.items():
            v = (u + k + 4 + struct.unpack_from('<i', y, k)[0]) & 0xffffffff
            if a <= t < a + n:
                why = '' if t - a == v - u else f'a jump goes to +{t - a:#x}, in the built exe to {v:#x}'
            else:
                why = self.same_place(t, v)
            if why is None:
                self.add(a + k, sec, 'NOT COMPARED', f'{name}+{k:#x}: {self.unknown(t)}')
            elif why:
                self.add(a + k, sec, f'{what} target', f'{name}+{k:#x}: {why}')
            good &= why == ''
        return good

    def run_code(self):
        self.fixo, self.fixb = sorted(self.o.exe.fixups), sorted(self.b.exe.fixups)
        marks = sorted(v for v, _, m, code in self.map if self.b.where(v) == '.text')
        taken = set(self.pair[a] for a in list(self.functions) + list(self.vars) if a in self.pair)     # DINPUT's tables are in .text too
        for a, (name, n) in sorted(self.functions.items()):
            if a not in self.pair:
                self.add(a, '.text', 'function missing', f'{name}: not in the built exe')
                continue
            self.covered.append((a, a + n))
            u = self.pair[a]
            nxt = next((m for m in marks[bisect.bisect_right(marks, u):]), None)
            if nxt and a < LIBC and not name.startswith('stub'):
                # our own size: up to the next name, without int3 filler; the original's size has no filler either
                body = self.b.data(u, nxt - u)
                size = len(body.rstrip(b'\xcc'))
                whole = self.o.data(a, size)
                if size != n and not (size > n and whole[n:size] == body[n:size]):
                    self.add(a, '.text', 'function size', f'{name}: {size} bytes, the original has {n}')
                    continue
            if self.compare(a, n, '.text', 'function', True):
                self.same['functions'] += 1
                self.same['function bytes'] += n
        order = [a for a in sorted(self.functions) if a in self.pair]
        self.order(order, '.text', 'function order')
        for u, (name, module) in sorted(self.code_at.items()):
            if u not in taken and module == 'standins.obj':
                self.add(u, '.text', 'function extra', f'{name}: a stand-in, at {u:#x} in the built exe')
            elif u not in taken and not any(m.startswith('LIBC') for m in [module]):
                self.add(u, '.text', 'function extra', f'{name} ({module}): only in the built exe, at {u:#x}')
        known = [r for r in self.public.items() if any(m.startswith('LIBC:') and self.b.where(v) == '.text' for v, m in r[1])]
        have = {m.lower() for _, rows in known for _, m in rows}
        theirs = {'libc:' + r[4].lower() for r in extract_data.table('config/libc_layout.tsv') if r[3] == 'LIBC.LIB'}
        for m in sorted(have - theirs):
            self.add(0, '.text', 'function extra', f'{m}: a C runtime member that the original does not have')

    def order(self, addresses, sec, kind):
        seq = [self.pair[a] for a in addresses]
        for i in out_of_order(seq):
            before = self.label[addresses[i - 1]] if i else 'the start'
            self.add(addresses[i], sec, kind, f'{self.label[addresses[i]]}: in the original it is after {before}, '
                                              f'in the built exe it is at {seq[i]:#x}')
        self.same[kind.split()[0] + 's at the original address'] += sum(a == self.pair[a] for a in addresses)
        self.same[kind.split()[0] + 's moved with the items around them'] += sum(a != self.pair[a] for a in addresses)

    def run_data(self):
        for a, n in sorted(list(self.vars.items()) + [(a, s[1]) for a, s in self.libc_data.items()]):
            sec = self.o.where(a)
            if a not in self.pair:
                kind, why = self.lost.get(a) or (('NOT COMPARED', f'{n} bytes: no name in the map') if a in self.libc_data or a in self.nameless
                                                 else ('data missing', 'not in the built exe'))
                self.add(a, sec, kind, f'{self.label[a]}: {why}')
                continue
            self.covered.append((a, a + n))
            if self.compare(a, n, sec, 'data', False):
                self.same['data items'] += 1
                self.same['data item bytes'] += n
        items = [a for a in sorted(set(self.vars) | set(self.libc_data)) if a in self.pair]
        for sec in sorted({self.o.where(a) for a in items}):
            self.order([a for a in items if self.o.where(a) == sec], sec, 'data order')

    def run_literals(self):
        paired = {}
        for a, n in self.texts.items():
            if a not in self.literals:
                self.add(a, '.data', 'NOT COMPARED', f'the text at {a:#x}: {n} bytes: nothing that was compared points at its start')
        for t, uses in sorted(self.literals.items()):
            s, (u, _) = self.string(self.o, t), uses.most_common(1)[0]
            if len(uses) > 1:
                self.add(t, '.data', 'literal different', f'{t:#x} is at {len(uses)} places in the built exe: ' + ', '.join(map(hex, uses)))
            if s != self.string(self.b, u):
                self.add(t, '.data', 'literal different', f'{t:#x}: the text at {u:#x} in the built exe is another one')
            else:
                self.same['literals'] += 1
            self.covered.append((t, t + len(s) + 1))
            paired[t] = u
            self.pair.setdefault(t, u)
            self.label.setdefault(t, f'literal at {t:#x}')
        self.order(sorted(paired), '.data', 'literal order')
        shared = collections.defaultdict(list)
        for t, u in paired.items():
            shared[u].append(t)
        for u, ts in shared.items():
            if len(ts) > 1:
                self.add(min(ts), '.data', 'literal different', f'{len(ts)} literals of the original are one at {u:#x} in the built exe: '
                         + ', '.join(map(hex, ts)))

    def run_imports(self):
        def table(pe):
            b, out, at = pe.b, [], BASE + struct.unpack_from('<I', pe.b, pe.pe + 24 + 104)[0]
            while True:
                ilt, _, _, name, iat = struct.unpack('<5I', pe.exe.bytes(at, 20))
                if not iat:
                    return out
                rows, k = [], 0
                while True:
                    e = pe.exe.u32(BASE + (ilt or iat) + 4 * k)
                    if not e:
                        break
                    if e >> 31:
                        rows.append((f'#{e & 0xffff}', None, 0))
                    else:
                        rows.append((self.string(pe, BASE + e + 2).decode('latin1'), struct.unpack('<H', pe.exe.bytes(BASE + e, 2))[0], e))
                    k += 1
                out.append((self.string(pe, BASE + name).decode('latin1'), rows, iat, name))
                at += 20
        x, y = table(self.o), table(self.b)
        if [t[0] for t in x] != [t[0] for t in y]:
            self.add(0x4ad000, '.idata', 'import dll', f'the DLLs are {" ".join(t[0] for t in y)}, not {" ".join(t[0] for t in x)}')
        other = {t[0]: t for t in y}
        for dll, rows, iat, _ in x:
            if dll not in other:
                continue
            theirs = other[dll][1]
            have = {r[0]: r for r in theirs}
            for name, hint, _ in rows:
                if name not in have:
                    self.add(BASE + iat, '.idata', 'import name', f'{dll}: {name} is not imported in the built exe')
                elif have[name][1] != hint:
                    self.add(BASE + iat, '.idata', 'import hint', f'{dll} {name}: hint {have[name][1]}, the original has {hint}')
            for name in sorted(set(have) - {r[0] for r in rows}):
                self.add(BASE + iat, '.idata', 'import name', f'{dll}: {name} is imported only in the built exe')
            for k, (r, q) in enumerate(zip(rows, theirs)):
                if r[0] != q[0]:
                    self.add(BASE + iat + 4 * k, '.idata', 'import slot', f'{dll} slot {k}: {q[0]}, the original has {r[0]}')
                else:
                    self.same['import slots'] += 1

        def loaded(t):
            return [n for _, n in sorted([(e, (dll, name)) for dll, rows, _, _ in t for name, _, e in rows if e] +
                                         [(at, (dll, '')) for dll, _, _, at in t])]
        lx, ly = loaded(x), loaded(y)
        place = {n: i for i, n in enumerate(ly)}
        common = [n for n in lx if n in place]
        for i in out_of_order([place[n] for n in common]):
            self.add(0x4ad644 + i, '.idata', 'import names order', f'{common[i][0]} {common[i][1]}: not in the place where the original link found it')
        self.same['imports in both'] += len(common)

    def run_rest(self):
        for (n, v), (m, w) in zip(self.o.fields(), self.b.fields()):
            if n != m or v != w:
                f = lambda z: f'{len(z)} bytes' if isinstance(z, bytes) else hex(z) if isinstance(z, int) else '(' + ', '.join(map(hex, z)) + ')' if isinstance(z, tuple) else z  # noqa: E731,E501
                if isinstance(v, bytes) and isinstance(w, bytes) and len(v) == len(w):
                    self.add(0, 'headers', 'header', f'{n}: {sum(p != q for p, q in zip(v, w))} of {len(v)} bytes differ')
                else:
                    self.add(0, 'headers', 'header', f'{n}: {f(w)}, the original has {f(v)}')
            else:
                self.same['header fields'] += 1
        size = [struct.unpack_from('<I', p.b, p.pe + 24 + 96 + 8 * 5 + 4)[0] for p in (self.o, self.b)]
        if len(self.o.exe.fixups) != len(self.b.exe.fixups):
            self.add(0x4d1000, '.reloc', 'reloc', f'{len(self.b.exe.fixups)} addresses, the original has {len(self.o.exe.fixups)}')
        del size
        # resources: the same bytes, when the addresses in the directory are taken from the section's start
        raws = []
        for pe in (self.o, self.b):
            s = next((s for s in pe.secs if s[0] == '.rsrc'), None)
            raw = bytearray(pe.data(s[1], s[2])) if s else bytearray()

            def walk(off):
                named, ids = struct.unpack_from('<HH', raw, off + 12)
                for j in range(named + ids):
                    to = struct.unpack_from('<I', raw, off + 20 + 8 * j)[0]
                    if to >> 31:
                        walk(to & 0x7fffffff)
                    else:
                        struct.pack_into('<I', raw, to, struct.unpack_from('<I', raw, to)[0] + BASE - s[1])
            if raw:
                walk(0)
            raws.append(raw)
        if raws[0] != raws[1]:
            n = sum(p != q for p, q in zip(*raws)) + abs(len(raws[0]) - len(raws[1]))
            self.add(0x4af000, '.rsrc', 'resource', f'{n} bytes differ, not counting the section address')
        else:
            self.same['resource bytes'] += len(raws[0])

    def run_filler(self):
        """What no item covers in .text, .rdata and .data: filler between paired neighbors, or NOT COMPARED."""
        for name, lo, vs, _, rs, _ in self.o.secs[:3]:
            hi = lo + min(vs, rs)
            spans, pos = [], lo
            for s, e in sorted(c for c in self.covered if lo <= c[0] < hi):
                if s > pos:
                    spans.append((pos, s))
                pos = max(pos, e)
            if pos < hi:
                spans.append((pos, hi))
            blind = 0
            for s, e in spans:
                x = self.o.data(s, e - s)
                k = bisect.bisect_right(self.known, s - 1) - 1
                a = self.known[k] if k >= 0 else None
                if len(x) < 16 and a is not None and a in self.pair and (not x.strip(b'\xcc') if name == '.text' else not x.strip(b'\0')):
                    y = self.b.data(self.pair[a] + (s - a), len(x))
                    if x == y:
                        self.same['filler bytes'] += len(x)
                        continue
                    z = self.b.data(self.pair[a] + (s - a), 1)
                    if (z == x[:1]) or not y or y[:1] != x[:1]:
                        # the next item starts earlier or later, because the item before it stands at another place
                        if (self.pair[a] - a) % 16 == 0 and all(c in (0, 0xcc) for c in y):
                            self.add(s, name, 'filler', f'{len(x)} bytes after {self.label.get(a, hex(a))} are not the same filler')
                            continue
                blind += e - s
                if e - s >= 16:
                    self.add(s, name, 'NOT COMPARED', f'{s:#x} to {e:#x}: {e - s} bytes that no paired item covers')
            if blind:
                self.blind[name] = blind

    def run(self):
        self.blind = {}
        self.items()
        self.run_code()
        self.run_data()
        self.run_literals()
        self.known = sorted(self.pair)
        self.run_imports()
        self.run_rest()
        self.run_filler()
        if self.o.b != self.b.b and not [f for f in self.found if f[2] != 'NOT COMPARED']:
            bad = [i for i in range(min(len(self.o.b), len(self.b.b))) if self.o.b[i] != self.b.b[i]] or [min(len(self.o.b), len(self.b.b))]
            self.add(bad[0], 'file', 'unnamed', f'{len(bad)} bytes of the files differ, first at file offset {bad[0]:#x}, and no check says why')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('built')
    ap.add_argument('map')
    ap.add_argument('--original', default=os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    ap.add_argument('--first', type=int, default=20)
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--tsv')
    a = ap.parse_args()
    if hashlib.sha1(open(a.original, 'rb').read()).hexdigest() != extract_data.SHA1:
        print(f'{a.original} is not the FROGGER.EXE this is made for')
        sys.exit(2)
    d = Diff(a.original, a.built, a.map)
    d.run()
    found = sorted(d.found, key=lambda f: (f[2] == 'NOT COMPARED', f[1] != 'headers', f[0]))
    if a.tsv:
        with open(a.tsv, 'w') as f:
            f.write('address\tsection\tkind\twhat\n' + ''.join(f'{at:06x}\t{s}\t{k}\t{t}\n' for at, s, k, t in found))
    real = [f for f in found if f[2] != 'NOT COMPARED']
    for at, sec, kind, text in real[:None if a.all else a.first]:
        print(f'{at:08x} {sec:8} {kind}: {text}')
    if not a.all and len(real) > a.first:
        print(f'... and {len(real) - a.first} more (--all)')
    totals = collections.Counter((s, k) for _, s, k, _ in found)
    print('\nTotals:')
    for (sec, kind), n in sorted(totals.items()):
        print(f'  {sec:8} {kind:22} {n}')
    print('NOT COMPARED, bytes that no paired item covers: ' + (', '.join(f'{k} {n}' for k, n in d.blind.items()) or 'none'))
    print('The same: ' + ', '.join(f'{n} {k}' for k, n in d.same.items()))
    print('Bytes that differ, each section compared from its start (so everything behind a move counts):')
    mine = {s[0]: s for s in d.b.secs}
    for name, va, vs, _, rs, _ in d.o.secs:
        x = d.o.data(va, min(vs, rs))
        y = d.b.data(mine[name][1], min(mine[name][2], mine[name][4])) if name in mine else b''
        print(f'  {name:8} {sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y)):7} of {len(x):7}' + (f', the built one has {len(y)}' if len(x) != len(y) else ''))
    identical = d.o.b == d.b.b
    print('The two files have the same bytes. That says nothing about how the built one was made: build.py does'
          if identical else 'The files are NOT identical')
    sys.exit(0 if identical else 1)


if __name__ == '__main__':
    main()
