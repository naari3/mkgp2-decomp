#!/usr/bin/env python3
"""Print the file and sprite size of resource ids, from ResourceTable.cpp.

    python3 -I tools/helpers/resname.py 0x16E8 2708 ...

A resource id names a sprite cut from a .tpl file; the file name usually says
what the sprite is (tpl2_JP_sp_COURSEname01: course names, tpl2_BGimg_MH_1a:
a course background, tpl2_sysFONT_64: the 64-pixel font). Use it to check a
name given to a table of resource ids.
"""
import re
import sys
from pathlib import Path

SRC = Path(__file__).resolve().parents[2] / "src/game/ResourceTable.cpp"


def load():
    s = SRC.read_text(encoding="utf-8")
    a = s.index("kResourcePathTable[")
    paths = re.findall(r'"([^"]*)"', s[a:s.index("};", a)])
    entries = {}
    for m in re.finditer(r"\{ (\d+), 0, ([-\d.]+)f, ([-\d.]+)f, ([-\d.]+)f, ([-\d.]+)f, (-?\d+), (-?\d+),", s):
        path = int(m.group(7))
        name = paths[path] if 0 <= path < len(paths) else "?"
        entries[int(m.group(1))] = (name, m.group(4), m.group(5))
    return entries


def main():
    entries = load()
    for arg in sys.argv[1:]:
        rid = int(arg, 0)
        e = entries.get(rid)
        if e:
            print(f"{rid:#x} {rid}: {e[0]} {e[1]}x{e[2]}")
        else:
            print(f"{rid:#x} {rid}: not in the table")


if __name__ == "__main__":
    main()
