#!/usr/bin/env python3
"""Prove where every call, outgoing jump, import and stored address in the matching functions goes, the way the
linker would decide it.

tools/relocs.py compares an address with a name that holds an address or is in a name list. This check uses no
name list. It starts from the ORIGINAL: every relative call and jump is decoded from FROGGER.EXE (x86len.py),
and the exe's own .reloc table lists every absolute address. For each one it takes the symbol our object refers
to at that exact place and resolves it like the linker:
- a symbol the same object defines: the function at that place in the object, and the address its
  /* FUNCTION */ marker gives (code with no marker is a problem, not a guess);
- an external function: its exact decorated name (_f, _f@8, @f@8) in the objects built from src/game, with one
  definition only; else the member of LIBC.LIB that defines that exact name, whose code must be the exe's code
  at the target (address fields masked); else an import stub;
- an import: the slot (or the stub's slot) in the exe's import table must be for that name. An import by number
  is named by the export table of the DLL on the game's own disc. Our exact decorated name must be in that
  DLL's Visual C++ 4.2 import library, where there is one (the argument bytes are in the name);
- an external data symbol: (the original's 4 bytes) - (our addend) must be ONE address for all its references,
  and not in the code. A symbol with a single reference cannot be compared (they are counted). The only data in
  .text is a table that the exe itself shows (textdata.py): there the name must also end in that exact address,
  and no object of ours may define it;
- an external data symbol whose name a library of the link line has: the address that the library itself proves
  (libdata.py), and no object of ours may define the name;
- data the object defines (strings, constants): the bytes at the original's address, and one address too.
An address with no relocation of ours, or the reverse, is a problem, and so is a relocation type or an
instruction that is not known. There is no list of functions, names or places to skip.

Usage: callproof.py [--only addr,addr] [--objs DIR] [-v]     (objects from tools/check.py: build/check)
Prints each problem, what is not exact (with the reason), and totals. Exit status 1 on a problem.
Run by tools/check.py when it checks every file.
"""
import collections
import glob
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import extents  # noqa: E402
import libdata  # noqa: E402
import match  # noqa: E402
import relocs  # noqa: E402
import textdata  # noqa: E402
import x86len  # noqa: E402
from libmatch import ar_members  # noqa: E402

LIB = os.path.join(ROOT, 'reference/msvc42/MSDEV/LIB')


class Obj:
    """a COFF object from bytes"""
    def __init__(self, data, label):
        self.label, self.ok, self.data = label, False, data
        if len(data) < 20:
            return
        mach, nsec, _, symptr, nsym, opt, _ = struct.unpack_from('<HHIIIHH', data, 0)
        if mach not in (0, 0x14c) or not symptr or data[2:4] == b'\xff\xff':    # OLDNAMES.LIB says machine 0
            return
        self.ok, self.secs, self.syms, self.symptr = True, [], {}, symptr
        for i in range(nsec):
            o = 20 + opt + 40 * i
            size, raw, rel, _, nrel, _, flags = struct.unpack_from('<IIIIHHI', data, o + 16)
            if flags & 0x01000000 and nrel == 0xffff:
                raise SystemExit('too many relocations in ' + label)
            self.secs.append((data[raw:raw + size] if raw else b'',
                              [struct.unpack_from('<IIH', data, rel + 10 * k) for k in range(nrel)], flags, size))
        strtab, i = symptr + 18 * nsym, 0
        while i < nsym:
            o = symptr + 18 * i
            raw = data[o:o + 8]
            if raw[:4] == b'\0\0\0\0':
                so = strtab + struct.unpack_from('<I', raw, 4)[0]
                name = data[so:data.index(b'\0', so)].decode('latin1')
            else:
                name = raw.rstrip(b'\0').decode('latin1')
            value, sec, typ, cls, naux = struct.unpack_from('<IhHBB', data, o + 8)
            self.syms[i] = (name, value, sec, typ, cls)
            i += 1 + naux

    def is_code(self, sec):
        return sec > 0 and bool(self.secs[sec - 1][2] & 0x20)


def lib_publics(path):
    """a library's first index: {exact public symbol: member data}"""
    d = open(path, 'rb').read()
    o, out = 8, {}
    while o + 60 <= len(d):
        h = d[o:o + 60]
        size = int(h[48:58].decode().strip())
        body = d[o + 60:o + 60 + size]
        if h[:16].decode('latin1').strip() == '/':
            n = struct.unpack_from('>I', body, 0)[0]
            offs = struct.unpack_from('>%dI' % n, body, 4)
            for name, mo in zip(body[4 + 4 * n:].split(b'\0'), offs):
                ms = int(d[mo + 48:mo + 58].decode().strip())
                out.setdefault(name.decode('latin1'), d[mo + 60:mo + 60 + ms])
            return out
        o += 60 + size + (size & 1)
    raise SystemExit('no symbol index in ' + path)


