#!/usr/bin/env python3
"""List functions that still carry the name Ghidra's analysis gave them.

    python3 -I tools/ghidra_names.py [--range LO-HI] [--game] [--checked FILE]

The early names (tools/ghidra_symbol_dump.json, before 12-01) were guesses
from a glance at the code, and several turned out to name the opposite or
another thing: the item handlers, the sine and cosine lookups, G2D_Begin and
G2D_End, the item description tables. A name that config/GNLJ82/symbols.txt
still has unchanged has never been checked against the body by anyone who
renamed it. This prints those, one per line with the address and the unit
(config/GNLJ82/splits.txt), so a lane can read each body, its strings, RTTI
and callers and rename the wrong ones (docs/notes/function_renames.md).

--range limits the addresses (hex, e.g. 801D0000-80300000); --game keeps
units under src/game/. Names that are mangled, compiler-generated (`__`,
`@`) or placeholders (`fn_`, `lbl_`) are left out. --checked FILE skips the
names listed in FILE (one per line), for names already read and kept.
"""
import argparse
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--range')
    ap.add_argument('--game', action='store_true')
    ap.add_argument('--checked')
    a = ap.parse_args()
    lo, hi = 0, 0xFFFFFFFF
    if a.range:
        lo, hi = (int(x, 16) for x in a.range.split('-'))
    with open(os.path.join(ROOT, 'tools/ghidra_symbol_dump.json')) as f:
        dump = json.load(f)
    ghidra = {int(k, 16): v['name'] for k, v in dump['functions'].items()}
    current = {}
    with open(os.path.join(ROOT, 'config/GNLJ82/symbols.txt')) as f:
        for line in f:
            m = re.match(r'(\S+) = \.text:0x([0-9A-F]+); // type:function', line)
            if m:
                current[int(m.group(2), 16)] = m.group(1)
    units = []
    unit = None
    with open(os.path.join(ROOT, 'config/GNLJ82/splits.txt')) as f:
        for line in f:
            m = re.match(r'^(\S+\.(?:c|cpp|cp|s)):', line)
            if m:
                unit = m.group(1)
                continue
            m = re.match(r'\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', line)
            if m and unit:
                units.append((int(m.group(1), 16), int(m.group(2), 16), unit))
    checked = set()
    if a.checked:
        with open(a.checked) as f:
            checked = {l.strip() for l in f if l.strip()}
    n = 0
    for addr in sorted(current):
        name = current[addr]
        if not lo <= addr < hi or ghidra.get(addr) != name or name in checked:
            continue
        if name.startswith(('fn_', 'lbl_', '@')) or '__' in name:
            continue
        u = next((x[2] for x in units if x[0] <= addr < x[1]), '?')
        if a.game and not u.startswith('game/'):
            continue
        print('%08X %-44s src/%s' % (addr, name, u))
        n += 1
    print('%d name(s) as Ghidra gave them' % n)


if __name__ == '__main__':
    main()
