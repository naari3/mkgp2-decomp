#!/usr/bin/env python3
"""List declarations of a function that the same file already defined above.

Merged units often keep the prototype a former single-function unit needed,
now below the definition it repeats. Dropping one keeps the image (checked on
four units, 12-27, lane 1); a declaration whose types differ from the
definition does not compile, so the build tells.

Usage: python3 -I tools/late_decls.py [FILE...]   (default: src/**/*.c, *.cpp)
"""
import re
import subprocess
import sys

COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
KEYWORDS = ('if', 'while', 'for', 'return', 'switch', 'sizeof')


def late_decls(path):
    text = open(path, encoding='utf-8', errors='replace').read()
    code = COMMENT.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text)
    defined = {}
    for m in re.finditer(r'^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?\{', code, re.M):
        defined.setdefault(m.group(1), m.start())
    for m in re.finditer(r'^(?:extern\s+)?[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{}()]*\)\s*;', code, re.M):
        name = m.group(1)
        if name in defined and defined[name] < m.start() and name not in KEYWORDS:
            yield code.count('\n', 0, m.start()) + 1, name


def main():
    files = sys.argv[1:] or [f for f in subprocess.run(
        ['git', 'ls-files', 'src/*.c', 'src/*.cpp'], capture_output=True, text=True).stdout.split()
        if '/autodata/' not in f]
    n = 0
    for f in files:
        for line, name in late_decls(f):
            print('%s:%d: %s' % (f, line, name))
            n += 1
    print('%d late declaration(s)' % n)


if __name__ == '__main__':
    main()
