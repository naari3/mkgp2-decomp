#!/usr/bin/env python3
"""Drop `this->` in member function definitions where nothing else could
be meant.

    python3 -I tools/helpers/drop_this.py [--write] src/game/X.cpp ...

In each `R Class::Name(...) {` defined at the start of a line, `this->x`
becomes `x` when the function (parameters and body) has no other `x`
standing on its own: no parameter, local, global or call named `x`. A
`this->x` whose `x` is also written bare anywhere in the function is left
as it is. Lines inside string literals are not touched. The image does
not change (the same member is meant); check the patch dry-runs of
mkgp2-pc, since the edited lines can be patch context.
"""
import argparse
import re
import sys

# The return type is optional, so constructors and destructors count too.
DEF = re.compile(r'^(?:inline |static )*(?:[A-Za-z_][\w \*&<>,:]*?[\s\*&]+)?(\w+)::~?(\w+)\s*\(', re.M)


def match_paren(s, i):
    depth = 0
    while i < len(s):
        c = s[i]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return i
        elif c == '"' or c == "'":
            q = c
            i += 1
            while s[i] != q:
                if s[i] == '\\':
                    i += 1
                i += 1
        i += 1
    raise ValueError


def match_brace(s, i):
    depth = 0
    while i < len(s):
        c = s[i]
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return i
        elif c == '"' or c == "'":
            q = c
            i += 1
            while s[i] != q:
                if s[i] == '\\':
                    i += 1
                i += 1
        elif s.startswith('/*', i):
            i = s.index('*/', i) - 1 + 2
        elif s.startswith('//', i):
            i = s.index('\n', i) - 1
        i += 1
    raise ValueError


def strip_strings(t):
    t = re.sub(r'"(?:\\.|[^"\\])*"', '""', t)
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    return re.sub(r'//[^\n]*', ' ', t)


def process(s):
    out = []
    pos = 0
    count = 0
    for m in DEF.finditer(s):
        if m.start() < pos:
            continue
        op = s.index('(', m.end() - 1)
        try:
            cp = match_paren(s, op)
        except (ValueError, IndexError):
            continue
        j = cp + 1
        # skip const, initializer lists, etc. up to the body or a ';'
        k = j
        while k < len(s) and s[k] not in '{;':
            if s[k] == '(':
                k = match_paren(s, k)
            k += 1
        if k >= len(s) or s[k] == ';':
            continue
        try:
            end = match_brace(s, k)
        except (ValueError, IndexError):
            continue
        params = s[op:cp + 1]
        head = s[j:k]  # initializer list
        body = s[k:end + 1]
        code = strip_strings(params + head + body)
        bare = re.sub(r'this->\w+', ' ', code)
        names = set(re.findall(r'this->(\w+)', strip_strings(body)))
        keep = {x for x in names if re.search(r'(?<![\w.>:])%s\b' % x, bare)}
        drop = names - keep
        if not drop:
            continue
        def fix(t):
            return re.sub(r'\bthis->(%s)\b' % '|'.join(sorted(drop)), r'\1', t)
        # do not edit inside strings or comments: split on them
        parts = re.split(r'("(?:\\.|[^"\\])*"|/\*.*?\*/|//[^\n]*)', body, flags=re.S)
        nb = ''.join(p if i % 2 else fix(p) for i, p in enumerate(parts))
        count += len(re.findall(r'this->', body)) - len(re.findall(r'this->', nb))
        out.append(s[pos:k] + nb)
        pos = end + 1
    out.append(s[pos:])
    return ''.join(out), count


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('files', nargs='+')
    a = ap.parse_args()
    for f in a.files:
        s = open(f, encoding='utf-8', errors='surrogateescape').read()
        t, n = process(s)
        if n:
            print('%s: %d' % (f, n))
            if a.write:
                open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t)


if __name__ == '__main__':
    main()
