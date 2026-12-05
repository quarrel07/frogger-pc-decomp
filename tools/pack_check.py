#!/usr/bin/env python3
"""Pack the compiled objects that pile up in build/check into one small archive.

The objects are near copies of each other, so one archive of all of them is far smaller than
compressing each alone (check.py already does that for every new object). check.py also calls
auto() at its end: once at least 500 objects are over an hour old, it packs those. The objects
of src/game itself stay, and so does everything newer.

Usage:
  pack_check.py pack             pack every object in build/check into build/check_packs/
  pack_check.py list [text]      packed objects whose name contains text, newest pack last
  pack_check.py restore NAME...  put packed objects back in build/check (from the newest pack)

pack removes a file only after the finished archive was read back, every object in it had the
SHA-256 of the file it came from, and the file on disk is still the one that was read. Each
pack has a list beside it (name, size, time, SHA-256).
"""
try:
    import fcntl
except ImportError:       # Windows: no automatic packing there
    fcntl = None
import glob
import gzip
import hashlib
import io
import lzma
import os
import sys
import tarfile
import time
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CHECK = os.path.join(ROOT, 'build/check')
PACKS = os.path.join(ROOT, 'build/check_packs')
AUTO_COUNT, AUTO_AGE, AUTO_EVERY = 500, 3600, 600   # objects, seconds old, seconds between looks
# objects of the same source file sort together; 64 MB reaches over a thousand neighbors
FILTERS = [{'id': lzma.FILTER_LZMA2, 'preset': 3, 'dict_size': 64 << 20}]


def read_list(pack):
    with gzip.open(pack[:-len('.tar.xz')] + '.tsv.gz', 'rt') as f:
        return [line.rstrip('\n').split('\t') for line in f]


def candidates(age):
    """Names of the objects at least age seconds old; empty ones (failed compiles) are left out."""
    names, now = [], time.time()
    with os.scandir(CHECK) as entries:
        for e in entries:
            if e.name.endswith(('.obj', '.obj.gz')):
                try:
                    st = e.stat()
                except FileNotFoundError:   # a running check.py replaced it
                    continue
                if st.st_size and now - st.st_mtime >= age:
                    names.append(e.name)
    return sorted(names)


def auto():
    """check.py's automatic packing. One process at a time, looking at most every 10 minutes;
    any failure is only a note on stderr, so it never changes check.py's output or result."""
    if fcntl is None:
        return
    try:
        os.makedirs(PACKS, exist_ok=True)
        looked = os.path.join(PACKS, 'looked')
        if os.path.exists(looked) and 0 <= time.time() - os.path.getmtime(looked) < AUTO_EVERY:
            return
        with open(os.path.join(PACKS, 'lock'), 'w') as lock:
            try:
                fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
            except BlockingIOError:   # another check.py is at it
                return
            try:
                own = {os.path.basename(f)[:-2] for f in glob.glob(os.path.join(ROOT, 'src/game/*.c'))}
                names = [n for n in candidates(AUTO_AGE) if n.split('.')[0] not in own]
                if len(names) >= AUTO_COUNT:
                    print('pack_check.py: ' + pack(names, AUTO_AGE), file=sys.stderr)
            finally:   # after a failure too, or every check.py would try again; not when killed
                with open(looked, 'w'):
                    pass
    except Exception as e:
        print(f'pack_check.py: automatic packing failed, check.py is not affected: {e}', file=sys.stderr)


