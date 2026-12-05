#!/usr/bin/env python3
"""Write the starting values of the variables that the C defines, from the user's own FROGGER.EXE.

Usage: gen_data.py [--src src/game] [--out build/gen]
A source file says (at its end, and build.py compiles it with /DGAME_DATA /I<out>;
when a text needs it, the first definitions are in a part of their own in front of a function, with their own names file):
    #include "names_u40e870.h"
    s32 g_471b80[2] = {
    #include "471b80.h"
    };
This tool writes those include files. They hold values from the exe, so they never go into git (it stops if git would track them).
The type of each variable comes from the compiler itself (/Z7 type records of a copy that defines the variables without
values), so a struct that changes in the C needs nothing here. A field that .reloc lists is written as the address of
a name, never as a number. names_*.h declares the names that the file itself does not.
A value that the type can't hold (a field of a second union member, a byte that isn't zero in a hole) stops it.
"""
import argparse
import bisect
import collections
import concurrent.futures
import glob
import os
import re
import struct
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import check  # noqa: E402
import extract_data as ed  # noqa: E402
import match  # noqa: E402
import relocs  # noqa: E402

DEFINITION = re.compile(r'^([^\n#]*\S)\s*=\s*\{\n#include "([0-9a-f]{6})\.h"\n\};', re.M)
GROUP = re.compile(r'^#ifdef GAME_DATA\b[^\n]*\n#include "(names_\w+)\.h"\n.*?^#endif\n', re.M | re.S)     # its definitions, with their names file
PRIMS = {0x10: ('int', 1), 0x70: ('int', 1), 0x68: ('int', 1), 0x20: ('uint', 1), 0x69: ('uint', 1), 0x11: ('int', 2), 0x72: ('int', 2),
         0x21: ('uint', 2), 0x71: ('uint', 2), 0x73: ('uint', 2), 0x12: ('int', 4), 0x74: ('int', 4), 0x22: ('uint', 4), 0x75: ('uint', 4),
         0x13: ('int', 8), 0x76: ('int', 8), 0x23: ('uint', 8), 0x77: ('uint', 8), 0x40: ('float', 4), 0x41: ('double', 8)}
Leaf = collections.namedtuple('Leaf', 'offset kind size shift bits')


def vc_text(text):
    """What VC 4.2 reads: no comments, and only its side of the FROGGER_PORT conditions (GAME_DATA is kept)."""
    text = re.sub(r'/\*.*?\*/', lambda m: ' ' + '\n' * m.group(0).count('\n'), text, flags=re.S)
    out, state = [], []
    for line in text.split('\n'):
        m = re.match(r'\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(\S*)', line)
        ours = True
        if m and m.group(1) in ('ifdef', 'ifndef', 'if'):
            ours = m.group(2) == 'FROGGER_PORT'
            state.append(m.group(1) == 'ifndef' if ours else None)
        elif m and m.group(1) == 'endif':
            ours = state.pop() is not None
        elif m and m.group(1) == 'else' and state[-1] is not None:
            state[-1] = not state[-1]
        else:
            ours = False
        out.append('' if ours or False in state else line)
    return '\n'.join(out)


def split_commas(text):
    out, depth, cur = [], 0, ''
    for c in text:
        depth += (c in '([{') - (c in ')]}')
        if c == ',' and not depth:
            out.append(cur)
            cur = ''
        else:
            cur += c
    return out + [cur]


BASE = re.compile(r'\s*((?:(?:volatile|const|struct|union|enum|unsigned|signed)\s+)*'
                  r'(?:(?:PTR32|PTR32_ARR)\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)|\w+)(?:\s+(?:volatile|const)\b)?)\s*(.*)\Z', re.S)


def declarator(base, text):
    """('s32', '*g_x[4]') -> (name, base, '*g_x[4]'), or None"""
    text = ' '.join(text.split())
    m = re.search(r'(\w+)\s*((?:\[[^\]]*\]\s*)*)(\)\s*\(.*\))?$', re.sub(r'\bvolatile\b', lambda x: x.group(0), text))
    return (m.group(1), base, text) if m else None


