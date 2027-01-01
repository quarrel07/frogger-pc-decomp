"""What the build tools share for a changed game (--changed): which functions differ from the original's, read from the
output of the function checks, and what the build says at its end. The checks themselves are the usual ones."""
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# the function check: a function that isn't the original's (its name and address), and the line with how many match of how many
OUTPUT = {
    'check.py': (r'^(?P<at>0x\w{8}) (?P<name>\S+)\s+(?!MATCH\b)\S', r'^(\d+) of (\d+) annotated functions match'),
    'dllmatch.py': (r'^DIFF  (?P<name>\S+) \((?P<at>\w{8})\)', r'^(\d+) of (\d+) match$'),
    'setupmatch.py': (r'^(?P<at>\w{8}) +\d+ (?:DIFF|MISSING) +(?P<name>\S+)(?:.* B\) (?P<source>\S+))?', r'^\w+: (\d+) of (\d+) functions match'),
}
SHOWN = 20


def functions(tool, text):
    """(the functions that differ, as "name (address)", how many were checked). None if the check didn't get to its end."""
    row, end = OUTPUT[tool]
    m = re.search(end, text, re.M)
    if not m:
        return None
    # source: the name that the setup programs' objects have, which has the one in the C++
    return [f'{x.groupdict().get("source") or x["name"]} (0x{int(x["at"], 16):08x})' for x in re.finditer(row, text, re.M)], int(m[2])


def listed(names):
    return ''.join(f'  {n}\n' for n in names[:SHOWN]) + (f'  and {len(names) - SHOWN} more\n' if len(names) > SHOWN else '')


def refused(names, command):
    """What a normal build adds when the result isn't the original: the functions that differ, and the option"""
    which = f'{len(names)} function{" differs" if len(names) == 1 else "s differ"} from the original:\n{listed(names)}' if names else ''
    return f'{which}If you changed the source on purpose, build it with: {command} --changed'


def finished(path, found, same):
    """The end of a changed build. path: the file it made; found: functions()'s result; same: the unchanged source gives this file"""
    names, total = found
    if same:
        text = 'Nothing is changed: this is what the unchanged source gives.\n'
    elif names:
        text = f'{len(names)} of {total} functions differ{"s" * (len(names) == 1)} from the original:\n{listed(names)}'
    else:
        text = f'None of the {total} functions differs from the original. Something else does (a variable, a text or a new function).\n'
    return f'\nCHANGED BUILD (the build does not run it, so test it yourself)\n{text}The file: {os.path.relpath(path, ROOT)}'
