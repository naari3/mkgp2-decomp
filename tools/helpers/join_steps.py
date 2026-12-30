#!/usr/bin/env python3
"""Join a value computed over several statements into one expression.

    x = A;                 x = c * (1.0f / A);
    x = 1.0f / x;     ->
    x = c * x;

A run of assignments to one variable, each using only the last, often comes
from reading the assembly line by line. Every pair is tried in the unit; the
joined form is written where the object stays the same (or only listed with
--list). `x = A; x += B;` is tried as `A + B` and `B + A`.

    python3 -I tools/helpers/join_steps.py [--list] src/game/A.cpp ...
"""
import difflib
import os
import re
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import simplify as S

STEP = re.compile(r'\n([ \t]*)((?:float |int )?)(\w+) = ([^;={}]{3,160});'
                  r'\n[ \t]*\3 (?:([-+*/])= ([^;=]+)|= ([^;=]*\b\3\b[^;=]*));')
OP = re.compile(r' [-+?*/%&|<>]+ ')


def norm(b):
    b = re.sub(r'\n+\S+\.o:\s+file format.*', '', b)
    return re.sub(r'\b[0-9a-f]+ <.*?>|<.*?>', '', re.sub(r'^\s*[0-9a-f]+:', '', b, flags=re.M))


def forms(m):
    x, a, op, b = m[3], m[4], m[5], m[6]
    pa = '(%s)' % a if OP.search(a) else a
    if op:
        if re.search(r'\b%s\b' % x, b):
            return []
        pb = '(%s)' % b if OP.search(b) else b
        out = ['%s %s %s' % (a if op in '+-' else pa, op, pb)]
        if op in '+*':
            out.append('%s %s %s' % (pb, op, pa))
        return out
    if len(re.findall(r'\b%s\b' % x, m[7])) > 1:
        return []
    alone = re.search(r'[(,] ?%s ?[,)]' % x, m[7]) or m[7].endswith(' + ' + x) and '*' in a
    return [re.sub(r'\b%s\b' % x, lambda _: a if alone else pa, m[7])]


def work(job):
    path, write = job
    t = open(path, encoding='latin-1', newline='').read()
    if not STEP.search(t):
        return path, []
    cmd = S.command(path)
    found = []
    with tempfile.TemporaryDirectory() as tmp:
        base = S.build(cmd, path, t, tmp)
        if base is None:
            return path, []
        base = norm(base)
        pos = 0
        while True:
            m = STEP.search(t, pos)
            if not m:
                break
            for e in forms(m):
                line = '\n%s%s%s = %s;' % (m[1], m[2], m[3], e)
                n = t[:m.start()] + line + t[m.end():]
                o = S.build(cmd, path, n, tmp)
                if o is not None and norm(o) == base:
                    found.append((t[:m.start()].count('\n') + 2, line.strip()))
                    t = n
                    break
            else:
                pos = m.start() + 5
    if found and write:
        open(path, 'w', encoding='latin-1', newline='').write(t)
    return path, found


def main():
    args = sys.argv[1:]
    write = '--list' not in args
    jobs = [(p, write) for p in args if p != '--list']
    with ProcessPoolExecutor() as ex:
        for path, found in ex.map(work, jobs):
            for line, text in found:
                print('%s:%d: %s' % (path, line, text[:140]))


if __name__ == '__main__':
    main()