def declarations(text):
    """{name: (base, declarator)} of the extern declarations outside functions, as VC 4.2 reads them. base is None when the
    type has no name that a definition could use again."""
    out, depth = {}, 0
    for m in re.finditer(r'[{}]|\bextern\b[^;{]*(\{[^}]*\})?[^;]*;', vc_text(text)):
        s = m.group(0)
        if s in '{}':
            depth += 1 if s == '{' else -1
            continue
        body = s[len('extern'):-1]
        if depth or re.match(r'\s*"C"', body):
            continue
        if m.group(1):
            n = re.search(r'\}\s*\**\s*(\w+)', body)
            if n:
                out.setdefault(n.group(1), (None, body))
            continue
        b = BASE.match(body)
        if not b:
            continue
        for item in split_commas(b.group(2)):
            got = declarator(b.group(1), item)
            if got and not re.search(r'\w\s*\([^*]*$', got[2].split('(*')[0]):
                old = out.get(got[0])
                if not old or '[]' in old[1] or old[1].count('[') < got[2].count('['):
                    out[got[0]] = got[1:]
    return out


def defined(text):
    """{name: True if it has a starting value} of the variables that a file defines itself, at the start of a line"""
    return {m.group(2): m.group(4) == '=' for m in re.finditer(
        r'^(?!extern\b|typedef\b|static\b|return\b|struct\b[^;]*\{)([A-Za-z_][^;{}=\n]*?)\b(\w+)[ ]*((?:\[[^\]\n]*\])*)[ ]*([=;])', vc_text(text), re.M)
        if not m.group(1).rstrip().endswith(('(', ')')) or m.group(1).startswith('PTR32')}


# ---- types, from the compiler's own records (CodeView 4: 16-bit type numbers) ----

def number(b, o):
    v = struct.unpack_from('<H', b, o)[0]
    if v < 0x8000:
        return v, o + 2
    fmt = {0x8000: '<b', 0x8001: '<h', 0x8002: '<H', 0x8003: '<i', 0x8004: '<I'}[v]
    return struct.unpack_from(fmt, b, o + 2)[0], o + 2 + struct.calcsize(fmt)


class Types:
    def __init__(self, coff):
        self.rec, self.var = {}, {}             # var also has the externs that the code uses
        self.common = {s['name'][1:]: s['value'] for s in coff.symbols if s['cls'] == 2 and not s['section'] and s['value']}
        for s in coff.sections:
            b, o, n = s['raw'], 4, 0x1000
            if s['name'] == '.debug$T':
                while o + 4 <= len(b):
                    size, leaf = struct.unpack_from('<HH', b, o)
                    self.rec[n] = (leaf, b[o + 4:o + 2 + size])
                    o, n = o + 2 + size, n + 1
            elif s['name'] == '.debug$S':
                while o + 4 <= len(b):
                    size, kind = struct.unpack_from('<HH', b, o)
                    if kind in (0x201, 0x202):
                        t, k = struct.unpack_from('<HB', b, o + 10)
                        self.var[b[o + 13:o + 13 + k].decode('latin1')] = t
                    o += 2 + size

    def size(self, t):
        if t < 0x1000:
            return 4 if t & 0x700 else PRIMS[t][1]
        leaf, b = self.rec[t]
        if leaf == 1:
            return self.size(struct.unpack_from('<H', b, 2)[0])
        if leaf == 2:
            return 4
        if leaf == 3:
            return number(b, 4)[0]
        if leaf in (4, 5):
            return number(b, 10)[0]
        if leaf == 6:
            return number(b, 6)[0]
        if leaf == 7:
            return self.size(struct.unpack_from('<H', b, 2)[0])
        if leaf == 0x206:
            return self.size(struct.unpack_from('<H', b, 2)[0])
        raise ValueError('a type record %#x has no size' % leaf)

    def members(self, t):
        out, (leaf, b) = [], self.rec[t]
        o = 0
        while o < len(b):
            if b[o] >= 0xf0:
                o += b[o] & 15 or 1
                continue
            kind, typ = struct.unpack_from('<HH', b, o)
            if kind == 0x406:
                at, o = number(b, o + 6)
                o += 1 + b[o]
                out.append((at, typ))
            elif kind == 0x405:                         # the list goes on in another record
                return out + self.members(typ)
            else:
                raise ValueError('a member record %#x' % kind)
        return out

    def leaves(self, t, at=0):
        """The scalars of a type in the order of a flat list of values."""
        if t < 0x1000:
            return [Leaf(at, 'ptr', 4, 0, 32)] if t & 0x700 else [Leaf(at, *PRIMS[t], 0, 8 * PRIMS[t][1])]
        leaf, b = self.rec[t]
        if leaf == 1:
            return self.leaves(struct.unpack_from('<H', b, 2)[0], at) if len(b) >= 4 else []
        if leaf == 2:
            return [Leaf(at, 'ptr', 4, 0, 32)]
        if leaf == 3:
            elem = struct.unpack_from('<H', b, 0)[0]
            n = self.size(elem)
            one = self.leaves(elem)
            return [x._replace(offset=x.offset + at + k) for k in range(0, self.size(t), n) for x in one]
        if leaf in (4, 5):
            return [x for o, m in self.members(struct.unpack_from('<H', b, 2)[0]) for x in self.leaves(m, at + o)]
        if leaf == 6:                                   # only the first member of a union can have a value
            o, m = self.members(struct.unpack_from('<H', b, 2)[0])[0]
            return self.leaves(m, at + o)
        if leaf == 7:
            return self.leaves(struct.unpack_from('<H', b, 2)[0], at)
        if leaf == 0x206:
            bits, shift, typ = b[0], b[1], struct.unpack_from('<H', b, 2)[0]
            return [x._replace(shift=shift, bits=bits) for x in self.leaves(typ, at)]
        raise ValueError('a type record %#x can not have a value' % leaf)


