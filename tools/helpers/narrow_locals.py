#!/usr/bin/env python3
"""Moves local declarations to where the local is needed, where the code allows.

    python3 -I tools/helpers/narrow_locals.py FILE.cpp ...        # list only
    python3 -I tools/helpers/narrow_locals.py --write FILE.cpp ...

Four moves are tried for every `T x;` without a value, each with a build of the
unit, and kept when the object stays the same:

  value  `T x;` ... `x = v;`      -> `T x = v;`          (same block)
  block  every use in one block   -> declared inside that block
  branch every block that uses it assigns it first -> declared in each
  loop   used only in `for (x = ` -> `for (T x = ` in each of those loops

`T a, b;` is taken apart for this and what stays is put together again. The
passes repeat until nothing moves. A local that goes into a loop body and
is read there before it is written would lose its value between two rounds; the
compiler gives the same code for it, so the script refuses such a move itself.
Functions with a goto are left out: clang (tools/host_check.py) refuses a jump
past a declaration with a value.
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
        whole = c[c.rfind('\n}', 0, m.start()) + 1:c.find('\n}', i)]
        if uses and not re.search(r'\bgoto\b', whole):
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


def branches(s):
    c = blank(s)
    for m, i, end, uses in locals_of(c):
        if m[5]:
            continue
        spans, depth = [], 0
        for k in range(i, end):
            if c[k] == '{':
                if depth == 0:
                    start = k
                depth += 1
            elif c[k] == '}':
                depth -= 1
                if depth == 0:
                    inside = [u for u in uses if start < u < k]
                    if inside:
                        spans.append(inside)
        if len(spans) < 2 or sum(map(len, spans)) != len(uses):
            continue
        firsts = [u[0] for u in spans]
        if not all(re.match(r'\s+%s = ' % m[4], c[line_start(c, a):]) and
                   len(c[line_start(c, a):a]) == len(m[1]) + 4 for a in firsts):
            continue
        if any(c[line_start(c, a):a].strip() for a in firsts):
            continue
        t = s
        for a in reversed(firsts):
            t = t[:a] + m[2] + ' ' + m[3] + t[a:]
        yield m[4], t[:m.start()] + t[i:]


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


MULTI = re.compile(r'^( {4,})' + TYPE + r'(\w+(?:, *\*?\w+)+);\n', re.M)


def split(s):
    """`T a, b;` as one line each; returns the groups for join()."""
    c, groups = blank(s), []
    for m in reversed([m for m in MULTI.finditer(c) if m[2].split()[0] not in NOT_TYPE]):
        names = [n.strip() for n in (m[3] + m[4]).split(',')]
        lines = [m[1] + m[2] + ' ' + n + ';\n' for n in names]
        s = s[:m.start()] + ''.join(lines) + s[m.end():]
        groups.append(lines)
    return s, groups


def join(s, groups):
    """Puts the longest run of each group that still stands together on one line."""
    for lines in groups:
        runs = [lines[k:k + n] for n in range(len(lines), 1, -1) for k in range(len(lines) - n + 1)]
        run = next((r for r in runs if ''.join(r) in s), None)
        if run:
            head = run[0][:run[0].rindex(' ') + 1]
            names = [l.strip()[:-1].split(' ')[-1] for l in run]
            s = s.replace(''.join(run), head + ', '.join(names) + ';\n', 1)
    return s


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
    s, groups = split(s)
    while again:
        again = False
        for pass_ in (loops, values, blocks, branches):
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
    return path, src, join(s, groups) if names else src, names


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
