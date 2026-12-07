#!/usr/bin/env python3
"""Plant faults in a throwaway copy (out/check_test) and make sure check.py and callproof.py refuse each one for
the RIGHT reason. The real src is never touched, and the copy is removed at the end.

Each fault says what the checks must print. A fault in masked bytes must leave the function's other bytes equal
(no DIFF), or the test proves nothing and fails. Every case prints the reason the checks gave.
Usage: python3 tools/check_test.py      Exit status 1 when any case fails. It takes about a minute and a half."""
import os
import re
import shutil
import subprocess
import sys
import time

REAL = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
R = os.path.join(REAL, 'out/check_test')
shutil.rmtree(R, ignore_errors=True)
os.makedirs(R + '/build')
for d in ('FROGGER', 'MRGLD16R', 'MRD3D', 'config', 'tools'):
    shutil.copytree(os.path.join(REAL, d), os.path.join(R, d), ignore=shutil.ignore_patterns('__pycache__'))
for d in ('reference', 'game', 'build/native'):      # (build/native: only when the native tools are there)
    if os.path.exists(os.path.join(REAL, d)):
        os.symlink(os.path.realpath(os.path.join(REAL, d)), os.path.join(R, d))
os.chdir(R)
cases = failures = 0
T0 = time.time()


def say(ok, what, why):
    global cases, failures
    cases += 1
    failures += not ok
    print(f'{"ok  " if ok else "FAIL"} {what}\n       {why}')


def run(*args):
    return subprocess.run([sys.executable, 'tools/' + args[0], *args[1:]], capture_output=True, text=True)


def states(out):
    return {int(a, 16): s.strip() for a, s in re.findall(r'^(0x[0-9a-f]{8}) \S+\s+(.*)$', out, re.M)}


def found(out):
    return [x for x in out.splitlines() if x.startswith(('PROBLEM', 'CALL PROOF'))]


first = run('check.py')
shutil.copytree('build/check', 'objects')
BASE, OLD = states(first.stdout), set(found(first.stdout))
MATCHED = {a for a, s in BASE.items() if s == 'MATCH'}
if len(MATCHED) < 100:
    raise SystemExit('the unchanged copy does not check:\n' + first.stdout[-500:] + first.stderr[-500:])
print(f'unchanged copy: {len(MATCHED)} functions match, {len(OLD)} problems of its own (a planted fault must add new ones)')


def edit(addr, old, new, count=1):
    """change text in one function, from its marker to the next one (addr 0: the whole file)"""
    def change(t):
        i = t.upper().index(f'FUNCTION 0X{addr:08X}') if addr else 0
        j = t.find('/* FUNCTION', i + 5) if addr else len(t)
        j = len(t) if j < 0 else j
        if old not in t[i:j]:
            raise ValueError(f'the text to change is not there: {old!r}')
        return t[:i] + t[i:j].replace(old, new, count) + t[j:]
    return change


def before(addr, text):
    def change(t):
        i = t.index(f'/* FUNCTION 0x{addr:08x} */')
        return t[:i] + text + t[i:]
    return change


def fault(what, addr, edits, want, code=None, proof=None, full=False, differs=False):
    """addr: the function that must stop matching (None: no single one); want: text one new PROBLEM line (or the
    function's own line) must hold; code: the exit status check.py must give; proof: text a new CALL PROOF line must hold;
    full: check every file; differs: the fault changes bytes that are compared"""
    saved = {}
    try:
        for f, change in edits:
            p = 'FROGGER/' + f
            t = open(p).read()
            saved.setdefault(p, t)
            n = change(t)
            if n == t:
                raise ValueError('the edit changes nothing')
            open(p, 'w').write(n)
        r = run('check.py', *([] if full else ['--no-proof', *saved]))
        now, new = states(r.stdout), [x for x in found(r.stdout) if x not in OLD]
        state = now.get(addr, '(no line)') if addr else ''
        why = []
        if addr and BASE[addr] != 'MATCH':
            why.append('the function did not match before')
        if addr and state == 'MATCH' and want:
            why.append('check.py still says MATCH')
        if not differs and state.startswith('DIFF'):
            why.append('it changed compared bytes, so it does not test the masked ones')
        hits = [x for x in new if want and want in x and (not addr or f'{addr:#010x}' in x)]
        if differs and want and want in state:
            hits = [f'{addr:#010x} {state}']
        if want and not hits:
            why.append(f'no new line says {want!r}; new lines: {new[:3]}, state {state!r} {r.stderr[-200:]}')
        if code is not None and r.returncode != code:
            why.append(f'exit status {r.returncode}, not {code}')
        if r.returncode == 0 and want:      # on one file, check.py cannot see a fault that lies between files
            why.append('exit status 0')
        seen = [f'check.py, status {r.returncode}: {hits[0]}'] if hits else []
        if proof:
            # the proof alone, on the functions whose bytes are still the same
            same = MATCHED - {a for a, s in now.items() if s.startswith(('DIFF', 'SIZE', 'NOT'))}
            q = run('callproof.py', '--only', ','.join(hex(a) for a in same))
            got = [x for x in found(q.stdout) if x not in OLD and proof in x]
            if not got or q.returncode != 1:
                why.append(f'the call proof does not say {proof!r}: {[x for x in found(q.stdout) if x not in OLD][:3]} '
                           f'{q.stdout[-150:]} {q.stderr[-300:]}')
            else:
                seen.append(got[0])
        say(not why, what, '; '.join(why) if why else '\n       '.join(x[:230] for x in seen))
    except (ValueError, OSError) as e:
        say(False, what, f'the fault could not be planted: {e}')
    finally:
        for p, t in saved.items():
            open(p, 'w').write(t)
            o = 'build/check/' + os.path.basename(p)[:-2] + '.obj.gz'
            shutil.copy('objects/' + os.path.basename(o), o)        # the unchanged object again


def home(addr):
    """the source file that holds a function now (files are cut and joined, so no test names one)"""
    mark = f'FUNCTION 0X{addr:08X}'
    found_in = [x for x in sorted(os.listdir('FROGGER')) if x.endswith('.c') and mark in open('FROGGER/' + x).read().upper()]
    if len(found_in) != 1:
        raise SystemExit(f'{addr:#x} is marked in {found_in}')
    return found_in[0]


CD, A, B = home(0x446540), home(0x40d3c0), home(0x45d3f0)
# plain differences
fault('a wrong constant', 0x446540, [(CD, edit(0x446540, '0x400', '0x402'))], 'DIFF 1 bytes', 1, differs=True)
fault('a wrong field offset', 0x45d3f0, [(B, edit(0x45d3f0, '(p + 2)', '(p + 6)'))], 'DIFF 1 bytes', 1, differs=True)
# faults in the masked bytes
fault('a wrong offset from a table (masked)', 0x444d70, [(home(0x444d70), edit(0x444d70, 'g_4853e8[g_48a99c]', 'g_4853e8[g_48a99c + 1]'))],
      'points at 0x4853e4, expected 0x4853e8', 19, proof='_g_4853e8 has more than one address')