def types_of(text, definitions, flags, where):
    """Compile the text with these definitions behind it, and read the types. where: the folder of the source file."""
    with tempfile.TemporaryDirectory(dir=where, prefix='tmp_types_') as tmp:
        c = os.path.join(tmp, 't.c')
        for h in glob.glob(os.path.join(where, '*.h')):
            with open(h) as f, open(os.path.join(tmp, os.path.basename(h)), 'w') as g:
                g.write(f.read())
        with open(c, 'w', encoding='latin1') as f:
            f.write(text + '\n' + '\n'.join(definitions) + '\n')
        import vctools
        z = vctools.winpath
        r = vctools.run('vcnative.sh', ['CL.EXE', '/nologo', '/c', '/Z7', *flags, '/I' + z(os.path.join(ROOT, 'include')),
                                        '/Fo' + z(c[:-2] + '.obj'), z(c)], cwd=tmp, nice=True, timeout=60)
        if not os.path.exists(c[:-2] + '.obj'):
            return None, '\n'.join(x.split('t.c')[-1] for x in r.stdout.splitlines() if 'error' in x)
        return Types(match.Coff(c[:-2] + '.obj')), ''


# ---- values ----

def first_marker(text):
    return min((int(m.group(1), 16) for m in relocs.MARKER.finditer(text)), default=0)


class Source:
    """The folder of C files: their texts, the functions, and the variables with a definition in the C"""
    def __init__(self, folder):
        self.folder, self.text, self.functions, self.defs = folder, {}, {}, collections.defaultdict(list)
        for path in sorted(glob.glob(os.path.join(folder, '*.c'))):
            with open(path, encoding='latin1', newline='') as f:
                self.text[path] = text = f.read()
            for m in relocs.MARKER.finditer(text):
                self.functions[int(m.group(1), 16)] = (m.group(3), path)
            for m in DEFINITION.finditer(text):
                self.defs[path].append((int(m.group(2), 16), m.group(1)))

    def prototype(self, addr):
        """A declaration of a function that gives its object name, for a file that has none"""
        name, path = self.functions[addr]
        t = vc_text(self.text[path])
        m = re.search(r'\b(__fastcall|__stdcall)\s+%s\s*\(([^;{]*?)\)\s*\{' % re.escape(name), t)
        if not m:
            return 'void %s();' % name
        args = [a for a in split_commas(m.group(2)) if a.strip() not in ('', 'void')]
        return 'void %s %s(%s);' % (m.group(1), name, ', '.join(['int'] * len(args)) or 'void')


def literal(raw):
    out = ''
    for c in raw:
        ch = chr(c)
        out += {'\n': '\\n', '\r': '\\r', '\t': '\\t', '"': '\\"', '\\': '\\\\', '?': '\\?'}.get(ch) or (
            ch if 32 <= c < 127 else '\\%03o' % c)
    return '"' + out + '"'


