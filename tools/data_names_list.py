#!/usr/bin/env python3
"""List the named global data of a range of units, for checking the names.

    python3 -I tools/data_names_list.py [--range LO-HI] [--game] [--checked FILE]

A data name in config/GNLJ82/symbols.txt says what the object holds, and
nothing measures whether that is true: names that hold the opposite
(g_itemAssetTable_EN held the Japanese texts), a neighbour's value or the
wrong kind of thing turn up only when someone reads the readers and
writers. This prints the named objects of the units whose .text starts in
--range (hex, e.g. 801D0000-80300000; config/GNLJ82/splits.txt gives each
unit's data sections), one per line: address, name, section, unit and the
number of source files that spell the name. --game keeps units under
src/game/. Placeholders and compiler names (`lbl_`, `@`, `__`, `anon_`,
`fn_`, `jumptable_`, mangled names) are left out. --checked FILE skips the
names listed in FILE (one per line, `#` starts a comment), for names
already read and kept (docs/notes/data_names_checked.txt).

Struct members and enum values are not listed: read them with the users
of each type (game/types/*.h).
"""
import argparse
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DATA = ('.data', '.bss', '.sdata', '.sbss', '.rodata', '.sdata2', '.sbss2')
SKIP = re.compile(r'^(lbl_|@|__|anon_|fn_|jumptable_|\.)|__\d|\$')


def units():
    out, cur = {}, None
    for line in open(os.path.join(ROOT, 'config/GNLJ82/splits.txt')):
        m = re.match(r'^(\S.*):\s*$', line)
        if m and not line.startswith('Sections'):
            cur = m.group(1)
            out[cur] = {}
            continue
        m = re.match(r'^\s+(\S+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
        if m and cur:
            out[cur][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--range')
    ap.add_argument('--game', action='store_true')
    ap.add_argument('--checked')
    a = ap.parse_args()
    lo, hi = 0, 0xFFFFFFFF
    if a.range:
        lo, hi = (int(x, 16) for x in a.range.split('-'))
    checked = set()
    if a.checked:
        for line in open(a.checked):
            line = line.split('#')[0].strip()
            if line:
                checked.add(line)
    spans = []
    for unit, secs in units().items():
        if a.game and not unit.startswith('game/'):
            continue
        text = secs.get('.text')
        if not text or not lo <= text[0] < hi:
            continue
        for sec in DATA:
            if sec in secs:
                spans.append((secs[sec][0], secs[sec][1], sec, unit))
    rows = []
    pat = re.compile(r'^(\S+) = (\.\w+):0x([0-9A-Fa-f]+);.*type:object')
    for line in open(os.path.join(ROOT, 'config/GNLJ82/symbols.txt')):
        m = pat.match(line)
        if not m:
            continue
        name, addr = m.group(1), int(m.group(3), 16)
        if SKIP.search(name) or name in checked:
            continue
        for s, e, sec, unit in spans:
            if s <= addr < e:
                rows.append((addr, name, sec, unit))
                break
    rows.sort()
    names = [r[1] for r in rows]
    users = {}
    if names:
        # One pass over the sources, word by word (a git grep with thousands
        # of -e patterns stalled on some checkouts).
        wanted = set(names)
        word = re.compile(r'[A-Za-z_]\w*')
        for n in names:
            users[n] = 0
        for top in ('src', 'include'):
            for d, _, fs in os.walk(os.path.join(ROOT, top)):
                for f in fs:
                    if not f.endswith(('.c', '.cpp', '.h', '.hpp', '.inc')):
                        continue
                    text = open(os.path.join(d, f), errors='replace').read()
                    for n in set(word.findall(text)) & wanted:
                        users[n] += 1
    for addr, name, sec, unit in rows:
        print('%08X %-44s %-7s src/%s %d' % (addr, name, sec, unit, users.get(name, 0)))
    print('%d name(s)' % len(rows))


if __name__ == '__main__':
    main()