class Libc:
    """LIBC.LIB: exact names, and every function's code with the address fields masked"""
    def __init__(self, exe):
        path = os.path.join(LIB, 'LIBC.LIB')
        self.exe, self.pub, self.members, self.funcs = exe, lib_publics(path), {}, []
        for label, data in ar_members(path):
            o = Obj(data, label)
            if o.ok:
                self.funcs += self.codes(o)
        if not self.pub or not self.funcs:
            raise SystemExit('nothing read from ' + path)

    @staticmethod
    def codes(o, want=None):
        marks = [(sec, v, n) for n, v, sec, typ, cls in o.syms.values()
                 if o.is_code(sec) and cls in (2, 3) and (typ == 0x20 or cls == 2)]
        out = []
        for sec, v, n in marks:
            if want and n != want:
                continue
            later = [x for s, x, _ in marks if s == sec and x > v]
            raw, rels = o.secs[sec - 1][:2]
            end = min(later) if later else len(raw)
            code = raw[v:end]
            while len(code) > 1 and code[-1] in (0x90, 0xcc):
                code = code[:-1]
            out.append((n, code, frozenset(r - v + k for r, _, _ in rels if v <= r < end for k in range(4))))
        return out

    def prove(self, sym, target):
        """-> (problem or None, doubt or None)"""
        if sym not in self.pub:
            return f'the linker would not find {sym}', None
        if sym not in self.members:
            self.members[sym] = self.codes(Obj(self.pub[sym], sym), sym)
        if not self.members[sym]:
            return f'{sym} is not code in LIBC.LIB', None
        _, code, masks = self.members[sym][0]
        b = self.exe.bytes(target, len(code)) or b''
        if len(b) != len(code) or any(b[i] != c for i, c in enumerate(code) if i not in masks):
            return f"LIBC.LIB's {sym} is not the code at {target:#x}", None
        same = sorted({n for n, c, m in self.funcs if n != sym and (c, m) == (code, masks)})
        fixed = len(code) - sum(m < len(code) for m in masks)
        if same:
            return None, f"{target:#x} is {sym}'s code, but also exactly that of {' '.join(same)}"
        if fixed < 10:
            return None, f"{target:#x} is {sym}'s code, but only {fixed} bytes of it are not addresses"
        return None, None


