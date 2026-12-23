#!/usr/bin/env python3
"""Write the ids inside one initialised table as enum names from
include/game/GameIds.h.

  python3 tools/table_enum.py FILE TABLE PREFIX [--cols N,M,...] [--width W]
  python3 tools/table_enum.py FILE TABLE PREFIX --row-comments [BASE]

TABLE is the array name; every number in its initializer whose value has a
PREFIX constant (e.g. ITEM_) is replaced.  With --cols only the numbers at
those 0-based positions inside each innermost `{ ... }` are touched (for a
struct row where only some members are ids); --width W counts positions in
groups of W numbers instead of braces (for a flat array of rows).  Values
with no constant stay numbers.  The file gets `#include "game/GameIds.h"`
after its first #include if it lacks one.  The data bytes do not change,
but build and compare anyway.

--row-comments puts `/* NAME */` in front of each top-level row of a table
(a table of plain values is written one value per line, the name after it)
indexed by an id (row i gets the PREFIX name of BASE + i, default 0) and
leaves the numbers alone; rows with no name get no comment.
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from enum_apply import constants  # noqa: E402

NUM = re.compile(r'(?<![\w.])(0x[0-9a-fA-F]+|\d+)(?![\w.])')


def main():
    a = sys.argv[1:]
    cols = width = None
    if '--cols' in a:
        i = a.index('--cols'); cols = {int(x) for x in a[i + 1].split(',')}; del a[i:i + 2]
    if '--width' in a:
        i = a.index('--width'); width = int(a[i + 1]); del a[i:i + 2]
    rowc = None
    if '--row-comments' in a:
        i = a.index('--row-comments')
        rowc = int(a[i + 1], 0) if i + 1 < len(a) and a[i + 1].lstrip('-').isdigit() else 0
        del a[i:i + (2 if i + 1 < len(a) and a[i + 1].lstrip('-').isdigit() else 1)]
    path, table, prefix = a
    names = constants(prefix)
    if rowc is not None:
        return row_comments(path, table, names, rowc)
    t = open(path).read()
    m = re.search(r'\b%s\s*(\[[^\]]*\]\s*)+=\s*\{' % re.escape(table), t)
    if not m:
        sys.exit('table %s not found in %s' % (table, path))
    i = m.end(); depth = 1
    while depth:
        depth += {'{': 1, '}': -1}.get(t[i], 0); i += 1
    body = t[m.end():i - 1]
    out = []; pos = 0; k = 0; n = 0
    # position counter: reset at each '{' (brace mode) or count globally (width mode)
    j = 0
    while j < len(body):
        c = body[j]
        if c == '{' and width is None:
            k = 0
        if c == '/' and body[j:j + 2] == '/*':
            e = body.index('*/', j) + 2; out.append(body[j:e]); j = e; continue
        mm = NUM.match(body, j) if (c.isdigit() and (j == 0 or not (body[j - 1].isalnum() or body[j - 1] in '_.'))) else None
        if mm:
            lit = mm.group(1)
            col = (k % width) if width else k
            name = names.get(int(lit, 0))
            neg = body[:j].rstrip().endswith('-')
            if name and not neg and (cols is None or col in cols):
                out.append(name); n += 1
            else:
                out.append(lit)
            k += 1; j = mm.end(); continue
        if c == '"':
            e = j + 1
            while body[e] != '"':
                e += 2 if body[e] == '\\' else 1
            out.append(body[j:e + 1]); j = e + 1
            if width is None:
                k += 1
            continue
        if c.isalpha() or c == '_':
            mm = re.compile(r'[A-Za-z_]\w*').match(body, j)
            out.append(mm.group(0)); j = mm.end()
            nxt = body[j:].lstrip()[:1]
            if nxt in (',', '}', ''):
                k += 1
            continue
        out.append(c); j += 1
    t = t[:m.end()] + ''.join(out) + t[i - 1:]
    if n and '"game/GameIds.h"' not in t:
        inc = re.search(r'^#include .*\n', t, re.M)
        p = inc.end() if inc else 0
        t = t[:p] + '#include "game/GameIds.h"\n' + t[p:]
    open(path, 'w').write(t)
    print('%s: %d ids in %s' % (path, n, table))


def row_comments(path, table, names, base):
    t = open(path).read()
    m = re.search(r'\b%s\s*(\[[^\]]*\]\s*)+=\s*\{' % re.escape(table), t)
    if not m:
        sys.exit('table %s not found in %s' % (table, path))
    i = m.end(); depth = 1; row = 0; out = []; n = 0
    start = i
    if not t[i:].lstrip().startswith('{'):
        e = t.index('}', i)
        elems = [x.strip() for x in re.sub(r'/\*.*?\*/', '', t[i:e], flags=re.S).split(',') if x.strip()]
        indent = '    '
        lines = []
        for k, v in enumerate(elems):
            name = names.get(base + k)
            lines.append('%s%s,%s' % (indent, v, (' /* %s */' % name) if name else ''))
            n += 1 if name else 0
        lines[-1] = lines[-1].replace(',', '', 1) if lines[-1].count(',') == 1 else lines[-1][::-1].replace(',', '', 1)[::-1]
        t = t[:start] + '\n' + '\n'.join(lines) + '\n' + t[e:]
        open(path, 'w').write(t)
        print('%s: %d row comments in %s' % (path, n, table))
        return
    while depth:
        c = t[i]
        if c == '{':
            if depth == 1:
                name = names.get(base + row)
                if name and not t[start:i].rstrip().endswith('*/'):
                    out.append('/* %s */ ' % name); n += 1
                row += 1
            depth += 1
        elif c == '}':
            depth -= 1
        elif c == '"':
            e = i + 1
            while t[e] != '"':
                e += 2 if t[e] == '\\' else 1
            out.append(t[i:e + 1]); i = e + 1; continue
        out.append(c); i += 1
    t = t[:start] + ''.join(out) + t[i:]
    open(path, 'w').write(t)
    print('%s: %d row comments in %s' % (path, n, table))


if __name__ == '__main__':
    main()
