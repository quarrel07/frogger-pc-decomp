#!/usr/bin/env python3
"""Build a setup program (FROGNUKE, later SCEEUNIN and VIDSETUP) with Visual C++ 5.0 SP1 and compare it with the user's exe.

Usage: setup_build.py PROGRAM [--changed] [--no-link]
Steps: the resources are copied from the user's exe (game/disc/FROGGER/<PROGRAM>.EXE) into a .res file at build time
(nothing of the game is in the repository), StdAfx.cpp makes the precompiled header (/Yc) and each other <PROGRAM>/*.cpp
is compiled with it (/Yu), as an AppWizard project does (CL through tools/vc5tools.py), the functions are compared
(tools/setupmatch.py), LINK 5.02 links the objects and the .res (NAFXCW, LIBCMT and CTL3D32S come from the objects'
default libraries), and the whole file is compared byte for byte. The time stamps LINK and its CVTRES write are read
from the user's exe at build time (the file header's, and the resource directory's). Output: build/setup/<PROGRAM>/.
Exit status: 0 the same, 1 it differs or something failed. --changed: for a program whose source you changed. The same build, but
the end says how many functions differ and where the exe is, and the exit status is 0 unless something doesn't compile or link.
"""
import os
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import changed  # noqa: E402
import setupmatch  # noqa: E402
import vc5tools  # noqa: E402
import vctools  # noqa: E402

ROOT = vctools.ROOT
PROGRAMS = {
    # program: (sources in link order, StdAfx.cpp last; CL options; LINK options)
    'FROGNUKE': (['FrogNuke.cpp', 'FrogNukeDlg.cpp', 'StdAfx.cpp'],
                 ['/O1', '/GX', '/MT', '/W3', '/D', 'WIN32', '/D', 'NDEBUG', '/D', '_WINDOWS'],
                 ['/subsystem:windows', '/incremental:no', '/machine:I386']),
    # started: the app and the first dialog only (use --no-link until every file is written)
    'SCEEUNIN': (['SceeUnin.cpp', 'SceeUninDlg.cpp', 'SetupApp.cpp', 'UninstallDlg.cpp', 'MessageDlg.cpp', 'StdAfx.cpp'],
                 ['/O1', '/GX', '/MT', '/W3', '/D', 'WIN32', '/D', 'NDEBUG', '/D', '_WINDOWS'],
                 ['/subsystem:windows', '/incremental:no', '/machine:I386']),
    # started: VIDSETUP (use --no-link until every file is written)
    'VIDSETUP': (['VidWnd.cpp', 'DriverDlg.cpp', 'PageA.cpp', 'SetupApp.cpp', 'BaseDlg.cpp', 'PageDlg.cpp', 'VidApp.cpp', 'MainDlg.cpp', 'StdAfx.cpp'],
                 ['/O2', '/GX', '/MT', '/W3', '/D', 'WIN32', '/D', 'NDEBUG', '/D', '_WINDOWS'],
                 ['/subsystem:windows', '/incremental:no', '/machine:I386']),
}


def resources(exe_path):
    """The resources of a PE file as a .res file: (type, name, language, data), in the order of their data in the file"""
    b = open(exe_path, 'rb').read()
    exe = setupmatch.Exe(exe_path)
    pe = struct.unpack_from('<I', b, 0x3c)[0]
    rva, _ = struct.unpack_from('<II', b, pe + 24 + 96 + 8 * 2)
    root = exe.base + rva

    def u16(va, n=1):
        return struct.unpack('<%dH' % n, exe.read(va, 2 * n))

    def entries(va):
        _, _, _, _, named, ids = struct.unpack('<IIHHHH', exe.read(va, 16))
        for i in range(named + ids):
            name, target = struct.unpack('<II', exe.read(va + 16 + 8 * i, 8))
            if name & 0x80000000:
                n = u16(root + (name & 0x7fffffff))[0]
                name = ''.join(map(chr, u16(root + (name & 0x7fffffff) + 2, n)))
            yield name, target

    found = []
    for typ, t in entries(root):
        for name, n in entries(root + (t & 0x7fffffff)):
            for lang, leaf in entries(root + (n & 0x7fffffff)):
                drva, size, cp, _ = struct.unpack('<IIII', exe.read(root + leaf, 16))
                found.append((drva, typ, name, lang, exe.read(exe.base + drva, size)))
    found.sort(key=lambda x: x[0])

    def ident(x):
        if isinstance(x, int):
            return struct.pack('<HH', 0xffff, x)
        return x.upper().encode('utf-16-le') + b'\0\0'

    out = bytearray(b'\0\0\0\0\x20\0\0\0\xff\xff\0\0\xff\xff\0\0' + bytes(16))
    for _, typ, name, lang, data in found:
        head = ident(typ) + ident(name)
        head += bytes(-len(head) % 4)
        flags = 0x1010 if typ in (3, 14) else 0x1030
        head += struct.pack('<IHHII', 0, flags, lang, 0, 0)
        out += struct.pack('<II', len(data), 8 + len(head)) + head + data + bytes(-len(data) % 4)
    return bytes(out)