class Proof:
    def __init__(self, objdir, verbose=False):
        self.exe, self.verbose = relocs.Exe(relocs.EXE), verbose
        self.starts = extents.load()
        self.text = (relocs.BASE + self.exe.secs[0][1], relocs.BASE + self.exe.secs[0][1] + self.exe.secs[0][0])
        self.problems, self.doubts = [], collections.Counter()
        self.failed = set()      # the addresses of the functions the problems are in
        self.units, self.ext = {}, collections.defaultdict(list)
        self.libdata, self.textdata = libdata.of(self.exe), textdata.of(self.exe)
        self.data_defs = collections.defaultdict(list)           # data that our objects define
        self.bases = collections.defaultdict(lambda: collections.defaultdict(list))   # data symbol -> address -> places
        for src in sorted(glob.glob(os.path.join(ROOT, 'src/game/*.c'))):
            unit = os.path.basename(src)[:-2]
            o = Obj(match.read_obj(os.path.join(objdir, unit + '.obj')), unit)
            if not o.ok:
                raise SystemExit(f'{unit}: the object cannot be read')
            marks = {m.group(3): int(m.group(1), 16) for m in relocs.MARKER.finditer(open(src).read())}
            place, found = {}, {}
            for n, v, sec, typ, cls in o.syms.values():
                if cls == 2 and typ != 0x20 and (sec or v):
                    self.data_defs[n].append(unit)
                if not (o.is_code(sec) and typ == 0x20):
                    continue
                bare = relocs.cname(n)
                if bare in marks:
                    if bare in found:
                        self.problems.append(f'{unit}: two functions could be {bare}')
                    found[bare] = (sec, v)
                    place[(sec, v)] = marks[bare]
                if cls == 2:
                    self.ext[n].append((unit, marks.get(bare)))
            for n in marks:
                if n not in found:
                    self.problems.append(f'{unit}: no function {n} in the object')
            self.units[unit] = (o, marks, found, place)
        for n, where in self.ext.items():
            if len(where) > 1:
                self.problems.append(f'{n} is defined in more than one file ({" ".join(u for u, _ in where)}): '
                                     'the linker would refuse it')
        self.libc = Libc(self.exe)
        # OLDNAMES.LIB: _open -> __open (weak externals with a default, as the linker uses them)
        self.old = {}
        for n, data in lib_publics(os.path.join(LIB, 'OLDNAMES.LIB')).items():
            o = Obj(data, n)
            for k, (sn, _v, _sec, _typ, cls) in o.syms.items() if o.ok else ():
                if sn == n and cls == 105:
                    self.old[n] = o.syms[struct.unpack_from('<I', data, o.symptr + 18 * (k + 1))[0]][0]
        self.implibs = {f.lower()[:-4]: os.path.join(LIB, f) for f in os.listdir(LIB) if f.lower().endswith('.lib')}
        self.implib_pub = {}

    def import_ok(self, sym, slot):
        """our symbol (_F@8, _F or __imp__F@8) against an import slot of the exe -> (problem, doubt)"""
        name, dll = self.exe.imports[slot], self.exe.import_dll[slot]
        stem = sym[len('__imp_'):] if sym.startswith('__imp_') else sym
        if name.startswith('#'):
            return f'{sym}: the exe imports {dll}!{name}, and no export table names that number', None
        if relocs.cname(stem) != name:
            return f'{sym} is not the import {dll}!{name}', None
        lib = dll.lower().rsplit('.', 1)[0]
        if lib not in self.implibs:
            return None, f'imports from {dll}: exact name compared, but VC 4.2 has no import library to check the argument bytes in'
        if lib not in self.implib_pub:
            self.implib_pub[lib] = lib_publics(self.implibs[lib])
        if sym not in self.implib_pub[lib]:
            return f'{sym} is not in the import library for {dll}', None
        return None, None

    def resolve(self, unit, symi, target, addend):
        """our reference to code or an import, against the original's target -> (kind, problem, doubt)"""
        o, _, _, place = self.units[unit]
        n, v, sec, typ, cls = o.syms[symi]
        if sec > 0:
            if not o.is_code(sec):
                return 'data', f'refers to data {n}, the original to code ({target:#x})', None
            got = place.get((sec, v + addend))
            if got is None:
                return 'same file', f'{n}+{addend} is code with no FUNCTION marker', None
            return 'same file', None if got == target else f'{n} is {got:#x}, the original goes to {target:#x}', None
        if addend:
            return 'external', f'{n} with an offset of {addend}', None
        if n.startswith('__imp_'):
            if target not in self.exe.imports:
                return 'import', f'{n}, but the original does not use an import slot there ({target:#x})', None
            return ('import',) + self.import_ok(n, target)
        if n in self.ext:
            got = self.ext[n][0][1]
            if got is None:
                return 'game', f'{n} has no FUNCTION marker', None
            return 'game', None if got == target else f'{n} is {got:#x}, the original goes to {target:#x}', None
        if target in self.exe.imports:
            return 'import', f'{n}, but the original uses the import slot of {self.exe.imports[target]}', None
        if n not in self.libc.pub and n in self.old:
            n = self.old[n]
        if n in self.libc.pub:
            return ('LIBC',) + self.libc.prove(n, target)
        if extents.stub(self.exe, target):
            return ('import stub',) + self.import_ok(n, self.exe.u32(target + 2))
        return 'unknown', f'the linker would not find {n}: {self.defined_as(target)}', None

    def defined_as(self, target):
        """what our objects call the function at this address"""
        got = [f'{n} ({unit})' for n, where in self.ext.items() for unit, a in where if a == target]
        if got:
            return f'our function at {target:#x} is ' + ' and '.join(got)
        return f'the original goes to {target:#x}, where ' + (
            'the C runtime is (LIBC.LIB has its name)' if target >= relocs.LIB_START else 'no file of ours has a function')

    def own_data(self, o, n, v, sec, at):
        """data our object defines (a string, a constant, a table) against the exe's bytes at `at` -> problem or None"""
        raw, rels, flags, size = o.secs[sec - 1]
        later = [x[1] for x in o.syms.values() if x[2] == sec and x[1] > v]
        end = min(later) if later else size
        if not raw or end <= v:
            return f'{n} has no bytes to compare (uninitialized data)'
        if any(v <= r < end for r, _, _ in rels):
            return f'{n} holds addresses: this check cannot compare them'
        data = raw[v:end]
        got = self.exe.bytes(at, len(data))
        if got == data:
            return None
        # a string's filler up to the next symbol depends on what the linker puts behind it
        if relocs.is_string(n) and got and data.rstrip(b'\0') and got[:len(data.rstrip(b'\0')) + 1] == data.rstrip(b'\0') + b'\0':
            return None
        return f'{n}: the bytes at {at:#x} differ'

    def function(self, unit, name, addr, tally):
        """check one matching function (finish() must follow the last one)"""
        o, marks, found, place = self.units[unit]
        sec, start = found[name]
        raw, rels = o.secs[sec - 1][:2]
        x = extents.extent(self.exe, addr, self.starts[addr])

        def bad(off, why):
            self.failed.add(addr)
            self.problems.append(f'{addr:#010x} {name} +{off:#x}: {why}')
        if x.error:
            return bad(0, 'the original cannot be read: ' + x.error)
        code = self.exe.bytes(addr, x.size)
        ours = raw[start:start + x.size]
        here = {r - start: (s, t) for r, s, t in rels if start <= r < start + x.size}
        insns, stop = x86len.sweep(code, 0, x.code)
        if stop is not None:
            return bad(stop, f'unknown instruction {code[stop:stop + 6].hex()}')
        operands, covered = {}, set()
        for i in insns:
            for f in (i.disp, i.imm):
                if f is not None:
                    operands[f] = i
            if not i.rel:
                continue
            target = x86len.target(code, i, addr)
            inside = addr <= target < addr + x.size and i.kind != 'call'
            if i.relsize == 1:
                if not inside:
                    bad(i.pos, 'a short jump leaves the function')
                continue
            if inside:
                if i.rel in here:
                    bad(i.pos, 'a jump inside the function has a relocation in our object')
                    covered.add(i.rel)
                continue
            covered.add(i.rel)
            if i.kind == 'call':
                tally['calls decoded in the original'] += 1
            if i.rel not in here:
                bad(i.pos, f'the original goes to {target:#x}; our object has no relocation there')
                continue
            s, t = here[i.rel]
            if t != 0x14:
                bad(i.pos, f'relocation type {t:#x}, not a relative call')
                continue
            kind, why, doubt = self.resolve(unit, s, target, struct.unpack_from('<i', ours, i.rel)[0])
            self.note(bad, i.pos, why, doubt)
            tally[f'{"calls" if i.kind == "call" else "jumps"} to {kind}'] += 1
            if self.verbose:
                print(f'{addr:#010x} +{i.pos:#x} {o.syms[s][0]} -> {target:#x} {kind}')
        labels = {i.pos for i in insns}
        # every absolute address the exe's own .reloc table lists here
        for f in (f for f in range(x.size) if addr + f in self.exe.fixups):
            covered.add(f)
            v = struct.unpack_from('<I', code, f)[0]
            table = f >= x.code
            if not table and f not in operands:
                bad(f, 'an address that is not an operand of an instruction')
            if f not in here:
                bad(f, f'the original has an address here ({v:#x}); ours is a plain number')
                continue
            s, t = here[f]
            if t != 6:
                bad(f, f'relocation type {t:#x}, not an absolute address')
                continue
            n, sv, ss, styp, scls = o.syms[s]
            addend = struct.unpack_from('<i', ours, f)[0]
            in_text = self.text[0] <= v < self.text[1]
            if ss == sec and styp != 0x20:
                got = addr + sv + addend - start
                if got != v:
                    bad(f, f'label {n} is {got:#x}, the original uses {v:#x}')
                elif table and v - addr not in labels:
                    bad(f, f'the table entry {v:#x} is not the start of an instruction')
                tally['switch table entries' if table else 'switch tables used'] += 1
            elif table:
                bad(f, f'a switch table entry refers to {n}')
            elif n.startswith('__imp_') or v in self.exe.imports:
                kind, why, doubt = self.resolve(unit, s, v, addend)
                self.note(bad, f, why, doubt)
                tally['import slots'] += 1
            elif scls == 2 and styp != 0x20 and n not in self.ext and not o.is_code(ss) and self.libdata.has(n):
                at, why = self.libdata.find(n)
                if self.data_defs[n]:
                    bad(f, f'{n}: a library of the link line has this name, but {" ".join(self.data_defs[n])} defines it too')
                elif at is None:
                    bad(f, f'the library data is not proven: {why}')
                elif at + addend != v:
                    bad(f, f'{n} is {at:#x} ({why}), the original uses {v - addend:#x}')
                tally["references to a library's own data"] += 1
            elif (in_text and not addend and scls == 2 and not ss and not sv and styp != 0x20 and n not in self.ext
                  and not self.data_defs[n] and textdata.named(relocs.cname(n)) == v and self.textdata.why_not(v) is None):
                tally['references to tables in .text'] += 1
            elif in_text or styp == 0x20 or o.is_code(ss) or n in self.ext or n in self.libc.pub and styp == 0x20:
                kind, why, doubt = self.resolve(unit, s, v, addend)
                self.note(bad, f, why, doubt)
                tally['function addresses stored or passed'] += 1
            elif ss > 0:
                at = (v - addend) & 0xffffffff
                why = self.own_data(o, n, sv, ss, at)
                self.note(bad, f, why, None)
                # an external COMDAT (a pooled string) is one object for the whole program
                self.bases[n if scls == 2 else f'{unit}:{n}'][at].append(f'{addr:#x} {name} +{f:#x}')
                tally['references to our own strings and constants'] += 1
            elif scls == 2 and ss == 0:
                self.bases[n][(v - addend) & 0xffffffff].append(f'{addr:#x} {name} +{f:#x}')
                tally['references to outside data'] += 1
            else:
                bad(f, f'{n}: a symbol of a kind this check does not know (class {scls}, section {ss})')
        for f, (s, t) in sorted(here.items()):
            if f not in covered:
                bad(f, f'our object has a relocation ({o.syms[s][0]}, type {t:#x}) where the original has no address')
        tally['functions'] += 1

    def note(self, bad, off, why, doubt):
        if why:
            bad(off, why)
        if doubt:
            self.doubts[doubt] += 1

    def finish(self, tally):
        """once every function has been read: one address for each data symbol"""
        for n, where in sorted(self.bases.items()):
            if len(where) > 1:
                self.problems.append(f'{n} has more than one address: ' + '; '.join(
                    f'{b:#x} ({len(w)} references, for example {w[0]})' for b, w in sorted(where.items())))
                self.failed.update(int(x.split()[0], 16) for w in where.values() for x in w)
            for b, w in where.items():
                if self.exe.off(b) is None and not self.in_image(b) or self.text[0] <= b < self.text[1]:
                    self.problems.append(f'{n} is at {b:#x}, which is not in the data of the exe ({w[0]})')
                    self.failed.update(int(x.split()[0], 16) for x in w)
        tally['data symbols with one address'] = sum(len(w) == 1 for w in self.bases.values())
        tally['of them with one reference only (nothing to compare)'] = sum(
            len(w) == 1 and len(next(iter(w.values()))) == 1 for w in self.bases.values())

    def in_image(self, va):
        return any(relocs.BASE + a <= va < relocs.BASE + a + max(v, r) for v, a, r, _ in self.exe.secs)


