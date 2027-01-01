#!/usr/bin/env python3
"""Rebuild every program of the game from this repository and say, one line each, whether it matches the original.

Usage: check_all.py [PROGRAM ...]   (default: all of them, in the order below)
  FROGGER   FROGGER.EXE        tools/build.py --out build/all/exe
  MRGLD16R  MRGLD16R.DLL       tools/dll_build.py MRGLD16R --out build/all/dlls
  MRD3D16R  MRD3D16R.DLL       tools/dll_build.py MRD3D16R --out build/all/dlls
  MRD3D08R  MRD3D08R.DLL       tools/dll_build.py MRD3D08R --out build/all/dlls
  FROGNUKE  FROGNUKE.EXE       tools/setup_build.py FROGNUKE   (build/setup/FROGNUKE)
  SCEEUNIN  SCEEUNIN.EXE       tools/setup_build.py SCEEUNIN
  VIDSETUP  VIDSETUP.EXE       tools/setup_build.py VIDSETUP
Each build runs in its own process group with limits on CPU time and file size; stopping this script stops the whole
group. The full output of each build is kept in build/all/<PROGRAM>.log.
Exit status: 0 every file checked matches byte for byte; 1 at least one doesn't, or a build failed.
"""
import os
import signal
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'build/all')
PY = sys.executable
PROGRAMS = [   # (name, file, command); a program whose source folder isn't in this copy of the repository is skipped
    ('FROGGER', 'FROGGER.EXE', [PY, 'tools/build.py', '--out', os.path.join(OUT, 'exe')]),
    ('MRGLD16R', 'MRGLD16R.DLL', [PY, 'tools/dll_build.py', 'MRGLD16R', '--out', os.path.join(OUT, 'dlls')]),
    ('MRD3D16R', 'MRD3D16R.DLL', [PY, 'tools/dll_build.py', 'MRD3D16R', '--out', os.path.join(OUT, 'dlls')]),
    ('MRD3D08R', 'MRD3D08R.DLL', [PY, 'tools/dll_build.py', 'MRD3D08R', '--out', os.path.join(OUT, 'dlls')]),
    ('FROGNUKE', 'FROGNUKE.EXE', [PY, 'tools/setup_build.py', 'FROGNUKE']),
    ('SCEEUNIN', 'SCEEUNIN.EXE', [PY, 'tools/setup_build.py', 'SCEEUNIN']),
    ('VIDSETUP', 'VIDSETUP.EXE', [PY, 'tools/setup_build.py', 'VIDSETUP']),
]
CPU_SECONDS = 3600          # per build, enforced by the kernel in the child
FILE_BYTES = 2 << 30        # no single file over 2 GB
WALL_SECONDS = 1800


def limits():
    import resource
    os.setsid()
    resource.setrlimit(resource.RLIMIT_CPU, (CPU_SECONDS, CPU_SECONDS))
    resource.setrlimit(resource.RLIMIT_FSIZE, (FILE_BYTES, FILE_BYTES))


def run(cmd, log):
    with open(log, 'w') as f:
        if os.name == 'nt':     # Windows: its own process group; taskkill /T ends the whole tree (no CPU or file limits there)
            p = subprocess.Popen(cmd, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT, creationflags=subprocess.CREATE_NEW_PROCESS_GROUP)
        else:
            p = subprocess.Popen(cmd, cwd=ROOT, stdout=f, stderr=subprocess.STDOUT, preexec_fn=limits)
        try:
            return p.wait(timeout=WALL_SECONDS)
        except BaseException:
            if os.name == 'nt':
                subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            else:
                try:
                    os.killpg(p.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
            p.wait()
            raise


def verdict(code, log):
    """-> (matches, the line to show)"""
    lines = [s.strip() for s in open(log, errors='replace').read().splitlines() if s.strip()]
    last = lines[-1] if lines else '(no output)'
    if code == 0 and ('byte for byte' in last or 'matches' in last):
        n = last.split('built with ')[1] if 'built with ' in last else ''
        return True, 'byte for byte' + (f' (with {n})' if n else '')
    return False, last


def main():
    want = [a.upper() for a in sys.argv[1:]]
    if any(a.startswith('-') for a in want) or any(a not in [p[0] for p in PROGRAMS] for a in want):
        sys.exit(__doc__)
    os.makedirs(OUT, exist_ok=True)
    rows, bad = [], 0
    for name, file, cmd in PROGRAMS:
        if want and name not in want:
            continue
        folder = 'MRD3D' if name.startswith('MRD3D') else name
        if not os.path.isdir(os.path.join(ROOT, folder)):
            continue
        t = time.time()
        log = os.path.join(OUT, name + '.log')
        try:
            code = run(cmd, log)
            ok, text = verdict(code, log)
        except subprocess.TimeoutExpired:
            ok, text = False, f'stopped after {WALL_SECONDS} s'
        bad += not ok
        rows.append((file, text, time.time() - t))
        print(f'{file:<14}{text}   ({time.time() - t:.0f} s)', flush=True)
    print(f'\n{len(rows) - bad} of {len(rows)} files match byte for byte')
    if bad:
        print('If you changed the source on purpose, build the file with --changed (README.md, "Building a changed game")')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
