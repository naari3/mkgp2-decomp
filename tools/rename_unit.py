#!/usr/bin/env python3
"""Rename a source unit (a file under src/) and every reference to its path.

    python3 -I tools/rename_unit.py [--write] game/Old.cpp game/New.cpp [...pairs]

For each pair: `git mv src/<old> src/<new>`, then replaces the unit path in
configure.py, config/, tools/ (text files, edited as text: JSON files are not
re-serialised), docs/open_work.md and docs/notes/rtti_classes.tsv (also the
quoted unit name without the extension, "game/Old"), and the bare
file name (`Old.cpp`) in comments under src/ and include/ when the base name is
distinctive (not a generic name like Dtor.cpp). Without --write it only lists
what would change. Record the pair in docs/notes/function_renames.md yourself:
mkgp2-pc patches apply by path.
"""
import os
import re
import subprocess
import sys

TEXT_EXT = ('.py', '.json', '.jsonl', '.tsv', '.txt', '.md', '.yml', '.yaml', '.sh', '.toml', '.csv')
GENERIC = {'Dtor.cpp', 'Ctor.cpp', 'Init.cpp', 'main.cpp'}


def tracked(paths):
    out = subprocess.run(['git', 'ls-files', '-z', '--'] + paths, capture_output=True, check=True).stdout
    return [p for p in out.decode().split('\0') if p]


def targets():
    files = ['configure.py', 'docs/open_work.md', 'docs/notes/rtti_classes.tsv']
    files += tracked(['config'])
    files += [p for p in tracked(['tools']) if p.endswith(TEXT_EXT)]
    return files


def main():
    args = sys.argv[1:]
    write = '--write' in args
    args = [a for a in args if a != '--write']
    if not args or len(args) % 2:
        print(__doc__)
        return 2
    pairs = list(zip(args[0::2], args[1::2]))
    for old, new in pairs:
        if not os.path.exists('src/' + old):
            sys.exit('missing src/' + old)
        if os.path.exists('src/' + new):
            sys.exit('exists src/' + new)
    changed = {}
    for old, new in pairs:
        srcfiles = tracked(['src', 'include'])
        path_re = re.compile(r'(?<![\w./-])((?:src/)?)' + re.escape(old) + r'(?![\w.])')
        for f in targets():
            if not os.path.exists(f):
                continue
            s = open(f, encoding='utf-8', errors='surrogateescape').read()
            t = path_re.sub(lambda m: m.group(1) + new, s)
            # Unit names without the extension ("game/Old" in configure.py's
            # TU lists, "unit" fields of tools/patterns/*.jsonl).
            t = re.sub(r'(["\'])((?:main/)?)' + re.escape(os.path.splitext(old)[0]) + r'\1',
                       lambda m: m.group(1) + m.group(2) + os.path.splitext(new)[0] + m.group(1), t)
            if t != s:
                changed.setdefault(f, []).append(old)
                if write:
                    open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t)
        ob, nb = os.path.basename(old), os.path.basename(new)
        if ob not in GENERIC:
            bare_re = re.compile(r'(?<![\w./-])(?:src/)?(?:game/)?' + re.escape(ob) + r'(?!\w)')
            for f in srcfiles + ['configure.py', 'docs/open_work.md']:
                if f == 'src/' + old or not f.endswith(('.c', '.cpp', '.h', '.inc', '.hpp', '.py', '.md')) or not os.path.exists(f):
                    continue
                s = open(f, encoding='utf-8', errors='surrogateescape').read()
                if ob not in s:
                    continue
                t = bare_re.sub(lambda m: m.group(0)[:-len(ob)] + nb if '/' in m.group(0) else nb, s)
                if t != s:
                    changed.setdefault(f, []).append(old)
                    if write:
                        open(f, 'w', encoding='utf-8', errors='surrogateescape').write(t)
        if write:
            subprocess.run(['git', 'mv', 'src/' + old, 'src/' + new], check=True)
    for f, olds in sorted(changed.items()):
        print(f'{f}: {", ".join(olds)}')
    print(('renamed' if write else 'would rename') + f' {len(pairs)} unit(s), {len(changed)} file(s) edited')
    return 0


if __name__ == '__main__':
    sys.exit(main())