def run(objdir, matched=None, verbose=False):
    """-> (problems, doubts, tally, Proof); matched: the addresses to prove (default: every marked function)"""
    p, tally = Proof(objdir, verbose), collections.Counter()
    for unit, (_o, marks, found, _place) in p.units.items():
        for name, addr in marks.items():
            if name in found and addr in p.starts and (matched is None or addr in matched):
                p.function(unit, name, addr, tally)
    p.finish(tally)
    if matched is not None and tally['functions'] != len(set(matched)):
        p.problems.append(f'{len(set(matched))} functions to prove, but {tally["functions"]} were checked')
    return p.problems, p.doubts, tally, p


def report(problems, doubts, tally):
    for x in problems:
        print('CALL PROOF: ' + x)
    for d, n in sorted(doubts.items()):
        print(f'call proof, not exact ({n}): {d}')
    print(f'call proof: {len(problems)} problems in {tally["functions"]} functions; ' +
          ', '.join(f'{n} {k}' for k, n in sorted(tally.items()) if k != 'functions'))
    return not problems


if __name__ == '__main__':
    a = sys.argv[1:]
    objdir = a[a.index('--objs') + 1] if '--objs' in a else os.path.join(ROOT, 'build/check')
    if '--only' in a:
        matched = {int(x, 16) for x in a[a.index('--only') + 1].split(',')}
    else:
        import subprocess
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/check.py'), '--no-proof'],
                           capture_output=True, text=True, cwd=ROOT)
        matched = {int(x, 16) for x in re.findall(r'^(0x[0-9a-f]{8}) \S+\s+MATCH', r.stdout, re.M)}
        if not matched:
            raise SystemExit('check.py found no matching function:\n' + r.stdout[-500:] + r.stderr[-500:])
    sys.exit(0 if report(*run(objdir, matched, '-v' in a)[:3]) else 1)
