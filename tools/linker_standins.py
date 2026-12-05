#!/usr/bin/env python3
"""Linker stand-ins. THEY ARE NOT RECOVERED CODE, and they are no evidence of what the original code was.

LINK drops functions that nothing calls (/OPT:REF), but a dropped function still leaves traces: it can change the order
in which library members and imports load, which copy of a text is kept, and how much space .reloc gets. Some functions
of the original were dropped like that. A few are rebuilt from another build (tools/dropped_check.py), and LINK drops them
too, so they need no row here. The code of the others isn't known, so the recovered source doesn't give the original exe.
Each row of config/linker_standins.tsv stands for one such trace that is left. The rows were chosen so that the exe fits. Other
rows give the same bytes (linker_standins_test.py shows two other sets), so they say nothing about the dropped code.

build.py links twice with the same objects: A without this tool, and B with the stand-ins, in a folder of its own.
Only copies of object files change, before the link. The table's columns:
  kind        name    an undefined name in the object's symbol table. Nothing refers to it: no code, no data, no address field
              text    a copy of a string constant that another of our objects has too. LINK keeps the first one, so this copy
                      is the one in B's exe, and its bytes (3 in all, for "-" and "") do come from the stand-ins
              fields  address fields in a data section of linker_standins.obj that nothing refers to: LINK drops it
  object      the object whose copy changes
  place       name: first, last, before:NAME or after:NAME (of the external names in the symbol table). Rows with the
              same place keep the table's order. text: before:'TEXT' (the string constant that comes next)
  what        the name, the text in quotes, or the number of address fields
  stands_for  the trace in the exe
  evidence    for the row's PLACE, never for any code: shown, likely, open or ARBITRARY (chosen only to fit; the whole row for the fields)
  arbitrary   what was simply chosen
After every link, B is measured against A, and refused (build.py: status 2) when
- an input differs in anything but what the rows add: a changed object without it has to be A's object again
- the maps don't list the same names from the same objects (except the copied texts), or the size of .bss differs
- the imports or the number of address fields in .reloc differ
- other bytes than the copied texts come from the stand-ins. This is measured, not assumed: a third link has every byte changed in
  the stand-ins' sections and in each library member that only B loads. The bytes that differ in its exe come from them.
Usage: linker_standins.py    checks the table and counts its rows
"""
import ast
import collections
import os
import re
import shutil
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import attach  # noqa: E402
import linkorder  # noqa: E402
import linkref  # noqa: E402
import relocs  # noqa: E402

TABLE = os.path.join(ROOT, 'config/linker_standins.tsv')
COLUMNS = ['kind', 'object', 'place', 'what', 'stands_for', 'evidence', 'arbitrary']
EVIDENCE = ['shown', 'likely', 'open', 'ARBITRARY']
OBJECT, FIELDS = 'linker_standins.obj', '_LINKER_STANDIN_FIELDS_not_code'
DATA = 0xc0301040                   # initialized data, COMDAT, 4-byte alignment, read and write: what VC gives a string constant
MARK = 0x5a
Row = collections.namedtuple('Row', COLUMNS)


class Refused(Exception):
    pass


def stop(text):
    raise Refused('linker stand-ins: ' + text)


def read(path=TABLE):
    with open(path) as f:
        path = os.path.relpath(path, ROOT)
        lines = [x.rstrip('\n').split('\t') for x in f if x.strip() and not x.startswith('#')]
    if not lines or lines[0] != COLUMNS:
        stop(f'{path}: the first row has to be: {" ".join(COLUMNS)}')
    for x in lines[1:]:
        if len(x) != len(COLUMNS) or not all(v.strip() for v in x):
            stop(f'{path}: every column has to be filled in: {x}')
        if x[0] not in ('name', 'text', 'fields'):
            stop(f'{path}: not a kind of row: {x}')
        if x[5] not in EVIDENCE:
            stop(f'{path}: the evidence has to be one of {", ".join(EVIDENCE)}: {x}')
    if len(lines) < 2:
        stop(f'{path} has no rows')
    return [Row(*x) for x in lines[1:]]


