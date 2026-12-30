#!/usr/bin/env python3
"""Replaces limits written out by hand with include/game/KeepWithin.h.

    python3 -I tools/helpers/limits.py [--write] FILE.cpp ...

    if (x < lo) x = lo;                       -> KeepAtLeast(x, lo);
    if (hi < x) x = hi;   if (x > hi) x = hi; -> KeepAtMost(x, hi);
    both, one after the other                 -> KeepWithin(x, lo, hi);

Every place is tried with a build of the unit and kept when the object stays
the same. Without --write only the counts are printed. C++ files only.
"""
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from narrow_locals import build, norm

VALUE = r'([\w.>\-\[\]]+)'
LIMIT = r'([\w.>\-\[\]\(\)/* ]+?)'
ENDING = r' = ([^;]*);(?:\n\1\})?(?=\n)'
RULES = [(re.compile(a, re.M), b) for a, b in [
    (r'^( *)if \(%s < %s\) \{?\s*\2%s' % (VALUE, LIMIT, ENDING), ('KeepAtLeast', 2, 3, 4)),
    (r'^( *)if \(%s > %s\) \{?\s*\3%s' % (LIMIT, VALUE, ENDING), ('KeepAtLeast', 3, 2, 4)),
    (r'^( *)if \(%s < %s\) \{?\s*\3%s' % (LIMIT, VALUE, ENDING), ('KeepAtMost', 3, 2, 4)),
    (r'^( *)if \(%s > %s\) \{?\s*\2%s' % (VALUE, LIMIT, ENDING), ('KeepAtMost', 2, 3, 4))]]
PAIR = re.compile(r'^( *)KeepAtLeast\(([^;]*), ([^,;]*)\);\n\1KeepAtMost\(\2, ([^,;]*)\);', re.M)


def bare(s):
    return re.sub(r'[() ]', '', s)


def include(s):
    if 'game/KeepWithin.h' in s:
        return s
    last = [m for m in re.finditer(r'^#include "[^"]*"\n', s, re.M)]
    if not last:
        return None
    at = last[-1].end()
    return s[:at] + '#include "game/KeepWithin.h"\n' + s[at:]


def limits(path):
    with open(path, encoding='latin-1', newline='') as f:
        s = f.read()
    want, got, seen = None, 0, 0
    for rule, make in RULES + [(PAIR, None)]:
        pos = 0
        while True:
            m = rule.search(s, pos)
            if not m:
                break
            pos = m.end()
            if make:
                name, value, limit, given = make
                if bare(m[limit]) != bare(m[given]) or s[pos:].lstrip().startswith('else'):
                    continue
                lim = m[limit]
                if lim[0] == '(' and lim[-1] == ')' and lim.count('(') == 1:
                    lim = lim[1:-1]
                new = '%s%s(%s, %s);' % (m[1], name, m[value], lim)
            else:
                new = '%sKeepWithin(%s, %s, %s);' % m.groups()
            seen += 1
            if want is None:
                want = build(path, s)
                if want is None:
                    return path, s, 0, seen
                want = norm(want)
            t = include(s[:m.start()] + new + s[m.end():])
            obj = t and build(path, t)
            if obj and norm(obj) == want:
                pos = m.start() + len(new) + len(t) - (len(s) - (m.end() - m.start()) + len(new))
                s, got = t, got + 1
    return path, s, got, seen


def main():
    write = '--write' in sys.argv
    paths = [a for a in sys.argv[1:] if not a.startswith('--')]
    with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        for path, text, got, seen in pool.map(limits, paths):
            if seen:
                print('%s: %d of %d' % (path, got, seen))
            if got and write:
                with open(path, 'w', encoding='latin-1', newline='') as f:
                    f.write(text)


if __name__ == '__main__':
    main()
