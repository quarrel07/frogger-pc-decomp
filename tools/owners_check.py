#!/usr/bin/env python3
"""Check that each of the game's variables is in the object of its owner (config/vars.tsv), as LINK will read it.

Usage: owners_check.py BUILD_FOLDER [--src src/game] [--fault]      (BUILD_FOLDER: build.py's output, for example build/exe)
build.py runs the same check before it links, and stops on any difference. It reads only the final objects, so it
doesn't matter whether the C or the extracted data gives a variable. The file of an owner comes from config/files.tsv.
  another object   the variable is in an object that isn't its owner's (also when it is in the right one as well)
  no object        a variable in .data is nowhere, or the objects use a COMMON variable that is nowhere. A piece without a
                   name can be inside a variable of the C (in_c.tsv, from build.py), when that variable is there
It can't see a variable without a name in the objects (a static one, or a literal of an initializer), and it doesn't cover
.bss. It shows that the build follows config/vars.tsv, not that an owner is right: many are guesses, and it counts those.
--fault plants faults in memory. For variables of the C, in .data and in COMMON: it puts one in an object that isn't its owner's
as well, moves it there, takes it away, and gives it another owner. If the build has extracted variables (none today), it also
attaches their objects to the wrong one and takes them away. All of them have to show, and nothing else. Exit status 1 if not, or on any difference.
"""
import argparse
import bisect
import collections
import glob
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import attach  # noqa: E402
import extract_data as ed  # noqa: E402
import gen_data  # noqa: E402
import own_vars  # noqa: E402


def symbols(raw):
    """(names of the variables an object defines, names that it only uses)"""
    _, syms, strings, _ = attach.parse(raw)
    defined, used, i = set(), set(), 0
    while i < len(syms):
        value, sec = int.from_bytes(syms[i][8:12], 'little'), int.from_bytes(syms[i][12:14], 'little', signed=True)
        if syms[i][16] == 2:
            (defined if sec > 0 or not sec and value else used).add(attach.name_of(syms[i], strings))
        i += 1 + syms[i][17]
    return defined, used


def read_objects(folder):
    return {os.path.basename(p)[:-4] + '.c': symbols(open(p, 'rb').read()) for p in glob.glob(os.path.join(folder, '*.obj'))}


def check(data, objects, rows, in_c):
    """objects: {source file: symbols()}; rows: own_vars.read(); in_c: [(start, end)] of the C's variables -> ([(address, text)] of the differences, what was checked)"""
    rows = sorted((r for r in rows if r[4] in ('.data', 'COMMON')), key=lambda r: r[1])
    starts = [r[1] for r in rows]
    file_of = {int(r[0], 16): r[3] for r in ed.table('config/files.tsv')}
    at = {'_d_%06x' % a: a for a in data.symbols}
    at.update((n, a) for a, names in data.names.items() for n in names)

    def row(a):
        k = bisect.bisect_right(starts, a) - 1
        return rows[k] if k >= 0 and a < rows[k][1] + rows[k][2] else None
    where, used = collections.defaultdict(set), set()
    for name, (defined, refers) in objects.items():
        for n in defined & at.keys():
            where[at[n]].add(name)
        used |= {at[n] for n in refers & at.keys()}
    wrong, count = [], collections.Counter()
    for a, names in sorted(where.items()):
        r = row(a)
        if not r:
            continue
        want = file_of[r[3]]
        wrong += [(a, f'{data.sym(a)[1:]} ({a:06x}, {r[4]}) is in another object: {n}, and its owner is {want} ({r[6]})')
                  for n in sorted(names - {want})]
        if a == r[1]:
            count[r[4], r[6]] += 1
    literals = set(gen_data.initializer_literals(data))
    known = set(data.symbols)
    in_c = sorted(x for x in in_c if x[0] in where)
    for r in rows:
        k = bisect.bisect_left(in_c, (r[1],)) - 1
        if not r[0] and k >= 0 and r[1] < in_c[k][1]:
            continue
        if r[1] not in where and r[1] in known and r[1] not in literals and (r[4] == '.data' or r[1] in used):
            wrong.append((r[1], f'{data.sym(r[1])[1:]} ({r[1]:06x}, {r[4]}) is in no object, and its owner is {file_of[r[3]]} ({r[6]})'))
    text = '; '.join('%s: %s' % (s, ', '.join(f'{count[s, c]} {c}' for c in ('proven', 'likely', 'guess'))) for s in ('.data', 'COMMON'))
    return wrong, f'each variable is in the object of its owner (owners: {text})'


