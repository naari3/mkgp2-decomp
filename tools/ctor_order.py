#!/usr/bin/env python3
"""Give a constructor ONE parameter order in every unit that declares it.

Companion of tools/arg_order.py for constructors (and other members) that
units reach through local class copies. The rename table
(tools/extab_user_renames.json) joins each copy's mangled constructor to the
real symbol, and the copies disagree on the float/integer interleaving:
some callers only match with one interleaving, so they carried
`ARGS_ORDER((as written), (as defined))` (include/game/types/arg_order.h).
The original had one declaration; this tool tries one order everywhere.

  python3 -I tools/ctor_order.py TARGET ORDER [--write]

TARGET is the real symbol (`Camera_Create`), ORDER the interleaving by
register class (`ffiii`; i = int register, f = float). For every unit whose
rename section maps a mangled name to TARGET, the class's declaration,
definition, `new Class(...)` calls and base initializers are rewritten in
the unit and in the headers it includes, ARGS_ORDER wrappers are dropped and
the mangled key in the rename table is permuted. Ints keep their relative
order and so do floats. Without --write it prints the plan.

Then build (`bash tools/helpers/b.sh 12`): main.dol OK means every caller and
the definition match with that order. `tools/port_abi/rename_order.py -v`
lists the targets that still have more than one order.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from arg_order import split_args, cls, is_decl, perm_for

RENAMES = 'tools/extab_user_renames.json'

def mtokens(p):
    """mangled parameter string -> [(token, kind)]"""
    out = []; j = 0
    while j < len(p):
        s = j
        while p[j] in 'CUSPR': j += 1
        ptr = any(c in 'PR' for c in p[s:j])
        if p[j].isdigit():
            n = re.match(r'\d+', p[j:]).group(0); j += len(n) + int(n)
        elif p[j] in 'FQA': return None
        else: j += 1
        tok = p[s:j]
        out.append((tok, 'f' if (not ptr and tok[-1] in 'fd' and not tok[-1].isdigit() and len(tok.lstrip('CUS')) == 1) else 'i'))
    return out

def split_mangled(m):
    mm = re.match(r'(__\w+?__)(\d+)', m)
    if not mm: return None
    k = mm.end(2) + int(mm.group(2))
    name = m[mm.end(2):k]
    if m[k:k + 1] != 'F': return None
    return m[:k + 1], name, m[k + 1:]

def includes(path, seen):
    try: s = open(path).read()
    except OSError: return
    for inc in re.findall(r'#\s*include\s+"([^"]+)"', s):
        for base in ('include', os.path.dirname(path)):
            p = os.path.normpath(os.path.join(base, inc))
            if os.path.exists(p) and p not in seen and not p.endswith('arg_order.h'):
                seen.add(p); includes(p, seen)

def occurrences(s, name):
    """(start of list, end, args, wrapped) for `name(...)` and `name ARGS_ORDER((...), (...))`"""
    for m in re.finditer(r'\b%s\s*(ARGS_ORDER\s*\(\s*)?\(' % re.escape(name), s):
        i = m.end() - 1
        args, e = split_args(s, i)
        if m.group(1):
            k = e
            while s[k] in ', \t\n': k += 1
            dargs, e2 = split_args(s, k)
            while s[e2] in ' \t\n': e2 += 1
            assert s[e2] == ')', s[m.start():e2 + 5]
            yield m.start(1), e2 + 1, [a.strip() for a in dargs], True
        else:
            yield i, e, [a.strip() for a in args], False

def main():
    target, order = sys.argv[1], sys.argv[2]; write = '--write' in sys.argv
    units = {}; cur = None
    for l in open(RENAMES):
        m = re.match(r'\s*"((?:src|libs)/[^"]+)": \{', l)
        if m: cur = m.group(1); continue
        m = re.match(r'\s*"(\w+)": "%s"' % re.escape(target), l)
        if m and cur:
            sp = split_mangled(m.group(1))
            if sp and mtokens(sp[2]) and len(mtokens(sp[2])) == len(order):
                units.setdefault(cur, []).append((m.group(1),) + sp)
    texts = {}; plan = []       # plan: (path, class, sig or None)
    for unit, lst in sorted(units.items()):
        seen = {unit}; includes(unit, seen)
        for mangled, pre, name, ps in lst:
            sig = None; wrapped = False
            src = open(unit).read()
            if not re.search(r'\b%s\s*(ARGS_ORDER\s*\(\s*)?\(' % name, src):
                # `#define Class Class_p2` style local renames
                al = re.search(r'#define\s+(\w+)\s+%s\b' % name, src)
                if al: name = al.group(1)
            for p in sorted(seen):
                s = texts.setdefault(p, open(p).read())
                for a, e, args, w in occurrences(s, name):
                    if len(args) == len(order) and is_decl(args):
                        sg = ''.join(cls(x) for x in args)
                        if sig is None: sig = sg; wrapped = w
            if sig is None:
                print('!! %s: no declaration of %s found' % (unit, name)); continue
            print('%-40s %-16s %s%s' % (unit, name, sig, ' (ARGS_ORDER)' if wrapped else ''))
            for p in sorted(seen): plan.append((p, name, sig))
            toks = mtokens(ps); pm = perm_for(''.join(k for _, k in toks), order)
            if pm is None: print('!! %s: %s does not fit %s' % (unit, mangled, order)); continue
            units[unit][lst.index(next(x for x in lst if x[0] == mangled))] = (mangled, pre + ''.join(toks[k][0] for k in pm))
    done = set(); out = dict(texts)
    for p, name, sig in plan:
        if (p, name) in done: continue
        done.add((p, name))
        s = out[p]; res = []; last = 0
        for a, e, args, w in occurrences(s, name):
            if len(args) != len(order): continue
            sg = ''.join(cls(x) for x in args) if is_decl(args) else sig
            pm = perm_for(sg, order)
            if pm is None: print('!! %s: %s(%s)' % (p, name, ', '.join(args))); continue
            res.append(s[last:a]); res.append('(' + ', '.join(args[k] for k in pm) + ')'); last = e
        res.append(s[last:]); out[p] = ''.join(res)
    ren = open(RENAMES).read().split('\n'); cur = None
    for k, l in enumerate(ren):
        m = re.match(r'\s*"((?:src|libs)/[^"]+)": \{', l)
        if m: cur = m.group(1); continue
        for item in units.get(cur, []):
            if len(item) == 2 and '"%s":' % item[0] in l:
                ren[k] = l.replace('"%s":' % item[0], '"%s":' % item[1])
    n = 0
    for p, s in out.items():
        if s != texts[p]:
            n += 1
            if write: open(p, 'w').write(s)
    if write: open(RENAMES, 'w').write('\n'.join(ren))
    print('%d files %s' % (n, 'rewritten' if write else 'would change'))

if __name__ == '__main__':
    main()
