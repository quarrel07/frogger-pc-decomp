#!/usr/bin/env python3
"""Compare the functions that v3.0e's linker dropped (as far as we know) with the press build of July 21, 1997.

Usage: dropped_check.py [--fault]
LINK drops functions that nothing calls, so v3.0e's exe doesn't have them, and their code can't be recovered from it.
The press build was linked with its unused functions kept. These few were rebuilt from ITS machine code. They are no
v3.0e matches: they don't count in the 1198, check.py doesn't read their marker, and this tool says nothing about the
code that v3.0e's own object had. It may have been different, or not there. In FROGGER each one has this marker:
    /* One line: what supports it in v3.0e. */
    /* DROPPED, from the press build of July 21, 1997: 0x0040b040 */
    void OpenDebugConsole(void)
config/dropped.tsv lists them, with what supports each one in v3.0e and what speaks against it. Its columns:
  kind      function  a function with the marker. how: the compiler options that fit its file
            pair      a name in our C and its address in press. how, and what this tool checks:
                      code:NAME    our function NAME of this file, with the same options, is in press byte for byte at one
                                   place only, and has this name there (or is this name). Its other fields aren't compared
                      around:A=B   the code around the field at A in press and the one at B in v3.0e is the same for 40
                                   bytes or more (address fields left out), and at no other place in press
                      bytes:N      the N starting bytes are the same in both exes, and only there in each one
                      order        values and order only. NOT CHECKED, so it's only "likely"
  name, build, address (in press), file, how
  evidence  a pair: shown or likely. A function: how sure it is that v3.0e's object had it (very likely or likely)
  why, against    what supports that, and what speaks against it
Each function is compiled in its whole file, as it stands (no names are added), but without /G5. Checked: the exact size,
every byte, where the address fields are (press's own .reloc), and what each one points at:
- imports by name, in press's import table
- C runtime functions by their code in LIBC.LIB (address fields left out)
- the other functions of this kind by their addresses, and any other name by its pair (above)
It also refuses a function that has a v3.0e address, or that code outside of these functions refers to.
Not checked: what "order" says, values in press that the C doesn't set, whether the names are right, and all of v3.0e's side.
It needs game/press/FROGGER_PRESS.EXE. The debug records behind its last section are zero in this copy (they were never
read). The normal build and the other checks don't need it. Each compile goes to a new numbered folder in
out/dropped_check, and nothing is deleted.
--fault also plants faults, in memory and in the copies that it compiles: each one has to be refused for its own reason.
Exit status: 0 everything is as listed, 1 something differs (or a fault isn't found), 2 the press exe isn't there, or is another file.
"""
import bisect
import glob
import hashlib
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import check  # noqa: E402
import libmatch  # noqa: E402
import linkorder  # noqa: E402
import match  # noqa: E402
import relocs  # noqa: E402

PRESS = os.path.join(ROOT, 'game/press/FROGGER_PRESS.EXE')
SHA1 = 'd03e93d97ae2ab6eb4e5e39f0282ba9bbc3a7ed8'
ORIGINAL = '21ffafadac6f79ef850b72919cc1152276bf86d9'
TABLE = os.path.join(ROOT, 'config/dropped.tsv')
WORK = os.path.join(ROOT, 'out/dropped_check')
COLUMNS = ['kind', 'name', 'build', 'address', 'file', 'how', 'evidence', 'why', 'against']
OTHERS = ['/O2 /G5', '/O2 /G3', '/O2 /G4', '/O2 /G6', '/Ox', '/O1']         # other options, only printed
MARKER = re.compile(r'/\*[^\n]*v3\.0e[^\n]*\*/[ \t]*\n/\* DROPPED, from the press build of July 21, 1997: 0x([0-9a-f]{8}) \*/\n'
                    r'[^\n{;(]*?\b(\w+)\s*\(')


