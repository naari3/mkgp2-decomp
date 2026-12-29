#!/usr/bin/env python3
"""Replace literal ids compared with, assigned to or switched on a variable
by enum names from include/game/GameIds.h (or from the header named by
the ENUM_HDR environment variable, e.g. a struct's own header; then no
include is added).

  python3 tools/enum_apply.py VAR_REGEX PREFIX FILE...

VAR_REGEX matches the variable or field (e.g. 'g_gameMode'); PREFIX picks
the constants from GameIds.h (e.g. GAMEMODE_).  Handled forms:
`VAR == N`, `VAR != N`, `VAR < N` (and <=, >, >=), `N == VAR`, `VAR = N;` and `case N:` inside
`switch (VAR)`.  Values with no constant are left as numbers.  A file
that is changed gets `#include "game/GameIds.h"` after its first
#include line (or at the top) unless it already has it.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HDR = os.path.join(ROOT, os.environ.get('ENUM_HDR', 'include/game/GameIds.h'))
NUM = r'(0x[0-9a-fA-F]+|\d+)'


def constants(prefix):
    out = {}
    for name, val in re.findall(r'\b(%s\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)' % re.escape(prefix),
                                open(HDR).read()):
        out.setdefault(int(val, 0), name)
    return out


def apply(text, var, names):
    n = 0

    def name_of(lit):
        return names.get(int(lit, 0))

    def r_cmp(m):
        nonlocal n
        nm = name_of(m.group(3))
        if not nm:
            return m.group(0)
        n += 1
        return m.group(1) + m.group(2) + nm

    text = re.sub(r'(\b(?:%s)\s*)(==\s*|!=\s*|<=\s*|>=\s*|<(?![<=])\s*|>(?![>=])\s*|=(?!=)\s*)%s\b(?!\.)' % (var, NUM), r_cmp, text)

    def r_rev(m):
        nonlocal n
        nm = name_of(m.group(1))
        if not nm:
            return m.group(0)
        n += 1
        return nm + m.group(2)

    text = re.sub(r'(?<![\w.])%s(\s*(?:==|!=)\s*(?:%s)\b)' % (NUM, var), r_rev, text)
    out = []
    pos = 0
    for m in re.finditer(r'switch\s*\(\s*(?:\([\w ]+\)\s*)?(?:%s)\s*\)\s*\{' % var, text):
        if m.start() < pos:
            continue
        i = m.end()
        d = 1
        j = i
        while d and j < len(text):
            d += text[j] == '{'
            d -= text[j] == '}'
            j += 1
        body = text[i:j]

        def r_case(cm):
            nonlocal n
            nm = name_of(cm.group(1))
            if not nm:
                return cm.group(0)
            n += 1
            return 'case ' + nm + cm.group(2)

        # only the switch's own case labels (not nested switches)
        body = replace_top_cases(body, r_case)
        out.append(text[pos:i])
        out.append(body)
        pos = j
    out.append(text[pos:])
    return ''.join(out), n


def replace_top_cases(body, fn):
    res = []
    depth = 0
    i = 0
    while i < len(body):
        m = re.compile(r'case\s+%s(\s*:)' % NUM).match(body, i)
        if m and depth == 0 and (i == 0 or not (body[i - 1].isalnum() or body[i - 1] == '_')):
            res.append(fn(m))
            i = m.end()
            continue
        c = body[i]
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
        res.append(c)
        i += 1
    return ''.join(res)


def add_include(text):
    if not os.environ.get('ENUM_HDR', 'include/game/GameIds.h').endswith('GameIds.h'):
        return text  # the struct's own header is already included
    if 'game/GameIds.h' in text:
        return text
    m = re.search(r'^#include[^\n]*\n', text, re.M)
    line = '#include "game/GameIds.h"\n'
    if m:
        return text[:m.end()] + line + text[m.end():]
    return line + text


def main():
    if len(sys.argv) < 4 or sys.argv[1] in ('-h', '--help'):
        sys.exit(__doc__)
    var, prefix, files = sys.argv[1], sys.argv[2], sys.argv[3:]
    names = constants(prefix)
    total = 0
    for f in files:
        s = open(f, encoding='utf-8', errors='surrogateescape').read()
        t, n = apply(s, var, names)
        if n:
            t = add_include(t)
            open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t)
            print(n, f)
            total += n
    print('total', total)


if __name__ == '__main__':
    main()