fault('a call to another game function', 0x40d3c0, [(A, edit(0x40d3c0, 'UnloadOptionsResources_445a90();', 'LoadOptionsResources_445a70();'))],
      'points at 0x445a90, expected 0x445a70', 19, proof='_LoadOptionsResources_445a70 is 0x445a70, the original goes to 0x445a90')
fault('another global', 0x444d60, [(home(0x444d60), edit(0x444d60, 'g_Option_page_request_g_498500 = 8', 'g_48a99c = 8'))],
      'points at 0x498500, expected 0x48a99c', 19, proof='_g_48a99c has more than one address')
fault('another import, through its slot', 0x446540, [(CD, edit(0x446540, 'PostMessageA(', 'DefWindowProcA('))],
      'points at import PostMessageA, expected DefWindowProcA', 19, proof='__imp__DefWindowProcA@16 is not the import USER32.dll!PostMessageA')
fault('another import, through its stub', 0x43dbe0, [(home(0x43dbe0), edit(0x43dbe0, 'Player_ShutDownVideoSystem()', 'Player_ShutDownSoundSystem()'))],
      'calls import Player_ShutDownVideoSystem', 19, proof='_Player_ShutDownSoundSystem is not the import winplay.dll!Player_ShutDownVideoSystem')
fault('another C runtime function', 0x41b840, [(home(0x41b840), edit(0x41b840, 'free(g_474d48)', 'malloc(g_474d48)'))],
      'points at 0x465f80, expected 0x465fd0', 19, proof="LIBC.LIB's _malloc is not the code at 0x465f80")
fault('another function passed as a callback', 0x45d3f0, [(B, edit(0x45d3f0, ', Func_45d430, p', ', MRPrintf_45b840, p'))],
      'points at 0x45d430, expected 0x45b840', 19, proof='_MRPrintf_45b840 is 0x45b840, the original goes to 0x45d430')
fault('another string of the same length', 0x4534e0, [(home(0x4534e0), edit(0x4534e0, '"IM_TRANS"', '"IM_TRANX"'))],
      'bytes differ at', 19, proof='differ')
fault('a switch entry that goes to another case', 0x42ba00, [(home(0x42ba00), edit(0x42ba00, '    case 2:\n', '')),
                                                             (home(0x42ba00), edit(0x42ba00, '    case 1:\n', '    case 1:\n    case 2:\n'))],
      'points at 0x42ba1f, expected 0x42ba7f', 19, proof='the original uses 0x42ba1f')
fault('an address written as a number', 0x43dbe0, [(home(0x43dbe0), edit(0x43dbe0, '(&g_47f5f8)', '((void *)0x47f5f8)'))],
      'a plain number in ours, an address (0x47f5f8) in the original', 18, proof='the original has an address here (0x47f5f8); ours is a plain number')
fault('a number written as an address', 0x446540, [(CD, edit(0x446540, '0x400', '(u32)g_000400')), (CD, before(0x446540, 'extern u8 g_000400[];\n\n'))],
      'an address in ours, a plain number in the original', 18, proof='our object has a relocation (_g_000400, type 0x6) where the original has no address')
# names that prove nothing
fault('a made-up function name that ends in the right address', 0x40d3c0, [(A, edit(0x40d3c0, 'UnloadOptionsResources_445a90();', 'Planted_445a90();'))],
      'the linker would find no function of this name', 20, proof='the linker would not find _Planted_445a90')
fault('a made-up data name whose address is not in the data', 0x444d60, [(home(0x444d60), edit(0x444d60, 'g_Option_page_request_g_498500 = 8', '*(s32 *)g_401000 = 8')),
                                                                          (home(0x444d60), edit(0, '/* FUNCTION 0x00444D60 */', 'extern u8 g_401000[];\n/* FUNCTION 0x00444D60 */'))],
      'only looks like an address', 20)
fault('a data name with no address', 0x446540, [(CD, edit(0x446540, 'g_4991c8', 'planted_name')),
                                                (CD, before(0x446540, 'extern void *volatile planted_name;\n\n'))],
      'UNCHECKED', 21)
fault('a caller with another calling convention (seen by the proof only)', None,
      [(A, edit(0, 'void UnloadOptionsResources_445a90(void);', 'void __stdcall UnloadOptionsResources_445a90(void);'))], None,
      proof='the linker would not find _UnloadOptionsResources_445a90@0: our function at 0x445a90 is _UnloadOptionsResources_445a90 (' + home(0x445a90)[:-2] + ')')
fault('a full check.py run fails on it', None,
      [(A, edit(0, 'void UnloadOptionsResources_445a90(void);', 'void __stdcall UnloadOptionsResources_445a90(void);'))],
      'the linker would not find _UnloadOptionsResources_445a90@0', full=True)
fault('a second definition in another file', None, [(CD, lambda t: t + '\nvoid UnloadOptionsResources_445a90(void)\n{\n}\n')],
      None, proof='_UnloadOptionsResources_445a90 is defined in more than one file')
# markers
fault('the same marker twice in a file', 0x446560, [(CD, edit(0x446580, 'FUNCTION 0x00446580', 'FUNCTION 0x00446560'))],
      '0x00446560 is marked in', 12)
fault('the same marker in two files', None, [(CD, lambda t: t + '\n/* FUNCTION 0x0040d3c0 */\nvoid Planted(void)\n{\n}\n')],
      f'0x0040d3c0 is marked in FROGGER/{A} and in FROGGER/{CD}', 12, full=True)
fault('a marker the pattern cannot read (an empty line)', None, [(CD, edit(0, 'FUNCTION 0x00446540 */\n', 'FUNCTION 0x00446540 */\n\n\n#define PLANTED 1\n'))],
      'MARKER', 11)
fault('a marker the pattern cannot read (7 digits)', None, [(CD, edit(0, 'FUNCTION 0x00446540 */', 'FUNCTION 0x0446540 */'))], 'MARKER', 11)
fault('a marker the pattern cannot read (spelling)', None, [(CD, edit(0, 'FUNCTION 0x00446540 */', 'Function: 0x00446540 */'))], 'MARKER', 11)
fault('a marker for an address that is not a function', None, [(CD, edit(0, 'FUNCTION 0x00446540', 'FUNCTION 0x00446544'))],
      f'0x00446544 MCPlayTrack_446540 (FROGGER/{CD}): no game function starts there', 13)
