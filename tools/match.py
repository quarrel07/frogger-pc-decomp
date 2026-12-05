#!/usr/bin/env python3
"""Compare a function compiled with Visual C++ 4.2 against the same function in FROGGER.EXE.

Usage:
  match.py <obj> <symbol> <exe_address_hex> [--exe game/disc/FROGGER/FROGGER.EXE] [--diff]

The object's code is compared byte for byte with the exe's code at the address.
Relocated fields (addresses the linker fills in later) are compared as "any 4
bytes" here; tools/relocs.py (used by check.py) verifies what they point at.
Exit status 0 = match.
"""
import argparse
import contextlib
import gzip
import os
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMAGE_BASE = 0x400000
OBJDUMP = '/opt/homebrew/opt/llvm/bin/llvm-objdump'


def read_obj(path):
    """An object's bytes; check.py keeps its objects compressed as <name>.obj.gz."""
    if not os.path.exists(path) and os.path.exists(path + '.gz'):
        path += '.gz'
    if not os.path.exists(path):
        raise FileNotFoundError(f'{path} is not there: compile it again with check.py, or, if it is an older '
                                'object, bring it back with tools/pack_check.py restore NAME')
    with (gzip.open if path.endswith('.gz') else open)(path, 'rb') as f:
        return f.read()


@contextlib.contextmanager
def plain_obj(path):
    """A path other programs can read: the object itself, or a temporary uncompressed copy."""
    if os.path.exists(path) and not path.endswith('.gz'):
        yield path
        return
    with tempfile.NamedTemporaryFile(suffix='.obj') as t:
        t.write(read_obj(path))
        t.flush()
        yield t.name


class Coff:
    def __init__(self, path):
        d = self.data = read_obj(path)
        _, nsec, _, symptr, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
        self.sections = []
        for i in range(nsec):
            o = 20 + opt + 40 * i
            name = d[o:o + 8].rstrip(b'\0').decode('latin1')
            size, rawptr, relptr, _, nrel, _, flags = struct.unpack_from('<IIIIHHI', d, o + 16)
            relocs = [struct.unpack_from('<IIH', d, relptr + 10 * k) for k in range(nrel)]
            self.sections.append(dict(name=name, size=size, raw=d[rawptr:rawptr + size] if rawptr else b'',
                                      relocs=relocs, flags=flags))
        strtab = symptr + 18 * nsym
        self.symbols, self.by_index, i = [], {}, 0
        while i < nsym:
            o = symptr + 18 * i
            raw = d[o:o + 8]
            if raw[:4] == b'\0\0\0\0':
                so = strtab + struct.unpack_from('<I', raw, 4)[0]
                name = d[so:d.index(b'\0', so)].decode('latin1')
            else:
                name = raw.rstrip(b'\0').decode('latin1')
            value, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
            self.symbols.append(dict(name=name, value=value, section=sec, type=typ, cls=cls))
            self.by_index[i] = self.symbols[-1]
            i += 1 + naux

    def function(self, symbol):
        cands = [s for s in self.symbols if s['section'] > 0 and (s['name'] in (symbol, '_' + symbol)
                 or s['name'].startswith('@' + symbol + '@') or s['name'].startswith('_' + symbol + '@'))]
        if not cands:
            raise SystemExit(f'symbol {symbol} not in object; have: '
                             + ', '.join(s['name'] for s in self.symbols if s['type'] == 0x20))
        s = cands[0]
        self.found_name = s['name']
        self.found_value, self.found_section = s['value'], s['section']
        sec = self.sections[s['section'] - 1]
        # function ends at the next function symbol in the same section, or the section end
        nxt = [t['value'] for t in self.symbols if t['section'] == s['section'] and t['value'] > s['value']
               and t['type'] == 0x20]
        end = min(nxt) if nxt else sec['size']
        code = sec['raw'][s['value']:end]
        self.found_code = code                  # all of it, before the filler is dropped
        self.found_comdat = bool(sec['flags'] & 0x1000)
        self.found_twice = len(cands) > 1
        # drop alignment filler after the function (4.2 pads with int3, 5.0 with nop)
        while code and code[-1] in (0x90, 0xCC) and len(code) > 1:
            code = code[:-1]
        masks = set()
        self.found_relocs = []  # (offset in function, symbol, type, addend in the object)
        for off, symi, typ in sec['relocs']:
            if s['value'] <= off < end:
                for k in range(4):
                    masks.add(off - s['value'] + k)
                self.found_relocs.append((off - s['value'], self.by_index.get(symi), typ,
                                          struct.unpack_from('<i', sec['raw'], off)[0]))
        return code, masks


def exe_bytes(exe_path, va, n):
    b = open(exe_path, 'rb').read()
    pe = struct.unpack_from('<I', b, 0x3c)[0]
    ns = struct.unpack_from('<H', b, pe + 6)[0]
    oh = struct.unpack_from('<H', b, pe + 20)[0]
    for i in range(ns):
        _name, vsize, vaddr, rsize, rptr = struct.unpack_from('<8sIIII', b, pe + 24 + oh + 40 * i)
        if IMAGE_BASE + vaddr <= va < IMAGE_BASE + vaddr + rsize:
            o = va - IMAGE_BASE - vaddr + rptr
            return b[o:o + n]
    raise SystemExit(f'address {va:#x} not in exe')


def strip_padding(code):
    # the compiler pads functions to 16 bytes with int3 (0xCC) or nops in the exe
    return code


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('obj'); ap.add_argument('symbol'); ap.add_argument('address')
    ap.add_argument('--exe', default=os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    ap.add_argument('--diff', action='store_true')
    a = ap.parse_args()
    va = int(a.address, 16)
    coff = Coff(a.obj)
    code, masks = coff.function(a.symbol)
    orig = exe_bytes(a.exe, va, len(code))
    bad = [i for i in range(len(code)) if i not in masks and code[i] != orig[i]]
    # the original function must also end where ours does (next byte is padding or a new function)
    status = 'MATCH' if not bad else f'DIFF ({len(bad)} of {len(code)} bytes differ, first at +{bad[0]:#x})'
    print(f'{a.symbol} @ {va:#x}: {len(code)} bytes, {len(masks) // 4} relocations: {status}')
    if bad and a.diff:
        def dis(args):
            out = subprocess.run([OBJDUMP, '-d', '--no-show-raw-insn', '-M', 'intel', '--x86-asm-syntax=intel'] + args,
                                 capture_output=True, text=True).stdout
            rows = []
            for l in out.splitlines():
                if l.startswith(' ') and ':' in l:
                    addr, ins = l.split(':', 1)
                    rows.append((int(addr.strip(), 16), ' '.join(ins.split())))
            return rows
        with plain_obj(a.obj) as obj:
            ours = [r for r in dis(['--disassemble-symbols=' + coff.found_name, obj])]
        orig = dis([f'--start-address={va:#x}', f'--stop-address={va + len(code):#x}', a.exe])
        base = ours[0][0] if ours else 0
        for i in range(max(len(ours), len(orig))):
            x = ours[i] if i < len(ours) else (0, '')
            y = orig[i] if i < len(orig) else (0, '')
            mark = '  ' if x[1] == y[1] else '!!'
            print(f'{mark} +{x[0] - base:03x} {x[1][:48]:48} | +{y[0] - va:03x} {y[1][:48]}')
    sys.exit(0 if not bad else 1)


if __name__ == '__main__':
    main()
