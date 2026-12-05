#!/usr/bin/env python3
"""Plant faults in a linked exe and make sure firstdiff.py names each one, for the right reason.

Usage: firstdiff_test.py [LINK FOLDER]      (default: build/exe/link, with frogger.exe, frogger.map and link.rsp)
The exe may already differ from the original. So each fault is judged by the findings that are new: at least one must
be of the kind and name given here, and nothing else may be new except what the fault itself brings (listed with it).
Faults in the bytes go into a copy of the exe. A swapped pair, a renamed function, and a variable that is renamed or
cut short are real links of changed objects. Without the objects, what depends on them must be NOT COMPARED.
If there is a link_standins folder beside the link folder (build.py's link with the stand-ins), its exe must have no difference.
Writes only to out/firstdiff_test/. Exit status 0: every fault was named.
"""
import os
import re
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import attach  # noqa: E402
import build  # noqa: E402
import firstdiff  # noqa: E402

ORIGINAL = os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE')
OUT = os.path.join(ROOT, 'out/firstdiff_test')


def findings(exe, map_path):
    d = firstdiff.Diff(ORIGINAL, exe, map_path)
    d.run()
    return d, {(s, k, t) for _, s, k, t in d.found}


def swap_sections(b, i, j):
    """Two sections of an object in each other's place (numbers from 1)."""
    opt, symptr, nsym = struct.unpack_from('<H', b, 16)[0], *struct.unpack_from('<II', b, 8)
    out = bytearray(b)
    p, q = 20 + opt + 40 * (i - 1), 20 + opt + 40 * (j - 1)
    out[p:p + 40], out[q:q + 40] = b[q:q + 40], b[p:p + 40]
    new, k = {i: j, j: i}, 0
    while k < nsym:
        o = symptr + 18 * k
        sec, _, cls, aux = struct.unpack_from('<hHBB', b, o + 12)
        if sec in new:
            struct.pack_into('<h', out, o + 12, new[sec])
        if aux and cls == 3 and struct.unpack_from('<H', b, o + 18 + 12)[0] in new:
            struct.pack_into('<H', out, o + 18 + 12, new[struct.unpack_from('<H', b, o + 18 + 12)[0]])
        k += 1 + aux
    return bytes(out)