fault('a marker for an import stub', None, [(CD, edit(0, 'FUNCTION 0x00446540', 'FUNCTION 0x00446490'))],
      f'0x00446490 MCPlayTrack_446540 (FROGGER/{CD}): no game function starts there', 13)
fault('a game function with no marker', None, [(CD, edit(0, '/* FUNCTION 0x00446540 */\n', ''))],
      '0x00446540: a game function with no FUNCTION marker', 14, full=True)
fault('a marker on a declaration only', 0x446540, [(CD, edit(0x446540, 'void MCPlayTrack_446540(u32 wp)\n{\n    PostMessageA(g_4991c8, 0x400, wp, 0);\n}', 'void MCPlayTrack_446540(u32 wp);'))],
      'the object has no function of this name', 15)
fault('a file that does not compile', None, [(CD, edit(0x446540, 'wp, 0);', 'wp, 0;'))], 'does not compile: its 8 functions', 10)
# sizes: both have the original's bytes as far as they go (naked, so that only the end differs)
NAKED = '__declspec(naked) void LanguageSelectionUpdate_444d60(void)\n{\n    __asm mov g_Option_page_request_g_498500, 8\n%s}\n'
BODY = 'void LanguageSelectionUpdate_444d60(void)\n{\n    g_Option_page_request_g_498500 = 8;\n}\n'
fault('a function that stops early', 0x444d60, [(home(0x444d60), edit(0x444d60, BODY, NAKED % ''))], 'but it has 11', 17)
fault('a function with one more byte (int3, like the filler)', 0x444d60,
      [(home(0x444d60), edit(0x444d60, BODY, NAKED % '    __asm ret\n    __asm int 3\n'))], 'but it has 11', 17)

# a file without /Gy has the compiler's own filler, as the original has behind 0x4485c0 and not behind 0x448100
ENDS = {a: n for a, n in ((0x448580, 11), (0x448100, 1)) if a in MATCHED}     # outside that object: filler bytes that differ
USED = sorted({home(a) for a in (0x4485c0, 0x44b660, *ENDS)})
r = subprocess.run([sys.executable, 'tools/check.py', '--no-proof', *('FROGGER/' + x for x in USED)],
                   capture_output=True, text=True, env=dict(os.environ, CL_FLAGS='/Ox /G5'))
s = states(r.stdout)
say(ENDS and s.get(0x4485c0) == s.get(0x44b660) == 'MATCH' and all(s.get(a) == f'DIFF {n} bytes' for a, n in ENDS.items()),
    'one section for a whole file: its filler must be the original\'s filler',
    f'/Ox: 0x4485c0 {s.get(0x4485c0)}, 0x44b660 {s.get(0x44b660)}; only the filler differs at '
    + ', '.join(f'{a:#x} ({s.get(a)})' for a in ENDS))
for u in USED:
    shutil.copy(f'objects/{u[:-2]}.obj.gz', f'build/check/{u[:-2]}.obj.gz')

# an import by number is named by the DLL's export table: the right name is accepted, the wrong one is not
p = 'FROGGER/' + home(0x41b570)
t = open(p).read()
before_fix = [x for x in found(run('check.py', '--no-proof', p).stdout) if 'import DirectPlayLobbyCreateA' in x]
open(p, 'w').write(t.replace('DirectPlayCreate(', 'DirectPlayLobbyCreateA('))
after = run('check.py', '--no-proof', p)
open(p, 'w').write(t)
run('check.py', '--no-proof', p)
wrong = 'DirectPlayCreate(' in t
say((not wrong or len(before_fix) == 1) and states(after.stdout)[0x41b570] == 'MATCH' and 'DirectPlayLobby' not in '\n'.join(found(after.stdout)),
    'an import by number: only the name in the export table of the DLL is accepted',
    (before_fix[0] if before_fix else 'the source already has the right name') + '; with DirectPlayLobbyCreateA: ' + states(after.stdout)[0x41b570])

# no matching function uses a floating-point constant, so a small compiled function stands in for one
open('out_float.c', 'w').write('double Planted(double v)\n{\n    return v * 0.625;\n}\n')
test = subprocess.run([sys.executable, '-c', r'''
import os, struct, subprocess, sys
sys.path.insert(0, 'tools')
import callproof, match, relocs, x86len
root = os.getcwd()
z = lambda p: 'Z:' + os.path.join(root, p).replace('/', chr(92))
subprocess.run(['tools/vcnative.sh', 'CL.EXE', '/nologo', '/c', '/O2', '/G5', '/Fo' + z('float.obj'), z('out_float.c')], cwd=root, capture_output=True)
c = match.Coff('float.obj')
code, masks = c.function('Planted')
(off, sym, typ, addend), = c.found_relocs
assert sym['section'] > 0 and not c.sections[sym['section'] - 1]['flags'] & 0x20, sym      # VC 4.2 calls it $T<number>
exe = relocs.Exe(relocs.EXE)
at, data = 0x401000, 0x46e100          # any place in the code and in .rdata of this copy in memory
b = bytearray(exe.b)
struct.pack_into('<I', b, exe.off(at) + off, data)
struct.pack_into('<d', b, exe.off(data), 0.625)
exe.b = bytes(b)
assert relocs.check(c, exe, at) == (1, [], []), relocs.check(c, exe, at)
o = callproof.Obj(match.read_obj('float.obj'), 'float')
n, v, sec = next(x[:3] for x in o.syms.values() if x[0] == sym['name'])
proof = lambda: callproof.Proof.own_data(type('P', (), dict(exe=exe)), o, n, v, sec, data)
assert proof() is None, proof()
struct.pack_into('<d', b, exe.off(data), 0.6250000001)
exe.b = bytes(b)
got = relocs.check(c, exe, at)
assert got[0] == 0 and 'bytes differ' in got[1][0][2], got
assert 'differ' in (proof() or ''), proof()
print('float: the right constant passes;', got[1][0][1], got[1][0][2] + ';', proof())

# exact runtime names, switch targets and the instruction reader
L = callproof.Libc(relocs.Exe(relocs.EXE))
assert L.prove('_free', 0x465f80)[0] is None and L.prove('_free', 0x465fd0)[0] and L.prove('free', 0x465f80)[0]
for bad in ('0fff', 'ff38', '0f0b', 'd6', '66e80000'):      # not known or not whole: never a guess
    assert x86len.decode(bytes.fromhex(bad), 0) is None, bad
print('names and unknown instructions ok')
'''], capture_output=True, text=True)
say('float: the right constant passes' in test.stdout, 'a wrong floating-point constant', test.stdout.split('\n')[0] or test.stderr[-900:])
say('names and unknown instructions ok' in test.stdout, 'exact runtime names, and unknown instructions are refused',
    'ok' if 'names and' in test.stdout else test.stderr[-400:])

# a library's own data (libdata.py): its name is UUID.LIB's GUID_NULL, which 0x41c150 copies
G = home(0x41c150)


