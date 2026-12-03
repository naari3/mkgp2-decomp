#!/usr/bin/env python3
"""Write a unit's `extern const float lbl_806Dxxxx` pool constants as literals.

  python3 -I tools/pool_literals.py src/game/X.c LO HI

Every lbl_XXXXXXXX whose address lies in LO..HI (the TU's part of the
.sdata2 literal pool, see float_pool_bounds.py) and that the file declares
as a float or double is replaced by the literal with the same bits, and
the declaration is removed.  Then give the unit `.sdata2 start:LO end:HI`
in splits.txt, cut the definitions out of the autodata unit that held
them by hand (drop / gen would lose hand-given types) and
compare: literal and named constant do not always schedule the same.
"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import float_pool_bounds as F  # noqa: E402


def lit(bits, double):
    if double:
        v = struct.unpack('>d', bits)[0]
        for p in range(1, 18):
            s = '%.*g' % (p, v)
            if struct.pack('>d', float(s)) == bits:
                break
        return s if ('.' in s or 'e' in s or 'n' in s) else s + '.0'
    v = struct.unpack('>f', bits)[0]
    for p in range(1, 10):
        s = '%.*g' % (p, v)
        if struct.pack('>f', float(s)) == bits:
            break
    s = repr(float(s))
    if 'e' in s:
        m, e = s.split('e')
        if '.' not in m:
            m += '.0'
        return m + 'e' + e + 'f'
    return (s if '.' in s else s + '.0') + 'f'


def main():
    path, lo, hi = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
    rd, _, _ = F.load()
    s = open(path).read()
    names = sorted(set(re.findall(r'\blbl_(806D[0-9A-F]{4})\b', s)))
    done = 0
    for n in names:
        a = int(n, 16)
        if not lo <= a < hi:
            continue
        name = 'lbl_' + n
        decl = re.search(r'^extern\s+(?:const\s+)?(float|double)\s+[^;()]*\b%s\b[^;()]*;' % name, s, re.M)
        if not decl:
            print('no float declaration for', name)
            continue
        dbl = decl.group(1) == 'double'
        text = lit(rd(a, 8 if dbl else 4), dbl)
        # drop the name from its declarations
        def fix(m):
            body = m.group(2)
            parts = [p.strip() for p in body.split(',') if p.strip() != name]
            return (m.group(1) + ' ' + ', '.join(parts) + ';' + m.group(3) + '\n') if parts else ''
        s = re.sub(r'^(extern\s+(?:const\s+)?(?:float|double))\s+([^;()]*\b%s\b[^;()]*);([^\n]*)\n' % name,
                   lambda m: fix(m) if True else '', s, flags=re.M)
        neg = text.startswith('-')
        s = re.sub(r'\b%s\b' % name, '(%s)' % text if neg else text, s)
        done += 1
    # comments that only annotated a removed declaration go with it
    s = re.sub(r'\n{3,}', '\n\n', s)
    open(path, 'w').write(s)
    print(path, done, 'constants written as literals')


if __name__ == '__main__':
    main()
