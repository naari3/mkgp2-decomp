#!/usr/bin/env python3
"""List places that step through objects by byte offset.

`(T *)((unsigned char *)base + offset)` with a variable offset, usually
together with `offset += sizeof(T)`, is how a decompiler writes an array
walk. Often `&base[i]` and `i++` give the same code (clMnPopup's text
cursor, 12-27); where they do not, the walk is a fakematch and needs a mark
(CoinSystem's CoinFill, PlayerData's course flags, miyazakishare's quads).

    python3 -I tools/byte_walks.py [FILES...]

Lines in a comment block that already says "fakematch" right above are
skipped. With no files, all of src/ is scanned. Report only.
"""
import pathlib
import re
import sys

CAST = re.compile(r'\(\s*(?:const\s+)?(?:unsigned\s+|signed\s+)?char\s*\*\s*\)\s*\(?&?[\w.>-]+\)?\s*[+-]\s*'
                  r'(?!\s*(?:0x[0-9A-Fa-f]+|\d+)\b)[A-Za-z_(]')
STEP = re.compile(r'\b\w+\s*\+=\s*sizeof\s*\(')


def main(argv):
    files = argv or [str(p) for p in sorted(pathlib.Path('src').rglob('*'))
                     if p.suffix in ('.c', '.cpp')]
    for f in files:
        lines = pathlib.Path(f).read_text(errors='replace').split('\n')
        for i, line in enumerate(lines):
            if not (CAST.search(line) or STEP.search(line)):
                continue
            before = '\n'.join(lines[max(0, i - 80):i])
            if 'fakematch' in before:
                continue
            print(f'{f}:{i + 1}: {line.strip()[:120]}')


if __name__ == '__main__':
    main(sys.argv[1:])