# data the user's exe gives at build time (nothing of it is in the repository): the object holds one .data range
# of the exe with a relocation for each pointer in the tables; it is linked in front of the named source's object
EXTRA_LIBS = {'SCEEUNIN': ['ole32.lib'], 'VIDSETUP': ['ole32.lib', 'ddraw.lib', 'version.lib']}
DATA_OBJECTS = {
    'SCEEUNIN': dict(name='Strings.obj', before='SetupApp.cpp', start=0x4270a0, end=0x42f934,
                     tables=[('A', 0x4270a0, 118), ('F', 0x427278, 118), ('C', 0x427450, 118), ('B', 0x427628, 118),
                             ('D', 0x427800, 118), ('E', 0x4279d8, 117)]),
    'VIDSETUP': dict(name='Strings.obj', before='SetupApp.cpp', start=0x42d0b8, end=0x43594c,
                     tables=[('A', 0x42d0b8, 118), ('F', 0x42d290, 118), ('C', 0x42d468, 118), ('B', 0x42d640, 118),
                             ('D', 0x42d818, 118), ('E', 0x42d9f0, 117)]),
}


def data_object(exe_path, spec):
    """An object with the exe's range [start, end) as .data, the six string tables as public symbols (g_aszTable<X>)"""
    import extract_data
    exe = setupmatch.Exe(exe_path)
    data = bytearray(exe.read(spec['start'], spec['end'] - spec['start']))
    rel = []
    for _, at, n in spec['tables']:
        for i in range(n):
            o = at - spec['start'] + 4 * i
            v = struct.unpack_from('<I', data, o)[0]
            if v:
                assert spec['start'] <= v < spec['end'], hex(v)
                struct.pack_into('<I', data, o, v - spec['start'])
                rel.append((o, '.data', 6))
    syms = [('.data', 0, 1, 3)] + [('?g_aszTable%s@@3PBQBDB' % x, at - spec['start'], 1, 2) for x, at, _ in spec['tables']]
    return extract_data.coff([('.data', bytes(data), 0xc0300040, rel)], syms)


# the DirectX GUIDs, copied from the user's exe at build time (their values are not in the repository): one .rdata block
# of 16 bytes per name, linked right after the named source's object, where the original defined them
GUID_OBJECTS = {
    'VIDSETUP': dict(name='DxGuids.obj', after='StdAfx.cpp', start=0x426b38,
                     names=['IID_IDirect3D2', 'IID_IDirect3D', 'IID_IDirectDraw2', 'IID_IDirect3DMMXDevice',
                            'IID_IDirect3DRampDevice', 'IID_IDirect3DRGBDevice', 'IID_IDirect3DHALDevice']),
}


def guid_object(exe_path, spec):
    """An object with the exe's GUIDs as .rdata (8-byte aligned, as the compiler emits them), each a public C symbol"""
    import extract_data
    exe = setupmatch.Exe(exe_path)
    data = exe.read(spec['start'], 16 * len(spec['names']))
    syms = [('.rdata', 0, 1, 3)] + [('_' + n, 16 * i, 1, 2) for i, n in enumerate(spec['names'])]
    return extract_data.coff([('.rdata', bytes(data), 0x40400040, [])], syms)


IMPORT_LIBS = {'VIDSETUP': ['ddraw.lib']}   # import libraries made at build time with the user's exe's import hints


def import_hints(exe_path, dll):
    """{name: hint} of the user's exe's imports from DLL (its hint/name table)"""
    exe = setupmatch.Exe(exe_path)
    pe = struct.unpack_from('<I', exe.b, 0x3c)[0]
    rva = struct.unpack_from('<I', exe.b, pe + 24 + 96 + 8 * 1)[0]
    def cstr(va):
        d = exe.read(va, 64)
        return d[:d.index(0)].decode()
    hints = {}
    while True:
        ilt, _, _, name, iat = struct.unpack('<5I', exe.read(exe.base + rva, 20))
        if not name:
            return hints
        if cstr(exe.base + name).lower() == dll.lower():
            t = exe.base + (ilt or iat)
            while True:
                e = struct.unpack('<I', exe.read(t, 4))[0]
                if not e:
                    break
                if not e & 0x80000000:
                    hints[cstr(exe.base + e + 2)] = struct.unpack('<H', exe.read(exe.base + e, 2))[0]
                t += 4
        rva += 20


def import_lib(exe_path, name):
    """The compiler's import library NAME with each import's hint (its .idata$6 section) set to the user's exe's.
    The compiler's libraries are an older SDK's; the exe was linked with a later one, whose hints differ."""
    data = bytearray(open(os.path.join(vc5tools.VC5, 'LIB', name.upper()), 'rb').read())
    hints = import_hints(exe_path, os.path.splitext(name)[0] + '.dll')
    o = 8
    while o + 60 <= len(data):
        size = int(data[o + 48:o + 58].decode().strip())
        m = o + 60
        if data[o:o + 16].strip() not in (b'/', b'//') and struct.unpack_from('<H', data, m)[0] == 0x14c:
            nsec, opt = struct.unpack_from('<H', data, m + 2)[0], struct.unpack_from('<H', data, m + 16)[0]
            for k in range(nsec):
                h = m + 20 + opt + 40 * k
                if data[h:h + 8] == b'.idata$6':
                    raw = m + struct.unpack_from('<I', data, h + 20)[0]
                    imp = bytes(data[raw + 2:raw + struct.unpack_from('<I', data, h + 16)[0]]).split(b'\0')[0].decode()
                    if imp in hints:
                        struct.pack_into('<H', data, raw, hints[imp])
        o = m + size + (size & 1)
    return bytes(data)


