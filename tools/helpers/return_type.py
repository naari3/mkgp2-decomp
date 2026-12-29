#!/usr/bin/env python3
"""Try other return types for a function and drop the casts of its result.

    python3 -I tools/helpers/return_type.py <function> <type> [<type> ...]

`(unsigned char)IsX()` at a call mostly means that IsX was declared with the
wrong type: the original returned bool (or unsigned char). For each type the
declarations, the definition and the casted calls are rewritten and the tree
is built; the first type that gives the original main.dol stays, otherwise the
files are put back. Find candidates with

    grep -rnE "\\((unsigned char|bool|signed char|short)\\)(\\w+(->|\\.|::))*\\w+\\(" src/game

A return type is not part of a mangled name, so symbols.txt does not change.
"""
import hashlib
import re
import subprocess
import sys

DOL = 'build/GNLJ82/main.dol'
SHA = open('config/GNLJ82/build.sha1').read().split()[0]
TYPES = 'int|unsigned char|signed char|unsigned int|bool|short'

name = sys.argv[1]
files = subprocess.run(['grep', '-rlw', '--include=*.cpp', '--include=*.h', '--include=*.inc', name, 'src', 'include'],
                       capture_output=True, text=True).stdout.split()
old = {p: open(p, encoding='latin-1', newline='').read() for p in files}
decl = re.compile(r'(^[ \t]*(?:extern )?(?:"C" )?(?:static )?(?:inline )?(?:virtual )?)(' + TYPES + r')( (?:\w+::)?' + name + r'\()', re.M)
cast = re.compile(r'\((?:unsigned char|bool|u8|signed char|short)\)((?:\w+(?:->|\.|::))*' + name + r'\()')


def put(texts):
    for p, t in texts.items():
        open(p, 'w', encoding='latin-1', newline='').write(t)


print(name, sum(len(decl.findall(t)) for t in old.values()), 'declarations,',
      sum(len(cast.findall(t)) for t in old.values()), 'casts')
for ty in sys.argv[2:]:
    put({p: cast.sub(r'\1', decl.sub(lambda m: m[1] + ty + m[3], t)) for p, t in old.items()})
    built = subprocess.run(['ninja', DOL], capture_output=True).returncode == 0
    same = built and hashlib.sha1(open(DOL, 'rb').read()).hexdigest() == SHA
    print(' ', ty, 'matches' if same else 'differs' if built else 'does not build')
    if same:
        break
else:
    put(old)
