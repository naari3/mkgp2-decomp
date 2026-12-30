#!/usr/bin/env python3
"""Moves local declarations to where the local is needed, where the code allows.

    python3 -I tools/helpers/narrow_locals.py FILE.cpp ...        # list only
    python3 -I tools/helpers/narrow_locals.py --write FILE.cpp ...

Three moves are tried for every `T x;` without a value, each with a build of the
unit, and kept when the object stays the same:

  value  `T x;` ... `x = v;`      -> `T x = v;`          (same block)
  block  every use in one block   -> declared inside that block
  loop   used only in `for (x = ` -> `for (T x = ` in each of those loops

The passes repeat until nothing moves. A local that goes into a loop body and
is read there before it is written would lose its value between two rounds; the
compiler gives the same code for it, so the script refuses such a move itself.
Look at the diff all the same, and build before committing.
"""
import difflib
import os
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import simplify as S

SKIP = re.compile(r'/\*[\s\S]*?\*/|//[^\n]*')
TYPE = r'((?:unsigned |signed |const |struct )*[A-Za-z_][\w:]*(?:<\w+>)?) ?(\*?)'
DECL = re.compile(r'^( {4,})' + TYPE + r'(\w+)((?:\[\w+\])*);\n', re.M)
NOT_TYPE = {'return', 'goto', 'delete', 'case', 'break', 'continue', 'else', 'using', 'typedef'}


def blank(s):
    return SKIP.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), s)


def block_end(c, i):
    depth = 0
    for k in range(i, len(c)):
        if c[k] == '{':
            depth += 1
        elif c[k] == '}':
            depth -= 1
            if depth < 0:
                return k
    return len(c)


def locals_of(c):
    for m in DECL.finditer(c):
        if m[2].split()[0] in NOT_TYPE:
            continue
        i, end = m.end(), block_end(c, m.end())
        uses = [i + u.start() for u in re.finditer(r'(?<![\w.])(?<!->)%s\b' % m[4], c[i:end])]
        if uses:
            yield m, i, end, uses


def line_start(c, at):
    return c.rfind('\n', 0, at) + 1


def values(s):
    c = blank(s)
    for m, i, end, uses in locals_of(c):
        a = uses[0]
        if m[5] or c[line_start(c, a):a] != m[1] or not re.match(r'%s = ' % m[4], c[a:]):
            continue
        if re.search(r'^\s*(case .*|default):', c[a:end], re.M) and 'switch' not in c[a:end]:
            continue
        yield m[4], s[:m.start()] + s[i:a] + m[2] + ' ' + m[3] + s[a:]


def blocks(s):
    c = blank(s)
    for m, i, end, uses in locals_of(c):
        name, lo, hi, loop, moved = m[4], i, end, 0, 0
        while True:
            depth, start, inner = 0, 0, None
            for k in range(lo, hi):
                if c[k] == '{':
                    start = start if depth else k
                    depth += 1
                elif c[k] == '}':
                    depth -= 1
                    if depth == 0 and start < uses[0] and uses[-1] < k:
                        inner = (start + 1, k)
            if not inner:
                break
            head = c[line_start(c, inner[0]):inner[0]].strip()
            if head.startswith('switch'):
                break
            loop |= bool(re.match(r'(\} )?(for|while|do)\b', head))
            moved, (lo, hi) = 1, inner
        if not moved:
            continue
        a = uses[0]
        writes = re.match(r'%s(\.\w+|\[\w+\])* = ' % name, c[a:]) or c[a - 1] == '&' or m[5]
        if loop and not writes and not re.match(r'(Vec|Mtx|Matrix)', m[2]):
            continue
        ind = re.match(r'\n( *)', c[lo:])
        if not ind:
            continue
        decl = m[2] + ' ' + m[3]
        if not m[5] and c[line_start(c, a):a] == ind[1] and re.match(r'%s = ' % name, c[a:]):
            yield name, s[:m.start()] + s[i:a] + decl + s[a:]
        else:
            at = lo + 1
            yield name, s[:m.start()] + s[i:at] + ind[1] + decl + name + m[5] + ';\n' + s[at:]


def loops(s):
    c = blank(s)
    for m, i, end, uses in locals_of(c):
        if m[3] or m[5]:
            continue
        spans = []
        for l in re.finditer(r'^( *)for \(%s = ' % m[4], c[i:end], re.M):
            a = i + l.start()
            close = re.compile(r'^%s\}' % l[1], re.M).search(c, i + l.end(), end)
            if not close or not c[a:c.find('\n', a)].rstrip().endswith('{'):
                spans = []
                break
            spans.append((a, close.end(), a + len(l[1]) + 5))
        if not spans or not all(any(a <= u <= b for a, b, _ in spans) for u in uses):
            continue
        t = s
        for _, _, at in reversed(spans):
            t = t[:at] + m[2] + ' ' + t[at:]
        yield m[4], t[:m.start()] + t[i:]


def norm(b):
    b = re.sub(r'\n+\S+\.o:\s+file format.*', '', b)
    return re.sub(r'\b[0-9a-f]+ <.*?>|<.*?>', '', re.sub(r'^\s*[0-9a-f]+:', '', b, flags=re.M))


def build(path, text):
    with tempfile.TemporaryDirectory() as t:
        return S.build(S.command(path), path, text, t)


def narrow(path):
    with open(path, encoding='latin-1', newline='') as f:
        src = s = f.read()
    want = build(path, s)
    if want is None:
        return path, src, src, []
    want, names, failed, again = norm(want), [], set(), True
    while again:
        again = False
        for pass_ in (loops, values, blocks):
            done = False
            while not done:
                done = True
                for name, t in pass_(s):
                    if t in failed:
                        continue
                    got = build(path, t)
                    if got is not None and norm(got) == want:
                        s, done, again = t, False, True
                        names.append(name)
                        break
                    failed.add(t)
    return path, src, s, names


def main():
    args = sys.argv[1:]
    write = '--write' in args
    paths = [a for a in args if not a.startswith('--')]
    with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        for path, old, new, names in pool.map(narrow, paths):
            if not names:
                continue
            print('%s: %d (%s)' % (path, len(names), ', '.join(names)))
            if write:
                with open(path, 'w', encoding='latin-1', newline='') as f:
                    f.write(new)
            else:
                sys.stdout.writelines(difflib.unified_diff(
                    old.splitlines(True), new.splitlines(True), path, path, n=0))


if __name__ == '__main__':
    main()
