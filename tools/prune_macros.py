#!/usr/bin/env python3
"""Remove `#define`s of a unit's source file that nothing uses.

Decompiled units keep helper macros (byte-offset accessors, field shorthands)
after the code that used them was rewritten with real types.  A macro is a
candidate when its name appears nowhere else in the file; the unit is then
compiled with its real command line and the removal kept only when the object
is identical (a macro used by an included .inc makes the compile fail or
differ, and stays).  Include guards and names starting with `_` are skipped.

    python3 -I tools/prune_macros.py [--write] [--jobs N] SRC...

Finish with the full build: main.dol OK.
"""
import argparse
import os
import re
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import prune_pragmas as P  # noqa: E402

DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[^\n]*(?:\\\r?\n[^\n]*)*\r?\n', re.M)


def candidates(text):
    out = []
    for m in DEFINE.finditer(text):
        name = m.group(1)
        if name.startswith('_') or name.endswith('_H'):
            continue
        rest = text[:m.start()] + text[m.end():]
        if not re.search(r'\b%s\b' % re.escape(name), rest):
            out.append((m.start(), m.end(), name))
    return out


def cut(text, spans):
    for a, b, _ in sorted(spans, reverse=True):
        text = text[:a] + text[b:]
    return text


def prune(src):
    cmd = P.compile_cmd(src)
    if cmd is None:
        return src, None, 'no compile command'
    with open(os.path.join(P.ROOT, src), encoding='utf-8', errors='surrogateescape', newline='') as f:
        text = f.read()
    names = []
    with tempfile.TemporaryDirectory() as tmp:
        base = None
        while True:   # removing one macro can orphan another
            cands = candidates(text)
            if not cands:
                break
            if base is None:
                base = P.build(cmd, src, text, tmp)
                if base is None:
                    return src, None, 'does not compile'
            if P.build(cmd, src, cut(text, cands), tmp) == base:
                keep = cands
            else:
                keep = [c for c in cands if P.build(cmd, src, cut(text, [c]), tmp) == base]
                if keep and P.build(cmd, src, cut(text, keep), tmp) != base:
                    keep = keep[:1]
            if not keep:
                break
            text = cut(text, keep)
            names += [n for _, _, n in keep]
    return src, (text if names else None), ' '.join(names)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('src', nargs='+')
    a = ap.parse_args()
    total = 0
    with ThreadPoolExecutor(a.jobs) as ex:
        for src, new, msg in ex.map(prune, a.src):
            if new is None:
                if msg:
                    print(src, msg, flush=True)
                continue
            total += len(msg.split())
            print(src, msg, flush=True)
            if a.write:
                with open(os.path.join(P.ROOT, src), 'w', encoding='utf-8', errors='surrogateescape', newline='') as f:
                    f.write(new)
    print('total', total)


if __name__ == '__main__':
    main()
