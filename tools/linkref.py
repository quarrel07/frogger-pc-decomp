#!/usr/bin/env python3
"""Check the native linker (linknative.sh) against the real LINK.EXE, LIB.EXE and CVTRES.EXE (vc42.sh).

Usage: linkref.py <work folder> <TOOL.EXE> <input file,input file,...> <output file,...> -- <arguments>
       (file names without a path in the arguments; the inputs are copied into <work folder>/real and /native)
Both tools get the same inputs and the same arguments in a folder of their own. The real one runs first. Its time
stamps are then given to the native one, so nothing is left out of an exe's compare. Two kinds of stamps that no
switch can set are masked, and counted: the dates in a library's member headers, and the stamps of its members.
When two exes differ, it also says whether the order of the import slots inside each DLL is the only difference:
it puts the slots of both in one order (by name), changes every address of a slot to match (.reloc lists them) and
compares the whole files. The order depends on which MSVCRT40.DLL LINK loads (the cause is probably its sort, qsort,
but that isn't shown). CrossOver's own DLL and Windows XP's give another order than the original's. A copy of the 1996
DLL from the VC 4.2 disc, beside the real LINK.EXE on XP, gives the original's. They still count as different.
Exit status: 0 every output is the same, 1 something differs or is missing, 2 a tool could not run.
"""
import os
import shutil
import struct
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import relocs  # noqa: E402

LIMIT = 120         # seconds for one run


def run(script, tool, args, cwd, env):
    tmp = os.path.join(ROOT, 'out', 'linktmp')
    os.makedirs(tmp, exist_ok=True)
    env = dict(os.environ, TMP='Z:' + tmp.replace('/', '\\'), TEMP='Z:' + tmp.replace('/', '\\'), **env)
    t = time.time()
    with open(os.path.join(cwd, 'output.txt'), 'wb') as f:      # a file, not a pipe: Wine's server keeps a pipe open
        try:
            r = subprocess.run([os.path.join(ROOT, 'tools', script), tool, *args], cwd=cwd, env=env,
                               stdin=subprocess.DEVNULL, stdout=f, stderr=subprocess.STDOUT, timeout=LIMIT).returncode
        except subprocess.TimeoutExpired:
            r = 'time limit'
    return r, time.time() - t


def stamps(path):
    """(link time stamp, resource time stamp) of an exe, None for what it does not have"""
    b = open(path, 'rb').read()
    if b[:2] != b'MZ':
        return None, None
    pe = struct.unpack_from('<I', b, 0x3c)[0]
    link, res = struct.unpack_from('<I', b, pe + 8)[0], None
    for i in range(struct.unpack_from('<H', b, pe + 6)[0]):
        o = pe + 24 + struct.unpack_from('<H', b, pe + 20)[0] + 40 * i
        if b[o:o + 5] == b'.rsrc':
            res = struct.unpack_from('<I', b, struct.unpack_from('<I', b, o + 20)[0] + 4)[0]
    return link, res


def mask(data):
    """the library's bytes with its stamps as zeros, and how many there were"""
    if data[:8] != b'!<arch>\n':
        if data[:2] == b'\x4c\x01':
            return data[:4] + bytes(4) + data[8:], 1
        return data, 0
    out, pos, n = bytearray(data), 8, 0
    while pos + 60 <= len(data):
        size = int(data[pos + 48:pos + 58])
        out[pos + 16:pos + 28] = b' ' * 12
        n += 1
        if data[pos + 60:pos + 62] == b'\x4c\x01':
            out[pos + 64:pos + 68] = bytes(4)
            n += 1
        pos += 60 + size + (size & 1)
    return bytes(out), n


