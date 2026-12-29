#!/usr/bin/env python3
"""Find runs of lines that repeat within a file with other names in them.

    python3 -I tools/helpers/repeated_shapes.py <min lines> <file regex>

Every identifier that is not called and not a member is renamed by its order
in the run, so `a->tlut = x;` and `b->tlut = y;` count as the same. Prints the
length, the count, the lines where each copy starts and the first line. A run
is a candidate for an inline function; pass its floats, handles and array
elements by reference first (docs/thread_tips.md).
"""
import collections
import glob
import re
import sys

STRIP = re.compile(r'/\*[\s\S]*?\*/|//[^\n]*')
WORD = re.compile(r'(?<![\w.>])[a-z]\w*(?!\w|\()')
KEEP = set('if else for while return switch case break int float unsigned signed char short void default do'.split())


def shape(lines):
    names = {}
    return WORD.sub(lambda m: m[0] if m[0] in KEEP else names.setdefault(m[0], '$%d' % len(names)), '\n'.join(lines))


def main():
    size, want = int(sys.argv[1]), re.compile(sys.argv[2])
    for path in sorted(glob.glob('src/game/**/*.cpp', recursive=True)):
        if not want.search(path):
            continue
        text = STRIP.sub(lambda m: '\n' * m[0].count('\n'), open(path, errors='replace').read())
        lines = [(i + 1, x.strip()) for i, x in enumerate(text.split('\n')) if x.strip() and not x.startswith('#')]
        body = [x for _, x in lines]
        used = set()
        for n in (40, 30, 24, 20, 16, 13, 10, 8, 7, 6, 5, 4):
            if n < size:
                break
            seen = collections.defaultdict(list)
            for i in range(len(body) - n):
                run = body[i:i + n]
                if run[0].startswith(('}', 'case', 'break', 'default', '{', '"')) or used & {i, i + n - 1}:
                    continue
                if sum(x.endswith(';') or x.startswith('if') for x in run) < max(2, n * 0.6):
                    continue
                if any(x.startswith(('case', '#', 'extern', 'static')) or re.match(r'[\w\s*]+;$', x) for x in run):
                    continue
                depth = 0
                for x in run:
                    depth += x.count('{') - x.count('}')
                    if depth < 0:
                        break
                if depth:
                    continue
                at = seen[shape(run)]
                if not at or i - at[-1] >= n:
                    at.append(i)
            for key, at in seen.items():
                at = [i for i in at if not used & set(range(i, i + n))]
                if len(at) > 1:
                    for i in at:
                        used |= set(range(i, i + n))
                    print('%s %d lines x%d at %s | %s' % (path[9:], n, len(at), ','.join(str(lines[i][0]) for i in at[:8]),
                                                        body[at[0]][:60]))


if __name__ == '__main__':
    main()
