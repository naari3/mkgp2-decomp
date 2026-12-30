#!/usr/bin/env python3
"""List bare numbers where the same argument or member has a named constant elsewhere.

Usage: python3 -I tools/helpers/bare_ids.py [FILES to report on]

Reads all of src/game. For every call argument, member assignment, comparison
and case label it collects the ALL_CAPS constants used there; a bare integer in the
same place is reported with those constants. It only points at places to look at: the
same member name may mean different things in different classes.
"""
import collections
import glob
import re
import sys

COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
CONST = re.compile(r'^\(?(?:\([\w ]+\))?[A-Z][A-Z0-9]*_[A-Z0-9_]+\)?$')
NUMBER = re.compile(r'^-?(?:\d+|0x[0-9A-Fa-f]+)u?$')
SKIP = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'DEG_TO_RAD', 'defined'}


def split_args(s, i):
    """Arguments of the call whose '(' is at i."""
    depth, start, args = 0, i + 1, []
    for j in range(i, min(len(s), i + 1500)):
        c = s[j]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if depth == 0:
                args.append(s[start:j].strip())
                return args
        elif c == ',' and depth == 1:
            args.append(s[start:j].strip())
            start = j + 1
    return []


def main():
    files = sorted(glob.glob('src/game/**/*.cpp', recursive=True) + glob.glob('src/game/*.c'))
    report = set(sys.argv[1:]) or set(files)
    named = collections.defaultdict(collections.Counter)
    bare = collections.defaultdict(list)
    for p in files:
        s = COMMENT.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), open(p, encoding='latin-1').read())
        uses = []
        for m in re.finditer(r'\b([A-Za-z_]\w*)\(', s):
            if m[1] in SKIP:
                continue
            for k, a in enumerate(split_args(s, m.end() - 1)):
                uses.append((m.start(), '%s() arg %d' % (m[1], k + 1), a))
        for m in re.finditer(r'(?:->|\.)(\w+) *(?:=|==|!=) *([^;,)&|?:\n]+?) *(?=[;,)&|])', s):
            uses.append((m.start(), '.' + m[1], m[2]))
        for pos, key, val in uses:
            if CONST.match(val):
                named[key][val.strip('()')] += 1
            elif NUMBER.match(val) and p in report:
                bare[key].append((p, s.count('\n', 0, pos) + 1, val))
    total = 0
    for key in sorted(bare):
        if key in named:
            total += len(bare[key])
            print('%s  [%s]' % (key, ', '.join(c for c, _ in named[key].most_common(5))))
            for p, line, val in bare[key]:
                print('    %s:%d: %s' % (p, line, val))
    print('%d places' % total)


if __name__ == '__main__':
    main()