def pack(names, age):
    """Pack the named objects; the caller holds the lock. Returns what was done, or raises."""
    for old in glob.glob(os.path.join(PACKS, '*.tmp')):   # an interrupted run's (nothing was removed for it)
        os.remove(old)
    base = os.path.join(PACKS, time.strftime('check_%Y-%m-%d_%H%M%S'))
    while os.path.exists(base + '.tar.xz'):   # never write over a pack
        time.sleep(1)
        base = os.path.join(PACKS, time.strftime('check_%Y-%m-%d_%H%M%S'))
    tmp, rows, seen = base + '.tmp', [], set()
    with lzma.open(tmp, 'wb', format=lzma.FORMAT_XZ, check=lzma.CHECK_SHA256, filters=FILTERS) as x, \
            tarfile.open(fileobj=x, mode='w|') as tar:
        for n in names:
            path = os.path.join(CHECK, n)
            try:
                with open(path, 'rb') as f:
                    st = os.fstat(f.fileno())
                    data = f.read()
                if time.time() - st.st_mtime < age:   # replaced since it was listed
                    continue
            except FileNotFoundError:   # a running check.py replaced it
                continue
            name = n
            if n.endswith('.gz'):
                try:
                    name, data = n[:-3], gzip.decompress(data)
                except (OSError, EOFError, zlib.error):   # damaged: left alone, the rest still pack
                    continue
            if name in seen or len(data) == 0:   # both forms, or still being written: left alone
                continue
            seen.add(name)
            info = tarfile.TarInfo(name)
            info.size, info.mtime = len(data), int(st.st_mtime)
            tar.addfile(info, io.BytesIO(data))
            rows.append((name, len(data), int(st.st_mtime), hashlib.sha256(data).hexdigest(), path, st))
    with open(tmp, 'rb') as f:
        os.fsync(f.fileno())
    with lzma.open(tmp) as x, tarfile.open(fileobj=x, mode='r|') as tar:
        back = [(m.name, m.size, m.mtime, hashlib.sha256(tar.extractfile(m).read()).hexdigest()) for m in tar]
    if back != [r[:4] for r in rows]:
        os.remove(tmp)
        raise RuntimeError('the archive does not read back the same: nothing was removed')
    with gzip.open(base + '.tsv.gz', 'wt') as f:
        f.writelines('\t'.join(map(str, r[:4])) + '\n' for r in rows)
    os.rename(tmp, base + '.tar.xz')
    removed = 0
    for *_, path, st in rows:
        try:
            now = os.stat(path)
        except FileNotFoundError:
            continue
        if (now.st_ino, now.st_size, now.st_mtime_ns) == (st.st_ino, st.st_size, st.st_mtime_ns):
            os.remove(path)
            removed += 1
    return (f'{len(rows)} objects ({sum(r[1] for r in rows) / 1e6:.0f} MB) packed into '
          f'{os.path.relpath(base, ROOT)}.tar.xz ({os.path.getsize(base + ".tar.xz") / 1e6:.1f} MB), '
          f'read back and compared; {removed} files removed')


def restore(names):
    want = {n[:-3] if n.endswith('.gz') else n for n in map(os.path.basename, names)}
    for p in sorted(glob.glob(os.path.join(PACKS, '*.tar.xz')), reverse=True):
        here = want & {r[0] for r in read_list(p)}
        if not here:
            continue
        with lzma.open(p) as x, tarfile.open(fileobj=x, mode='r|') as tar:
            for m in tar:
                if m.name in here:
                    out = os.path.join(CHECK, m.name)
                    if os.path.exists(out) or os.path.exists(out + '.gz'):
                        print(f'{m.name}: build/check already has one, left as it is')
                    else:
                        with open(out, 'wb') as f:
                            f.write(tar.extractfile(m).read())
                        print(f'{m.name}: restored (compiled {time.strftime("%Y-%m-%d %H:%M", time.localtime(m.mtime))})')
        want -= here
    if want:
        sys.exit('not in any pack: ' + ', '.join(sorted(want)))


def main():
    if sys.argv[1:] == ['pack']:
        if fcntl is None:
            sys.exit('pack needs macOS or Linux (fcntl)')
        os.makedirs(PACKS, exist_ok=True)
        with open(os.path.join(PACKS, 'lock'), 'w') as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            names = candidates(60)
            print(pack(names, 60) if names else 'nothing to pack')
    elif sys.argv[1:2] == ['restore'] and sys.argv[2:]:
        restore(sys.argv[2:])
    elif sys.argv[1:2] == ['list']:
        for p in sorted(glob.glob(os.path.join(PACKS, '*.tar.xz'))):
            for r in read_list(p):
                if not sys.argv[2:] or sys.argv[2] in r[0]:
                    print(os.path.basename(p), *r[:2], time.strftime('%Y-%m-%d %H:%M', time.localtime(int(r[2]))), sep='\t')
    else:
        sys.exit(__doc__)


if __name__ == '__main__':
    main()