def summary(rows):
    """What every result line of B says"""
    kinds, how = collections.Counter(r.kind for r in rows), collections.Counter(r.evidence for r in rows)
    count = sum(int(r.what) for r in rows if r.kind == 'fields')
    return (f'{len(rows)} linker stand-ins, which are NOT recovered code ({kinds["name"]} names, {kinds["text"]} texts, {count} address '
            f'fields in {kinds["fields"]} row{"s" * (kinds["fields"] != 1)}; evidence for their places: '
            + ', '.join(f'{how[k]} {k}' for k in EVIDENCE) + '; the list: config/linker_standins.tsv)')


class Object:
    """A COFF object. Each symbol is one list with its auxiliary records, so that others can be put in between."""
    def __init__(self, path):
        with open(path, 'rb') as f:
            raw = f.read()
        self.path, self.file = path, os.path.basename(path)
        self.secs, records, strings, self.stamp = attach.parse(raw)
        self.strings, self.symbols, self.at, i = bytearray(strings), [], {}, 0
        while i < len(records):
            aux = records[i][17]
            entry = [bytearray(x) for x in records[i:i + 1 + aux]]
            _, sec, typ, cls = struct.unpack_from('<IhHB', entry[0], 8)
            if cls == 105 or aux and not (cls == 103 or cls == 3 and sec > 0 and not typ):
                stop(f'{self.file}: a kind of symbol that this tool does not know')
            self.at[i] = entry
            self.symbols.append(entry)
            i += 1 + aux
        self.fixed = [[(off, self.at[s], typ) for off, s, typ in rel] for _, _, _, rel, _ in self.secs]
        if len(self.strings) != struct.unpack_from('<I', self.strings)[0] or b''.join(self.lines()) != b''.join(records):
            stop(f'{self.file}: this tool can not read it')

    def lines(self):
        return [bytes(x) for e in self.symbols for x in e]

    def name(self, entry):
        return attach.name_of(bytes(entry[0]), bytes(self.strings))

    def external(self):
        return [e for e in self.symbols if e[0][16] == 2]

    def record(self, name, section, cls=2):
        raw = name.encode('latin1')
        if len(raw) > 8:
            field = struct.pack('<II', 0, len(self.strings))
            self.strings += raw + b'\0'
            struct.pack_into('<I', self.strings, 0, len(self.strings))
        else:
            field = raw.ljust(8, b'\0')
        return bytearray(field + struct.pack('<IhHBB', 0, section, 0, cls, 0))

    def constants(self):
        """{text: (its symbol, its section number)} for the string constants"""
        out = {}
        for e in self.external():
            sec = struct.unpack_from('<h', e[0], 12)[0]
            if self.name(e).startswith('??_C@_0') and sec > 0 and self.secs[sec - 1][4] == DATA:
                out[self.secs[sec - 1][2].decode('latin1')] = e, sec
        return out

    def find(self, name):
        hits = [e for e in self.external() if self.name(e) == name]
        if len(hits) != 1:
            stop(f'{self.file} has {name} {len(hits)} times, not once')
        return hits[0]

    def add_name(self, row):
        if any(self.name(e) == row.what for e in self.symbols):
            stop(f'{self.file} has {row.what} already')
        return [self.record(row.what, 0)]

    def index(self, place):
        """where a name goes in the list of symbols"""
        how, _, name = place.partition(':')
        if how in ('first', 'last') and not name:
            e = self.external()[0 if how == 'first' else -1]
        elif how in ('before', 'after') and name:
            e = self.find(name)
        else:
            stop(f'{self.file}: not a place for a name: {place}')
        k = next(i for i, x in enumerate(self.symbols) if x is e)
        return k if how in ('first', 'before') else k + 1

    def add_text(self, place, text, section, name):
        """a string constant's section, in front of another one's, and its two symbols"""
        if not place.startswith(("before:'", 'before:"')) or ast.literal_eval(place[7:]) + '\0' not in self.constants():
            stop(f'{self.file}: not a place for a text: {place}')
        if any(self.name(e) == name for e in self.symbols):
            stop(f'{self.file} has {text} already')
        _, n = self.constants()[ast.literal_eval(place[7:]) + '\0']
        for e in self.symbols:
            sec = struct.unpack_from('<h', e[0], 12)[0]
            if sec >= n:
                struct.pack_into('<h', e[0], 12, sec + 1)
            if e[0][16] == 3 and sec > 0 and len(e) > 1:            # the section that this section goes with
                other = struct.unpack_from('<H', e[1], 12)[0]
                if other >= n:
                    struct.pack_into('<H', e[1], 12, other + 1)
        self.secs.insert(n - 1, section)
        self.fixed.insert(n - 1, [])
        own = self.record('.data', n, 3)
        own[17] = 1
        k = next(i for i, e in enumerate(self.symbols) if e[0][16] == 3 and struct.unpack_from('<h', e[0], 12)[0] == n + 1)
        self.symbols[k:k] = [[own, bytearray(struct.pack('<IHHIHB3x', section[1], 0, 0, 0, 0, 2))], [self.record(name, n)]]

    def content(self, names=(), sections=()):
        """Everything in the object, without these undefined names and these sections (with their symbols)"""
        def number(sec):
            return sec - sum(0 < s < sec for s in sections)
        kept, out = {}, []
        for e in self.symbols:
            value, sec, typ, cls = struct.unpack_from('<IhHB', e[0], 8)
            if sec in sections or (value, sec, cls) == (0, 0, 2) and self.name(e) in names:
                continue
            kept[id(e)] = len(out)
            more = [bytes(x) for x in e[1:]]
            if cls == 3 and sec > 0 and more:
                more[0] = more[0][:12] + struct.pack('<H', number(struct.unpack_from('<H', more[0], 12)[0])) + more[0][14:]
            out.append((self.name(e), value, number(sec), typ, cls, more))
        return out, [(name, size, data, flags, [(off, kept.get(id(e)), typ) for off, e, typ in rel])
                     for n, ((name, size, data, _, flags), rel) in enumerate(zip(self.secs, self.fixed), 1) if n not in sections]

    def write(self, path=None):
        place, k = {}, 0
        for e in self.symbols:
            place[id(e)] = k
            k += len(e)
        pos, head, body = 20 + 40 * len(self.secs), b'', b''
        for (name, size, data, _, flags), rel in zip(self.secs, self.fixed):
            at = pos + len(body) if data else 0
            body += data or b''
            at_rel = pos + len(body) if rel else 0
            body += b''.join(struct.pack('<IIH', off, place[id(e)], typ) for off, e, typ in rel)
            head += struct.pack('<8sIIIIIIHHI', name, 0, 0, size, at, at_rel, 0, len(rel), 0, flags)
        first = struct.pack('<HHIIIHH', 0x14c, len(self.secs), self.stamp, pos + len(body), k, 0, 0)
        with open(path or self.path, 'wb') as f:
            f.write(first + head + body + b''.join(self.lines()) + bytes(self.strings))


