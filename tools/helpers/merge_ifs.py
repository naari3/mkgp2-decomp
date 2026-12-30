#!/usr/bin/env python3
"""Join an `if` that holds nothing but another `if`.

Usage: python3 -I tools/helpers/merge_ifs.py [--write] FILES

    if (a) {                      if (a && b) {
        if (b) {            ->        ...
            ...                   }

Each place is tried with a build of the unit and kept when the object stays the
same. Left alone: an if with an else, a condition that changes something, a
comment between the two, and a joined line over 100 columns.
"""
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from narrow_locals import build, norm

NEST = re.compile(r'^( *)if \((.*)\) \{\n\1    if \((.*)\) \{\n((?:\1        [^\n]*\n|\n)+)\1    \}\n\1\}\n(?! *else)', re.M)
CHANGES = re.compile(r'(?<![=!<>])=(?!=)|\+\+|--')


def joined(s):
    """The places from the last to the first, so that the earlier ones keep theirs."""
    at, out = 0, []
    while True:
        m = NEST.search(s, at)
        if not m:
            return out[::-1]
        at = m.start() + 1
        conds = m[2], m[3]
        if any(CHANGES.search(c) for c in conds):
            continue
        head = '%sif (%s) {' % (m[1], ' && '.join('(%s)' % c if '||' in c or '?' in c else c for c in conds))
        if len(head) <= 100:
            out.append((m.start(), m.end(), head + '\n' + re.sub(r'^    ', '', m[4], flags=re.M) + m[1] + '}\n'))


def merge(path):
    with open(path, encoding='latin-1', newline='') as f:
        s = f.read()
    n, want = 0, build(path, s)
    if want is None:
        return path, s, 0
    want, again = norm(want), True
    while again:
        again = False
        for a, b, t in joined(s):
            got = build(path, s[:a] + t + s[b:])
            if got is not None and norm(got) == want:
                s, n, again = s[:a] + t + s[b:], n + 1, True
        # nested three deep: another round joins the next pair
    return path, s, n


def main():
    args = sys.argv[1:]
    with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        for path, new, n in pool.map(merge, [a for a in args if a != '--write']):
            if n:
                print('%s: %d' % (path, n))
                if '--write' in args:
                    with open(path, 'w', encoding='latin-1', newline='') as f:
                        f.write(new)


if __name__ == '__main__':
    main()
