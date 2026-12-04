#!/usr/bin/env python3
"""Rebuild the tools/extab_user_renames.json block of a hand-merged TU.

tools/hand_merge.py refuses pieces that have rename entries, because the
compiler's @N labels are numbered per TU and change when the pieces become
one file. After merging such pieces by hand (source, configure.py,
splits.txt), run:

    python3 -I tools/merge_renames.py base game/OUT.cpp game/OUT.cpp game/PIECE.cpp ...
    ninja build/GNLJ82/src/game/OUT.o
    python3 -I tools/merge_renames.py at   game/OUT.cpp game/OUT.cpp game/PIECE.cpp ...
    ninja   # full build; check main.dol

The pieces are read from the committed json (git HEAD), so run it before
committing the merge.

`base` writes OUT's block as the union of the pieces' named entries (keys not
starting with @; the first piece wins on a clash) and deletes the other
pieces' blocks. Compile once with that block, so the object has the raw @N
labels.

`at` adds the @N entries:
- extab / extabindex: per function. Each extabindex entry points at a
  function and its extab entry; the target object's entry for the same
  function gives the @etb_/@eti_ names. Weak inline copies the merged TU
  emits have no target entry and keep their @N (the linker drops them).
- other sections: by section and offset against the target object. A name
  the pieces wrote with `global:` keeps that prefix.
Labels that match nothing are listed; check them by hand.
"""
import json
import re
import subprocess
import sys

RENAMES = 'tools/extab_user_renames.json'
AT = re.compile(r'@\d+')


def obj(kind, unit):
    return 'build/GNLJ82/%s/%s.o' % (kind, unit.rsplit('.', 1)[0])


def symbols(path):
    out = subprocess.check_output(['objdump', '-t', path]).decode()
    res = []
    for line in out.splitlines():
        f = [x for x in line.split() if x != '.hidden']
        if len(f) >= 5 and '*UND*' not in line and f[-3] != '*ABS*':
            res.append((f[-3], int(f[0], 16), f[-1]))
    return res


def extab_index(path):
    """function name -> (extabindex offset, extab symbol)"""
    out = subprocess.check_output(['objdump', '-r', '-j', 'extabindex', path]).decode()
    rel = {}
    for line in out.splitlines():
        f = line.split()
        if len(f) == 3 and re.fullmatch(r'[0-9a-f]{8}', f[0]):
            rel[int(f[0], 16)] = f[2]
    return {rel[o]: (o, rel[o + 8]) for o in sorted(rel) if o % 12 == 0 and o + 8 in rel}


def main():
    stage, unit, pieces = sys.argv[1], sys.argv[2], sys.argv[3:]
    if stage not in ('base', 'at') or not pieces:
        sys.exit(__doc__)
    head = json.loads(subprocess.check_output(['git', 'show', 'HEAD:' + RENAMES]))
    ent, global_names = {}, set()
    for p in pieces:
        for k, v in head.get('src/' + p, {}).items():
            if v.startswith('global:'):
                global_names.add(v[7:])
            if not k.startswith('@'):
                ent.setdefault(k, v)
    if stage == 'at':
        src, tgt = obj('src', unit), obj('obj', unit)
        s, t = symbols(src), symbols(tgt)
        se, te = extab_index(src), extab_index(tgt)
        sidx = {o: n for sec, o, n in s if sec == 'extabindex' and n.startswith('@')}
        tidx = {o: n for sec, o, n in t if sec == 'extabindex' and n.startswith('@')}
        for fn, (off, etb) in se.items():
            if fn in te:
                toff, tetb = te[fn]
                ent[etb] = tetb
                if off in sidx and toff in tidx:
                    ent[sidx[off]] = tidx[toff]
            elif AT.fullmatch(etb):
                print('no target extab (weak copy?):', fn, file=sys.stderr)
        tmap = {}
        for sec, off, name in t:
            if name != sec and not name.startswith('gap_'):
                tmap.setdefault((sec, off), name)
        for sec, off, name in s:
            if sec in ('extab', 'extabindex') or not AT.fullmatch(name):
                continue
            v = tmap.get((sec, off))
            if v is None or AT.fullmatch(v):
                print('unmatched:', sec, hex(off), name, file=sys.stderr)
                continue
            ent[name] = ('global:' + v) if v in global_names else v
    txt = open(RENAMES).read()
    key = '  "src/%s": {' % unit
    if key not in txt:
        sys.exit('no block for src/%s in %s; add an empty one first' % (unit, RENAMES))
    i = txt.index(key)
    j = txt.index('\n  }', i)
    body = ',\n'.join('    %s: %s' % (json.dumps(k), json.dumps(v)) for k, v in ent.items())
    txt = txt[:i] + key + '\n' + body + txt[j:]
    for p in pieces:
        k2 = '  "src/%s": {' % p
        if p == unit or k2 not in txt:
            continue
        a = txt.index(k2)
        b = txt.index('\n  }', a) + 4
        if txt[b] == ',':
            b += 1
        txt = txt[:a].rstrip(' ') + txt[b:].lstrip('\n')
    json.loads(txt)
    open(RENAMES, 'w').write(txt)
    print(len(ent), 'entries in src/' + unit)


if __name__ == '__main__':
    main()