def fields(count):
    """An object with address fields that point at their own section. Nothing refers to it, so LINK drops it."""
    if not 0 < count < 16384:
        stop(f'{count} address fields in one section')
    rel = b''.join(struct.pack('<IIH', 4 * i, 2, 6) for i in range(count))
    data = bytes(4 * count)
    head = struct.pack('<HHIIIHH', 0x14c, 1, 0, 60 + len(data) + len(rel), 3, 0, 0)
    head += struct.pack('<8sIIIIIIHHI', b'.data', 0, 0, len(data), 60, 60 + len(data), 0, count, 0, DATA)
    symbols = b'.data\0\0\0' + struct.pack('<IhHBB', 0, 1, 0, 3, 1) + struct.pack('<IHHIHB3x', len(data), count, 0, 0, 0, 2)
    symbols += struct.pack('<IIIhHBB', 0, 4, 0, 1, 0, 2, 0)
    name = FIELDS.encode() + b'\0'
    return head + data + rel + symbols + struct.pack('<I', 4 + len(name)) + name


def apply(rows, folder):
    """Change the copies of the objects in the folder. Returns the objects to add to the link."""
    files = sorted(f for f in os.listdir(folder) if f.endswith('.obj'))
    if OBJECT in files:
        stop(f'{OBJECT} is there already')
    ours = {f: Object(os.path.join(folder, f)) for f in files if f[0] == 'u'}
    defined = {o.name(e) for o in ours.values() for e in o.external() if struct.unpack_from('<Ih', e[0], 8) != (0, 0)}
    changed, done = sorted({r.object for r in rows if r.kind != 'fields'}), []
    for name in changed:
        if name not in ours:
            stop(f'{name} is not one of our objects')
    for r in rows:                          # each text's source is read before anything changes
        if r.kind == 'text':
            found = []
            for other, o in ours.items():
                if other != r.object and ast.literal_eval(r.what) + '\0' in o.constants():
                    e, sec = o.constants()[ast.literal_eval(r.what) + '\0']
                    if o.fixed[sec - 1]:
                        stop(f'{r.what} in {other} has address fields')
                    found.append((o.name(e), tuple(o.secs[sec - 1][:3]), o.secs[sec - 1][4]))
            if len(set(found)) != 1:
                stop(f'{r.what} is in our other objects in {len(set(found))} forms, not in one')
            done.append((r, found[0]))
        elif r.kind == 'name' and r.what in defined:
            stop(f'{r.what} is defined in our own objects, so it is no stand-in for dropped code')
    for name in changed:
        obj = ours[name]
        for r, (symbol, (sec, size, data), flags) in done:
            if r.object == name:
                obj.add_text(r.place, r.what, [sec, size, data, [], flags], symbol)
        puts = collections.defaultdict(list)            # every place is looked up before a name is added
        for r in rows:
            if r.object == name and r.kind == 'name':
                puts[obj.index(r.place)].append(obj.add_name(r))
        for k in sorted(puts, reverse=True):
            obj.symbols[k:k] = puts[k]
        obj.write()
    count = [r for r in rows if r.kind == 'fields']
    if any((r.object, r.place) != (OBJECT, 'last') or not r.what.isdigit() for r in count):
        stop(f'a number of fields goes in {OBJECT}, last')
    if not count:
        return []
    with open(os.path.join(folder, OBJECT), 'wb') as f:
        f.write(fields(sum(int(r.what) for r in count)))
    return [OBJECT]


