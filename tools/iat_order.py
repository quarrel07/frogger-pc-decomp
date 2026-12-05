#!/usr/bin/env python3
"""A model of the order of FROGGER.EXE's import address table (IAT), slot by slot. It fits (163 of 163 slots), but it isn't proof.

In the model, the imports are sorted by DLL name with the method in Sorter, which divides a part of more than 8 items.
Equal names can change places, so inside one DLL the order depends on the order the link found the imports in, and that
order is still readable: the hint and name strings are stored in it. Each DLL's closing entry (its null thunk) is sorted
too, at the place of the DLL's name string. The model also has three more imports, found and then removed (see UNUSED).
Without them, not all slots are right. With them, all 163 are. That doesn't show that there were such imports, or which
sort the original's linker used: another model could fit too. The exe doesn't have their names, and each can be at any of
a few neighboring places. The first one is very likely AllocConsole, which the dropped console function uses
(config/dropped.tsv). The other two names aren't known.

Usage: iat_order.py [FROGGER.EXE] [--places]    (--places: try every place for the three removed imports, about 10 s)
"""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import extract_data  # noqa: E402

# (its place: how many imports were found before it, with the one that has only a number (DPLAYX's); its DLL)
UNUSED = [(1, 'KERNEL32.dll'), (26, 'ADVAPI32.dll'), (81, 'KERNEL32.dll')]


class Sorter:
    """Sorts a list in place by key(item), the way the model needs it: which items are compared and swapped, and when, decides
    the order of equal items. It's rewritten in a structure of its own, but it isn't a clean-room rewrite."""
    FEW = 8                 # a part with no more items than this isn't divided

    def __init__(self, items, key):
        self.items, self.key = items, key

    def order(self, x, y):
        """-1, 0 or 1: the item at x comes before the one at y, is equal, or comes after it"""
        p, q = self.key(self.items[x]), self.key(self.items[y])
        return (p > q) - (p < q)

    def swap(self, x, y):
        self.items[x], self.items[y] = self.items[y], self.items[x]

    def few(self, part):
        """Put the largest item (the first of equal ones) last, and do the same with the items before it."""
        for count in range(len(part), 1, -1):
            largest = part[0]
            for x in part[1:count]:
                if self.order(x, largest) > 0:
                    largest = x
            self.swap(largest, part[count - 1])

    def divide(self, part):
        """Move the middle item between the ones that go before it and after it -> the part after it, and the one before it"""
        first = part[0]
        self.swap(part[len(part) // 2], first)
        up, down = iter(part[1:]), iter(part[:0:-1])
        while True:
            x = next((x for x in up if self.order(x, first) > 0), part.stop)
            y = next((y for y in down if self.order(y, first) < 0), first)
            if x > y:
                break
            self.swap(x, y)
        self.swap(first, y)
        return range(x, part.stop), range(first, y)

    def sort(self, part=None):
        part = range(len(self.items)) if part is None else part
        if len(part) <= self.FEW:
            self.few(part)
        else:
            for smaller in sorted(self.divide(part), key=len):      # of two with the same length, the one behind is first
                self.sort(smaller)


def main():
    args = [x for x in sys.argv[1:] if x != '--places']
    d = extract_data.Data(args[0] if args else os.path.join(ROOT, 'game/disc/FROGGER/FROGGER.EXE'))
    imps = extract_data.imports(d)
    found = []
    for dll, at, rows in imps:
        found.append((at, dll, None))
        for _, name, number, where in rows:
            found.append((where, dll, name) if name else (at - 1, dll, number))     # an ordinal has no string
    found = [x[1:] for x in sorted(found, key=lambda x: x[0])]
    real = {dll: [name or number for _, name, number, _ in rows] for dll, _, rows in imps}

    def right(unused):
        seq, named = [], 0
        for item in found + [None]:
            if item is None or item[1] is not None:
                seq += [(dll, 'removed') for n, dll in unused if n == named]
                named += 1
            if item:
                seq.append(item)
        Sorter(seq, lambda x: x[0]).sort()
        n = 0
        for dll, names in real.items():
            mine = [x[1] for x in seq if x[0] == dll and x[1] not in (None, 'removed')]
            n += sum(a == b for a, b in zip(mine, names))
        return n
    items = [x[1] for x in found if x[1] is not None]

    def named(n):
        return f'{n} ({sum(isinstance(x, str) for x in items[:n])} by name)'
    numbers = ', '.join(f'place {k + 1} ({x[0]})' for k, x in enumerate(x for x in found if x[1] is not None) if not isinstance(x[1], str))
    print(f'A place is the number of imports found before it. It also counts the import that has only a number: {numbers}. '
          'So behind that one, the place is one more than the number of imports by name.')
    total = sum(map(len, real.values()))
    print(f'without the removed imports: {right([])} of {total} slots right')
    for k in range(len(UNUSED)):
        print(f'with only {UNUSED[k][1]} after import {named(UNUSED[k][0])}: {right([UNUSED[k]])}')
    print(f'with all {len(UNUSED)}: {right(UNUSED)} of {total}')
    if '--places' in sys.argv:
        for k, (_, dll) in enumerate(UNUSED):
            good = [n for n in range(total + 1) if right(UNUSED[:k] + [(n, dll)] + UNUSED[k + 1:]) == total]
            print(f'{dll}: all {total} right at places {", ".join(map(named, good))}')
    sys.exit(0 if right(UNUSED) == total else 1)


if __name__ == '__main__':
    main()