def rows_of(text):
    rows = [x.split('\t') for x in text.splitlines() if x.strip() and not x.startswith('#')]
    if not rows or rows[0] != COLUMNS or any(len(r) != len(COLUMNS) or not all(v.strip() for v in r) for r in rows):
        raise SystemExit(f'config/dropped.tsv: every row needs these columns, all filled in: {" ".join(COLUMNS)}')
    return [dict(zip(COLUMNS, r)) for r in rows[1:]]


def wrong_file(raw):
    got = hashlib.sha1(raw).hexdigest()
    return '' if got == SHA1 else (f'NOT CHECKED: game/press/FROGGER_PRESS.EXE has SHA-1 {got}, not {SHA1}. That is the press exe with the '
                                   f'debug records behind its last section set to zero (the original file has {ORIGINAL})')


def compiled(text, name, options):
    """The object of this text, in a new numbered folder"""
    os.makedirs(WORK, exist_ok=True)
    n = len(os.listdir(WORK))
    while True:
        folder = os.path.join(WORK, f'{n:05d}')
        try:
            os.mkdir(folder)
            break
        except FileExistsError:
            n += 1
    src, obj = os.path.join(folder, name), os.path.join(folder, name[:-2] + '.obj')
    with open(src, 'w', encoding='latin1', newline='') as f:
        f.write(text)

    def z(path):
        return 'Z:' + path.replace('/', '\\')
    r = subprocess.run([os.path.join(ROOT, 'tools/vcnative.sh'), 'CL.EXE', *check.FLAGS, *options.split(), '/I' + z(os.path.join(ROOT, 'FROGGER')),
                        '/Fo' + z(obj), z(src)], cwd=folder, capture_output=True, text=True, timeout=60, env=dict(os.environ, TMPDIR=WORK))
    if r.returncode or not os.path.exists(obj) or not os.path.getsize(obj):
        raise SystemExit(f'{name} does not compile with {options}: {r.stdout[-400:]}')
    return match.Coff(obj)