def guid(name):
    """the whole file with another name for the GUID that 0x41c150 copies"""
    def change(t):
        n = re.sub(r'\b(?:g_46e5a0|GUID_NULL)\b', name, t)
        if name not in n:
            raise ValueError('the GUID of 0x41c150 is not there')
        return n
    return change


def other_file(text):
    return CD, lambda t: t + '\n' + text + '\n'


# the source can have the name already: then there is nothing to rename first
NAMED = [] if re.search(r'\bGUID_NULL\b', open('FROGGER/' + G).read()) else [(G, guid('GUID_NULL'))]
GUID_DEF = 'typedef struct { unsigned long a; unsigned short b, c; unsigned char d[8]; } PLANTED_GUID;\n'
fault('library data: another name of the library at the right address', 0x41c150, [(G, guid('IID_IUnknown'))],
      'the library data is not proven: UUID.LIB(unknwn_i.obj)', 20, proof='the library data is not proven: UUID.LIB(unknwn_i.obj)')
fault('library data: the right name at another address', 0x444d60,
      [(home(0x444d60), edit(0x444d60, 'g_Option_page_request_g_498500 = 8', '*(s32 *)GUID_NULL = 8')),
       (home(0x444d60), edit(0, '/* FUNCTION 0x00444D60 */', 'extern u8 GUID_NULL[];\n/* FUNCTION 0x00444D60 */'))],
      'points at 0x498500, expected 0x46e5a0', 19, proof='_GUID_NULL is 0x46e5a0 (UUID.LIB(cguid_i.obj)+0x0), the original uses 0x498500')
fault('library data: a name at another offset in the right member', 0x41c150, [(G, guid('IID_IRpcChannel'))],
      'points at 0x46e5a0, expected 0x46e5b0', 19, proof='_IID_IRpcChannel is 0x46e5b0 (UUID.LIB(cguid_i.obj)+0x10), the original uses 0x46e5a0')
fault('library data: a name that no library defines', 0x41c150, [(G, guid('GUID_PLANTED'))], 'UNCHECKED', 21)
fault('library data: a name of a library that is not in the link line (UUID2.LIB)', 0x41c150, [(G, guid('CLSID_CDAOField'))], 'UNCHECKED', 21)
fault('library data: a DirectInput name, which only the copy of the exe\'s own bytes could have', None,
      [(home(0x44fe50), lambda t: t.replace('g_46cef0', 'c_dfDIKeyboard'))],
      'PROBLEM UNCHECKED: 0x0044fe50 Func_44fe50 +0x4b _c_dfDIKeyboard')
fault('library data: a game variable with the library\'s name (zero-filled, same file)', 0x41c150,
      [*NAMED, (G, lambda t: t.replace('extern NET_GUID GUID_NULL;', 'NET_GUID GUID_NULL;'))],
      'but our object defines it too', 20, proof=f'but {G[:-2]} defines it too')
fault('library data: a game variable with the library\'s name and bytes (same file)', 0x41c150,
      [*NAMED, (G, lambda t: t.replace('extern NET_GUID GUID_NULL;', 'NET_GUID GUID_NULL = {0};'))],
      'but our object defines it too', 20, proof=f'but {G[:-2]} defines it too')
fault('library data: a game variable with the library\'s name in another file (seen by the proof only)', None,
      [*NAMED, other_file(GUID_DEF + 'PLANTED_GUID GUID_NULL = {0};')], None, proof=f'but {CD[:-2]} defines it too')
fault('library data: the same, and a full check.py run fails on it', None,
      [*NAMED, other_file(GUID_DEF + 'PLANTED_GUID GUID_NULL;')], f'but {CD[:-2]} defines it too', full=True)

# the right name is accepted, and an address in a list of names changes nothing: it is refused
gp, sp = 'FROGGER/' + G, 'config/symbols.tsv'
gt, st = open(gp).read(), open(sp).read()
open(gp, 'w').write(guid('GUID_NULL')(gt))
right = run('check.py', '--no-proof', gp)
proved = run('callproof.py', '--only', '0x41c150')
shutil.copy(f'build/check/{G[:-2]}.obj.gz', 'guid.obj.gz')
listed = []
for at in ('0x0046e5a0', '0x00498500'):
    open(sp, 'w').write(st.rstrip('\n') + f'\n{at}\tdata\tGUID_NULL\tplanted\n')
    r = run('check.py', '--no-proof', gp)
    q = run('callproof.py', '--only', '0x41c150')
    listed.append((states(r.stdout)[0x41c150], [x for x in found(r.stdout) if 'is a name of the game' in x],
                   [x for x in found(q.stdout) if 'is a name of the game' in x], q.returncode))
open(sp, 'w').write(st)
open(gp, 'w').write(gt)
say(states(right.stdout)[0x41c150] == 'MATCH' and not set(found(right.stdout)) - OLD and proved.returncode == 0
    and "1 references to a library's own data" in proved.stdout,
    'library data: the right name is accepted (GUID_NULL)', f'check.py: {states(right.stdout)[0x41c150]}; {proved.stdout[-190:].strip()}')
say(all(s != 'MATCH' and a and b and c == 1 for s, a, b, c in listed),
    'library data: a game variable in config/symbols.tsv with the name, at the right address and at another',
    '\n       '.join(f'{s}: {a[:1]} {b[:1]}'[:330] for s, a, b, c in listed))

