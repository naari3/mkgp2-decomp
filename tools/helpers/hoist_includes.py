#!/usr/bin/env python3
"""Move header includes that stand between functions up to the file's
include block.

    python3 -I tools/helpers/hoist_includes.py [--write] src/game/X.cpp ...

An `#include "....h"` (or .hpp) after the first function definition moves
to just after the last include in front of that function, unless it is
already there; the forward declarations `struct X;` / `class X;` that the
move makes redundant are left for the reader to drop. `.inc` includes
(pieces of the unit kept in their place for the order of the code) and
includes inside `#if` or `extern "C" {` blocks stay. With --early,
includes after the first declaration or data move as well. Merged units
collected these as each
piece brought its own. Build and check main.dol after: a header that
defines inline functions or data can change the order of the output when
it moves, so put back any file that changes.
"""
import argparse
import re


def process(s, early=False):
    if early:
        # from the first line that is neither an include, a comment nor blank
        m = re.search(r'^(?!#include|/\*| \*|\s*$)[^\n]', s, re.M)
    else:
        m = re.search(r'^[A-Za-z][^\n;]*\)\s*(?:const\s*)?\{', s, re.M)
    if not m:
        return s, 0
    head, rest = s[:m.start()], s[m.start():]
    lines = rest.split('\n')
    depth = 0
    linkage = 0
    moved = []
    out = []
    for ln in lines:
        st = ln.strip()
        if st.startswith('#if'):
            depth += 1
        elif st.startswith('#endif'):
            depth -= 1
        if re.match(r'extern "C"\s*\{', st):
            linkage += 1
        elif linkage and st.startswith('}') and ('extern' in st or st == '}'):
            linkage -= 1
        mm = re.match(r'#include\s+[<"]([^">]+)[">]', st)
        if mm and depth == 0 and linkage == 0 and not mm.group(1).endswith('.inc'):
            if ln not in head and ln not in moved:
                moved.append(ln)
            continue
        out.append(ln)
    if not moved:
        return s, 0
    incs = list(re.finditer(r'^#include[^\n]*\n', head, re.M))
    at = incs[-1].end() if incs else 0
    head = head[:at] + ''.join(x + '\n' for x in moved) + head[at:]
    body = re.sub(r'\n{3,}', '\n\n', '\n'.join(out))
    return head + body, len(moved)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--early', action='store_true',
                    help='also move includes that follow data or declarations ahead of the first function')
    ap.add_argument('files', nargs='+')
    a = ap.parse_args()
    for f in a.files:
        s = open(f, encoding='utf-8', errors='surrogateescape').read()
        t, n = process(s, a.early)
        if n:
            print('%s: %d' % (f, n))
            if a.write:
                open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t)


if __name__ == '__main__':
    main()