def misfit(d, addr, leaves, size):
    """Why a type can't hold the bytes at addr, or ''"""
    raw, covered = d.exe.bytes(addr, size), bytearray(size)
    pointers = {p - addr for p in range(addr - 3, addr + size) if p in d.placeset}
    for x in leaves:
        for k in range(x.offset, x.offset + x.size):
            covered[k] = 1
        if pointers and not pointers.isdisjoint(range(x.offset - 3, x.offset + x.size)):
            if x.offset not in pointers or x.size != 4 or x.kind == 'float' or x.bits != 32:
                return 'there is a pointer in the field at %06x, and its type can not hold one' % (addr + x.offset)
    holes = [k for k in range(size) if not covered[k] and (raw[k] or k in pointers)]
    return 'the byte at %06x is not zero, and the type has no field there that can have a value' % (addr + holes[0]) if holes else ''


class Writer:
    def __init__(self, data, source, literals=()):
        """literals: the addresses of string literals that only initializers use (found when the definitions were written)"""
        self.d, self.source, self.literals = data, source, set(literals)
        self.units = []                                 # (start, end, name) of each variable the C gives values to
        self.texts = {}                                 # the texts in the values files: {address: bytes}
        self.common, self.all = [], []                  # the same for the uninitialized ones, and for both
        self.plain = {link: n for n, link in data.link_names.items()}
        self.blocks = [(a, b) for a, b, _, kind, _ in data.layout if kind == 'literals']

    def in_the_c(self, t):
        """Does the C make this literal of an initializer? It does when it defines the first variable behind the literals."""
        while t in self.literals:
            t = self.d.symbols[bisect.bisect_right(self.d.symbols, t)]
        return any(u[0] == t for u in self.units)

    def target(self, t, need):
        d = self.d
        if t < 0x46bef0:
            if t not in self.source.functions:
                raise SystemExit('a pointer to the function %06x, which the C does not have' % t)
            need[self.source.functions[t][0]] = self.source.prototype(t)
            return '(void *)' + self.source.functions[t][0]
        if t in self.literals and not self.in_the_c(t):
            need[d.sym(t)[1:]] = 'extern char %s[];' % d.sym(t)[1:]
            return '(void *)' + d.sym(t)[1:]
        if t in self.literals or any(a <= t < b for a, b in self.blocks):
            end = t
            while d.exe.bytes(end, 1) != b'\0':
                end += 1
            self.texts[t] = end - t + 1
            return literal(d.exe.bytes(t, end - t))
        i = bisect.bisect_right([u[0] for u in self.all], t) - 1
        if i >= 0 and t < self.all[i][1]:
            name, off = self.all[i][2], t - self.all[i][0]
        else:
            name, off = self.plain.get(d.sym(t)[1:], d.sym(t)[1:]), 0
        need[name] = 'extern char %s[];' % name
        return '(void *)((char *)&%s + %d)' % (name, off) if off else '(void *)&' + name

    def values(self, addr, leaves, size, need):
        d, out = self.d, []
        problem = misfit(d, addr, leaves, size)
        if problem:
            raise SystemExit('%06x: %s' % (addr, problem))
        raw = d.exe.bytes(addr, size)
        for x in leaves:
            a = addr + x.offset
            if a in d.placeset:
                v = self.target(d.exe.u32(a), need)
                out.append(v if x.kind == 'ptr' else '(long)' + v)
                continue
            b = raw[x.offset:x.offset + x.size]
            if x.kind in ('float', 'double'):
                out.append(repr(struct.unpack('<f' if x.size == 4 else '<d', b)[0]))
                continue
            v = int.from_bytes(b, 'little') >> x.shift & (1 << x.bits) - 1
            if x.kind == 'int' and v >> (x.bits - 1):
                v -= 1 << x.bits
            out.append('(void *)%#x' % v if x.kind == 'ptr' and v else '(-2147483647 - 1)' if v == -1 << 31 else
                       '%#x' % v if x.kind == 'uint' and v > 0x7fffffff else str(v))
            out[-1] += 'i64' * (x.size == 8)
        return out

    def run(self, out):
        s, total, plans = self.source, 0, []
        where = {n[1:]: a for a, names in self.d.names.items() for n in names}
        jobs = []
        for path, text in sorted(s.text.items()):
            defs = [(a, declarator('', BASE.match(x).group(2))[0], x) for a, x in s.defs.get(path, [])]
            if defs:
                text = GROUP.sub('', text)
            elif ed.BLOCK not in text:
                continue
            jobs.append((path, text, defs))
        with concurrent.futures.ThreadPoolExecutor(4) as pool:      # the compiles are independent: four at a time
            found = list(pool.map(lambda j: types_of(j[1], [x + ';' for _, _, x in j[2]], check.file_flags(j[0]), s.folder), jobs))
        for (path, text, defs), (types, error) in zip(jobs, found):
            if not types:
                raise SystemExit('%s: the variables do not compile:\n%s' % (os.path.basename(path), error))
            plans.append((path, defs, types))
            self.units += [(a, a + types.size(types.var[n]), n) for a, n, _ in defs]
            self.common += [(where[n], where[n] + size, self.plain.get(n, n)) for n, size in types.common.items()
                            if where.get(n, 0) >= ed.DATA_END]
        self.units, self.common = sorted(self.units), sorted(self.common)
        self.all = sorted(self.units + self.common)
        for (a, b, n), (c, _, m) in zip(self.all, self.all[1:]):
            if b > c:
                raise SystemExit(f'{n} (to {b:06x}) and {m} (from {c:06x}) overlap')
        for path, defs, types in plans:
            text, left = s.text[path], {a: n for a, n, _ in defs}
            groups = list(GROUP.finditer(text))
            for m in groups or [None]:                  # (a file with only COMMON variables has no group, but a names file)
                need = {}
                for a in [int(x.group(2), 16) for x in DEFINITION.finditer(m.group(0))] if m else []:
                    size = types.size(types.var[left[a]])
                    v = self.values(a, types.leaves(types.var[left.pop(a)]), size, need)
                    with open(os.path.join(out, '%06x.h' % a), 'w') as f:
                        f.write(',\n'.join(', '.join(v[i:i + 12]) for i in range(0, len(v), 12)) + '\n')
                    total += size
                before = text[:m.start()] if m else text
                have = set(re.findall(r'\b[A-Za-z_]\w*', vc_text(before.split(ed.BLOCK)[0])))
                need.update({n: 'extern %s;' % x for _, n, x in defs if n in need})
                with open(os.path.join(out, '%s.h' % (m.group(1) if m else 'names_' + os.path.basename(path)[:-2])), 'w') as f:
                    f.write(''.join(need[n] + '\n' for n in sorted(need) if n not in have))
            if left:
                raise SystemExit('%s: these definitions are in no group with a names file: %s' % (os.path.basename(path), ' '.join('%06x' % a for a in left)))
        return total + sum(self.texts.values())         # texts are copied bytes too


