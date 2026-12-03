#!/usr/bin/env python3
"""Rewrite a C unit with its functions in reverse order, for `-inline deferred`.

  python3 -I tools/reverse_fns.py src/game/X.c

Under `-inline deferred` CW emits the functions in reverse source order
while data from the front end (local aggregate initialisers, file-level
objects) stays in source order.  A TU whose .rodata runs against its
function order was compiled that way (docs/thread_tips.md).

Everything that is not a function stays in front in its order, then come
prototypes of all functions, then the functions last-first, each with the
comment that names it.  Add "-inline deferred" to the Object line yourself.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import split_unit as S  # noqa: E402


def main():
    path = sys.argv[1]
    fn_addr, obj_addr = {}, {}
    for line in open(S.SYMS):
        m = re.match(r'(\S+) = \.?(\w+):0x([0-9A-F]+);', line)
        if m:
            (fn_addr if m.group(2) == 'text' else obj_addr)[m.group(1)] = (m.group(2), int(m.group(3), 16))
    cs = S.chunks(open(path).read())
    kinds = [S.classify(c, fn_addr, obj_addr) for c in cs]
    head, fns, notes = [], [], {}
    for c, (kind, name) in zip(cs, kinds):
        if kind == 'fn':
            fns.append((name, c))
        elif kind == 'note':
            notes.setdefault(name, []).append(c)
        else:
            head.append(c)
    protos = []
    for name, c in fns:
        clean = S.strip_comments(c)
        # the definition starts after any comment glued on top
        start = len(clean) - len(clean.lstrip())
        sig = c[start:clean.index('{')].strip()
        protos.append(re.sub(r'\s+', ' ', sig) + ';')
    out = [c for c in head if c.startswith('#include')]
    out.append('\n'.join(out_ for out_ in []) or '')
    out += [c for c in head if not c.startswith('#include')]
    out.append('\n'.join(protos))
    for name, c in reversed(fns):
        out += notes.get(name, [])
        out.append(c)
    incs = [c for c in out if c.startswith('#include')]
    rest = [c for c in out if c and not c.startswith('#include')]
    open(path, 'w').write('\n'.join(incs) + '\n\n' + '\n\n'.join(rest) + '\n')
    print(path, len(fns), 'functions reversed')


if __name__ == '__main__':
    main()
