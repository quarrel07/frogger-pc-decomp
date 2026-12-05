#!/usr/bin/env python3
"""Plant faults in the linker stand-ins, and check that they are no evidence: two other sets of rows give the same bytes.

Usage: linker_standins_test.py
- build.py links without (A) and with the stand-ins (B), ends with status 0 and the one result line, names the stand-ins
  as NOT recovered code in its first line, and no other line says that the exe matches
- A is the recorded exe (ALONE in build.py) with and without the stand-in files, and a stand-in that gets into A's files, or into A's link, stops the build
- B's exe given as A, another exe as A, and a B with one wrong byte get status 1, A alone status 5 (verdict)
- every row is needed for B, and one more row that isn't needed is found
- without the fields, B differs only in 4 header bytes and the 1,024 zero bytes at its end. One field more or less is wrong
- stand-ins that put a byte, a name or an address field into the exe are refused. Marking library members works
- rows that can't be right are refused, and so are other inputs than A's
Each fault has to stop for its own reason: the message is checked. Writes only to out/linker_standins_test/ and empties it.
Exit status 0: everything was as it has to be.
"""
import contextlib
import os
import shutil
import struct
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import build  # noqa: E402
import linker_standins as S  # noqa: E402

OUT = os.path.join(ROOT, 'out/linker_standins_test')
OTHER_NAMES = {'__imp__RegDeleteKeyA@8': '__imp__GetUserNameA@8', '__imp__WaitForSingleObject@8': '__imp__DeleteFileA@4'}
bad, cases, work_number = [], 0, 0


def note(what, ok, more=''):
    global cases
    cases += 1
    print(('ok      ' if ok else 'FAILED  ') + what + (f': {more}' if more else ''), flush=True)
    if not ok:
        bad.append(what)


def refused(what, reason, f):
    try:
        f()
    except S.Refused as e:
        note(what, reason in str(e), str(e).replace('linker stand-ins: ', '').replace('\n', ' ')[:110])
    else:
        note(what, False, 'not refused')


@contextlib.contextmanager
def folder():
    global work_number
    work_number += 1
    path = os.path.join(OUT, 'link%d' % work_number)
    try:
        yield path
    finally:
        for p in (path, path + '_marked'):
            shutil.rmtree(p, ignore_errors=True)


def read(path):
    with open(path, 'rb') as f:
        return f.read()


def linked(rows, marked=None):
    """The exe of a link with these rows"""
    with folder() as work:
        S.link(rows, ALONE, work, build.run_tool, marked)
        return read(os.path.join(work, 'frogger.exe'))


def whole(rows, fault=None):
    """What build.py does for B. fault(folder): changes something between the link and the checks"""
    with folder() as work:
        S.link(rows, ALONE, work, build.run_tool)
        if fault:
            fault(work)
        S.measure(rows, ALONE, work, work + '_marked', build.run_tool)
        return read(os.path.join(work, 'frogger.exe'))


def not_needed(rows):
    return [r for i, r in enumerate(rows) if linked(rows[:i] + rows[i + 1:]) == WANT]


def run_build(root, *args):
    r = subprocess.run([sys.executable, os.path.join(root, 'tools/build.py'), *args], capture_output=True, text=True, errors='replace')
    return r.returncode, r.stdout + r.stderr


def altered(rows, change):
    return [S.Row(**change(dict(r._asdict()))) for r in rows]


def other_names(row):
    row['what'] = OTHER_NAMES.get(row['what'], row['what'])
    return row


def other_places(row):
    what, row = row['what'], other_names(row)
    if what.startswith('__imp__Reg'):
        row['object'], row['place'] = 'u401000.obj', 'first'
    elif 'WideChar' in what:
        row['object'], row['place'] = 'u414860.obj', 'last'
    elif what == '__chkstk':
        row['place'] = 'after:_malloc'
    return row


def fields_fault(flags, keep_relocations=True, static=False):
    """A version of the fields object: other section flags, no relocations, or no name that the map lists"""
    real = S.fields

    def fields(count):
        raw = bytearray(real(count))
        struct.pack_into('<I', raw, 56, flags)
        if not keep_relocations:
            struct.pack_into('<H', raw, 52, 0)
        if static:
            raw[struct.unpack_from('<I', raw, 8)[0] + 36 + 16] = 3
        return bytes(raw)
    return fields


@contextlib.contextmanager
def instead(name, value):
    old = getattr(S, name)
    setattr(S, name, value)
    try:
        yield
    finally:
        setattr(S, name, old)