def faults(data, folder, objects, rows, inside):
    """Plant them one by one -> how many didn't show exactly"""
    file_of = {int(r[0], 16): r[3] for r in ed.table('config/files.tsv')}
    at = {'_d_%06x' % a: a for a in data.symbols}
    at.update((n, a) for a, names in data.names.items() for n in names)
    starts, literals = {r[1] for r in rows}, set(gen_data.initializer_literals(data))
    tests = []                                          # (what, objects, rows, the addresses that have to show, kind)
    for kind in ('vars', 'common'):
        for path in sorted(glob.glob(os.path.join(folder, f'data/{kind}_*.obj')))[:40:8]:
            raw = open(path, 'rb').read()
            mine = symbols(raw)[0]
            home = next((n for n, (defined, _) in objects.items() if mine and mine <= defined), None)
            if not home:
                continue
            other = next(n for n in sorted(objects) if n != home and not mine & objects[n][1])
            both = attach.attach(open(os.path.join(folder, 'obj', other[:-2] + '.obj'), 'rb').read(), raw)
            tests.append((f'{os.path.basename(path)} attached to {other}', dict(objects, **{other: symbols(both)}), rows, {at[n] for n in mine}, 'another object'))
            defined, used = objects[home]
            gone = dict(objects, **{home: (defined - mine, used | mine)})
            still = literals | {at[n] for defined, _ in gone.values() for n in defined & at.keys()}      # (a second name)
            tests.append((f'{os.path.basename(path)} taken out of {home}', gone, rows,
                          {at[n] for n in mine} & starts - still, 'no object'))
    in_c = {n for p in glob.glob(os.path.join(folder, 'data/*.obj')) for n in symbols(open(p, 'rb').read())[0]}
    have = {n for defined, _ in objects.values() for n in defined}
    c_rows = [r for r in rows if r[4] in ('.data', 'COMMON') and any(n in have and n not in in_c for n in data.names.get(r[1], []))]
    for r in c_rows[::max(1, len(c_rows) // 5)]:
        owner = next(f for f in sorted(file_of) if f != r[3])
        changed = [x[:3] + (owner,) + x[4:] if x == r else x for x in rows]
        tests.append((f'another owner for {data.sym(r[1])[1:]} of the C', objects, changed, {r[1]}, 'another object'))
    planted = collections.Counter()
    for section in ('.data', 'COMMON'):
        group = [r for r in c_rows if r[4] == section and r[1] not in literals]
        for r in group[::max(1, len(group) // 5)][:5]:
            home, mine, name = file_of[r[3]], {n for n in data.names[r[1]] if n in have}, data.sym(r[1])[1:]
            other = next((n for n in sorted(objects) if n != home and not mine & objects[n][0]), None)
            if not other or not mine <= objects[home][0]:
                continue
            extra = {other: (objects[other][0] | mine, objects[other][1] - mine)}
            gone = {home: (objects[home][0] - mine, objects[home][1] | mine)}
            tests.append((f'{name} also in {other}', dict(objects, **extra), rows, {r[1]}, 'another object'))
            tests.append((f'{name} moved to {other}', dict(objects, **extra, **gone), rows, {r[1]}, 'another object'))
            tests.append((f'{name} taken out of {home}', dict(objects, **gone), rows, {r[1]}, 'no object'))
            planted[section] += 1
    failed = 0
    for what, objs, rows_, want, kind in tests:
        got, _ = check(data, objs, rows_, inside)
        ok = want and {a for a, _ in got} == want and all(kind in x for _, x in got)
        failed += not ok
        print(f'{"shown" if ok else "NOT SHOWN"}: {what}: {len(got)} differences' + (f', for example {got[0][1]}' if got else ''))
    print(f'planted faults: {len(tests) - failed} of {len(tests)} shown; {len(c_rows)} variables are in the C '
          f'(moved or taken away: {planted[".data"]} in .data, {planted["COMMON"]} in COMMON)')
    return failed or not planted['.data'] or not planted['COMMON']


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('build')
    ap.add_argument('--src', default=os.path.join(ROOT, 'src/game'))
    ap.add_argument('--fault', action='store_true')
    a = ap.parse_args()
    data = ed.Data(os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'), a.src)
    objects, rows = read_objects(os.path.join(a.build, 'obj')), own_vars.read()
    if not objects:
        raise SystemExit(f'{a.build} has no objects: run build.py first')
    with open(os.path.join(a.build, 'in_c.tsv')) as f:
        inside = [tuple(int(v, 16) for v in x.split('\t')[:2]) for x in f.readlines()[1:]]
    wrong, text = check(data, objects, rows, inside)
    print('\n'.join(x for _, x in wrong) or text)
    bad = faults(data, a.build, objects, rows, inside) if a.fault else 0
    sys.exit(1 if wrong or bad else 0)


if __name__ == '__main__':
    main()
