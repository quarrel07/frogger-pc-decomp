#!/usr/bin/env python3
"""Make the import libraries that VC 4.2 does not have (winplay, DPLAYX, DINPUT) or has in another version (DSOUND).

Usage: mklibs.py <output folder>
The names come from the export tables of the DLLs on the user's own disc (game/disc). A name's place in the sorted
list is its import hint. That gives the hint FROGGER.EXE has for all 29 imports by name from these four DLLs.
LIB reads a .def file and a small object that defines each name. The object is only read for the names: a __stdcall
function is _Name@16 in a library, but plain Name in the DLL, and LIB learns that from it. None of its code is in
the library. The winplay functions are __cdecl. The argument bytes of the others are in STDCALL.
"""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import relocs  # noqa: E402
import vctools  # noqa: E402

DLLS = ['winplay.dll', 'DPLAYX.dll', 'DINPUT.dll', 'DSOUND.dll']        # the DLL names as FROGGER.EXE spells them
STDCALL = {'DirectPlayLobbyCreateA': 20, 'DirectInputCreateA': 16, 'DirectSoundCreate': 12}
BY_NUMBER = {'DPLAYX.dll'}          # FROGGER.EXE imports from it by number, not by name


def run(argv, cwd, env):
    """One tool, with the limits of vctools.limited_run (tools/windows_kit.py puts its own in place of this)"""
    return vctools.limited_run(argv, cwd=cwd, env=env, timeout=vctools.TIMEOUT, stopped=124)



def make(out):
    out = os.path.abspath(out)
    os.makedirs(out, exist_ok=True)
    made = []
    for dll in DLLS:
        exports = relocs.exports(dll)
        if not exports:
            raise SystemExit(f'{dll} is not in game/disc (copy the whole disc there), or there is more than one')
        base = dll[:-4].lower()
        with open(os.path.join(out, base + '_names.c'), 'w') as f:
            for name in sorted(exports.values()):
                n = STDCALL.get(name)
                f.write(f'int {"" if n is None else "__stdcall "}{name}({", ".join(f"int a{i}" for i in range((n or 0) // 4)) or "void"}) {{ return 0; }}\n')
        with open(os.path.join(out, base + '.def'), 'w', newline='\r\n') as f:
            f.write(f'LIBRARY {dll}\nEXPORTS\n')
            for number, name in sorted(exports.items(), key=lambda x: x[1]):
                f.write(f'  {name}' + (f' @{number} NONAME' if dll in BY_NUMBER else '') + '\n')
        for cmd in (['vcnative.sh', 'CL.EXE', '/nologo', '/c', base + '_names.c'],
                    ['linknative.sh', 'LIB.EXE', '/NOLOGO', '/MACHINE:IX86', f'/DEF:{base}.def', f'/OUT:{base}.lib', base + '_names.obj']):
            argv, env = vctools.command(cmd[0], cmd[1:])
            r = run(argv, cwd=out, env=env)
            if r.returncode:
                raise SystemExit(f'{" ".join(cmd)}: exit status {r.returncode}\n{r.stdout}{r.stderr}')
        made.append(os.path.join(out, base + '.lib'))
    return made


if __name__ == '__main__':
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    for lib in make(sys.argv[1]):
        print(lib, os.path.getsize(lib), 'bytes')