# faults in the exe and in the libraries, in memory: each one must be refused by relocs.py AND by callproof.py
test = subprocess.run([sys.executable, '-c', r"""
import copy, gzip, os, struct, sys
sys.path.insert(0, 'tools')
import build, callproof, libdata, match, relocs
unit = sys.argv[1]
os.makedirs('guid_objs', exist_ok=True)
for f in os.listdir('objects'):
    if f.endswith('.obj.gz') and not os.path.exists('guid_objs/' + f):
        os.symlink(os.path.abspath(('guid.obj.gz' if f == unit + '.obj.gz' else 'objects/' + f)), 'guid_objs/' + f)
real_exe, real_lib = relocs.Exe, libdata.LibData
AT, SIZE = 0x46e5a0, 576


def look(change_exe=None, change_lib=None):
    "-> (why relocs.py refuses, why callproof.py refuses), None when it accepts"
    exe = real_exe(relocs.EXE)
    if change_exe:
        b = bytearray(exe.b)
        change_exe(exe, b)
        exe.b = bytes(b)

    class Changed(real_lib):
        def __init__(self, e):
            real_lib.__init__(self, e)
            if change_lib:
                change_lib(self)
    relocs.Exe, libdata.LibData = (lambda path: exe), Changed
    libdata._all.clear()
    try:
        c = match.Coff('guid.obj')
        c.function('MNFindSessions_41c150')
        _, bad, unk = relocs.check(c, exe, 0x41c150)
        one = [w for _, n, w in bad + unk if n == '_GUID_NULL']
        problems = [x for x in callproof.run('guid_objs', {0x41c150})[0] if 'MNFindSessions_41c150' in x]
    finally:
        relocs.Exe, libdata.LibData = real_exe, real_lib
        libdata._all.clear()
    return (one or [None])[0], (problems or [None])[0]


def refused(what, why, change_exe=None, change_lib=None):
    a, b = look(change_exe, change_lib)
    good = a and b and why in a and why in b
    print(f"{'REFUSED' if good else 'MISSED'}|{what}|{a} // {b}")


print('CONTROL|' + ('ok' if look() == (None, None) else 'FAIL') + '|' + str(look()))
ex = real_exe(relocs.EXE)
def flip(at):
    def f(e, b): b[e.off(at)] ^= 1
    return f
for off in (0, 300, SIZE - 1):
    refused(f'one changed byte in the exe, at +{off}', 'at 0 places', flip(AT + off))
def uuid(L): return next(x for x in L.line if x.name == 'UUID.LIB')
def member(L): return next(o for o in uuid(L).members if any(s[0] == '_GUID_NULL' for s in o.syms.values()))
def raw(L):
    o = member(L); r, rel, fl, size = o.secs[0]
    o.secs[0] = (r[:100] + bytes([r[100] ^ 1]) + r[101:], rel, fl, size)
refused('one changed byte in the member', 'at 0 places', None, raw)
refused('a second copy of the bytes in the exe', 'at 2 places',
        lambda e, b: b.__setitem__(slice(e.off(0x470000), e.off(0x470000) + SIZE), e.bytes(AT, SIZE)))
refused('an address added in the .reloc table', 'only the exe has an address', lambda e, b: e.fixups.add(AT + 0x10))
refused('an address that overlaps the start', 'only the exe has an address', lambda e, b: e.fixups.add(AT - 2))
def rel(L):
    o = member(L); r, _, fl, size = o.secs[0]
    o.secs[0] = (r, [(0x20, next(k for k, s in o.syms.items() if s[0] == '_GUID_NULL'), 6)], fl, size)
refused('a relocation added in the member', 'only the member has an address', None, rel)
def rel20(L):
    o = member(L); r, _, fl, size = o.secs[0]
    o.secs[0] = (r, [(0x20, next(k for k, s in o.syms.items() if s[0] == '_GUID_NULL'), 0x14)], fl, size)
refused('a relocation of another type', 'is not an absolute address', None, rel20)
def symbol(new):
    def f(L):
        o = member(L)
        k = next(k for k, s in o.syms.items() if s[0] == '_GUID_NULL')
        o.syms[k] = new(o.syms[k])
    return f
refused('the name at another offset in the member', '0x46e5a0', None, symbol(lambda s: s[:1] + (16,) + s[2:]))
refused('the name as a function', 'not as data', None, symbol(lambda s: s[:3] + (0x20,) + s[4:]))
refused('the name outside the section', 'not inside its section', None, symbol(lambda s: s[:1] + (SIZE,) + s[2:]))
def flags(bit):
    def f(L):
        o = member(L); r, rl, fl, size = o.secs[0]
        o.secs[0] = (r, rl, fl | bit, size)
    return f
refused('a section of code', 'the section is code', None, flags(0x20))
refused('a COMDAT section', 'the section is COMDAT', None, flags(0x1000))
def aligned(L):
    o = member(L); r, rl, fl, size = o.secs[0]
    o.secs[0] = (r, rl, fl & ~0xf00000 | 0x700000, size)        # 64 bytes; 0x46e5a0 is a multiple of 32 only
refused('a place without the alignment of the section', 'does not have the alignment', None, aligned)
def moved(e, b):
    b[e.off(0x470000):e.off(0x470000) + SIZE] = e.bytes(AT, SIZE)
    b[e.off(AT)] ^= 1
refused('the bytes in .data only, not in .rdata', 'its section is .rdata, but the bytes are in .data', moved)
def second_member(L):
    x = copy.copy(member(L)); x.syms = {0: ('_OTHER', 0, 1, 0, 2)}; x.label = 'planted.obj'
    L.line[0].members.append(x)
refused('the same bytes in another member, under another name', 'has a section with the same bytes', None, second_member)
refused('a second library with the name', 'not one library only', None, lambda L: L.line[0].index.update({'_GUID_NULL': [0]}))
refused('two entries in the index', 'in one member only', None, lambda L: uuid(L).index['_GUID_NULL'].append(0))
refused('a library whose SHA-1 is not known', 'checks no SHA-1', None, lambda L: setattr(uuid(L), 'original', False))
refused('a variable of config/vars.tsv with the name', 'is a name of the game', None, lambda L: L.ours.add('GUID_NULL'))
refused('a DLL that exports the name', 'exported by a DLL', None, lambda L: L.exports.add('GUID_NULL'))
key = build.VC + 'LIB/UUID.LIB'
old = build.NEEDED[key]
build.NEEDED[key] = '0' * 40
refused('a UUID.LIB with another SHA-1', 'its SHA-1 differs')
build.NEEDED[key] = old

# a member that has addresses: LIBC.LIB's ctype.obj (its two pointers are right, and then each fault is refused)
def ctype(change=None, change_lib=None):
    exe = real_exe(relocs.EXE)
    if change:
        b = bytearray(exe.b); change(exe, b); exe.b = bytes(b)
    L = real_lib(exe)
    if change_lib:
        change_lib(L)
    return L.find('__ctype')
at, what = ctype()
L = real_lib(ex)
o, k = next((o, s[2]) for x in L.line if x.name == 'LIBC.LIB' for o in x.members for s in o.syms.values() if s[0] == '__ctype' and s[2] > 0)
spots = sorted(r for r, _, _ in o.secs[k - 1][1])
start = L.section(o, k, '')[0]
print('CONTROL|' + ('ok' if at and len(spots) == 2 and all(start + r in ex.fixups for r in spots) else 'FAIL') + f'|__ctype: {at:#x}, {what}, 2 addresses')
def both(what, why, change, change_lib=None):
    a, w = ctype(change, change_lib)
    print(f"{'REFUSED' if a is None and why in w else 'MISSED'}|{what}|{a} {w}")
for r in spots:
    both(f'ctype.obj: the address at +{r:#x} points 4 bytes further', 'but the exe has',
         lambda e, b, r=r: struct.pack_into('<I', b, e.off(start + r), e.u32(start + r) + 4))
    both(f'ctype.obj: the address at +{r:#x} is not in the .reloc table', 'only the member has an address', lambda e, b, r=r: e.fixups.discard(start + r))
    both(f'ctype.obj: the .reloc entry of +{r:#x} is 4 bytes later', 'has an address', lambda e, b, r=r: (e.fixups.discard(start + r), e.fixups.add(start + r + 4)))
def outside(L):
    m = next(x for y in L.line if y.name == 'LIBC.LIB' for x in y.members if x.label == o.label)
    r, rl, fl, size = m.secs[k - 1]
    m.syms[9999] = ('_planted', 0, 0, 0, 2)
    m.secs[k - 1] = (r, [(rl[0][0], 9999, 6)] + rl[1:], fl, size)
both('ctype.obj: an address of an outside name', 'it cannot be proven', None, outside)
both('ctype.obj: one changed byte', 'at 0 places', flip(start + 40))

# every byte of the 576 matters
L = real_lib(ex)
L.find('_GUID_NULL')
orig, missed = ex.b, 0
for off in range(SIZE):
    b = bytearray(orig); b[ex.off(AT + off)] ^= 0x40; ex.b = bytes(b)
    L.known.clear()
    missed += L.find('_GUID_NULL')[0] is not None
print(f"{'REFUSED' if not missed else 'MISSED'}|each of the {SIZE} bytes changed, one at a time|{missed} accepted")
made = {'dinput.lib', 'dinput_formats.lib', 'cdaudio.lib', 'game.lib'}
print('CONTROL|' + ('ok' if not made & {x.name for x in L.line} and {x.name for x in L.line if x.original} == {'UUID.LIB', 'LIBC.LIB', 'OLDNAMES.LIB'} else 'FAIL')
      + '|no library that the build makes is evidence; the only evidence: ' + ' '.join(x.name for x in L.line if x.original))
""", G[:-2]], capture_output=True, text=True)
rows = [x.split('|', 2) for x in test.stdout.splitlines()]
for kind, what, why in rows:
    if kind == 'CONTROL':
        say(what == 'ok', 'library data: the unchanged case', why[:230])
    else:
        say(kind == 'REFUSED', 'library data: ' + what, why[:230])
