#!/usr/bin/env python3
"""Find (and drop) repeated extern declarations of one variable in a file.

Merged files often declare the same global several times, once per former
file (`extern int g_x;` near the top, again before the second part, ...).
A repeat with the same type changes nothing in the object, so it can go.

    python3 -I tools/dup_externs.py [FILES...]          report
    python3 -I tools/dup_externs.py --write FILES...    drop the repeats

Only plain variable declarations that start a line are considered
(`extern T a, *b, c[4];`, also `extern "C" T a;`); functions, anything in a
namespace and declarations whose type text differs from the first one are
left alone (a differing type is printed: it is a view to look at by hand).
With no files, all of src/ is scanned. Compile and compare after --write.
"""
import pathlib
import re
import sys

DECL = re.compile(r'^extern\s+(?:"C"\s+)?([^;(){}=]*?);[ \t]*(//[^\n]*)?$', re.M)


def split_decl(decl):
    """'const int a, *b, c[4]' -> base 'const int', [(name, fulltype, text)]."""
    parts = [p.strip() for p in decl.split(',')]
    m = re.match(r'^(.*?)([\s*]*)(\w+)(\s*(?:\[[^\]]*\]\s*)*)$', parts[0])
    if not m or not m.group(1).strip():
        return None, []
    base = m.group(1).strip()
    out = []
    items = [(m.group(2), m.group(3), m.group(4))]
    for p in parts[1:]:
        q = re.match(r'^([\s*]*)(\w+)(\s*(?:\[[^\]]*\]\s*)*)$', p)
        if not q:
            return None, []
        items.append(q.groups())
    for stars, name, arr in items:
        full = ' '.join(w for w in base.split() if w not in ('struct', 'class')) + ' ' + stars.replace(' ', '') + '#' + arr.replace(' ', '')
        out.append((name, full, (stars.strip() + name + arr.strip())))
    return base, out


def process(path, write):
    text = pathlib.Path(path).read_text(errors='replace')
    if re.search(r'^\s*namespace\b', text, re.M):
        return 0
    seen = {}
    edits = []
    count = 0
    for m in DECL.finditer(text):
        base, items = split_decl(m.group(1))
        if not items:
            continue
        keep = []
        for name, full, src in items:
            if name in seen:
                if seen[name] == full:
                    count += 1
                    continue
                print(f'{path}: {name} declared as {seen[name]!r} and {full!r}')
            else:
                seen[name] = full
            keep.append(src)
        if len(keep) != len(items):
            prefix = text[m.start():m.start(1)]
            new = '' if not keep else prefix + base + ' ' + ', '.join(keep) + ';'
            edits.append((m.start(), m.end(), new))
    if count:
        print(f'{path}: {count} repeated extern declaration(s)')
    if write and edits:
        for s, e, new in reversed(edits):
            if new == '' and text[e:e + 1] == '\n':
                e += 1
            text = text[:s] + new + text[e:]
        pathlib.Path(path).write_text(text)
    return count


def main(argv):
    write = '--write' in argv
    files = [a for a in argv if not a.startswith('-')]
    if not files:
        files = [str(p) for p in sorted(pathlib.Path('src').rglob('*'))
                 if p.suffix in ('.c', '.cpp')]
    total = sum(process(f, write) for f in files)
    print(f'{total} repeated extern declaration(s)')


if __name__ == '__main__':
    main(sys.argv[1:])
