#!/usr/bin/env python3
"""Count, per source file, what still reads like decompiler output (src/game by default).

    python3 -I tools/readability_census.py               # table, worst first
    python3 -I tools/readability_census.py --files F...  # only these files
    python3 -I tools/readability_census.py --list F      # every hit in F

Columns:
  names  declarations of placeholder parameters and locals: arg0, param_1,
         tmp2, temp, var_r3, local_10, iVar1, uStack_8, ...;
  numbered  declarations of a numbered single letter (v1, a2, p0): often a
         decompiler's, but also the vertices of a triangle or the points of a
         curve, so look before renaming (plain i, j, x, y are not counted);
  goto   goto statements;
  fn     distinct fn_XXXXXXXX names (functions still named by address);
  lbl    distinct lbl_XXXXXXXX names (data still named by address);
  offset reads and writes through a byte offset, `(char *)p + 0x10` or
         `((u8 *)p)[0x10]`: a member the source does not name yet.

--dir (default src/game) picks the tree when no --files are given, e.g.
`--dir src/sysdolphin`; `--dir src` counts every source file.

Comments and string literals are ignored. A count is a lead: a name like v1
can be the one the original used, and some gotos are needed to match.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from extern_data_check import strip_comments  # noqa: E402

STRONG = (
    r'(?:arg|param|parm|tmp|temp|var|local|unk|loc|val)_?\d+'
    r'|var_r\d+|var_f\d+|in_r\d+|[iufb]Var\d+|[iuf]Stack_?\w+|local_\w+|auStack_\w+'
    r'|temp|tmp')
LETTER = r'[a-z]_?\d+'
PLACEHOLDER = STRONG + '|' + LETTER
TYPE_WORD = (r'(?:\b(?:int|unsigned|signed|short|long|char|float|double|bool|void|'
             r'u8|u16|u32|s8|s16|s32|f32|f64|BOOL|register|const|volatile|struct|class|enum)\b|'
             r'\b[A-Z]\w*\b|\*|&)')
DECL = re.compile(r'(?:' + TYPE_WORD + r')\s*\**\s*\b(' + PLACEHOLDER + r')\b\s*(?=[,;=)\[])')
GOTO = re.compile(r'\bgoto\s+\w+')
FN = re.compile(r'\bfn_[0-9A-Fa-f]{8}\w*')
LBL = re.compile(r'\blbl_[0-9A-Fa-f]{8}\w*')
BYTE_PTR = r'\(\s*(?:const\s+)?(?:(?:unsigned|signed)\s+)?(?:char|u8|s8)\s*\*\s*\)'
OFFSET = re.compile(BYTE_PTR + r'\s*\(?\s*[\w.>-]+\s*\)?\s*(?:\+\s*(?:0x[0-9A-Fa-f]+|\d+)\b|\)\s*\[\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\])')


def census(path):
    text = strip_comments(open(path, errors='replace').read())
    text = re.sub(r'^[ \t]*#.*$', '', text, flags=re.M)
    names = [(text.count('\n', 0, m.start()) + 1, m.group(1)) for m in DECL.finditer(text)]
    names = [n for n in names if not re.fullmatch(r'[usf](?:8|16|32|64)', n[1])]  # typedef u8 etc.
    numbered = [n for n in names if re.fullmatch(LETTER, n[1])]
    names = [n for n in names if not re.fullmatch(LETTER, n[1])]
    gotos = [(text.count('\n', 0, m.start()) + 1, m.group(0)) for m in GOTO.finditer(text)]
    fns = sorted(set(FN.findall(text)))
    lbls = sorted(set(LBL.findall(text)))
    offsets = [(text.count('\n', 0, m.start()) + 1, m.group(0)) for m in OFFSET.finditer(text)]
    return names, numbered, gotos, fns, lbls, offsets


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--files', nargs='*')
    ap.add_argument('--list')
    ap.add_argument('--dir', default='src/game')
    args = ap.parse_args()
    if args.list:
        names, numbered, gotos, fns, lbls, offsets = census(args.list)
        for line, n in names:
            print(f'{args.list}:{line}: name {n}')
        for line, n in numbered:
            print(f'{args.list}:{line}: numbered {n}')
        for line, g in gotos:
            print(f'{args.list}:{line}: {g}')
        for n in fns:
            print(f'{args.list}: fn {n}')
        for n in lbls:
            print(f'{args.list}: lbl {n}')
        for line, o in offsets:
            print(f'{args.list}:{line}: offset {o}')
        return
    files = args.files
    if not files:
        files = []
        for dp, dn, fn in os.walk(args.dir):
            dn.sort()
            files += [os.path.join(dp, f) for f in sorted(fn) if f.endswith(('.c', '.cpp'))]
    rows = []
    for f in files:
        r = census(f)
        if any(r):
            counts = [len(x) for x in r]
            rows.append((counts[0] + sum(counts[2:]), f, counts))
    rows.sort(key=lambda r: (-r[0], -r[2][1], r[1]))
    print(f'{"names":>5} {"numbered":>8} {"goto":>4} {"fn":>4} {"lbl":>4} {"offset":>6}  file')
    tot = [0] * 6
    for _, f, c in rows:
        print(f'{c[0]:5} {c[1]:8} {c[2]:4} {c[3]:4} {c[4]:4} {c[5]:6}  {f}')
        tot = [a + b for a, b in zip(tot, c)]
    print(f'{tot[0]:5} {tot[1]:8} {tot[2]:4} {tot[3]:4} {tot[4]:4} {tot[5]:6}  total ({len(rows)} files)')


if __name__ == '__main__':
    main()