say(len(rows) == 35 and test.returncode == 0, 'library data: every fault in memory was planted', f'{len(rows)} results; {test.stderr[-600:]}')

# a table in .text that only the exe itself can show to be data (textdata.py): DirectInput's three data formats
D = home(0x44fe50)
swap = {'g_46cef0': 'g_46cf80', 'g_46cf80': 'g_46cef0'}
swapped = [(D, lambda t: re.sub(r'\bg_46c(?:ef0|f80)\b', lambda m: swap[m.group(0)], t))]
fault('a table in .text: two of the three swapped (the first)', 0x44fe50, swapped,
      'points at 0x46cef0, expected 0x46cf80', 19, proof='the linker would not find _g_46cf80')
fault('a table in .text: two of the three swapped (the second)', 0x44ff20, swapped,
      'points at 0x46cf80, expected 0x46cef0', 19, proof='the linker would not find _g_46cef0')
fault('a table in .text: an address a few bytes inside it', 0x44fe50, [(D, lambda t: t.replace('g_46cef0', 'g_46cef4'))],
      '0x46cef4 is not in the data of the exe (it is not the start of a data format header)', 20, proof='the linker would not find _g_46cef4')
fault('a table in .text: an offset from its name', 0x44fe50, [(D, edit(0x44fe50, 'g_46cef0)', 'g_46cef0 + 4)'))],
      'points at 0x46ceec, expected 0x46cef0', 19, proof='_g_46cef0 with an offset of 4')
fault('a table in .text: a game function\'s address as data, at the right address', 0x45d3f0,
      [(B, edit(0x45d3f0, ', Func_45d430, p', ', (void *)g_45d430, p')), (B, before(0x45d3f0, 'extern u8 g_45d430[];\n\n'))],
      '0x45d430 is not in the data of the exe (it is not the start of a data format header)', 20, proof='the linker would not find _g_45d430')
fault('a table in .text: a variable of ours has its name (same file)', 0x44fe50, [(D, lambda t: t.replace('extern u8 g_46cef0[];', 'u8 g_46cef0[24];'))],
      'only an outside name that ends in its address', 20, proof='the linker would not find _g_46cef0')
fault('a table in .text: a variable of ours has its name (another file, seen by the proof only)', None,
      [(CD, lambda t: t + '\nunsigned char g_46cef0[24];\n')], None, proof='the linker would not find _g_46cef0')

# no list can switch it on: a name with the right address in config/symbols.tsv only
dp, sp = 'FROGGER/' + D, 'config/symbols.tsv'
dt, st = open(dp).read(), open(sp).read()
open(dp, 'w').write(dt.replace('g_46cef0', 'c_dfDIKeyboard'))
open(sp, 'w').write(st.rstrip('\n') + '\n0x0046cef0\tdata\tc_dfDIKeyboard\tplanted\n')
r = run('check.py', '--no-proof', dp)
q = run('callproof.py', '--only', '0x44fe50')
open(sp, 'w').write(st)
open(dp, 'w').write(dt)
shutil.copy(f'objects/{D[:-2]}.obj.gz', f'build/check/{D[:-2]}.obj.gz')
got = [x for x in found(r.stdout) if 'only an outside name that ends in its address' in x]
say(states(r.stdout)[0x44fe50] != 'MATCH' and got and q.returncode == 1 and 'the linker would not find _c_dfDIKeyboard' in q.stdout,
    'a table in .text: a name with the right address in config/symbols.tsv does not switch it on', (got or ['nothing'])[0][:230])