def library(folder, name):
    """The library that LINK reads: the folder's own comes first"""
    own = [f for f in os.listdir(folder) if f.upper() == name.upper()]
    return linkorder.Library(os.path.join(folder, own[0]) if own else os.path.join(linkorder.LIBDIR, name))


def only_in(alone, folder):
    """{library: [the places of the members that only the second link loads]} (linkorder.py's model)"""
    out = collections.defaultdict(list)
    sets = []
    for where in (alone, folder):
        libs, loads = {}, set()
        for lib, _, name in linkorder.simulate(where):
            if lib not in libs:
                libs[lib] = library(where, lib)
            loads.add((lib, libs[lib].members[libs[lib].index[name]][0] if lib in ('GAME.LIB', 'CDAUDIO.LIB') else libs[lib].index[name]))
        sets.append(loads)
    for lib, at in sorted(sets[1] - sets[0]):
        if isinstance(at, str):
            stop(f'{at} of our own {lib} is loaded only because of the stand-ins')
        out[lib].append(at)
    return out


def mark(rows, folder, more):
    """Change every byte of the sections that the stand-ins add, and of the library members in `more`, in this folder"""
    for name in sorted({r.object for r in rows if r.kind == 'text'}):
        obj = Object(os.path.join(folder, name))
        for r in rows:
            if r.object == name and r.kind == 'text':
                _, n = obj.constants()[ast.literal_eval(r.what) + '\0']
                obj.secs[n - 1][2] = bytes(x ^ MARK for x in obj.secs[n - 1][2])
        obj.write()

    def change(raw, start):
        count, opt = struct.unpack_from('<H', raw, start + 2)[0], struct.unpack_from('<H', raw, start + 16)[0]
        for i in range(count):
            name, _, _, size, at = struct.unpack_from('<8sIIII', raw, start + 20 + opt + 40 * i)
            if at and not name.startswith((b'.drectve', b'.debug')):
                for k in range(start + at, start + at + size):
                    raw[k] ^= MARK
    if os.path.exists(os.path.join(folder, OBJECT)):
        with open(os.path.join(folder, OBJECT), 'r+b') as f:
            raw = bytearray(f.read())
            change(raw, 0)
            f.seek(0)
            f.write(raw)
    for lib, places in more.items():
        raw = bytearray(library(folder, lib).raw)
        for at in places:
            change(raw, at + 60)
        own = [f for f in os.listdir(folder) if f.upper() == lib.upper()]
        with open(os.path.join(folder, own[0] if own else lib), 'wb') as f:
            f.write(raw)


