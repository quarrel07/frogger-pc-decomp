#!/usr/bin/env python3
"""Watch each limit of vctools.limited_run end a small test program that breaks it.

Usage: limits_test.py      (POSIX only: Windows can't enforce these limits without other packages, see tools/vctools.py)
  - CPU time: an endless loop, with a limit of 1 second, is ended by the kernel
  - file size: a program that writes 4 MB, with a limit of 1 MB, is stopped at 1 MB
  - time limit: a program that waits forever, and one that it started, both end at the time limit (the whole group)
  - parent gone: a Python program that started a waiting program is killed. The watcher ends the waiting program.
    The control: without limited_run, the same program keeps running (the test ends it itself)
  - the limits are in the program, not in its parent, and they don't stop a program that stays inside them
Each waiting program holds one end of a pipe, and the test reads the other end: it is closed when the last of them ends.
Writes only to out/limits_test/ and empties it. Exit status 0: every limit was seen to work.
"""
import os
import resource
import select
import shutil
import signal
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import vctools  # noqa: E402

OUT = os.path.join(ROOT, 'out', 'limits_test')
PY = sys.executable
WAIT = 'import os, select, subprocess, sys\n'  # waits forever, with a second program that waits too
WAIT += 'if sys.argv[1:] == ["two"]:\n    subprocess.Popen([sys.executable, "-c", "import select; select.select([], [], [])"], close_fds=False)\n'
WAIT += 'os.write(int(os.environ["READY"]), str(os.getpid()).encode())\nselect.select([], [], [])\n'
results = []


def say(ok, text):
    results.append(bool(ok))
    print(f'{"ok  " if ok else "FAIL"} {text}', flush=True)


def closed(fd, seconds):
    """True when every program that holds the other end of the pipe has ended within the seconds"""
    ready, _, _ = select.select([fd], [], [], seconds)
    return bool(ready) and os.read(fd, 1) == b''


def ready(fd, seconds=20):
    """The process number that the waiting program writes when it runs, or None"""
    got, _, _ = select.select([fd], [], [], seconds)
    text = os.read(fd, 20) if got else b''
    return int(text) if text.isdigit() else None


def pipes():
    hold, held = os.pipe()          # the test reads hold; the waiting programs keep held open
    seen, tell = os.pipe()          # the waiting program writes one byte here when it runs
    os.set_inheritable(held, True)
    os.set_inheritable(tell, True)
    return hold, held, seen, tell


def cpu():
    t = time.time()
    r = vctools.limited_run([PY, '-c', 'while True: pass'], cpu=1, timeout=60)
    say(r.returncode in (-signal.SIGXCPU, -signal.SIGKILL), f'CPU time: the endless loop was ended by signal {-r.returncode} after '
        f'{time.time() - t:.1f} s (limit 1 s of CPU)')


def size():
    path = os.path.join(OUT, 'big')
    write = ('import signal\nsignal.signal(signal.SIGXFSZ, signal.SIG_DFL)\n'      # Python ignores the signal: give it back
             f'with open({path!r}, "wb") as f:\n    for _ in range(64):\n        f.write(bytes(65536))\n')
    r = vctools.limited_run([PY, '-c', write], size=1 << 20, timeout=60)
    got = os.path.getsize(path) if os.path.exists(path) else -1
    say(r.returncode == -signal.SIGXFSZ and got == 1 << 20, f'file size: the writer was ended by signal {-r.returncode}, its file has '
        f'{got} bytes (limit 1,048,576; it wanted 4,194,304)')
    r = vctools.limited_run([PY, '-c', write.replace('range(64)', 'range(8)')], size=1 << 20, timeout=60)
    say(r.returncode == 0 and os.path.getsize(path) == 512 << 10, f'control: 512 KB with the same limit: exit status {r.returncode}')


def wall_clock():
    hold, held, seen, tell = pipes()
    t = time.time()
    try:
        vctools.limited_run([PY, '-c', WAIT, 'two'], env=dict(os.environ, READY=str(tell)), timeout=2, pass_fds=(held, tell))
        say(False, 'time limit: the waiting program was not stopped')
    except subprocess.TimeoutExpired:
        took = time.time() - t
        os.close(held)
        os.close(tell)
        say(ready(seen, 0) and closed(hold, 10), f'time limit: the waiting program and the one it started both ended, {took:.1f} s '
            'after the start (limit 2 s)')


def parent_gone():
    for watched in (True, False):
        hold, held, seen, tell = pipes()
        start = (f'import os, subprocess, sys\nsys.path.insert(0, {os.path.join(ROOT, "tools")!r})\nimport vctools\n'
                 f'cmd = [sys.executable, "-c", {WAIT!r}]\nkeep = ({held}, {tell})\n')
        start += ('vctools.limited_run(cmd, timeout=None, pass_fds=keep)\n' if watched else
                  'subprocess.Popen(cmd, start_new_session=True, pass_fds=keep).wait()\n')
        parent = subprocess.Popen([PY, '-c', start], env=dict(os.environ, READY=str(tell)), pass_fds=(held, tell))
        os.close(held)
        os.close(tell)
        pid = ready(seen)
        if not pid:
            parent.kill()
            say(False, 'parent gone: the waiting program did not start')
            continue
        parent.kill()                   # SIGKILL: nothing in the parent runs any more
        parent.wait()
        gone = closed(hold, 10 if watched else 2)       # the control only shows that it keeps running
        if watched:
            say(gone, 'parent gone: the parent was killed, and the watcher ended the program that it had started')
        else:
            say(not gone, 'control: without limited_run, the program keeps running when its parent is killed')
            if not gone:
                os.killpg(pid, signal.SIGKILL)      # the control's own program, started above in a session of its own
                say(closed(hold, 10), 'control: the test ended it')


def inside():
    r = vctools.limited_run([PY, '-c', 'import resource; print(resource.getrlimit(resource.RLIMIT_CPU)[0], '
                             'resource.getrlimit(resource.RLIMIT_FSIZE)[0], resource.getrlimit(resource.RLIMIT_CORE)[0])'], timeout=60)
    want = f'{vctools.CPU_SECONDS} {vctools.FILE_BYTES} 0'
    mine = resource.getrlimit(resource.RLIMIT_CPU)[0]
    say(r.stdout.split() == want.split() and mine != vctools.CPU_SECONDS, f'the program has the limits ({r.stdout.strip()}), '
        f'this test does not (CPU: {mine})')
    r = vctools.limited_run([PY, '-c', 'import select; select.select([], [], [])'], timeout=1, stopped=124)
    say(r.returncode == 124 and 'stopped after 1 s' in r.stderr, f'the time limit as an exit status (what the tools get): {r.returncode}, '
        f'{r.stderr.strip()[-40:]}')
    r = vctools.limited_run(['no-such-program-here'], timeout=60)
    say(r.returncode == 127 and 'no-such-program-here' in r.stderr, f'a program that is not there: exit status {r.returncode}')


def main():
    if os.name == 'nt':
        print('NOT RUN: Windows enforces none of these limits without other packages (tools/vctools.py)')
        sys.exit(0)
    if os.path.exists(OUT):
        shutil.rmtree(OUT)
    os.makedirs(OUT)
    t = time.time()
    cpu()
    size()
    wall_clock()
    parent_gone()
    inside()
    shutil.rmtree(OUT)
    print(f'{sum(results)} of {len(results)} are right; {time.time() - t:.0f} s')
    sys.exit(0 if all(results) else 1)


if __name__ == '__main__':
    main()
