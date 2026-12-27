#!/usr/bin/env python3
"""Find leftovers of unit merges in source files.

When several units were merged into one file, each part kept its own copies:
static inline helpers with the same parameters and body under different names
(Renew_DrawItems, Reprint_DrawItems, ...), static inline helpers nothing in
the file calls any more, and `extern "C" { }` blocks whose includes or
prototypes have since moved to headers.

    python3 -I tools/merge_leftovers.py [FILES...]          report both
    python3 -I tools/merge_leftovers.py --write FILES...    drop empty blocks

Duplicate inlines are only reported: keep one (with a name that fits every
caller), point the callers at it, and check the unit still matches (it did
for every case in CardCreate_Page.cpp, 12-27). Bodies are compared as
plain text, so copies that differ only in brace style or in hex versus enum
spelling are missed; look for those by eye.
Unused inlines are only reported too: most can go (13 files, 12-27), but
some are kept on purpose (ASSUMED CheckType/Probe helpers that place RTTI
names, or inlines whose presence shifts @N numbers or inlining weight), so
read the comment above each, apply at_label_remap and compare.
With no files, all of src/ is scanned. --write only removes empty extern "C"
blocks (and collapses the blank lines they leave); check the PC patches of
the files afterwards, since a removed line can be patch context.
"""
import collections
import pathlib
import re
import sys

INLINE = re.compile(r'^static inline [^\n(]*?\b(\w+)\s*\(([^)]*)\)\s*\n?\{\n(.*?)\n\}',
                    re.M | re.S)
UNUSED = re.compile(r'^static inline [^\n(]*?\b(\w+)\s*\(', re.M)
EMPTY = re.compile(r'^extern "C"\s*\{\s*\}[ \t]*\n', re.M)


def dup_inlines(text):
    groups = collections.defaultdict(list)
    for m in INLINE.finditer(text):
        body = m.group(3).strip()
        if body.count('\n') < 2:
            continue
        groups[(m.group(2), body)].append(m.group(1))
    return [names for names in groups.values() if len(names) > 1]


def main(argv):
    write = '--write' in argv
    files = [a for a in argv if not a.startswith('-')]
    if not files:
        files = [str(p) for p in sorted(pathlib.Path('src').rglob('*'))
                 if p.suffix in ('.c', '.cpp')]
    for f in files:
        text = pathlib.Path(f).read_text(errors='replace')
        for names in dup_inlines(text):
            print(f'{f}: same inline body: {", ".join(names)}')
        included = ''
        for inc in re.findall(r'^#include "([^"]+)"', text, re.M):
            for base in ('include', 'src', str(pathlib.Path(f).parent)):
                p = pathlib.Path(base) / inc
                if p.is_file():
                    included += p.read_text(errors='replace')
                    break
        for m in UNUSED.finditer(text):
            name = m.group(1)
            if (len(re.findall(r'\b' + name + r'\b', text)) == 1
                    and not re.search(r'\b' + name + r'\b', included)):
                print(f'{f}: unused static inline {name}')
        n = len(EMPTY.findall(text))
        if n:
            print(f'{f}: {n} empty extern "C" block(s)')
            if write:
                text = EMPTY.sub('', text)
                text = re.sub(r'\n{4,}', '\n\n\n', text)
                pathlib.Path(f).write_text(text)


if __name__ == '__main__':
    main(sys.argv[1:])
