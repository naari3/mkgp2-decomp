#!/usr/bin/env python3
"""List casts of a struct member or a g_ global to the type it already has.

`(signed char)item->hitState` where every member called hitState in
include/ or src/ is declared `signed char` is a cast a person would not write; it
is usually left over from a decompiler view of the struct. The cast does
not change the code, so dropping it keeps the image (check with ninja and
the SHA-1 anyway: a member name can be declared in a file this script did
not read, or with a typedef it does not resolve).

Usage: python3 -I tools/same_type_casts.py [files...]   (default: src/game)
"""
import os
import re
import subprocess
import sys
from collections import defaultdict

TYPES = r'(?:signed |unsigned )?(?:char|short|int|long|float|double)|u8|s8|u16|s16|u32|s32|f32|bool'
ANY = re.compile(r'^\s*(?:/\*.*?\*/\s*)?[A-Za-z_][\w\s]*?[\s*]+\**\s*(\w+)\s*(?:\[[^\]]*\])*\s*(?::\s*\d+)?\s*;')
MEMBER = re.compile(r'^\s*(?:/\*.*?\*/\s*)?(?:const\s+)?(' + TYPES + r')\s+(\w+)\s*(?:\[[^\]]*\])*\s*(?::\s*\d+)?\s*;')
ALIAS = {'u8': 'unsigned char', 's8': 'signed char', 'u16': 'unsigned short',
         's16': 'short', 'signed short': 'short', 'u32': 'unsigned int',
         's32': 'int', 'signed int': 'int', 'f32': 'float', 'unsigned long': 'unsigned int',
         'long': 'int', 'signed long': 'int'}


def norm(t):
    t = ' '.join(t.split())
    return ALIAS.get(t, t)


def member_types():
    seen = defaultdict(set)
    for root, _, files in [w for top in ('include', 'src') for w in os.walk(top)]:
        for name in files:
            if not name.endswith(('.h', '.inc', '.c', '.cpp')):
                continue
            for line in open(os.path.join(root, name), errors='replace'):
                line = re.sub(r'/\*.*?\*/', ' ', line)
                m = MEMBER.match(line)
                if m and '*' not in line.split(';')[0]:
                    seen[m.group(2)].add(norm(m.group(1)))
                    continue
                m = ANY.match(line)
                if m and not line.lstrip().startswith(('return', 'typedef', 'extern', '#')):
                    seen[m.group(1)].add('other')
    return seen


def main():
    files = sys.argv[1:] or [f for f in subprocess.check_output(
        ['git', 'ls-files', 'src/game'], text=True).split()
        if f.endswith(('.c', '.cpp', '.h', '.inc'))]
    types = member_types()
    cast = re.compile(r'\((' + TYPES + r')\)\s*(\(?\w+(?:\[[^\]]*\])?(?:(?:->|\.)\w+(?:\[[^\]]*\])?)*(?:->|\.)(\w+))\b(?!\s*(?:\(|\[|->|\.))')
    total = 0
    for f in files:
        for n, line in enumerate(open(f, errors='replace'), 1):
            for m in cast.finditer(line):
                t = types.get(m.group(3))
                if t and t == {norm(m.group(1))}:
                    print(f'{f}:{n}: ({m.group(1)}){m.group(2)}')
                    total += 1
    # Globals: (T)g_name where every declaration of g_name is T.
    gdecl = re.compile(r'^\s*(?:extern\s+)?(?:volatile\s+)?(' + TYPES + r')\s+(g_\w+)\s*(?:=[^;]*)?;')
    gtypes = defaultdict(set)
    for root, _, names in [w for top in ('include', 'src') for w in os.walk(top)]:
        for name in names:
            if name.endswith(('.h', '.inc', '.c', '.cpp')):
                for line in open(os.path.join(root, name), errors='replace'):
                    m = gdecl.match(line)
                    if m:
                        gtypes[m.group(2)].add(norm(m.group(1)))
                    elif re.search(r'\b(g_\w+)\s*(?:\[[^\]]*\])*\s*(?:=[^;]*)?;', line) and \
                            re.match(r'^\s*(?:extern\s+)?[\w\s*]+\b(g_\w+)\s*(?:\[|=|;)', line):
                        gtypes[re.match(r'^\s*(?:extern\s+)?[\w\s*]+\b(g_\w+)', line).group(1)].add('other')
    gcast = re.compile(r'\((' + TYPES + r')\)\s*(g_\w+)\b(?!\s*(?:\(|\[|->|\.))')
    for f in files:
        for n, line in enumerate(open(f, errors='replace'), 1):
            for m in gcast.finditer(line):
                if gtypes.get(m.group(2)) == {norm(m.group(1))}:
                    print(f'{f}:{n}: ({m.group(1)}){m.group(2)}')
                    total += 1
    print(f'{total} casts', file=sys.stderr)


if __name__ == '__main__':
    main()
