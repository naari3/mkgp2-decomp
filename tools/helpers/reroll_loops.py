#!/usr/bin/env python3
"""Turn statements written out for each element of a small array back into a
loop, wherever the object stays the same.

    python3 -I tools/helpers/reroll_loops.py list [LENGTH]    list the runs
    python3 -I tools/helpers/reroll_loops.py try [LENGTH]     try each one

A run is LENGTH (default 3) or more lines that hold one statement each and
differ only by an index counting up (`text[0]->font = 1;`, `text[1]->...`).
MWCC unrolls a short loop completely, so both forms usually give the same
code and the loop is what a person writes. `try` rewrites one run per file in
each round, builds once, compares the disassembly with the one from before
and puts back what changed. Run it from the root of a built tree.
"""
import os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sweep_inline import SKIP, code_of_all, ok, rd, sh, users, wr

NUMBER = re.compile(r'(?<![\w.])(\d+)(?![\w.])')
STATEMENT = re.compile(r'\s+[^{}#]*;\s*$')
NOT_A_STEP = re.compile(r'\s+(return|case|break|[A-Za-z_][\w:<>]* \*?\w+( =|;))')


def blank_comments(text):
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), text, flags=re.S)
    return re.sub(r'//[^\n]*', lambda m: ' ' * len(m[0]), text)


def step(a, b):
    """The pieces of line a and, for each number, its value if b has one more."""
    pa, pb = NUMBER.split(a), NUMBER.split(b)
    if len(pa) != len(pb) or pa[::2] != pb[::2]:
        return None
    counts = []
    for x, y in zip(pa[1::2], pb[1::2]):
        if x != y and int(y) != int(x) + 1:
            return None
        counts.append(None if x == y else int(x))
    return (pa, counts) if any(c is not None for c in counts) else None


def fill(pieces, counts, value):
    out = list(pieces)
    for j, c in enumerate(counts):
        if c is not None:
            out[2 * j + 1] = value(c)
    return ''.join(out)


def runs(text, length):
    """(start, end, indent, first index, count, body with IDX) of each run."""
    lines, at = [], 0
    for line in blank_comments(text).split('\n'):
        lines.append((at, line))
        at += len(line) + 1
    found, i = [], 0
    while i < len(lines) - 1:
        line = lines[i][1]
        s = None
        if STATEMENT.match(line) and not NOT_A_STEP.match(line):
            s = step(line, lines[i + 1][1])
        if not s:
            i += 1
            continue
        pieces, counts = s
        n = 1
        while i + n < len(lines) and fill(pieces, counts, lambda c: str(c + n)) == lines[i + n][1]:
            n += 1
        first = min(c for c in counts if c is not None)
        indexed = any(c is not None and pieces[2 * j].endswith('[') for j, c in enumerate(counts))
        if n >= length and indexed:
            body = fill(pieces, counts, lambda c: 'IDX' if c == first else 'IDX + %d' % (c - first))
            end = lines[i + n - 1]
            found.append((lines[i][0], end[0] + len(end[1]), re.match(r'\s*', line)[0], first, n, body.strip()))
        i += n
    return found


def loop(run, text):
    start, end, indent, first, n, body = run
    function = text[text.rfind('\n}\n', 0, start):text.find('\n}\n', end)]
    for var in 'ijkn':
        if not re.search(r'\b%s\b' % var, function):
            return '%sfor (int %s = %d; %s < %d; %s++) {\n%s    %s\n%s}' % (
                indent, var, first, var, first + n, var, indent, body.replace('IDX', var), indent)
    return None


def main():
    what = sys.argv[1] if len(sys.argv) > 1 else 'list'
    length = int(sys.argv[2]) if len(sys.argv) > 2 else 3
    files = [f for f in users(['.'], SKIP) if runs(rd(f), length)]
    if what == 'list':
        for f in files:
            text = rd(f)
            for r in runs(text, length):
                print('%s:%d %d x %s' % (f, text.count('\n', 0, r[0]) + 1, r[4], r[5][:100]))
        return
    before = code_of_all(files)
    seen = {f: set() for f in files}
    while True:
        tried = {}
        for f in files:
            text = rd(f)
            for r in runs(text, length):
                old = text[r[0]:r[1]]
                key = (old, text.count(old, 0, r[0]))
                if key in seen[f]:
                    continue
                seen[f].add(key)
                new = loop(r, text)
                if new:
                    tried[f] = (text, r)
                    wr(f, text[:r[0]] + new + text[r[1]:])
                    break
        if not tried:
            break
        out = sh('ninja -k0 2>&1')
        after = code_of_all(list(tried))
        for f, (text, r) in tried.items():
            failed = any('FAILED' in l and f[:-4] + '.o' in l for l in out.splitlines())
            same = not failed and after[f] == before[f]
            if not same:
                wr(f, text)
            print('%s %s:%d %d x %s' % ('loop' if same else 'kept', f, text.count('\n', 0, r[0]) + 1, r[4], r[5][:80]))
    print('main.dol', ok())


if __name__ == '__main__':
    main()
