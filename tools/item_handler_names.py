#!/usr/bin/env python3
"""Check item handler names against the items they really handle.

g_itemClassTable (src/game/ItemClassTable.cpp) is indexed by the ITEM_ id
(include/game/GameIds.h) and holds each item's handler and debug name.
For each handler this prints the item ids and names it serves, the file
that defines it, and the models that file loads with SpriteSlot_Init*
(their g_itemDescriptorTable rows in src/game/ItemModelTables.cpp).

A handler or unit named after another item (StarItem_Tick serving the
rakugaki pen, MukadeItem serving the tarai, hex suffixes naming other
ids) shows up as a name that matches neither column.

Usage: python3 -I tools/item_handler_names.py [name-substring]
"""
import os
import re
import sys


def rows(path, start):
    text = open(path, encoding='utf-8', errors='replace').read()
    text = text[text.index(start):]
    text = text[text.index('{') + 1:]
    out = []
    for line in text.splitlines():
        if line.startswith('};'):
            break
        if re.match(r'\s*\{', line):
            out.append(line)
    return out


def main():
    want = sys.argv[1].lower() if len(sys.argv) > 1 else ''
    models = []
    for line in rows('src/game/ItemModelTables.cpp', 'g_itemDescriptorTable['):
        names = re.findall(r'"([^"]*)"', line)
        models.append(names[0] if names else '?')
    handlers = {}
    for i, line in enumerate(rows('src/game/ItemClassTable.cpp', 'g_itemClassTable[')):
        m = re.match(r'\s*\{\s*(\w+),.*?"([^"]*)"', line)
        if m and m.group(1) != '0':
            handlers.setdefault(m.group(1), []).append((i, m.group(2)))
    defs = {}
    for root, _, names in os.walk('src/game'):
        for name in names:
            if not name.endswith(('.c', '.cpp', '.inc')):
                continue
            path = os.path.join(root, name)
            text = open(path, encoding='utf-8', errors='replace').read()
            for fn in handlers:
                if fn not in defs and re.search(r'^\w[\w\s\*]*\b%s\s*\([^;]*$' % fn, text, re.M):
                    defs[fn] = (path, text)
    for fn, items in handlers.items():
        ids = ' '.join('%02X' % i for i, _ in items)
        names = ', '.join(sorted({n for _, n in items if n != '***'})) or '***'
        path, text = defs.get(fn, ('?', ''))
        used = sorted({int(x, 0) for x in re.findall(
            r'SpriteSlot_Init\w*\(\s*&[\w>.-]+sprite\s*,\s*(0x[0-9A-Fa-f]+|\d+)', text)})
        files = ', '.join('%s' % models[u] if u < len(models) else hex(u) for u in used)
        line = '%-44s %-18s %-36s %s  [%s]' % (fn, ids, names, path, files)
        if want in line.lower():
            print(line)


if __name__ == '__main__':
    main()