class Checker:
    def __init__(self, rows, texts, press, v3, symbols=''):
        self.rows, self.texts, self.press, self.v3 = rows, texts, press, v3
        self.functions = {r['name']: r for r in rows if r['kind'] == 'function'}
        self.symbols = symbols
        self.bad, self.notes, self.objects = [], [], {}
        _, rva, size, _ = press.secs[0]
        self.start, self.code = relocs.BASE + rva, press.bytes(relocs.BASE + rva, size)
        self.sorted = {exe: sorted(exe.fixups) for exe in (press, v3)}
        self.library = {}

    def object(self, file, options):
        key = file, options
        if key not in self.objects:
            self.objects[key] = compiled(self.texts[file], file, options)
        return self.objects[key]

    def address(self, name):
        """the v3.0e address of a name in our C, or None"""
        m = re.search(r'_(?:00)?([0-9a-f]{6})$', name)
        return int(m.group(1), 16) if m else relocs.names()[1].get(name)

    def function(self, coff, name):
        """-> (its code, masked places, fields), or None"""
        try:
            masks = coff.function(name)[1]
        except SystemExit:
            return None
        return None if coff.found_twice else (bytes(coff.found_code), masks, coff.found_relocs)

    def target(self, at, off, typ, addend):
        v = self.press.u32(at + off)
        return ((at + off + 4 if typ == 0x14 else 0) + v - addend) & 0xffffffff

    def places(self, code, masks):
        """where this code is in press (its address fields can be anything)"""
        found = re.finditer(b'(?s)(?=' + b''.join(b'.' if i in masks else re.escape(code[i:i + 1]) for i in range(len(code))) + b')', self.code)
        return [self.start + m.start() for m in found if not (self.start + m.start()) % 16]

    def around(self, exe, at, n=40):
        """the code around a field, with every address field set to 0"""
        out, fields = bytearray(exe.bytes(at - n, 2 * n + 4)), self.sorted[exe]
        for f in fields[bisect.bisect_left(fields, at - n - 3):bisect.bisect_left(fields, at + n + 4)]:
            for k in range(max(0, f - at + n), min(len(out), f - at + n + 4)):
                out[k] = 0
        return bytes(out[:n]), bytes(out[n + 4:])

    def pair(self, r):
        """'' or why the pair's evidence isn't there"""
        how, _, what = r['how'].partition(':')
        name, at, v3 = r['name'], int(r['address'], 16), self.address(r['name'])
        if r['evidence'] != ('likely' if how == 'order' else 'shown'):
            return 'a pair by order is likely, and any other pair is shown'
        if how == 'order':
            return ''
        if how == 'code':
            row = next((f for f in self.functions.values() if f['file'] == r['file']), None)
            got = row and self.function(self.object(r['file'], row['how']), what)
            if not got:
                return f'{r["file"]} has no function {what}, or no function of this kind'
            code, masks, fields = got
            found = self.places(code, masks)
            if len(found) != 1 or len(code) - len(masks) < 6:
                return f'{what} is in press at {len(found)} places, or has too few bytes'
            if not self.exact(found[0], len(code)) or self.fields(found[0], len(code)) != {o for o, _, t, _ in fields if t == 6}:
                return f'{what} has another size or other places of its address fields in press'
            values = [found[0]] if what == name else []
            values += [self.target(found[0], o, t, a) for o, s, t, a in fields if s and relocs.cname(s['name']) == name]
            # in a few bytes of code, another name says more: every import has to be the right one
            for o, s, t, a in fields:
                if s and s['name'].startswith('__imp_') and self.press.imports.get(self.target(found[0], o, t, a)) != relocs.cname(s['name'][6:]):
                    return f'{what} at {found[0]:#x} in press has another import'
            return '' if set(values) == {at} else f'{what} in press says {sorted(map(hex, set(values)))}'
        if how == 'around':
            a, b = (int(x, 16) for x in what.split('='))
            if a not in self.press.fixups or b not in self.v3.fixups or (self.press.u32(a), self.v3.u32(b)) != (at, v3):
                return f'{what}: these two fields do not point at {at:#x} and {v3:#x}'
            want = self.around(self.v3, b)

            def same(x):
                one = self.around(self.press, x)
                left = next((k for k in range(40) if one[0][39 - k] != want[0][39 - k]), 40)
                return left + next((k for k in range(40) if one[1][k] != want[1][k]), 40)
            good = [f for f in self.press.fixups if self.start + 40 <= f < self.start + len(self.code) - 44 and same(f) >= 40]
            return '' if good == [a] else f'the same code is around {len(good)} fields in press: {[hex(x) for x in good[:4]]}'
        if how == 'bytes':
            n = int(what)
            one, two = self.press.bytes(at, n), self.v3.bytes(v3, n) if v3 else None
            if not one or one != two or not any(one):
                return f'the {n} bytes are not the same, or all zero'
            counts = [len(re.findall(b'(?s)(?=' + re.escape(one) + b')', x.b)) for x in (self.press, self.v3)]
            return '' if counts == [1, 1] else f'these bytes are in press {counts[0]} times, and in v3.0e {counts[1]} times'
        return f'not a kind of evidence: {r["how"]}'

    def exact(self, at, size):
        """whether a function of exactly this size can be here: at a multiple of 16, with filler (int3) right in front, and behind it
        up to the next multiple of 16"""
        return not at % 16 and self.press.bytes(at - 1, 1) == b'\xcc' and set(self.press.bytes(at + size, -(at + size) % 16)) <= {0xcc}

    def fields(self, at, size):
        return {f - at for f in self.press.fixups if at <= f < at + size}

    def runtime(self, name):
        if not self.library:
            for _, obj in libmatch.ar_members(os.path.join(linkorder.LIBDIR, 'LIBC.LIB')):
                for n, code, masks in libmatch.coff_funcs(obj):
                    self.library.setdefault(n, (code, masks))
        return self.library.get(name)

    def where(self, r, coff, sym, got, typ):
        """what one address field points at -> (problem or '', note or '')"""
        name, c = sym['name'], relocs.cname(sym['name'])
        if name.startswith('__imp_'):
            real = self.press.imports.get(got)
            return (f'the import {real}, not {relocs.cname(name[6:])}' if real != relocs.cname(name[6:]) else ''), f'{relocs.cname(name[6:])}: import'
        if c in self.functions:
            want = int(self.functions[c]['address'], 16)
            return (f'{got:#x}, and {c} is at {want:#x}' if got != want else ''), f'{c}: its own row'
        v3 = self.address(c)
        rows = [x for x in self.rows if x['kind'] == 'pair' and (x['name'] == c or v3 and self.address(x['name']) == v3)]
        if len(rows) == 1:
            want = int(rows[0]['address'], 16)
            return (f'{got:#x}, and the pair of {c} says {want:#x}' if got != want else ''), \
                f'{c}: pair, {rows[0]["evidence"]}' + (' (NOT CHECKED)' if rows[0]['evidence'] != 'shown' else '')
        lib = self.runtime(name) if typ == 0x14 else None
        if lib and not rows:
            code, masks = lib
            there = self.press.bytes(got, len(code)) or b''
            same = len(there) == len(code) and all(k in masks or there[k] == code[k] for k in range(len(code)))
            return ('' if same else f'{got:#x}, which does not have the code of {c} in LIBC.LIB'), f'{c}: its code in LIBC.LIB'
        return f'{c} at {got:#x} has no pair', ''

    def compare(self, r, options):
        """-> [problems], [notes] for one function, compiled with these options"""
        at, coff = int(r['address'], 16), self.object(r['file'], options)
        got = self.function(coff, r['name'])
        if not got:
            return ['the object has no such function, or more than one'], []
        code, masks, fields = got
        there = self.press.bytes(at, len(code)) or b''
        differ = sum(1 for k in range(min(len(code), len(there))) if k not in masks and code[k] != there[k])
        if differ or len(there) != len(code):
            return [f'{differ} of its {len(code)} bytes differ'], []
        if not self.exact(at, len(code)):
            return [f'press has a function of another size, or no start, at {at:#x} ({len(code)} bytes here)'], []
        if self.fields(at, len(code)) != {o for o, _, t, _ in fields if t == 6}:
            return ['the address fields are at other places in press'], []
        bad, notes = [], []
        for off, sym, typ, addend in fields:
            if typ not in (6, 0x14) or not sym:
                bad.append(f'+{off:#x}: a kind of field that is not known')
                continue
            problem, note = self.where(r, coff, sym, self.target(at, off, typ, addend), typ)
            if problem:
                bad.append(f'+{off:#x} points at {problem}')
            notes.append(note)
        return bad, list(dict.fromkeys(notes))

    def names(self):
        """the markers, the table, v3.0e addresses, and other code that refers to these functions"""
        game = {}
        for file, text in self.texts.items():
            for m in relocs.MARKER.finditer(text):
                game[m.group(3)] = m.group(1)
            marks = [(m.group(2), m.group(1), m.span()) for m in MARKER.finditer(text)]
            for m in re.finditer(r'\bDROPPED\b', text):
                if not any(a <= m.start() < b for _, _, (a, b) in marks):
                    self.bad.append(f'{file}, line {text.count(chr(10), 0, m.start()) + 1}: a DROPPED marker that can not be read '
                                    '(it needs a one-line comment about v3.0e in front of it, and the function on the next line)')
            for name, at, _ in marks:
                row = self.functions.get(name)
                if not row or (row['address'], row['file']) != (at, file):
                    self.bad.append(f'{name} (0x{at} in {file}): config/dropped.tsv does not list it like this')
            for r in self.functions.values():
                count = [n for n, _, _ in marks].count(r['name'])
                if r['file'] == file and count != 1:
                    self.bad.append(f'{r["name"]}: {count} markers in {file}')
                if r['file'] != file and re.search(rf'\b{r["name"]}\b', text):
                    self.bad.append(f'{r["name"]}: {file} refers to it')
        for r in self.rows:
            if r['kind'] not in ('function', 'pair') or r['build'] != 'press' or r['file'] not in self.texts or \
                    not re.fullmatch('[0-9a-f]{8}', r['address']):
                self.bad.append(f'{r["name"]}: its kind, build, address or file in config/dropped.tsv is wrong')
                r['kind'] = 'unknown'
        seen = [(r['kind'], r['name']) for r in self.rows]
        for key in sorted({x for x in seen if seen.count(x) > 1}):
            self.bad.append(f'{key[1]}: listed more than once')
        listed = {x.split('\t')[2] for x in self.symbols.splitlines()[1:] if x.count('\t') > 1}
        for name, r in self.functions.items():
            if name in game or name in listed or re.search('[0-9a-f]{6}$', name):
                self.bad.append(f'{name}: it has a v3.0e address (a FUNCTION marker, a row of config/symbols.tsv, or a name that ends in one)')
            if r['evidence'] not in ('very likely', 'likely'):
                self.bad.append(f'{name}: the evidence for v3.0e can only be very likely or likely')

    def users(self, r):
        """other code or data in its own object that refers to the function"""
        coff = self.object(r['file'], r['how'])
        own = set()
        for f in self.functions.values():
            if f['file'] == r['file'] and self.function(coff, f['name']):
                own.add(coff.found_section)
        for k, s in enumerate(coff.sections, 1):
            if k not in own and s['name'] not in ('.debug$S', '.debug$F') and \
                    any(relocs.cname(coff.by_index[i]['name']) == r['name'] for _, i, _ in s['relocs'] if i in coff.by_index):
                return [f'{r["name"]}: other code or data of {r["file"]} refers to it, so LINK would keep it']
        return []

    def run(self):
        self.names()
        if self.bad:
            return self
        for r in self.rows:
            if r['kind'] == 'pair':
                why = self.pair(r)
                if why:
                    self.bad.append(f'{r["name"]}: the evidence for its pair {r["address"]} ({r["how"]}) is not there: {why}')
        for r in self.functions.values():
            bad, notes = self.compare(r, r['how'])
            self.bad += [f'{r["name"]} (press 0x{r["address"]}): {x}' for x in bad] + self.users(r)
            self.notes.append((r, notes, not bad))
        return self


