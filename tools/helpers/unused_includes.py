#!/usr/bin/env python3
"""Drop `#include "game/..."` lines of src/game whose header names nothing the
file uses, and keep each removal where the object stays the same.

    python3 -I tools/helpers/unused_includes.py list|try [FILE_REGEX]

A header counts as unused when no identifier written in it (its own text, not
that of the headers it includes) appears in the file. `new` and `delete` count
as a use of operator_new.h. What is refused is needed after all: the header
brings another one, or emits data the image keeps (speed_curves.h,
unused_zero.h). 12-29: 291 lines in 170 files went, 175 were refused.
The rounds, the comparison and the time limit are try_rewrites.py's. Run it
from the root of a built tree, then tools/host_check.py --all.
"""
import os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import try_rewrites as T

INCLUDE = re.compile(r'^#include "(game/[^"]+)"[^\n]*\n', re.M)
C_WORDS = set('''if else for while do switch case default break continue return goto sizeof struct class union
enum typedef extern static inline const volatile void int char short long float double unsigned signed bool public
private protected virtual template this friend namespace using true false ifndef ifdef define endif include pragma
undef elif once defined dynamic_cast typename register asm x y z i j k n a b c d f m t u v p r g s w h self'''.split())
names = {}


def words(text):
    text = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|^#include[^\n]*', ' ', text, flags=re.S | re.M)
    return set(re.findall(r'[A-Za-z_]\w*', text)) - C_WORDS


def names_of(header):
    if header not in names:
        path = 'include/' + header
        names[header] = words(T.rd(path)) if os.path.exists(path) else None
    return names[header]


def unused(text):
    used, found = words(text), []
    for m in INCLUDE.finditer(text):
        own = names_of(m[1])
        if own is None or own & used:
            continue
        line = text.count('\n', 0, m.start())
        found.append((line, text[:m.start()] + text[m.end():], line))
    return found


if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in ('list', 'try'):
        sys.exit(__doc__)
    T.RULES['includes'] = unused
    sys.argv[1:2] = [sys.argv[1], 'includes']
    T.main()