def sorted_slots(path):
    """The exe's bytes with the import slots of each DLL in the order of their names."""
    exe = relocs.Exe(path)
    out, pe = bytearray(exe.b), struct.unpack_from('<I', exe.b, 0x3c)[0]
    at, moved = 0x400000 + struct.unpack_from('<I', exe.b, pe + 24 + 104)[0], {}
    while True:
        ilt, _, _, _, iat = struct.unpack('<5I', exe.bytes(at, 20))
        if not iat:
            break
        rows, k = [], 0
        while exe.u32(0x400000 + ilt + 4 * k):
            slot = 0x400000 + iat + 4 * k
            rows.append((exe.imports[slot], slot, exe.u32(0x400000 + ilt + 4 * k), exe.u32(slot)))
            k += 1
        for k, (_, slot, a, b) in enumerate(sorted(rows)):
            moved[slot] = 0x400000 + iat + 4 * k
            struct.pack_into('<I', out, exe.off(0x400000 + ilt + 4 * k), a)
            struct.pack_into('<I', out, exe.off(0x400000 + iat + 4 * k), b)
        at += 20
    for place in exe.fixups:
        to = exe.u32(place)
        if to in moved:
            struct.pack_into('<I', out, exe.off(place), moved[to])
    return bytes(out)


def main():
    if '--' not in sys.argv or sys.argv.index('--') != 5:
        raise SystemExit(__doc__)
    work, tool, inputs, outputs = sys.argv[1:5]
    args = sys.argv[6:]
    dirs = {k: os.path.join(os.path.abspath(work), k) for k in ('real', 'native')}
    if any(' ' in d for d in dirs.values()):
        raise SystemExit('the path has a space: VC 4.2 cannot use it')
    for d in dirs.values():
        os.makedirs(d, exist_ok=True)
        for f in filter(None, inputs.split(',')):
            shutil.copyfile(f, os.path.join(d, os.path.basename(f)))
        for f in outputs.split(','):
            if os.path.exists(os.path.join(d, f)):
                os.remove(os.path.join(d, f))
    env = {}
    for which, script, e in (('real', 'vc42.sh', {'WINEDLLOVERRIDES': 'winemac.drv='}), ('native', 'linknative.sh', env)):
        code, took = run(script, tool, args, dirs[which], e)
        text = open(os.path.join(dirs[which], 'output.txt'), errors='replace').read().strip()
        print(f'{which:7} exit {code}, {took:.1f} s' + (f'\n  {text[:600]}' if text else ''))
        if not isinstance(code, int) or code < 0 or code >= 126:
            sys.exit(2)
        if which == 'real':
            real_code, real_text = code, text
            for f in outputs.split(','):
                p = os.path.join(dirs['real'], f)
                if os.path.exists(p):
                    link, res = stamps(p)
                    if link is not None:
                        env['LINKNATIVE_TIME'] = hex(link)
                        print(f'  {f}: link stamp {link:#x}' + (f', resource stamp {res:#x}' if res is not None else ''))
                    if res is not None:
                        env['LINKNATIVE_RESTIME'] = hex(res)
    bad = code != real_code or text != real_text
    if bad:
        print('the exit status or the messages are not the same')
    for f in outputs.split(','):
        p = [os.path.join(dirs[k], f) for k in ('real', 'native')]
        if not all(map(os.path.exists, p)):
            print(f'{f}: missing from ' + ' and '.join(k for k, q in zip(('real', 'native'), p) if not os.path.exists(q)))
            bad = True
            continue
        raw = [open(q, 'rb').read() for q in p]
        (a, n), (b, _) = map(mask, raw)
        diff = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
        same = a == b
        bad |= not same
        print(f'{f}: {len(a)} and {len(b)} bytes, ' + (f'the same ({n} stamps masked)' if same else
              f'{len(diff)} differ, first at {", ".join(hex(i) for i in diff[:8])} ({n} stamps masked)'))
        if not same and raw[0][:2] == raw[1][:2] == b'MZ':
            c, d = map(sorted_slots, p)
            print('  with the import slots of both in one order: ' + ('every byte is the same' if c == d else
                  f'{sum(x != y for x, y in zip(c, d)) + abs(len(c) - len(d))} bytes still differ'))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
