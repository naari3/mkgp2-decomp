#!/usr/bin/env python3
"""List tables of main.dol whose bytes are the same in more than one unit.

Such a table was most likely a static of a header that each unit included
(docs/thread_tips.md, "The same table in several units"). Reads the built
main.dol, config/GNLJ82/symbols.txt and splits.txt; prints size, name and unit.
Tables that already have one name everywhere are left out unless --all is given.
Some matches are chance (short tables of small numbers, animation tracks).
"""
import collections
import re
import struct
import sys

dol = open("build/GNLJ82/main.dol", "rb").read()
offs, addrs, sizes = (struct.unpack(">18I", dol[k:k + 72]) for k in (0, 72, 144))


def read(addr, n):
    for off, base, size in zip(offs, addrs, sizes):
        if base <= addr < base + size:
            return dol[off + addr - base:off + addr - base + n]
    return b""


units, unit = [], ""
for line in open("config/GNLJ82/splits.txt"):
    if re.match(r"\S.*:\s*$", line):
        unit = line.strip()[:-1].split("/")[-1]
    m = re.match(r"\s+\.\w+\s+start:0x(\w+) end:0x(\w+)", line)
    if m:
        units.append((int(m[1], 16), int(m[2], 16), unit))


def unit_of(addr):
    return next((u for a, b, u in units if a <= addr < b), "?")


tables = collections.defaultdict(list)
for line in open("config/GNLJ82/symbols.txt"):
    m = re.match(r"(\S+) = \.(?:data|rodata):0x(\w+);.*type:object size:0x(\w+)", line)
    if not m or m[1].startswith("__"):
        continue
    data = read(int(m[2], 16), int(m[3], 16))
    text = all(c == 0 or c >= 32 for c in data) and any(c >= 32 for c in data[:4])
    if len(data) >= 16 and len(set(data)) > 3 and not text:
        tables[data].append((m[1], unit_of(int(m[2], 16))))

for data, users in sorted(tables.items(), key=lambda t: -len(t[0]) * len(t[1])):
    if len({u for _, u in users}) > 1 and ("--all" in sys.argv or len({n for n, _ in users}) > 1):
        print(hex(len(data)), ", ".join("%s (%s)" % u for u in users[:8]))