def main():
    link = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'build/exe/link'))
    exe, mp = os.path.join(link, 'frogger.exe'), os.path.join(link, 'frogger.map')
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT)
    base, before = findings(exe, mp)
    flagged = ' '.join(t for _, k, t in before)
    pe, raw = base.b, base.b.b

    def off(va):
        return pe.exe.off(va)
    # a function that is the same in both now, with a call in it, and a variable and a literal that are the same
    func = next(a for a, (n, size) in sorted(base.functions.items()) if a in base.pair and 60 < size < 400 and a < 0x446000
                and n not in flagged and base.branches(base.o, a, size, size) and base.o.data(a + size, 1) == b'\xcc')
    name, size = base.functions[func]
    at = base.pair[func]
    rel = sorted(base.branches(base.o, func, size, size).items())
    rel = next(k for k, t in rel if not func <= t < func + size)
    plain = next(i for i in range(size) if not any(i - 4 < k <= i for k in [f - func for f in base.fixo if func <= f < func + size])
                 and not any(k <= i < k + 4 for k in base.branches(base.o, func, size, size)))
    var = next(a for a, n in sorted(base.vars.items()) if a in base.pair and 0x475000 < a < 0x48a000 and n >= 4
               and not any(a <= f < a + n for f in base.fixo) and base.label[a] not in flagged)
    lit = next(a for a in sorted(base.literals) if len(base.string(base.o, a)) > 6 and f'{a:#x}' not in flagged)
    slot = next(s for s, n in sorted(pe.exe.imports.items()) if n == 'SetFocus')
    hint = off(0x400000 + struct.unpack_from('<I', raw, off(slot))[0])
    rsrc = next(s for s in pe.secs if s[0] == '.rsrc')
    reloc = next(s for s in pe.secs if s[0] == '.reloc')
    inside = next(f for f in base.fixo if func <= f < func + size)
    page, entry = reloc[3], None
    while entry is None:
        rva, n = struct.unpack_from('<II', raw, page)
        for k in range(page + 8, page + n, 2):
            if 0x400000 + rva + (struct.unpack_from('<H', raw, k)[0] & 0xfff) == at + inside - func:
                entry = k
        page += n
    flip = lambda o: (o, bytes([raw[o] ^ 1]))  # noqa: E731
    faults = [
        ('a code byte', [flip(off(at + plain))], 'function different', name, r'$^'),
        ('a call to another place', [(off(at + rel), struct.pack('<i', struct.unpack_from('<i', raw, off(at + rel))[0] + 16))],
         'function target', name, r'$^'),
        ('int3 filler changed to nop', [(off(at + size), b'\x90')], 'function size', name, r'$^'),
        ('a data byte', [flip(off(base.pair[var]))], 'data different', base.label[var], r'$^'),
        ('a byte of a literal', [flip(off(base.pair[lit]) + 2)], 'literal different', f'{lit:#x}', r'the literal at'),
        ('a letter of an import name', [(hint + 2, b'Z')], 'import name', 'SetFocus', r'ZetFocus|import SetFocus'),
        ('an import hint', [(hint, b'\x01\x00')], 'import hint', 'SetFocus', r'$^'),
        ('a header field', [(pe.pe + 24 + 72, b'\0\0\x20\0')], 'header', 'stack reserve', r'$^'),
        ('the time stamp', [flip(pe.pe + 8)], 'header', 'time stamp', r'$^'),
        ('the DOS stub', [flip(0x50)], 'header', 'DOS header and stub', r'$^'),
        ('a resource byte', [flip(rsrc[3] + rsrc[2] - 64)], 'resource', 'bytes differ', r'$^'),
        ('a .reloc entry gone', [(entry, b'\0\0')], 'function different', name, r'addresses, the original has'),
    ]
    # places that have no name in the map: inside a variable, and the text of an initializer
    spot = next(x for x in sorted(base.inside) if x in base.pair and not any(x <= f < x + base.size[x] for f in base.fixo))
    tables = [f for f in base.fixo if f >= 0x46f000 and struct.unpack('<I', base.o.data(f, 4))[0] in base.texts]
    text = struct.unpack('<I', base.o.data(tables[0], 4))[0]
    other = next(t for t in sorted(base.texts) if base.string(base.o, t) != base.string(base.o, text))
    field = off(base.resolve(tables[0]))
    faults += [
        ('a data byte inside a variable', [flip(off(base.pair[spot]))], 'data different', base.label[spot], r'$^'),
        ("a byte of an initializer's text", [flip(off(base.pair[text]) + 2)], 'literal different', f'{text:#x}', r'the literal at'),
        ("a pointer to another initializer's text", [(field, struct.pack('<I', base.pair[other]))], 'data target', f'{text:#x}',
         rf'{text:#x}|{other:#x}'),
    ]
    if base.biases:             # only when the link has one (its data has moved)
        f, k = base.biases[0]
        o = off(base.pair[f] + k)
        faults.append(('an index with a bias moved by 4 bytes', [(o, struct.pack('<I', struct.unpack_from('<I', raw, o)[0] + 4))],
                       'function target', base.functions[f][0], r'$^'))
    else:
        print('(no index with a bias in this link that needs its object, so that fault is not planted)')
    good = 0

    def judge(what, exe_path, map_path, kind, text, also):
        nonlocal good
        _, after = findings(exe_path, map_path)
        new = after - before
        hit = [f for f in new if f[1] == kind and text in f[2]]
        rest = [f for f in new if f not in hit and not re.search(also, f[2])]
        ok = bool(hit) and not rest
        good += ok
        print(f'{"ok  " if ok else "FAIL"} {what}: ' + (f'{hit[0][1]}: {hit[0][2][:110]}' if hit else 'not named')
              + (f'; {len(rest)} other new findings, for example {sorted(rest)[0]}' if rest else ''))
        return ok
    for what, changes, kind, text, also in faults:
        b = bytearray(raw)
        for o, value in changes:
            b[o:o + len(value)] = value
        path = os.path.join(OUT, 'fault.exe')
        with open(path, 'wb') as f:
            f.write(b)
        judge(what, path, mp, kind, text, also)

    # real links of changed objects
    def relink(change):
        work = os.path.join(OUT, 'link')
        shutil.rmtree(work, ignore_errors=True)
        shutil.copytree(link, work, ignore=shutil.ignore_patterns('frogger.exe', 'frogger.map'))
        for obj in sorted(f for f in os.listdir(work) if re.fullmatch(r'u4[0-9a-f]{5}\.obj', f)):
            with open(os.path.join(work, obj), 'rb') as f:
                b = change(obj, f.read())
            with open(os.path.join(work, obj), 'wb') as f:
                f.write(b)
        for lib in ('cdaudio', 'game'):
            subprocess.run([os.path.join(ROOT, 'tools/linknative.sh'), 'LIB.EXE', f'@{lib}_lib.rsp'], cwd=work, capture_output=True)
        env = dict(os.environ, LINKNATIVE_TIME=build.STAMP, LINKNATIVE_RESTIME=build.RES_STAMP)
        r = subprocess.run([os.path.join(ROOT, 'tools/linknative.sh'), 'LINK.EXE', '@link.rsp'], cwd=work, env=env, capture_output=True, text=True)
        if r.returncode:
            print('the link failed:', r.stdout[:300])
        return os.path.join(work, 'frogger.exe'), os.path.join(work, 'frogger.map')
    # the control: the same objects linked again give the same findings
    _, again = findings(*relink(lambda obj, b: b))
    print(('ok  ' if again == before else 'FAIL') + ' control: the same objects linked again have the same findings')
    good += again == before
    # two neighbors of one size, so that nothing else moves
    slots = lambda a: (base.functions[a][1] + 15) // 16  # noqa: E731
    where = lambda a: base.code_at.get(base.pair.get(a), ('', ''))[1]  # noqa: E731
    blocks = sorted(a for a in base.functions if a < 0x446540)
    x, y = next((x, y) for x, y in zip(blocks, blocks[1:]) if slots(x) == slots(y) and re.match(r'u4', where(x)) and where(x) == where(y))
    obj = where(x)
    names = [base.code_at[base.pair[a]][0] for a in (x, y)]

    def swap(o, b):
        if o != obj:
            return b
        secs, syms, strings, _ = attach.parse(b)
        place = {}
        for s in syms:
            if s[16] == 2:
                place[attach.name_of(s, strings)] = struct.unpack_from('<h', s, 12)[0]
        return swap_sections(b, place[names[0]], place[names[1]])
    judge(f'two functions swapped ({names[0]}, {names[1]})', *relink(swap), 'function order', base.label[x], base.label[x] + '|' + base.label[y])
    old = base.code_at[at][0]
    judge(f'a function missing ({old} under another name)', *relink(lambda o, b: attach.rename(b, {old: old[0] + 'Other_name' + (re.search(r'@\d+$', old) or [''])[0]})),
          # its own bytes, up to the next function, can't be compared any more
          'function missing', name, rf'Other_name|{re.escape(name)}|to {min(a for a in base.functions if a > func):#x}: \d+ bytes that no')
    # a variable with addresses inside it that is there no more: each of them must be missing too
    def missing(what, places, files):
        _, after = findings(*files)
        # a row that was there before is not new when only its address in the built exe has moved
        old_rows = {(s, k, re.sub(r'it is at 0x\w+$', '', t)) for s, k, t in before}
        new = {f for f in after if (f[0], f[1], re.sub(r'it is at 0x\w+$', '', f[2])) not in old_rows}
        lost = {t.split(':')[0] for _, k, t in new if k == 'data missing'}
        rest = sorted(f for f in new if f[1] not in ('data missing', 'NOT COMPARED', 'header'))
        ok = lost == {base.label[x] for x in places} and not rest
        print(f'{"ok  " if ok else "FAIL"} {what}: data missing: {", ".join(sorted(lost)) or "nothing"}'
              + (f'; {len(rest)} other new findings, for example {rest[0]}' if rest else ''))
        return ok
    owned = {}
    for x, v in base.inside.items():
        owned.setdefault(v, set()).add(x)
    var = min(owned)
    old = next(n for v, n, _, _ in base.map if v == base.pair[var])
    good += missing(f'a variable missing ({old} under another name)', owned[var] | {var},
                    relink(lambda o, b: attach.rename(b, {old: old[0] + 'Other_name'})))
    # the last variable of an object's section, cut at the last address inside it
    cut = None
    for v in sorted(owned):
        x = max(owned[v])
        for name, module in {(n, m) for a, n, m, _ in base.map if a == base.pair[v]}:
            c = base.object(module)
            for q in c.symbols if c else []:
                if q['name'] == name and q['section'] > 0 and not cut:
                    sec = c.sections[q['section'] - 1]
                    last = all(z['value'] <= q['value'] for z in c.symbols if z['section'] == q['section'])
                    keep = q['value'] + x - v
                    if last and keep < sec['size'] and not any(r + 4 > keep for r, _, _ in sec['relocs']):
                        cut = v, x, module.split(':')[-1], q['section'], keep
    v, x, cut_obj, number, keep = cut

    def shorter(o, b):
        if o != cut_obj:
            return b
        out = bytearray(b)
        struct.pack_into('<I', out, 20 + struct.unpack_from('<H', b, 16)[0] + 40 * (number - 1) + 16, keep)
        return bytes(out)
    good += missing(f'the end of a variable missing ({base.label[v]}, cut at +{x - v:#x})', {x}, relink(shorter))
    # without the objects, the places inside variables can't be paired. They must not count as equal, or as missing
    alone = os.path.join(OUT, 'alone')
    os.makedirs(alone)
    for f in (exe, mp):
        shutil.copy(f, alone)
    bare, after = findings(os.path.join(alone, 'frogger.exe'), os.path.join(alone, 'frogger.map'))
    rows = [t for _, k, t in after if k == 'NOT COMPARED' and 'bytes: no linked object says' in t]
    ok = len(rows) == len(base.inside) and not any(x in bare.pair for x in base.inside) and not any(k == 'data missing' for _, k, _ in after) \
        and bare.blind['.data'] >= base.blind['.data'] + sum(base.size[x] for x in base.inside)
    good += ok
    print(f'{"ok  " if ok else "FAIL"} without the objects: {len(rows)} of {len(base.inside)} places inside variables are NOT COMPARED '
          f'({bare.blind[".data"]} bytes of .data that nothing covers, {base.blind[".data"]} with the objects)')
    total = len(faults) + 6
    standins = os.path.join(os.path.dirname(link), 'link_standins')
    if os.path.exists(os.path.join(standins, 'frogger.exe')):
        total += 1
        b, after = findings(os.path.join(standins, 'frogger.exe'), os.path.join(standins, 'frogger.map'))
        rows = [f for f in after if f[1] != 'NOT COMPARED']
        ok = b.o.b == b.b.b and not rows
        good += ok
        print(f'{"ok  " if ok else "FAIL"} the link with the stand-ins has the same bytes as the original: {b.o.b == b.b.b}, and {len(rows)} differences are named')
    else:
        print('(there is no link_standins/frogger.exe beside the link folder, so the link with the stand-ins is not checked)')
    print(f'{good} of {total} are right')
    sys.exit(0 if good == total else 1)


if __name__ == '__main__':
    main()
