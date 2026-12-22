#!/usr/bin/env python3
"""Give a unit the .sbss / .bss it uses but does not define.

Some zero data is still linked from dtk's `auto_*` objects: the unit that
uses it only has `extern` declarations (list the ranges with
`grep '"name": "auto_' build/GNLJ82/config.json`). This tool turns the
unit's own `extern` declarations of the symbols in an address range into
definitions, in address order, at the place of the first of them, compiles
the unit and compares the layout of the object with the addresses.

    python3 -I tools/own_zero_data.py game/clRom.cpp 0x806D0FE0 0x806D0FF8 [--write] [--reverse]

Without --write nothing is changed: it prints the declarations it found.
With --write it edits the source, compiles (tools/own_pool.py) and prints
`layout ok` or the symbols that are out of place. It does not touch
splits.txt: add the `.sbss` / `.bss` line yourself, then do a clean build.

Order: a C++ unit (or a `#pragma cplusplus on` region) lays the variables
out in the order of their definitions. A C unit emits tentative definitions
last and in reverse, so pass --reverse there (NamCam.c); in a file that
switches languages, define them in the C++ region (StrPcbDevice.c).

Only one-name declarations (`extern T name;`, `extern T name[N];`) are
moved (`extern "C" T name;` becomes `extern "C" { T name; }`); a symbol declared with others on one line, or only in a header, is
reported and left for a manual edit (define it in the unit, keep the
header's extern).
"""
import re
import subprocess
import sys


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    write = '--write' in sys.argv
    unit, lo, hi = args[0], int(args[1], 16), int(args[2], 16)
    path = 'src/' + unit
    syms = []
    for line in open('config/GNLJ82/symbols.txt'):
        m = re.match(r'(\S+) = \.(s?bss):0x([0-9A-Fa-f]+);', line)
        if m and lo <= int(m.group(3), 16) < hi:
            syms.append((int(m.group(3), 16), m.group(1)))
    syms.sort()
    lines = open(path).read().split('\n')
    defs, drop, first, manual = [], set(), None, []
    for addr, name in syms:
        pat = re.compile(r'^\s*extern\s+([^;(),=]*\b%s\b\s*(\[[^\]]*\]\s*)*);(.*)$' % re.escape(name))
        hits = [(i, pat.match(x)) for i, x in enumerate(lines) if pat.match(x)]
        defined = any(re.match(r'^(static\s+)?(?!extern\b|return\b)[A-Za-z_][\w\s\*]*[\s\*]%s\s*(\[[^\]]*\]\s*)*;' % re.escape(name), x)
                      for x in lines)
        if defined:
            print('%08X %s: already defined' % (addr, name))
            continue
        if not hits:
            manual.append(name)
            print('%08X %s: no one-name extern in the unit' % (addr, name))
            continue
        decls = {re.sub(r'\s+', ' ', m.group(1)).strip() for _, m in hits}
        if len(decls) > 1:
            print('%08X %s: declared differently: %s' % (addr, name, sorted(decls)))
        i0, m0 = hits[0]
        d = m0.group(1).strip()
        if d.startswith('"C"'):  # extern "C" T x; -> extern "C" { T x; }
            defs.append(('extern "C" { %s; }%s' % (d[3:].strip(), m0.group(3))).rstrip())
        else:
            defs.append((d + ';' + m0.group(3)).rstrip())
        for i, _ in hits:
            drop.add(i)
        first = i0 if first is None else min(first, i0)
        print('%08X %s: line %d: %s' % (addr, name, i0 + 1, lines[i0].strip()))
    if not write or first is None:
        return
    if '--reverse' in sys.argv:
        defs.reverse()
    out = []
    for i, x in enumerate(lines):
        if i == first:
            out.extend(defs)
        if i not in drop:
            out.append(x)
    open(path, 'w').write('\n'.join(out))
    sys.path.insert(0, 'tools')
    import own_pool
    obj, err, _ = own_pool.compile_unit(unit)
    if err:
        print('compile error:', err.replace(' | ', '\n')[:1500])
        return
    nm = subprocess.run(['build/binutils/powerpc-eabi-nm', '-n', obj], capture_output=True, text=True).stdout
    at = {}
    for l in nm.split('\n'):
        p = l.split()
        if len(p) == 3 and p[1] in 'BbSs':
            at[p[2]] = int(p[0], 16)
    bad = []
    base = None
    for addr, name in syms:
        if name not in at:
            bad.append('%s not defined' % name)
            continue
        if base is None:
            base = addr - at[name]
        if addr - at[name] != base:
            bad.append('%s at +0x%X, wanted +0x%X' % (name, at[name], addr - base))
    print('layout ok (object offset 0 = 0x%08X)' % base if not bad and base is not None else 'layout differs: ' + '; '.join(bad))


main()