# the same in memory: where the name says one place and the original goes to that same place, only textdata.py can refuse it
test = subprocess.run([sys.executable, '-c', r"""
import gzip, os, struct, sys
sys.path.insert(0, 'tools')
import callproof, extents, match, relocs, textdata
unit = sys.argv[1]
os.makedirs('text_objs', exist_ok=True)
for f in os.listdir('objects'):
    if f.endswith('.obj.gz') and f != unit + '.obj.gz':
        os.symlink(os.path.abspath('objects/' + f), 'text_objs/' + f)
original = gzip.decompress(open('objects/' + unit + '.obj.gz', 'rb').read())
assert original.count(b'_g_46cef0\0') == 1
real_exe, real_text = relocs.Exe, textdata.TextData
USE, KBD, HEAD, END = 0x44fe50 + 0x4b, 0x46bef0, 0x46cef0, 0x46cf08


def look(change=None, at=HEAD, lists=None):
    "-> (why relocs.py refuses, why callproof.py refuses), None when it accepts"
    exe = real_exe(relocs.EXE)
    b = bytearray(exe.b)
    if at != HEAD:
        struct.pack_into('<I', b, exe.off(USE), at)     # the original goes to the place the name says
    exe.b = bytes(b)
    if change:
        change(exe, b)
        exe.b = bytes(b)
    with gzip.open('text_objs/' + unit + '.obj.gz', 'wb') as f:
        f.write(original.replace(b'_g_46cef0\0', b'_g_%06x\0' % at))

    class Changed(real_text):
        def __init__(self, e):
            real_text.__init__(self, e)
            if lists:
                lists(self)
    relocs.Exe, textdata.TextData = (lambda path: exe), Changed
    textdata._all.clear()
    try:
        c = match.Coff('text_objs/' + unit + '.obj')
        c.function('Func_44fe50')
        _, bad, unk = relocs.check(c, exe, 0x44fe50)
        one = [w for o, _, w in bad + unk if o == USE - 0x44fe50]
        problems = [x for x in callproof.run('text_objs', {0x44fe50})[0] if 'Func_44fe50 +0x4' in x]
    finally:
        relocs.Exe, textdata.TextData = real_exe, real_text
        textdata._all.clear()
    return (one or [None])[0], (problems or [None])[0]


def refused(what, why, change=None, at=HEAD, lists=None):
    a, b = look(change, at, lists)
    print(f"{'REFUSED' if a and b and why in a else 'MISSED'}|{what}|{a} // {b}")


def put(at, fmt, *v):
    return lambda e, b: struct.pack_into('<' + fmt, b, e.off(at), *v)


got = look()
print('CONTROL|' + ('ok' if got == (None, None) else 'FAIL') + f'|the unchanged case: {got}')
ex, starts = real_exe(relocs.EXE), extents.load()
game = extents.game_functions(ex)
table = next(a + off for a, x in game.items() for off, kind in x.tables if kind == 'jump')
filler = next(a + x.size for a, x in game.items() if x.fill == 'int3' and starts[a] - a - x.size >= 8)
for what, at in (("a game function's address", 0x45d430), ("a library function's address (free)", 0x465f80), ('an import stub', 0x46d278),
                 ('a jump table', table), ('the middle of a function', 0x45d430 + 9), ('filler between functions', filler),
                 ('4 bytes inside the header', HEAD + 4), ('the start of the array', KBD), ('an entry of the array', KBD + 160),
                 ('the byte in front of the header', HEAD - 1), ('the byte behind the header', END)):
    refused(f'{what} ({at:#x}), where the name and the original agree', 'is not the start of a data format header', at=at)
H, E = 'is not the start of a data format header', 'has a field that no data format has'
refused('header: another size', H, put(HEAD, 'I', 25))
refused('header: another entry size', H, put(HEAD + 4, 'I', 12))
for v in (0, 3, 4):
    refused(f'header: flags {v}', H, put(HEAD + 8, 'I', v))
for v in (255, 260):
    refused(f'header: data size {v}', f'the header says {v}', put(HEAD + 12, 'I', v))
for v in (255, 257, 0):
    refused(f'header: count {v}', 'the array is not right in front', put(HEAD + 16, 'I', v))
for v in (KBD + 16, KBD - 16, 0x46cf10):
    refused(f'header: pointer {v:#x}', 'the array is not right in front', put(HEAD + 20, 'I', v))
refused('header: count and pointer both one entry short', 'there is no int3', lambda e, b: (put(HEAD + 16, 'I', 255)(e, b), put(HEAD + 20, 'I', KBD + 16)(e, b)))
refused('no int3 in front of the array', 'there is no int3', put(KBD - 1, 'B', 0x90))
refused('entry: another kind', E, put(KBD + 160 + 8, 'B', 0x0d))
refused('entry: a bit outside the fields', E, put(KBD + 160 + 11, 'B', 0x81))
refused('entry: another instance', E, put(KBD + 160 + 9, 'B', 0x77))
refused('entry: flags that a button cannot have', E, put(KBD + 160 + 12, 'I', 0x100))
refused('entry: a wrong offset', 'does not follow the one before it', lambda e, b: (put(KBD + 164, 'I', 11)(e, b), put(KBD + 169, 'B', 11)(e, b)))
refused('entry: a pointer into .text', 'does not point at a GUID', put(KBD + 160, 'I', 0x401000))
refused('entry: a GUID of zeros', 'does not point at a GUID', put(KBD + 160, 'I', 0x46e5a0))
refused('.reloc: the pointer of the header is missing', '.reloc table', lambda e, b: e.fixups.discard(HEAD + 20))
refused('.reloc: the pointer of an entry is missing', '.reloc table', lambda e, b: e.fixups.discard(KBD + 160))
refused('.reloc: one address too many', '.reloc table', lambda e, b: e.fixups.add(KBD + 164))
refused('.reloc: an address that overlaps the start', '.reloc table', lambda e, b: e.fixups.add(KBD - 2))
free = ex.bytes(filler, 8)
assert free == b'\xcc' * 8
for what, code in (('a call', lambda to: b'\xe8' + struct.pack('<i', to - filler - 5)), ('a jump', lambda to: b'\xe9' + struct.pack('<i', to - filler - 5)),
                   ('a conditional jump', lambda to: b'\x0f\x84' + struct.pack('<i', to - filler - 6))):
    for where, to in (('the array', KBD + 160), ('the header', HEAD), ('another table', 0x46cfa0)):
        refused(f'{what} into {where}', 'could be a call or jump to', lambda e, b: b.__setitem__(slice(e.off(filler), e.off(filler) + len(code(to))), code(to)))
refused('a short jump into the array', 'could be a call or jump to', lambda e, b: b.__setitem__(slice(e.off(KBD - 4), e.off(KBD - 4) + 2), b'\xeb\x10'))
other = next(f for f in sorted(ex.fixups) if 0x470000 <= f < 0x480000)
refused('an address in .data that leads into the array', 'leads into the table', put(other, 'I', KBD + 160))
refused('an address in .data that leads to the header', 'is not an operand of a plain instruction', put(other, 'I', HEAD))
refused('the header is read as memory (mov eax, [address])', 'is not an operand of a plain instruction', put(USE - 1, 'B', 0xa1))
refused('no instruction uses it', 'no instruction uses it', lambda e, b: e.fixups.discard(USE))
quiet = next(a for a in range(0x470000, 0x480000, 4) if not any(f in ex.fixups for f in range(a - 3, a + 4)))
refused('the address as a plain number in .data', 'not in the .reloc table', put(quiet, 'I', HEAD))
refused('the address of an entry as a plain number in .data, not on a 4-byte boundary', 'not in the .reloc table',
        put(next(a for a in range(0x470001, 0x480000, 4) if not any(f in ex.fixups for f in range(a - 3, a + 4))), 'I', KBD + 160))
refused('LIBC.LIB code that overlaps it', "LIBC.LIB's planted overlaps", lists=lambda T: T.libc.append((END - 1, END + 10, 'planted')))
real_extent = extents.extent
extents.extent = lambda e, a, n: extents.Extent(32, 32, [], '', None, None) if a == KBD else real_extent(e, a, n)
refused('a function that can be read overlaps it', 'the function at 0x46bef0 overlaps')
extents.extent = real_extent

# every byte address of .text: only the three
T = real_text(ex)
passed = [a for a in range(T.lo, T.hi) if T.why_not(a) is None]
print('CONTROL|' + ('ok' if passed == [0x46cef0, 0x46cf80, 0x46d260] else 'FAIL') + f'|{T.hi - T.lo} addresses of .text, accepted: {" ".join(map(hex, passed))}')
""", D[:-2]], capture_output=True, text=True)
rows = [x.split('|', 2) for x in test.stdout.splitlines()]
for kind, what, why in rows:
    if kind == 'CONTROL':
        say(what == 'ok', 'a table in .text: the unchanged exe', why[:230])
    else:
        say(kind == 'REFUSED', 'a table in .text: ' + what, why[:230])
