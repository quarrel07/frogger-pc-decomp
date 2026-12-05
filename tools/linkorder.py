#!/usr/bin/env python3
"""Predict the order in which LINK 4.20 loads library members, and compare it with LINK's own report.

Usage: linkorder.py LINK_FOLDER [--verbose TEXT] [--show REGEX]
LINK_FOLDER holds link.rsp and its objects and libraries (build.py's link folder). TEXT is the output of LINK with
/VERBOSE for the same inputs. Use the real LINK.EXE for it: the native one stops at the first C++ name.
The rules:
- The objects come first, in their order. Each undefined name goes to the end of one list when it is first seen.
- The entry point comes next. Then each library is searched in turn: the names still undefined, in the order of the list. The
  first member that defines one is loaded, and its own undefined names go to the end of the same list (breadth first).
- The /DEFAULTLIB libraries come after the ones on the command line. The search starts again until nothing is loaded.
Exit status with --verbose: 0 when every load is the same (member and name), 1 when not.
"""
import argparse
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
LIBDIR = os.path.join(ROOT, 'reference/msvc42/MSDEV/LIB')


def coff(raw):
    """[(name, kind)] of the external symbols, in the order of the table, and the libraries it asks for"""
    nsec, _, at, count, opt = struct.unpack_from('<HIIIH', raw, 2)
    strings = at + 18 * count

    def text(b):
        if b[:4] == bytes(4):
            o = strings + struct.unpack('<I', b[4:])[0]
            return raw[o:raw.index(b'\0', o)].decode('latin1')
        return b.rstrip(b'\0').decode('latin1')
    rows, names, i = [], {}, 0
    while i < count:
        b = raw[at + 18 * i:at + 18 * i + 18]
        value, section, _, cls, aux = struct.unpack('<IhHBB', b[8:])
        name = names[i] = text(b[:8])
        if cls == 2:
            rows.append((name, 'defined' if section else 'common' if value else 'undefined', None))
        elif cls == 105:
            rows.append((name, 'weak', struct.unpack_from('<II', raw, at + 18 * (i + 1))))
        i += 1 + aux
    rows = [(n, k, w and (names[w[0]], w[1])) for n, k, w in rows]
    libs = []
    for k in range(nsec):
        h = raw[20 + opt + 40 * k:60 + opt + 40 * k]
        if h[:8] == b'.drectve':
            size, pos = struct.unpack_from('<II', h, 16)
            libs += re.findall(r'[-/]defaultlib:"?([^\s"]+)', raw[pos:pos + size].decode('latin1'), re.I)
    return rows, libs


class Library:
    def __init__(self, path):
        self.file = os.path.basename(path)
        self.raw = open(path, 'rb').read()
        raw, pos, self.index, long = self.raw, 8, {}, b''
        self.members, linker = {}, 0
        while pos + 60 <= len(raw):
            name, size = raw[pos:pos + 16].decode('latin1').rstrip(), int(raw[pos + 48:pos + 58])
            body = raw[pos + 60:pos + 60 + size]
            if name == '/':
                linker += 1
                if linker == 1:
                    n = struct.unpack_from('>I', body)[0]
                    where = struct.unpack_from('>%dI' % n, body, 4)
                    for o, s in zip(where, body[4 + 4 * n:].split(b'\0')):
                        self.index.setdefault(s.decode('latin1'), o)
            elif name == '//':
                long = body
            else:
                if name[0] == '/':
                    o = int(name[1:])
                    name = long[o:long.index(b'\0', o)].decode('latin1')
                self.members[pos] = (re.split(r'[\\/]', name.rstrip('/'))[-1], body)
            pos += 60 + size + (size & 1)


def simulate(folder, rsp='link.rsp', extra=()):
    """[(library, member, name that loaded it)], in order. extra: [(name, after)], a test: the list of names as it would be
    if an object also needed `name`, first seen right after the name `after`"""
    files = [x for x in open(os.path.join(folder, rsp)).read().split() if x[0] != '/']
    libs = [Library(next(p for p in (os.path.join(folder, f), os.path.join(LIBDIR, f)) if os.path.exists(p)))
            for f in files if f.lower().endswith('.lib')]
    defined, order, seen, weak = set(), [], set(), {}
    known = {x.file.upper() for x in libs}              # a member of LIBC asks for kernel32.lib again

    def add(raw):
        rows, more = coff(raw)
        for d in more:
            d = d.upper() if d.upper().endswith('.LIB') else d.upper() + '.LIB'
            if d not in known:
                known.add(d)
                libs.append(Library(os.path.join(LIBDIR, d)))
        for name, kind, w in rows:
            if kind in ('defined', 'common'):
                defined.add(name)
            elif name not in seen:
                seen.add(name)
                order.append(name)
            if kind == 'weak':
                weak.setdefault(name, w)
                if w[0] not in seen:
                    seen.add(w[0])
                    order.append(w[0])
    for f in files:
        if f.lower().endswith('.obj'):
            add(open(os.path.join(folder, f), 'rb').read())
    if '_WinMainCRTStartup' not in seen:
        seen.add('_WinMainCRTStartup')
        order.append('_WinMainCRTStartup')
    for name, after in extra:
        if name not in seen:
            seen.add(name)
            order.insert(order.index(after) + 1, name)
    out, loaded, again, k = [], set(), True, 0
    while again:
        again, k = False, 0
        while k < len(libs):                            # the default libraries stand behind the others
            lib, i = libs[k], 0
            while i < len(order):
                name = order[i]
                i += 1
                if name in defined or (name in weak and weak[name][1] == 1):
                    continue
                at = lib.index.get(name)
                if at is not None and (lib.file, at) not in loaded:
                    loaded.add((lib.file, at))
                    member, body = lib.members[at]
                    out.append((lib.file.upper(), member.lower(), name))
                    add(body)
                    again = True
            k += 1
    return out


def reported(path):
    """[(library, member, name)] from LINK's /VERBOSE text"""
    out, name = [], None
    for line in open(path, encoding='latin1'):
        m = re.match(r'\s+(Found|Loaded) (.*?)\s*$', line)
        if line.startswith('End Pass1'):
            break
        if m and m.group(1) == 'Found':
            name = m.group(2)
        elif m:
            lib, member = re.fullmatch(r'(.*)\((.*)\)', m.group(2)).groups()
            out.append((re.split(r'[\\/]', lib)[-1].upper(), member.lower(), name))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('folder')
    ap.add_argument('--verbose')
    ap.add_argument('--show', help='print the loads whose library or member matches')
    a = ap.parse_args()
    ours = simulate(a.folder)
    print(f'{len(ours)} members loaded (model)')
    for i, row in enumerate(ours):
        if a.show and re.search(a.show, ' '.join(row[:2]), re.I):
            print('%4d %-20s %-22s %s' % (i, *row))
    if a.verbose:
        real = reported(a.verbose)
        same = sum(x == y for x, y in zip(ours, real))
        print(f'LINK loaded {len(real)}; the same at the same place: {same}')
        for i, (x, y) in enumerate(zip(ours, real)):
            if x != y:
                print(f'the first difference, at {i}: model {x}, LINK {y}')
                break
        sys.exit(ours != real)


if __name__ == '__main__':
    main()
