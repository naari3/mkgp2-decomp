#!/usr/bin/env python3
"""Rename functions (or any symbols) everywhere they are spelled.

    python3 -I tools/rename_fn.py [--write] OLD=NEW [OLD=NEW ...]
    python3 -I tools/rename_fn.py [--write] --file pairs.tsv     # OLD<TAB>NEW per line

Replaces whole words (and the base of a mangled Name__F... symbol) in config/GNLJ82/symbols.txt, src/, include/ and
tools/extab_user_renames.json, tools/extab_order.json and
tools/text_order.json (as text; no JSON is re-dumped).
Refuses when a new name already exists in symbols.txt or is given twice.
Leaves alone the spellings that are not the symbol: a unit path
(`game/fn_80123456.cpp`, `fn_80123456.c`) and a longer identifier.

After --write: `rm -rf build/GNLJ82/src` and the full build (ninja does not
track the JSON or the headers), then land with tools/helpers/land.sh.
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--file')
    ap.add_argument('--allow-word', action='store_true')
    ap.add_argument('pairs', nargs='*')
    a = ap.parse_args()
    pairs = [p.split('=', 1) for p in a.pairs]
    if a.file:
        for line in open(a.file):
            line = line.split('#')[0].split()
            if len(line) >= 2:
                pairs.append(line[:2])
    m = dict(pairs)
    if len(m) != len(pairs) or len(set(m.values())) != len(m):
        sys.exit('a name is given twice')
    sym = open(os.path.join(ROOT, 'config/GNLJ82/symbols.txt')).read()
    names = set(re.findall(r'^(\S+) = ', sym, re.M))
    # A C++ function is in symbols.txt by its mangled name (Name__FP10DrawEffect);
    # its base name is renamed there too.
    names |= set(re.findall(r'^([A-Za-z]\w*?)__F\S* = ', sym, re.M))
    for old, new in m.items():
        if old not in names:
            sys.exit('%s is not in symbols.txt' % old)
        if new in names:
            sys.exit('%s already exists in symbols.txt' % new)
        if not re.match(r'^[A-Za-z_]\w*$', new):
            sys.exit('%s is not an identifier' % new)
        # A plain word (vtable, data, buffer...) is also spelled in comments
        # and member names: renaming it everywhere once turned every "vtable"
        # in src/ into __vt__9clCGameKP (12-02). Rename such a symbol in
        # symbols.txt and its real users by hand.
        if re.match(r'^[A-Za-z]+$', old) and not a.allow_word:
            sys.exit('%s is a plain word; pass --allow-word only if every '
                     'whole-word use in src/ is this symbol' % old)
    pat = re.compile(r'(?<![\w/])(%s)(?=__F|(?!\w|\.c\b|\.cpp\b))' % '|'.join(map(re.escape, m)))
    files = subprocess.check_output(
        ['git', 'grep', '-lE', '|'.join(map(re.escape, m)), '--', 'src', 'include',
         'config/GNLJ82/symbols.txt', 'tools/extab_user_renames.json',
         'tools/extab_order.json'], cwd=ROOT, text=True).split('\n')
    total = 0
    for f in filter(None, files):
        p = os.path.join(ROOT, f)
        with open(p, encoding='utf-8', errors='surrogateescape', newline='') as h:
            s = h.read()
        t, n = pat.subn(lambda x: m[x.group(1)], s)
        if n:
            total += n
            print('%4d %s' % (n, f))
            if a.write:
                with open(p, 'w', encoding='utf-8', errors='surrogateescape', newline='') as h:
                    h.write(t)
    print('%d replacements%s' % (total, '' if a.write else ' (dry run)'))


if __name__ == '__main__':
    main()