# (what, kind, the function, the old text, the new text, what the refusal has to say)
FAULTS = [
    ('a changed instruction', 'text', 'OpenDebugConsole', 'if (AllocConsole())', 'if (!AllocConsole())', 'bytes differ'),
    ('another constant', 'text', 'OpenDebugConsole', 'GetStdHandle(-11)', 'GetStdHandle(-10)', 'bytes differ'),
    ('another variable', 'text', 'OpenDebugConsole', 'g_474d50 = 0;', 'g_474dc4 = 0;', 'g_474dc4 at 0x45d390 has no pair'),
    ('another import', 'text', 'OpenDebugConsole', 'if (AllocConsole())', 'if (FreeConsole())', 'the import AllocConsole, not FreeConsole'),
    ('a wrong address in the marker', 'text', 'OpenDebugConsole', '0x0040b040', '0x0040b050', 'does not list it like this'),
    ('a FUNCTION marker too', 'text', 'OpenDebugConsole', '/* DROPPED', '/* FUNCTION 0x0041b470 */\nvoid OpenDebugConsole(void);\n/* DROPPED', 'DROPPED marker'),
    ('a FUNCTION marker elsewhere', 'other', 'OpenDebugConsole', '', '\n/* FUNCTION 0x0041b470 */\nvoid OpenDebugConsole(void);\n', 'it has a v3.0e address'),
    ('a row in symbols.tsv', 'symbols', 'OpenDebugConsole', '', '\n0x0041b470\tfunc\tOpenDebugConsole\t', 'it has a v3.0e address'),
    ('no comment about v3.0e', 'text', 'OpenDebugConsole', 'v3.0e', 'the exe', 'a DROPPED marker that can not be read'),
    ('other code that calls it', 'text', 'OpenDebugConsole', '\n}\n', '\n}\nvoid Caller(void)\n{\n    OpenDebugConsole();\n}\n', 'LINK would keep it'),
    ('another file that names it', 'other', 'OpenDebugConsole', '', '\nvoid OpenDebugConsole(void);\n', 'refers to it'),
    ('both wrong addresses', 'both', 'OpenDebugConsole', '0040b040', '0040b050', 'bytes differ'),
    ('a row less', 'row', 'OpenDebugConsole', None, None, 'does not list it like this'),
    ('evidence that says too much', 'row', 'OpenDebugConsole', 'evidence', 'shown', 'very likely or likely'),
    ('a wrong pair (code)', 'row', 'g_474d50', 'address', '0045d394', 'MNKillDebugConsole_41b480 in press says'),
    ('options that do not fit', 'row', 'OpenDebugConsole', 'how', '/Od', 'bytes differ'),
    ('another constant in the parser', 'text', 'ParseCommandLine', 'world * 6', 'world * 5', 'differ'),
    ('a call to another function of this kind', 'text', 'ParseCommandLine', 'ParseNumber(world_text)', '((s32 (*)(char *))ParseCommandLine)(world_text)',
     'ParseCommandLine is at 0x4011e0'),
    ('another function of the C runtime', 'text', 'ParseCommandLine', 'c = toupper(c)', 'c = tolower(c)', 'does not have the code of tolower'),
    ('another variable (likely pair)', 'text', 'ParseCommandLine', 'g_475910 = 1', 'g_47f618 = 1', 'g_47f618 at 0x459220 has no pair'),
    ('a wrong pair (around)', 'row', 'g_Game_map_494768', 'address', '0049cef4', 'these two fields do not point at'),
    ('other fields of a pair (around)', 'row', 'g_Game_map_494768', 'how', 'around:0040d214=0041e0c1', 'the same code is around 0 fields'),
    ('a likely pair that is called shown', 'row', 'g_475910', 'evidence', 'shown', 'a pair by order is likely'),
    ('a wrong likely pair', 'row', 'g_475910', 'address', '00459224', 'the pair of g_475910 says 0x459224'),
    ('options that fit only small functions', 'row', 'ParseNumber', 'how', '/O2 /G5', 'ParseNumber (press 0x004012d0)'),
    ('another constant in the arctangent', 'text', 'ArcTangent', '0x800 - a', '0x801 - a', 'bytes differ'),
    ('a table that v3.0e uses', 'text', 'ArcTangent', '= g_487a18[a]', '= g_485a18[a]', 'g_485a18 at 0x46ff50 has no pair'),
    ('a wrong pair (bytes)', 'row', 'g_487a18', 'address', '0046ff52', 'bytes are not the same'),
    ('too few bytes for a pair', 'row', 'g_487a18', 'how', 'bytes:4', 'these bytes are in press'),
    ('a call to another function of the game', 'text', 'MatrixToQuaternion', 'Func_446f60((tr', 'Func_446ee0((tr', 'Func_446ee0 at 0x4380f0 has no pair'),
    ('the other table with the same numbers', 'text', 'MatrixToQuaternion', 'j = g_488fa0[i]', 'j = g_488fa8[i]', 'g_488fa8 at 0x470c0c has no pair'),
    ('a number in place of an address', 'text', 'MatrixToQuaternion', 'j = g_488fa0[i]', 'j = ((s16 *)0x470c0c)[i]', 'the address fields are at other places'),
    ('a wrong pair of a function (code)', 'row', 'Func_446f60', 'address', '00438100', 'Func_446f60 in press says'),
    ('too few bytes to tell two tables apart', 'row', 'g_488fa0', 'how', 'bytes:8', 'these bytes are in press'),
]