say(len(rows) == 57 and test.returncode == 0, 'a table in .text: every fault in memory was planted', f'{len(rows)} results; {test.stderr[-600:]}')

# a missing input: one clear message and status 2, never a traceback. The folder 'bare' has no links to start with
for d in ('FROGGER', 'MRGLD16R', 'MRD3D', 'config', 'tools'):
    shutil.copytree(d, 'bare/' + d, ignore=shutil.ignore_patterns('__pycache__'))
for d in ('reference', 'game'):
    os.makedirs('bare/' + d)
NO_DISC, NO_VC, NO_CL = 'FROGGER.EXE: not there', 'reference/msvc42/MSDEV/: not there', 'there is no native compiler'
# without the native tools the default is Microsoft's tools: they need Wine (or CrossOver and a bottle) and MSVCRT40.DLL
NO_TOOLS, NO_DLL, NO_BOTTLE = "Visual C++ 4.2 can't run here", 'MSVCRT40.DLL 4.10.6038 is not there', 'has no bottle of that name'
bare_env = {k: v for k, v in os.environ.items() if k not in ('VC', 'NATIVE_DIR', 'VC_TOOLS', 'WINE', 'WINEPREFIX', 'CX_BOTTLE', 'MSVCRT40')}
TOOLS = [NO_TOOLS] if os.name != 'nt' and not shutil.which('wine') else []


def bare(what, want, *args, env=None):
    r = subprocess.run([sys.executable, 'bare/tools/' + args[0], *args[1:]], capture_output=True, text=True, env=dict(bare_env, **(env or {})))
    wrong = [m for m in (NO_DISC, NO_VC, NO_CL, NO_TOOLS, NO_DLL, NO_BOTTLE) if (m in r.stdout) != (m in want)]
    say(r.returncode == 2 and not wrong and not r.stderr and len(r.stdout.splitlines()) == 1 + len(want), what,
        f'status {r.returncode}: {" | ".join(r.stdout.splitlines())[:300]} {r.stderr[-200:]}')


bare('no disc, no VC 4.2, no native tools and no MSVCRT40.DLL', [NO_DISC, NO_VC, *TOOLS, NO_DLL], 'check.py')
bare('the same, for one file', [NO_DISC, NO_VC, *TOOLS, NO_DLL], 'check.py', '--no-proof', 'bare/FROGGER/u401000.c')
bare('the same, with VC=vcnative', [NO_DISC, NO_VC, NO_CL], 'check.py', env={'VC': 'vcnative'})
bare('objects_check.py without the disc', [NO_DISC], 'objects_check.py')
os.symlink(os.path.realpath('reference/msvc42'), 'bare/reference/msvc42')
bare('no disc, no native tools and no MSVCRT40.DLL', [NO_DISC, *TOOLS, NO_DLL], 'check.py')
os.symlink(os.path.realpath('game/disc'), 'bare/game/disc')
bare('no native tools and no MSVCRT40.DLL', [*TOOLS, NO_DLL], 'check.py')
bare('no native compiler, with VC=vcnative', [NO_CL], 'check.py', env={'VC': 'vcnative'})
if TOOLS and any(os.path.exists(p) for p in __import__('vctools').CROSSOVER):
    bare('CX_BOTTLE names no bottle', [NO_BOTTLE, NO_DLL], 'check.py', env={'CX_BOTTLE': 'no bottle of this name'})
# without Wine and CrossOver: the message names what to install (as if CrossOver were not there)
ask = [sys.executable, '-c', 'import sys; sys.path.insert(0, "bare/tools"); import vctools; vctools.CROSSOVER = []; '
       'print(vctools.route_problems("microsoft")[0])']
r = subprocess.run(ask, capture_output=True, text=True, env=dict(bare_env, PATH='/usr/bin:/bin'))
say(r.stdout.startswith(NO_TOOLS + ": Wine isn't found and CX_BOTTLE isn't set. Install Wine or CrossOver"), 'no Wine and no CrossOver',
    r.stdout.strip() + r.stderr[-200:])
# VC=vc42 doesn't need the native compiler. Only the question is asked: vc42.sh itself isn't started
ask = [sys.executable, '-c', 'import sys; sys.path.insert(0, "bare/tools"); import check; print(check.missing_inputs())']
r = subprocess.run(ask, capture_output=True, text=True, env=dict(bare_env, VC='vc42'))
say(r.stdout.strip() == '[]', 'VC=vc42 without the native compiler: nothing is missing', r.stdout.strip() + r.stderr[-200:])
r = subprocess.run(ask, capture_output=True, text=True, env=dict(bare_env, VC='nothing'))
say('tools/nothing.sh: not there' in r.stdout, 'VC names a script that is not there', r.stdout.strip() + r.stderr[-200:])

# a file that doesn't compile, with every file checked: the proof can't run, and that's said
with open('FROGGER/u401000.c') as f:
    text = f.read()
with open('FROGGER/u401000.c', 'w') as f:
    f.write(text + '\nthis is not C;\n')
r = run('check.py')
with open('FROGGER/u401000.c', 'w') as f:
    f.write(text)
new = [x for x in found(r.stdout) if x not in OLD]
say(r.returncode == 10 and 'Traceback' not in r.stderr and any('PROBLEM PROOF: callproof.py did not run' in x for x in new),
    'a file that does not compile, with every file checked', f'status {r.returncode}: {" | ".join(new)[:300]} {r.stderr[-200:]}')

last = run('check.py')
say(states(last.stdout) == BASE and set(found(last.stdout)) == OLD and last.returncode == first.returncode,
    'the copy checks as it did at the start', f'{len(MATCHED)} match, status {last.returncode}')
os.chdir(REAL)
shutil.rmtree(R)
print(f'{cases} cases, {failures} failures, {time.time() - T0:.0f} seconds')
sys.exit(1 if failures else 0)
