#!/usr/bin/env python3
"""List comments that still use a function's old name.

docs/notes/function_renames.md records every rename (old name, tab, new
name). Comments written before a rename keep the old one; this lists them
with the name to use instead. Section markers that record a former file on
purpose ("was ...", "formerly ...", "==== game/X.c ====", "---- X.c ----",
"Joined ... from X") are skipped.

    python3 -I tools/stale_names.py [FILES...]

Mangled new names are shown demangled where it is simple (Update__9clCGameDKFv
-> clCGameDK::Update). Report only; with no files, all of src/ and include/.
"""
import pathlib
import re
import sys

SKIP = re.compile(r'\bwas\b|formerly|====|----|[Jj]oined|merged|\.c\b|\.cpp\b|renamed|old name')


def demangle(name):
    m = re.match(r'^(\w+?)__(\d+)(\w+)$', name)
    if m and len(m.group(3)) > int(m.group(2)):
        cls = m.group(3)[:int(m.group(2))]
        meth = m.group(1)
        if meth == '__ct':
            return cls + ' constructor'
        if meth == '__dt':
            return cls + ' destructor'
        return f'{cls}::{meth}'
    return name


def load():
    pairs = {}
    for line in pathlib.Path('docs/notes/function_renames.md').read_text().split('\n'):
        parts = line.split('\t')
        if len(parts) == 2 and re.fullmatch(r'\w+', parts[0]) and re.fullmatch(r'\w+', parts[1]):
            pairs[parts[0]] = parts[1]
    # follow chains (a -> b -> c)
    for k in list(pairs):
        seen = {k}
        while pairs[k] in pairs and pairs[k] not in seen:
            seen.add(pairs[k])
            pairs[k] = pairs[pairs[k]]
    return pairs


def main(argv):
    pairs = load()
    files = argv or [str(p) for p in sorted(list(pathlib.Path('src').rglob('*')) +
                                            list(pathlib.Path('include').rglob('*')))
                     if p.suffix in ('.c', '.cpp', '.h', '.hpp', '.inc')]
    word = re.compile(r'\b(' + '|'.join(sorted(map(re.escape, pairs), key=len, reverse=True)) + r')\b')
    for f in files:
        text = pathlib.Path(f).read_text(errors='replace')
        code = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
        for m in re.finditer(r'/\*.*?\*/|//[^\n]*', text, re.S):
            for lineno_off, line in enumerate(m.group(0).split('\n')):
                if SKIP.search(line):
                    continue
                for w in set(word.findall(line)):
                    if re.search(r'\b' + w + r'\b', code):
                        continue  # still a live name in this file
                    ln = text.count('\n', 0, m.start()) + 1 + lineno_off
                    print(f'{f}:{ln}: {w} -> {demangle(pairs[w])}')


if __name__ == '__main__':
    main(sys.argv[1:])
