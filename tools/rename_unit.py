#!/usr/bin/env python3
"""Rename translation units (source files) everywhere the build names them.

    python3 -I tools/rename_unit.py [--write] OLD=NEW [...]   # paths under src/, e.g. game/fn_80174698.c=game/ShadowTree_Counts.c
    python3 -I tools/rename_unit.py [--write] --auto          # every fn_<addr>.c(pp) whose function at <addr> now has a plain name

`git mv`s the file and replaces the path in configure.py,
config/GNLJ82/splits.txt, tools/ and config/ data files (as text; no JSON is
re-dumped) and in comments under src/ and include/.  Reports under docs/ are
history and stay as they are.  --auto skips mangled names (lane for the C++
class files) and names that would collide with an existing file.

After --write: `rm -rf build/GNLJ82/src`, the full build, then land.sh.
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def auto_pairs():
    sym = {}
    for line in open(os.path.join(ROOT, 'config/GNLJ82/symbols.txt')):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+);', line)
        if m:
            sym[m.group(2)] = m.group(1)
    pairs = []
    for line in open(os.path.join(ROOT, 'config/GNLJ82/splits.txt')):
        m = re.match(r'((?:\S*/)?)fn_(8[0-9A-F]{7})\.(c|cpp):', line)
        if not m:
            continue
        name = sym.get(m.group(2), '')
        if not name or name.startswith('fn_') or '__' in name or not re.fullmatch(r'\w+', name):
            continue
        pairs.append(('%sfn_%s.%s' % m.groups(), '%s%s.%s' % (m.group(1), name, m.group(3))))
    return pairs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--auto', action='store_true')
    ap.add_argument('pairs', nargs='*')
    a = ap.parse_args()
    pairs = [tuple(p.split('=', 1)) for p in a.pairs]
    if a.auto:
        pairs += auto_pairs()
    ok = []
    for old, new in pairs:
        if not os.path.exists(os.path.join(ROOT, 'src', old)):
            print('skip (no such file): %s' % old)
        elif os.path.exists(os.path.join(ROOT, 'src', new)) or new in [n for _, n in ok]:
            print('skip (target exists): %s -> %s' % (old, new))
        else:
            ok.append((old, new))
    files = subprocess.run(['git', 'ls-files', 'configure.py', 'config', 'tools', 'src', 'include'],
                           cwd=ROOT, capture_output=True, text=True).stdout.split('\n')
    stems = [(os.path.splitext(o)[0], os.path.splitext(n)[0], os.path.splitext(o)[1]) for o, n in ok]
    # the path with its extension, or the bare stem where an object is named without one
    rx = re.compile('|'.join(r'(?<![\w/])(?:src/)?%s(?:%s|(?![\w.]))' % (re.escape(s), re.escape(e))
                             for s, _, e in stems)) if stems else None
    table = {}
    for (o, n), (so, sn, e) in zip(ok, stems):
        for pre in ('', 'src/'):
            table[pre + o] = pre + n
            table[pre + so] = pre + sn
    total = 0
    for f in files:
        if not f or not rx:
            continue
        p = os.path.join(ROOT, f)
        try:
            s = open(p, encoding='utf-8').read()
        except (UnicodeDecodeError, FileNotFoundError, IsADirectoryError):
            continue
        t, k = rx.subn(lambda m: table[m.group(0)], s)
        if k:
            total += k
            print('%4d %s' % (k, f))
            if a.write:
                open(p, 'w', encoding='utf-8').write(t)
    for o, n in ok:
        print('%s -> %s' % (o, n))
        if a.write:
            subprocess.run(['git', 'mv', 'src/' + o, 'src/' + n], cwd=ROOT, check=True)
    print('%d units, %d replacements%s' % (len(ok), total, '' if a.write else ' (dry run)'))


if __name__ == '__main__':
    sys.exit(main())