def link(rows, alone, folder, run, marked=None):
    """Copy A's inputs to a new folder, add the stand-ins and link. run(program, argument, folder) -> (exit status, text)"""
    os.makedirs(folder)
    for f in os.listdir(alone):
        if f.endswith(('.obj', '.lib', '.res', '.rsp')):
            shutil.copy(os.path.join(alone, f), folder)
    added = apply(rows, folder)
    if marked is not None:
        mark(rows, folder, marked)
    for rsp in sorted(f for f in os.listdir(folder) if f.endswith('_lib.rsp')):
        with open(os.path.join(folder, rsp)) as f:
            members = f.read().split()
        if any(r.object in members for r in rows):
            code, text = run('LIB.EXE', '@' + rsp, folder)
            if code:
                stop(f'LIB could not make the library of {rsp}: {text[-300:]}')
    with open(os.path.join(folder, 'link.rsp')) as f:
        lines = f.read().split('\n')
    if lines.count('frogger.res') != 1:
        stop('link.rsp has no frogger.res, or more than one')
    k = lines.index('frogger.res')          # behind the last object
    with open(os.path.join(folder, 'link.rsp'), 'w') as f:
        f.write('\n'.join(lines[:k] + added + lines[k:]))
    code, text = run('LINK.EXE', '@link.rsp', folder)
    if code or not os.path.exists(os.path.join(folder, 'frogger.exe')):
        stop(f'LINK, exit status {code}: {text[-300:]}')


def same_inputs(rows, alone, folder):
    """Only what the rows name may differ between the inputs of the two links."""
    def data(where, name):
        with open(os.path.join(where, name), 'rb') as f:
            return f.read()
    a, b = ({f for f in os.listdir(d) if f.endswith(('.obj', '.lib', '.res', '.rsp'))} for d in (alone, folder))
    new = {OBJECT} if any(r.kind == 'fields' for r in rows) else set()
    if b != a | new or OBJECT in a:
        stop(f'the two links do not have the same files: {sorted(a ^ b)}')
    changed = {r.object for r in rows} - {OBJECT}
    for f in sorted(a - changed):
        if f == 'link.rsp':
            if [x for x in data(folder, f).decode().split() if x != OBJECT] != data(alone, f).decode().split():
                stop('the two links do not have the same link.rsp')
        elif data(alone, f) != data(folder, f):
            x, y = (linkorder.Library(os.path.join(d, f)).members.values() if f.endswith('.lib') else [] for d in (alone, folder))
            x, y = ([(n, linkref.mask(m)[0]) for n, m in z] for z in (x, y))
            own = {n: linkref.mask(data(folder, n))[0] for n in changed}       # the library has to have the changed object itself
            if not x or [(n, own.get(n, m)) for n, m in x] != y:
                stop(f'{f} differs between the two links')
    for f in sorted(changed):               # a changed object without what the rows add has to be A's again
        one, two = (Object(os.path.join(d, f)) for d in (alone, folder))
        names = [r.what for r in rows if r.object == f and r.kind == 'name']
        texts = [two.constants()[t][1] for t in (ast.literal_eval(r.what) + '\0' for r in rows if r.object == f and r.kind == 'text')]
        if one.content() != two.content(names, texts):
            stop(f'{f} differs from A\'s in more than what the rows add')
    if new and data(folder, OBJECT) != fields(sum(int(r.what) for r in rows if r.kind == 'fields')):
        stop(f'{OBJECT} has something else than the address fields')


def facts(folder):
    """(the names in the map with their objects, the size of .bss, the imports, the number of address fields, the exe)"""
    names, bss = collections.Counter(), None
    with open(os.path.join(folder, 'frogger.map'), encoding='latin1') as f:
        for line in f:
            m = re.match(r' [0-9a-f]{4}:[0-9a-f]{8} {2,}(\S+) +([0-9a-f]{8}) (?:f| ) (?:i )?\s*(\S.*)?$', line.rstrip())
            if m:
                names[m.group(1), (m.group(3) or '').lower()] += 1
            elif re.match(r' [0-9a-f]{4}:[0-9a-f]{8} [0-9a-f]{8}H \.bss ', line):
                bss = line.split()[1]
    exe = relocs.Exe(os.path.join(folder, 'frogger.exe'))
    at, imports = 0x400000 + struct.unpack_from('<I', exe.b, struct.unpack_from('<I', exe.b, 0x3c)[0] + 24 + 104)[0], []
    while any(exe.bytes(at, 20)):
        dll, slot = 0x400000 + exe.u32(at + 12), 0x400000 + exe.u32(at + 16)
        while slot in exe.imports:
            imports.append((exe.bytes(dll, 32).split(b'\0')[0], exe.imports[slot]))
            slot += 4
        at += 20
    return names, bss, sorted(imports, key=str), len(exe.fixups), exe


