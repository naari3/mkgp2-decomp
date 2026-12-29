#!/usr/bin/env python3
"""Find float literals of src/game and include/game that are an angle in
degrees or a simple fraction once converted to single precision.

    python3 -I tools/helpers/degrees.py [FILE ...]

Prints `file:line: literal -> spelling`. DEG_TO_RAD uses the game's pi
(3.141592f), MTXDegToRad the SDK's factor (both in game/DegToRad.h). Only
half degrees up to 1440 and denominators seen in frame counts are tried;
large data tables are full of accidental hits, look before replacing.
"""
import glob
import os
import re
import struct
import sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))


def f32(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


NAMES = {}
for factor, macro in ((f32(f32(3.141592) / 180.0), "DEG_TO_RAD"), (f32(0.01745329252), "MTXDegToRad")):
    for half in range(1, 2881):
        NAMES.setdefault(f32(factor * half / 2), "%s(%.1ff)" % (macro, half / 2))
for div in (3, 6, 7, 9, 12, 15, 18, 30, 60, 255):
    for num in range(1, 201):
        if num % div:
            NAMES.setdefault(f32(num / div), "%d.0f / %d.0f" % (num, div))
for div in (21, 22, 36, 45, 90, 120, 150, 180, 240, 300, 360, 600, 900):
    NAMES.setdefault(f32(1 / div), "1.0f / %d.0f" % div)

COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
LITERAL = re.compile(r"(?<![\w.])(\d+\.\d+)f(?!\w)")


def main():
    files = sys.argv[1:] or sorted(
        glob.glob("src/game/**/*.c*", recursive=True) + glob.glob("include/game/**/*.h", recursive=True))
    for path in files:
        with open(path, encoding="utf-8", errors="replace") as f:
            text = COMMENT.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), f.read())
        for m in LITERAL.finditer(text):
            digits = m.group(1).replace(".", "").strip("0")
            if len(digits) < 7 or float(m.group(1)) > 1e30:
                continue
            name = NAMES.get(f32(float(m.group(1))))
            if name:
                print("%s:%d: %s -> %s" % (path, text.count("\n", 0, m.start()) + 1, m.group(0), name))


if __name__ == "__main__":
    main()
