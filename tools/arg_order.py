#!/usr/bin/env python3
"""Give a C-linkage callee ONE argument order in every caller and its definition.

Why: PowerPC numbers int and float argument registers independently, so
`f(obj, int id, float x)` and `f(obj, float x, int id)` use the same registers
and a C-linkage name does not record the interleaving. MWCC evaluates
arguments in prototype order, so a caller that passes a computed int and a
computed float matches with only one interleaving. Threads worked around
that per caller (`#ifdef __MWERKS__` prototype + `NAME_Reordered` shim for
other compilers, docs/notes/port_abi.md). The original had one prototype;
this tool tries one order everywhere.

  python3 -I tools/arg_order.py NAME ORDER [--write]

ORDER names the target interleaving by parameter class, e.g. `pffffii` for
(obj, x, y, sx, sy, id, flags): p/i = an int-register argument, f = a float.
Each file's current order is read from its own declaration (the __MWERKS__
one when there is a shim); ints keep their relative order and so do floats.
Every declaration, definition and call in src/ and include/ is rewritten and
the shim blocks are removed. Without --write it only prints the plan.

Then build (`bash tools/helpers/b.sh 12`); main.dol OK means every caller
matches with that order. If some caller does not, `git checkout` the files
and try another order (the callers that break tell which pair is wrong).
"""
import re, subprocess, sys

def split_args(s, i):
    d = 0; args = []; cur = i + 1; j = i
    while True:
        c = s[j]
        if c in '([{': d += 1
        elif c in ')]}':
            d -= 1
            if d == 0:
                args.append(s[cur:j]); return args, j + 1
        elif c == ',' and d == 1:
            args.append(s[cur:j]); cur = j + 1
        j += 1

def cls(param):
    p = param.strip()
    if '*' in p or '&' in p or '[' in p: return 'i'
    return 'f' if re.search(r'\b(float|double|f32|f64)\b', p) else 'i'

def is_decl(args):
    # a declaration/definition has type words in every argument
    return all(re.match(r'\s*(const\s+|unsigned\s+|signed\s+|struct\s+|class\s+)*[A-Za-z_]\w*(\s|\*|&|$)', a) and
               not re.fullmatch(r'\s*[\w.>\-\[\]]+\s*', a) or re.fullmatch(r'\s*(float|int|char|short|long|double|unsigned|void\s*\*|u8|u16|u32|s8|s16|s32|f32)\s*', a)
               for a in args)

def perm_for(sig, order):
    ints = [k for k, c in enumerate(sig) if c == 'i']; fl = [k for k, c in enumerate(sig) if c == 'f']
    if len(ints) != order.count('i') or len(fl) != order.count('f'): return None
    it = iter(ints); ft = iter(fl)
    return [next(it) if c == 'i' else next(ft) for c in order]

def main():
    name, order = sys.argv[1], sys.argv[2].replace('p', 'i'); write = '--write' in sys.argv
    files = subprocess.run(['grep', '-rlw', name, 'src', 'include'], capture_output=True, text=True).stdout.split()
    shim = re.compile(r'#ifdef __MWERKS__[^\n]*\n((?:extern )?[^\n]*\b' + re.escape(name) + r'\([^\n]*\);\n)#else\n(?:/\*[^\n]*\*/\n)?[^\n]*\n[^\n]*_Reordered[^\n]*\n#define ' + re.escape(name) + r' \w+_Reordered\n#endif\n')
    sigs = {}; texts = {}
    for f in files:
        s = open(f).read(); s = shim.sub(r'\1', s); texts[f] = s
        for m in re.finditer(r'(?<![\w.>])' + re.escape(name) + r'\s*\(', s):
            args, e = split_args(s, m.end() - 1)
            if len(args) == len(order) and is_decl(args):
                sigs.setdefault(f, ''.join(cls(a) for a in args))
    by_sig = {}
    for f, g in sigs.items(): by_sig.setdefault(g, []).append(f)
    print('declared orders:', {g: len(v) for g, v in by_sig.items()})
    total = 0
    for f in files:
        s = texts[f]; sig = sigs.get(f)
        if sig is None:
            # no declaration of its own: use the nearest one in the headers it includes
            if not re.search(r'(?<![\w.>])' + re.escape(name) + r'\s*\([^)]', s): continue
            seen = set(); queue = re.findall(r'#include "([^"]+)"', s); sig = None
            while queue and sig is None:
                h = queue.pop(0)
                if h in seen: continue
                seen.add(h)
                for cand in ('include/' + h, 'src/' + h, f.rsplit('/', 1)[0] + '/' + h):
                    if cand in sigs: sig = sigs[cand]; break
                    try: queue += re.findall(r'#include "([^"]+)"', open(cand).read())
                    except OSError: pass
            if sig is None:
                # declared by whoever includes this file: assume the commonest order
                sig = max(by_sig, key=lambda g: len(by_sig[g]))
                print('  ?? no declaration reachable from', f, '- assuming', sig)
        P = perm_for(sig, order)
        if P is None: print('  ?? class counts differ in', f, sig); continue
        out = []; p = 0; n = 0
        for m in re.finditer(r'(?<![\w.>])' + re.escape(name) + r'\s*\(', s):
            if m.start() < p: continue
            ls = s.rfind('\n', 0, m.start()) + 1
            if s[ls:m.start()].lstrip().startswith('#define'): continue
            i = m.end() - 1; args, e = split_args(s, i)
            if len(args) != len(order): continue
            out.append(s[p:i] + '(' + ', '.join(args[k].strip() for k in P) + ')'); p = e; n += 1
        out.append(s[p:]); new = ''.join(out)
        if new != open(f).read():
            total += n; print('  %-55s %s -> %s  (%d)' % (f, sig, sys.argv[2], n))
            if write: open(f, 'w').write(new)
    print('rewrote' if write else 'would rewrite', total, 'declarations and calls')

if __name__ == '__main__':
    main()
