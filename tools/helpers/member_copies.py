#!/usr/bin/env python3
"""Lists locals that only copy a member pointer and are then used through ->.

    python3 -I tools/helpers/member_copies.py [file regex]

Such a local ("CourseBanner *banner = this->banner; if (banner->state ...)")
or an element ("Slot *slot = &slots[i];") is often the `this` of an inline member function that was written out: put the
method back and drop the local. Prints file:line, the local, how many of its
uses follow, and the first use. Locals passed on or assigned again are left
out."""
import glob
import re
import sys

COPY = re.compile(r'^(\s+)(?:const )?([A-Za-z_]\w*) \*(?:const )?(\w+) = (&?(?:\w+->)*\w+(?:\[[^\]\n]*\])?);', re.M)
SPLIT = re.compile(r'^(\s+)(\w+) = ((?:\w+->)*\w+(?:\[[^\]\n]*\])?);', re.M)


def body_end(text, pos):
    """The end of the block that holds pos."""
    depth = 0
    for i in range(pos, len(text)):
        if text[i] == '{':
            depth += 1
        elif text[i] == '}':
            depth -= 1
            if depth < 0:
                return i
    return len(text)


def main():
    want = re.compile(sys.argv[1]) if len(sys.argv) > 1 else None
    for path in sorted(glob.glob('src/game/**/*.cpp', recursive=True)):
        if want and not want.search(path):
            continue
        text = open(path, encoding='utf-8', errors='replace').read()
        found = [(m.start(), m.end(), m[3], m[4]) for m in COPY.finditer(text)]
        for m in SPLIT.finditer(text):
            if re.search(r'\n\s+\w+ \*(?:const )?%s;' % re.escape(m[2]), text[:m.start()][-3000:]):
                found.append((m.start(), m.end(), m[2], m[3]))
        for start, end, name, value in sorted(found):
            if value in ('this', 'NULL', '0') or value.isdigit() or value.startswith(('g_', '&g_')):
                continue
            rest = text[end:body_end(text, end)]
            uses = re.findall(r'(?<![\w.>])%s\b(->)?' % re.escape(name), rest)
            through = sum(1 for u in uses if u)
            if through < 2 or through < len(uses) - 1:
                continue
            first = re.search(r'[^\n]*(?<![\w.>])%s->[^\n]*' % re.escape(name), rest)[0].strip()
            line = text.count('\n', 0, start) + 1
            if text[start] == '\n':
                line += 1
            print(f'{path}:{line} {name} = {value} ({through} uses) | {first[:60]}')


if __name__ == '__main__':
    main()