def initializer_literals(d):
    """The string literals in front of an object's variables: only pointers in .data refer to them, or code too. A block
    of variables that starts with such strings has them up to the first thing that isn't one."""
    code = {d.exe.u32(p) for p in d.places if p < 0x466000}
    tables = {d.exe.u32(p) for p in d.places if p >= 0x46f000}
    out = []
    for lo, hi, _, kind, _ in d.layout:
        if kind != 'vars':
            continue
        marks = [a for a in d.symbols if lo <= a < hi]
        if not marks or marks[0] != lo:
            continue
        for a, b in zip(marks, marks[1:] + [hi]):
            raw = d.exe.bytes(a, b - a)
            end = raw.find(b'\0')
            if a not in tables or (a in code and not out) or end < 1 or any(raw[end:]) or -(-(a + end + 1) // 4) * 4 != b and \
                    -(-(a + end + 1) // 8) * 8 != b or any(c < 32 and c not in b'\n\r\t' for c in raw[:end]):
                break
            if a in code and a == lo:
                break
            out.append(a)
    return out


def generate(data, folder, out):
    """Write everything into out. -> (variables with values [(start, end, name)], the same for COMMON, bytes of values and texts)"""
    os.makedirs(out, exist_ok=True)
    import vctools
    if vctools.limited_run(['git', '-C', ROOT, 'check-ignore', '-q', os.path.join(os.path.abspath(out), 'x')], timeout=60).returncode:
        raise SystemExit(f'git does not ignore {out}: refusing to write game data there')
    source = Source(folder)
    w = Writer(data, source, initializer_literals(data))
    total = w.run(out)
    return w.units, w.common, total


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('exe', nargs='?', default=os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    ap.add_argument('--src', default=os.path.join(ROOT, 'src/game'))
    ap.add_argument('--out', default=os.path.join(ROOT, 'build/gen'))
    a = ap.parse_args()
    units, common, total = generate(ed.Data(a.exe, a.src), os.path.abspath(a.src), a.out)
    print(f'{len(units)} variables, {total} bytes of values and texts -> {a.out}; {len(common)} uninitialized variables have no files')


if __name__ == '__main__':
    main()