def reloc_section(exe):
    """(size in memory, address, size in the file, place in the file) of .reloc"""
    pe = struct.unpack_from('<I', exe.b, 0x3c)[0]
    first, count = pe + 24 + struct.unpack_from('<H', exe.b, pe + 20)[0], struct.unpack_from('<H', exe.b, pe + 6)[0]
    return next(struct.unpack_from('<4I', exe.b, first + 40 * i + 8) for i in range(count) if exe.b[first + 40 * i:].startswith(b'.reloc'))


def measure(rows, alone, folder, marked, run):
    """Stop if anything but the copied texts got into B's exe. Returns the bytes that come from the stand-ins, [(address, the text)],
    and the unused bytes at the end of .reloc, all zero, in both exes. `marked` is a new folder for the third link."""
    same_inputs(rows, alone, folder)
    (names, bss, imports, count, first), (names_b, bss_b, imports_b, count_b, exe) = facts(alone), facts(folder)
    if len(names) < 1000 or not bss or len(imports) < 100 or not count:
        stop('the first link can not be read')
    copied = {}                             # {a copied text's name: (the object it comes from now, its bytes)}
    for r in rows:
        if r.kind == 'text':
            obj = Object(os.path.join(folder, r.object))
            copied[obj.name(obj.constants()[ast.literal_eval(r.what) + '\0'][0])] = r.object, ast.literal_eval(r.what).encode('latin1') + b'\0'
    lost, new = names - names_b, names_b - names
    allowed = collections.Counter((n, o) for n, (o, _) in copied.items())
    if new != allowed or sorted(n for n, _ in lost.elements()) != sorted(copied):
        stop('the exes do not have the same names from the same objects (apart from the copied texts): '
             f'only with the stand-ins {sorted(new - allowed)[:4]}, only without {sorted(x for x in lost if x[0] not in copied)[:4]}')
    if (bss, imports, count) != (bss_b, imports_b, count_b):
        stop(f'.bss {bss} and {bss_b}, {len(imports)} and {len(imports_b)} imports (other ones: {sorted(set(imports) ^ set(imports_b), key=str)[:4]}), '
             f'{count} and {count_b} address fields in .reloc: they have to be the same without and with the stand-ins')
    link(rows, alone, marked, run, only_in(alone, folder))
    with open(os.path.join(marked, 'frogger.exe'), 'rb') as f:
        other = f.read()
    differ = [i for i in range(min(len(other), len(exe.b))) if other[i] != exe.b[i]]
    at = {}
    with open(os.path.join(folder, 'frogger.map'), encoding='latin1') as f:
        for x in map(str.split, f):
            if len(x) > 2 and x[1] in copied and x[-1].lower() == copied[x[1]][0]:
                at[int(x[2], 16)] = copied[x[1]][1]
    want = [exe.off(a) + k for a, text in sorted(at.items()) for k in range(len(text))]
    if len(at) != len(copied) or any(exe.bytes(a, len(t)) != t for a, t in at.items()) or len(other) != len(exe.b) or differ != want:
        stop(f'{len(differ)} bytes of the exe come from the stand-ins, and only the {len(want)} of the copied texts may '
             f'(the first file offsets: {" ".join(map(hex, differ[:8]))})')
    unused = []
    for e in (first, exe):
        pe = struct.unpack_from('<I', e.b, 0x3c)[0]
        used, (size, _, length, start) = struct.unpack_from('<I', e.b, pe + 24 + 96 + 44)[0], reloc_section(e)
        if any(e.b[start + used:start + length]):
            stop("the unused part of .reloc is not zero")
        unused.append(size - used)
    return sorted(at.items()), unused


if __name__ == '__main__':
    try:
        print(summary(read()))
    except Refused as e:
        print(e)
        sys.exit(2)