def fault(f, rows, texts, symbols, press, v3):
    """-> the refusals when this fault is in"""
    _, kind, name, old, new, _ = f
    rows, texts = [dict(r) for r in rows], dict(texts)
    row = next(r for r in rows if r['name'] == name)
    if kind == 'row' and old is None:
        rows.remove(row)
    elif kind == 'row':
        row[old] = new
    if kind == 'both':
        row['address'] = new
    if kind in ('text', 'both'):
        text = texts[row['file']]
        m = next(m for m in MARKER.finditer(text) if m.group(2) == name)
        end = text.index('\n}\n', m.start()) + 3
        if old not in text[m.start():end]:
            return ['the fault can not be planted']
        texts[row['file']] = text[:m.start()] + text[m.start():end].replace(old, new, 1) + text[end:]
    if kind == 'other':
        texts[next(t for t in texts if t != row['file'])] += new
    return Checker(rows, texts, press, v3, symbols + new if kind == 'symbols' else symbols).run().bad


def main():
    os.chdir(ROOT)
    if not os.path.exists(PRESS):
        print('NOT CHECKED: game/press/FROGGER_PRESS.EXE is not there. These functions can only be compared with your own copy of the '
              'press build. Nothing else needs it.')
        return 2
    with open(PRESS, 'rb') as f:
        raw = f.read()
    if wrong_file(raw):
        print(wrong_file(raw))
        return 2
    press, v3 = relocs.Exe(PRESS), relocs.Exe(relocs.EXE)
    with open(TABLE) as f:
        rows = rows_of(f.read())
    with open('config/symbols.tsv') as f:
        symbols = f.read()
    texts = {}
    for path in sorted(glob.glob('FROGGER/*.c')):
        with open(path, encoding='latin1', newline='') as f:
            texts[os.path.basename(path)] = f.read()
    c = Checker(rows, texts, press, v3, symbols).run()
    for r, notes, ok in c.notes:
        fit = [o for o in OTHERS if not c.compare(r, o)[0]]
        print(f'press 0x{r["address"]} {r["name"]:20} {"the same as in press" if ok else "DIFFERENT"} with {r["how"]}, in {r["file"]} as it stands. '
              f'Its fields: {"; ".join(notes) or "none"}. Other options that give the same: {", ".join(fit) or "none"} '
              f'(not: {", ".join(o for o in OTHERS if o not in fit) or "none"}). In v3.0e: {r["evidence"]}')
    for r in rows:
        if r['kind'] == 'pair':
            print(f'pair {r["name"]} = press 0x{r["address"]}: {r["evidence"]} ({r["how"]})')
    for x in c.bad:
        print('PROBLEM', x)
    same = sum(ok for _, _, ok in c.notes)
    print(f'{same} of {len(c.functions)} functions are the same as in the press build, {len(c.bad)} problems. They are not v3.0e matches: '
          "no exe has v3.0e's own copy, so that can't be checked.")
    missed = []
    if '--fault' in sys.argv:
        for f in FAULTS:
            bad = fault(f, rows, texts, symbols, press, v3)
            if not any(f[5] in x for x in bad):
                missed.append(f'{f[0]}: {bad[:2]}')
        if not wrong_file(raw[:-1] + bytes([raw[-1] ^ 1])) or not wrong_file(b''):
            missed.append('another press exe')
        print(f'planted faults: {len(FAULTS) + 1 - len(missed)} of {len(FAULTS) + 1} found', *missed, sep='\n  ')
    return 1 if c.bad or missed or not c.functions else 0


if __name__ == '__main__':
    sys.exit(main())
