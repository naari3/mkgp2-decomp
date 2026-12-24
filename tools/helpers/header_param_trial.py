"""Try retyping void * parameters of a shared header one function at a time.

    python3 -I tools/helpers/header_param_trial.py SCRATCH_DIR ROWS.tsv

ROWS.tsv is the output of redecl_void_params.py, filtered to header rows.
For each (header, function) it rewrites the listed void * parameters to
`struct T *`, deletes the objects of every unit that includes the header
(directly or through other headers; ninja does not track header deps here)
and rebuilds them. KEEP: all built; REVERT: some unit failed, the header is
put back and the units rebuilt. Check main.dol afterwards with a clean build.
"""
import re, subprocess, sys, os, glob, collections
S = sys.argv[1]; rows = [l.split('\t') for l in open(sys.argv[2]).read().split('\n') if l]
files = glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True) + glob.glob('include/**/*.h', recursive=True) + glob.glob('src/**/*.h', recursive=True) + glob.glob('src/**/*.inc', recursive=True)
inc = collections.defaultdict(set)
for f in files:
    try: s = open(f, encoding='latin-1').read()
    except: continue
    for m in re.finditer(r'#include\s+"([^"]+)"', s):
        h = m.group(1); inc['include/' + h].add(f); inc[h].add(f)
def users(h):
    seen = set(); todo = [h]; out = set()
    while todo:
        x = todo.pop()
        for u in inc.get(x, ()):
            if u in seen: continue
            seen.add(u)
            if u.endswith(('.c', '.cpp')): out.add(u)
            else: todo.append(u)
    return sorted(out)
def objs(us):
    return ['build/GNLJ82/' + u[:u.rindex('.')] + '.o' for u in us if os.path.exists(u)]
groups = collections.OrderedDict()
for r in rows: groups.setdefault((r[0], r[2]), []).append(r)
for (h, fn), rs in groups.items():
    s0 = open(h, encoding='latin-1').read()
    m = re.search(r'\b' + fn + r'\s*\(([^()]*)\)\s*;', s0)
    if not m: print('miss', h, fn); continue
    ps = m.group(1).split(',')
    for r in rs: ps[int(r[3])] = re.sub(r'\b(?:const\s+)?void\s*\*', 'struct %s *' % r[4], ps[int(r[3])], count=1)
    s1 = s0[:m.start(1)] + ','.join(ps) + s0[m.end(1):]
    missing = sorted(T for T in set(r[4] for r in rs)
                     if not re.search(r'^\s*(?:struct|class|typedef struct)\s+%s\b' % T, s1, re.M))
    if missing:
        ls = s1.rfind('\n', 0, m.start()) + 1
        s1 = s1[:ls] + ''.join('struct %s;\n' % T for T in missing) + s1[ls:]
    open(h, 'w', encoding='latin-1').write(s1)
    os.makedirs(S + '/trial', exist_ok=True)
    us = objs([h] if h.endswith(('.c', '.cpp')) else users(h))
    for o in us:
        if os.path.exists(o): os.remove(o)
    r = subprocess.run(['ninja', '-k', '0'] + us, capture_output=True, text=True, errors='replace')
    bad = re.findall(r'FAILED: (\S+)', r.stdout)
    if bad:
        open(h, 'w', encoding='latin-1').write(s0)
        print('REVERT', fn, len(bad), ' '.join(b.replace('build/GNLJ82/src/game/', '') for b in bad[:6]))
        for o in us:
            if os.path.exists(o): os.remove(o)
        subprocess.run(['ninja', '-k', '0'] + us, capture_output=True)
    else:
        print('KEEP', fn, len(us))