def table_fault(change):
    """read() of a copy of the table with the first row changed"""
    path = os.path.join(OUT, 'table.tsv')
    with open(S.TABLE) as f, open(path, 'w') as g:
        lines = f.read().split('\n')
        k = next(i for i, x in enumerate(lines) if x.startswith('name\t'))
        lines[k] = '\t'.join(change(lines[k].split('\t')))
        g.write('\n'.join(lines))
    return S.read(path)


t0 = time.time()
shutil.rmtree(OUT, ignore_errors=True)
os.makedirs(OUT)
print('-- build.py: the two links and the result')
status, text = run_build(ROOT, '--out', os.path.join(OUT, 'both'))
ALONE, B = os.path.join(OUT, 'both/link'), os.path.join(OUT, 'both/link_standins')
WANT = read(os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
lines, ROWS = [x for x in text.split('\n') if x.strip()], S.read()
note('build.py: status 0', status == 0, f'status {status}')
if status != 0:
    print(text[-1500:])
    sys.exit(1)
alone, both = read(os.path.join(ALONE, 'frogger.exe')), read(os.path.join(B, 'frogger.exe'))
note('A is the recorded exe, and is not identical', build.sha1(os.path.join(ALONE, 'frogger.exe')) == build.ALONE and alone != WANT)
note('B is identical', both == WANT)
RESULT = f'FROGGER.EXE matches v3.0e (SHA-1 {build.extract_data.SHA1}), built with {len(ROWS)} linker stand-ins'
note('the first line names the stand-ins, and says that they are NOT recovered code', S.summary(ROWS) in lines[0] and 'NOT recovered code' in lines[0])
note('the last line is the result, with the number of rows in the table', lines[-1] == RESULT, lines[-1][:150])
note('no other line says that it matches, or "identical"', not any('match' in x.lower().replace("doesn't match", '') or 'identical' in x.lower()
                                                                    for x in lines[:-1]))
note('the report says what the stand-ins change, and names the SHA-1 without them', 'What the 10 linker stand-ins change'.replace('10', str(len(ROWS))) in text
     and f'without the stand-ins   {build.ALONE}' in text)

print('-- A and B mixed up (verdict)')
flipped = bytes([alone[0] ^ 1]) + alone[1:]
for what, args, want, said in (
        ('the real results', (alone, both), 0, RESULT), ("B's exe given as A", (both, both), 1, 'NOT ACCEPTED: the link without the stand-ins matches'),
        ("B's exe given as A, and A's as B", (both, alone), 1, 'NOT ACCEPTED: the link without the stand-ins matches'),
        ("A's exe given as B", (alone, alone), 1, "doesn't match the original: with the 10 linker stand-ins".replace('10', str(len(ROWS)))),
        ('another exe as A', (flipped, both), 1, "NOT ACCEPTED: the link without the stand-ins isn't the recorded exe"),
        ('B with one wrong byte', (alone, both[:-1] + b'\1'), 1, '1 byte differs'),
        ('only A (--no-standins)', (alone, None), 5, f'without the linker stand-ins. Its SHA-1 is {build.ALONE}'),
        ('only A, another exe', (flipped, None), 1, "isn't the recorded build without the stand-ins"),
        ('only A, if it were identical', (WANT, None), 0, 'built without linker stand-ins')):
    line, got = build.verdict(WANT, *args, len(ROWS))
    note(f'{what}: status {want}', got == want and said in line, f'status {got}: {line[:120]}')

print('-- every row is needed')
note('no row can be left out', not_needed(ROWS) == [], f'{len(ROWS)} links')
extra = ROWS[0]._replace(object='u465cd0.obj', place='last', what='__imp__FreeConsole@0')
found = linked(ROWS + [extra]) == WANT and not_needed(ROWS + [extra])
note('PLANTED: one more row that is not needed is found', found == [extra], str([r.what for r in found or []]))

print('-- the address fields')
fields = ROWS[-1]
note('the last row is the fields', fields.kind == 'fields' and not any(r.kind == 'fields' for r in ROWS[:-1]))
for n in (int(fields.what) - 1, int(fields.what) + 1):
    exe = linked(ROWS[:-1] + [fields._replace(what=str(n))])
    note(f'PLANTED: {n} fields are wrong', exe != WANT, f'{sum(x != y for x, y in zip(exe, WANT))} byte differs')
exe = linked(ROWS[:-1])
differ = [i for i in range(len(exe)) if exe[i] != WANT[i]]
note('without the fields: 4 header bytes and 1,024 zero bytes at the end of the file',
     len(differ) == 4 and max(differ) < 1024 and WANT[len(exe):] == bytes(1024), f'{len(differ)} and {len(WANT) - len(exe)}')

print('-- THE ROWS ARE NO EVIDENCE: other rows give the same bytes')
first, second = altered(ROWS, other_names), altered(ROWS, other_places)
second[-1:] = [fields._replace(what='100'), fields._replace(what=str(int(fields.what) - 100))]
k, n = (next(i for i, r in enumerate(second) if r.what == w) for w in ('__imp__GetUserNameA@8', '__imp__RegCloseKey@4'))
second[k], second[n] = second[n], second[k]
for what, rows, least in (('two other removed imports', first, 2), ('also other files, places and order, and the fields in two rows', second, 8)):
    changed = len([r for r in rows if r not in ROWS])
    note(f'{what}: the same bytes', whole(rows) == WANT and changed >= least, f'{changed} rows are different')

print('-- stand-ins that put something into the exe are refused')
for what, reason, fault in (
        ('a section that LINK has to keep', 'do not have the same names', fields_fault(0xc0300040)),
        ('the same, with a static name, so that the map does not list it', f'20294 and {20294 + int(fields.what)} address fields in .reloc', fields_fault(0xc0300040, static=True)),
        ('kept bytes, no address fields, a static name: only the marked link sees them', 'bytes of the exe come from the stand-ins', fields_fault(0xc0300040, False, True)),
        ('kept code', 'do not have the same names', fields_fault(0x60500020))):
    with instead('fields', fault):
        refused('PLANTED: ' + what, reason, lambda: whole(ROWS))
for library, name in (('LIBC.LIB', '_sprintf'), ('KERNEL32.LIB', '__imp__FreeConsole@0'), ('ADVAPI32.LIB', '__imp__RegCloseKey@4')):
    place = S.library(ALONE, library).index[name]
    n = sum(x != y for x, y in zip(linked([], {library: [place]}), alone))
    note(f'control: marking {name} in {library}, which the exe uses, changes the exe', n > 0, f'{n} bytes')
extra = ROWS[0]._replace(object='u465cd0.obj', place='last', what='_tmpfile')
refused('PLANTED: a library function whose data LINK keeps (_tmpfile)', 'do not have the same names', lambda: whole(ROWS + [extra]))

print('-- rows and inputs that are not right are refused')
refused('no evidence word', 'every column', lambda: table_fault(lambda x: x[:5] + [''] + x[6:]))
refused('a wrong evidence word', 'the evidence has to be', lambda: table_fault(lambda x: x[:5] + ['proven'] + x[6:]))
refused('nothing about what is arbitrary', 'every column', lambda: table_fault(lambda x: x[:6] + [' ']))
refused('another kind of row', 'not a kind', lambda: table_fault(lambda x: ['code'] + x[1:]))
row, text_row = ROWS[0], next(r for r in ROWS if r.kind == 'text')
for what, reason, r in (
        ('a name that the object has already', 'already', row._replace(what='__imp__FreeConsole@0')),
        ('a function of the game', 'defined in our own objects', row._replace(what='_Func_45b830')),
        ('a name that no library has', 'LINK, exit status', row._replace(what='_no_such_function')),
        ('a place that is not there', '0 times', row._replace(place='before:_nothing')),
        ('a place that is not a place', 'not a place for a name', row._replace(place='somewhere')),
        ('an object that is not there', 'not one of our objects', row._replace(object='u44b9e0.obj')),
        ('a text that no other object has', 'in 0 forms', text_row._replace(what='"no such text"')),
        ('a text at no text', 'not a place for a text', text_row._replace(place='before:"no such text"')),
        ('fields in an object of the game', 'fields goes in', fields._replace(object='u41b020.obj')),
        ('no number of fields', 'fields goes in', fields._replace(what='-5'))):
    refused(what, reason, lambda: linked([r]))


def flip(name, at=-1):
    def f(work):
        raw = bytearray(read(os.path.join(work, name)))
        raw[at] ^= 1
        with open(os.path.join(work, name), 'wb') as g:
            g.write(raw)
    return f


def code_of(name):
    """The code of the first function in A's object (before LINK sets its addresses), so that a fault can be put there"""
    return next(data for sec, _, data, _, flags in S.Object(os.path.join(ALONE, name)).secs if flags & 0x20 and data and len(data) > 32)


def more_names(path):
    obj = S.Object(path)
    obj.symbols.append([obj.record('_abs', 0)])
    obj.write()


refused('PLANTED: another object differs from A\'s', 'differs between the two links', lambda: whole(ROWS, flip('u401000.obj', 4000)))
refused('PLANTED: a member of game.lib differs from A\'s', 'differs between the two links',
        lambda: whole(ROWS, lambda d: flip('game.lib', read(os.path.join(d, 'game.lib')).index(b'.text\0\0\0') + 2)(d)))
refused('PLANTED: the code of a changed object differs from A\'s', 'in more than what the rows add',
        lambda: whole(ROWS, lambda d: flip('u41b020.obj', read(os.path.join(d, 'u41b020.obj')).index(code_of('u41b020.obj')))(d)))
refused('PLANTED: a changed object has a name that is in no row', 'in more than what the rows add',
        lambda: whole(ROWS, lambda d: more_names(os.path.join(d, 'u41b020.obj'))))
refused('PLANTED: game.lib has another version of a changed object', 'differs between the two links',
        lambda: whole(ROWS, lambda d: flip('game.lib', read(os.path.join(d, 'game.lib')).index(code_of('u447e90.obj')))(d)))
refused('PLANTED: the link line differs from A\'s', 'the same link.rsp', lambda: whole(ROWS, flip('link.rsp', 3)))

print('-- A with and without the stand-in files, and stand-ins that get into A')
tree = os.path.join(OUT, 'tree')
for d in ('FROGGER', 'MRGLD16R', 'MRD3D', 'config', 'tools'):
    shutil.copytree(os.path.join(ROOT, d), os.path.join(tree, d), ignore=shutil.ignore_patterns('linker_standins*', '__pycache__'))
os.mkdir(os.path.join(tree, 'build'))
for d in ('game', 'reference', 'build/native'):      # (build/native: only when the native tools are there)
    if os.path.exists(os.path.join(ROOT, d)):
        os.symlink(os.path.realpath(os.path.join(ROOT, d)), os.path.join(tree, d))
exe = os.path.join(tree, 'build/exe/link/frogger.exe')
status, text = run_build(tree, '--no-standins')
note('--no-standins without the files: status 5, and A is the recorded exe', status == 5 and build.sha1(exe) == build.ALONE, f'status {status}')
last = text.strip().split('\n')[-1]
note("... and it says so in its first and last lines: no stand-ins, doesn't match, the SHA-1 and how many bytes differ",
     'without the linker stand-ins' in text.split('\n')[0] and "doesn't match the original" in last and build.ALONE in last
     and build.differ_text(read(exe), WANT) in last, last[:150])
status, text = run_build(tree)
note('the normal build without the files: status 2', status == 2 and '(--no-standins builds without it)' in text
     and text.strip().endswith('FROGGER.EXE was not built.'), f'status {status}')
shutil.copy(S.TABLE, os.path.join(tree, 'config'))
with open(os.path.join(ROOT, 'tools/linker_standins.py')) as f:
    code = f.read()
planted = '    added = apply(rows, folder)\n    if marked'
note('the fault can be planted', code.count(planted) == 1)
with open(os.path.join(tree, 'tools/linker_standins.py'), 'w') as f:
    f.write(code.replace(planted, '    added = apply(rows, folder)\n    if marked is None:\n'
                                  '        shutil.copy(os.path.join(folder, OBJECT), alone)\n    if marked'))
status, text = run_build(tree)
note("PLANTED: a stand-in is copied to A's files: status 2", status == 2 and ("A's files changed" in text or 'do not have the same files' in text),
     f'status {status}')
shutil.copy(os.path.join(ROOT, 'tools/linker_standins.py'), os.path.join(tree, 'tools'))
with open(os.path.join(tree, 'tools/build.py')) as f:
    code = f.read()
planted = '    write_rsp([])\n'
note('the second fault can be planted', code.count(planted) == 1)
with open(os.path.join(tree, 'tools/build.py'), 'w') as f:
    f.write(code.replace(planted, '    added = linker_standins.apply(rows, link)\n    make_libs()\n    write_rsp(added)\n'))
status, text = run_build(tree)
note("PLANTED: A itself is linked with the stand-ins: its exe is the original's, and the build stops with status 2",
     read(exe) == WANT and status == 2 and 'matches v3.0e' not in text and 'is there already' in text, f'status {status}')
shutil.rmtree(OUT)
print(f'\n{cases} checks, {len(bad)} failed; {time.time() - t0:.0f} s')
sys.exit(1 if bad else 0)