def stamps(exe_path):
    """(the file header's time stamp, the resource directory's) of the user's exe"""
    exe = setupmatch.Exe(exe_path)
    pe = struct.unpack_from('<I', exe.b, 0x3c)[0]
    rva = struct.unpack_from('<I', exe.b, pe + 24 + 96 + 8 * 2)[0]
    return struct.unpack_from('<I', exe.b, pe + 8)[0], struct.unpack('<I', exe.read(exe.base + rva + 4, 4))[0]


def compare(mine, theirs):
    a, b = open(mine, 'rb').read(), open(theirs, 'rb').read()
    if a == b:
        return f'byte for byte the same ({len(a)} bytes)'
    ranges, i = [], 0
    n = min(len(a), len(b))
    while i < n:
        if a[i] != b[i]:
            j = i
            while j < n and a[j] != b[j]:
                j += 1
            ranges.append((i, j))
            i = j
        else:
            i += 1
    total = sum(j - i for i, j in ranges)
    shown = ', '.join(f'0x{i:x}-0x{j:x}' for i, j in ranges[:12])
    return f'{total} bytes differ in {len(ranges)} ranges (sizes {len(a)} and {len(b)}): {shown}'


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 1 or args[0].upper() not in PROGRAMS:
        sys.exit(__doc__)
    prog = args[0].upper()
    sources, cl_options, link_options = PROGRAMS[prog]
    out = os.path.join(ROOT, 'build', 'setup', prog)
    os.makedirs(out, exist_ok=True)
    exe = os.path.join(ROOT, 'game', 'disc', 'FROGGER', setupmatch.EXE[prog])
    with open(os.path.join(out, prog + '.res'), 'wb') as f:
        f.write(resources(exe))
    src = os.path.join(ROOT, prog)
    objs = [os.path.splitext(s)[0] + '.obj' for s in sources]
    if prog in DATA_OBJECTS:
        spec = DATA_OBJECTS[prog]
        with open(os.path.join(out, spec['name']), 'wb') as f:
            f.write(data_object(exe, spec))
        objs.insert(sources.index(spec['before']), spec['name'])
    if prog in GUID_OBJECTS:
        spec = GUID_OBJECTS[prog]
        with open(os.path.join(out, spec['name']), 'wb') as f:
            f.write(guid_object(exe, spec))
        objs.insert(objs.index(os.path.splitext(spec['after'])[0] + '.obj') + 1, spec['name'])
    pch = ['/Fp' + prog + '.pch']
    steps = [(['/Ycstdafx.h'], [sources[-1]]), (['/Yustdafx.h'], sources[:-1])]
    for flag, files in steps:
        r = vc5tools.run('CL.EXE', ['/nologo', '/c', *cl_options, '/I' + vctools.winpath(src), *pch, *flag,
                                    *[vctools.winpath(os.path.join(src, s)) for s in files]], out)
        if r.returncode:
            sys.exit(f'{" ".join(files)}: CL failed\n{r.stdout}{r.stderr}')
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'setupmatch.py'), prog, *[os.path.join(out, o) for o in objs[:-1] if o in [os.path.splitext(x)[0] + '.obj' for x in sources]], *(['-v'] if '--v' in sys.argv else [])], stdout=subprocess.PIPE, universal_newlines=True)
    sys.stdout.write(r.stdout)
    found = changed.functions('setupmatch.py', r.stdout)
    if '--no-link' in sys.argv:
        return
    for name in IMPORT_LIBS.get(prog, []):
        with open(os.path.join(out, name), 'wb') as f:
            f.write(import_lib(exe, name))
    stamp, res_stamp = stamps(exe)
    r = vc5tools.run('LINK.EXE', ['/nologo', *link_options, '/out:' + prog + '.EXE', *objs, prog + '.res', *EXTRA_LIBS.get(prog, [])], out,
                     stamp=stamp, res_stamp=res_stamp)
    sys.stdout.write(r.stdout + r.stderr)
    if r.returncode:
        sys.exit(f'{prog}: LINK failed')
    built = os.path.join(out, prog + '.EXE')
    result = compare(built, exe)
    same = result.startswith('byte for byte the same')
    if '--changed' in sys.argv:
        if not found:
            sys.exit(f'tools/setupmatch.py could not compare the functions (the exe is there: {built})')
        print(changed.finished(built, found, same))
        return
    if not same:
        print(changed.refused(found[0] if found else [], f'tools/setup_build.py {prog}'))
    print(f'{prog}.EXE: ' + result)
    if not same:
        sys.exit(1)


if __name__ == '__main__':
    main()
