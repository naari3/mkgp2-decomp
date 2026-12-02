#!/usr/bin/env python3
"""Every unit named in config/GNLJ82/splits.txt must have its source file.

A unit whose name in splits.txt / configure.py differs from the file in src/
is silently not built: the link takes the split object instead, main.dol
stays OK, and the only sign is the function count of the report (for
example 7604 / 7612). It has happened when a rename tool rewrote a unit name
that was also a function name. tools/helpers/land.sh runs this check.

  python3 tools/check_units.py        exit 1 and a list when a source is missing
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    conf = open(os.path.join(ROOT, 'configure.py')).read()
    listed = set(re.findall(r'Object\(\s*\w+\s*,\s*"([^"]+)"', conf))
    bad = []
    for l in open(os.path.join(ROOT, 'config', 'GNLJ82', 'splits.txt')):
        m = re.match(r'(\S+\.(?:c|cpp|cp|s|S)):\s*(?:#.*)?$', l)
        if not m: continue
        u = m.group(1)
        if not any(os.path.exists(os.path.join(ROOT, d, u)) for d in ('src', 'libs', '')):
            bad.append((u, 'in configure.py' if u in listed else 'not in configure.py'))
    for u, why in bad:
        print('check_units: %s has no source file (%s)' % (u, why))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
