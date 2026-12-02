"""mergeviews.py FILE TARGET SIZE BASE [BASE...] [--obj NAME ...]
Merge every in-file struct view named BASE or BASE_pN into one struct TARGET of
SIZE bytes (hex ok), defined at the first view's place. Member names that differ
at one offset take the most common name; other views' accesses are renamed in
their own section. --obj NAME strips _pN from NAME (the global the views type).
Builds; restores the file unless main.dol still matches."""
import re, sys, subprocess, collections
import os, tempfile
S = tempfile.gettempdir() + '/merged_tu_'
HERE = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[1:]
objs = []; skip = []
if '--skip' in args:
    i = args.index('--skip'); j = args.index('--obj') if '--obj' in args and args.index('--obj') > i else len(args)
    skip = args[i+1:j]; args = args[:i] + args[j:]
if '--obj' in args:
    i = args.index('--obj'); objs = args[i+1:]; args = args[:i]
f, target, size = args[0], args[1], int(args[2], 0)
bases = args[3:]
t0 = open(f, newline='').read()
CPP = f.endswith('.cpp')
norm = lambda x: re.sub(r'\s+', ' ', x).strip()

SIZES = {'char':1,'signed char':1,'unsigned char':1,'u8':1,'s8':1,'bool':1,
 'short':2,'signed short':2,'unsigned short':2,'u16':2,'s16':2,
 'int':4,'signed int':4,'unsigned int':4,'unsigned':4,'long':4,'unsigned long':4,'signed long':4,'u32':4,'s32':4,'float':4,'f32':4,
 'long long':8,'unsigned long long':8,'double':8,'OSTime':8,'s64':8,'u64':8,'f64':8}

def strip_comments(s):
    return re.sub(r'/\*.*?\*/|//[^\n]*', '', s, flags=re.S)

def parse(body):
    """-> list of (off, size, align, type, name, arrdims) or None"""
    out = []; off = 0
    for decl in strip_comments(body).split(';'):
        decl = ' '.join(decl.split())
        if not decl: continue
        fm = re.match(r'^(.*?)\(\s*\*\s*(\w+)\s*\)\s*(\(.*\))$', decl)
        if fm:
            off = (off + 3) // 4 * 4
            out.append((off, 4, 4, 'FNPTR:' + fm.group(1).strip() + ' (*@)' + fm.group(3), fm.group(2), []))
            off += 4; continue
        if '{' in decl or ':' in decl or '(' in decl: return None
        m = re.match(r'((?:const |volatile )*(?:struct |union |class )?(?:signed |unsigned )?(?:long long|long|short|char|int|\w+))\s*(.*)$', decl)
        if not m: return None
        base, rest = m.group(1).strip(), m.group(2)
        for d in rest.split(','):
            d = d.strip()
            dm = re.match(r'^(\**)\s*(\w+)\s*((?:\[[^\]]+\])*)$', d)
            if not dm: return None
            stars, name, arr = dm.groups()
            if stars: sz = 4; al = 4; ty = base + ' ' + stars
            else:
                b = re.sub(r'^(const |volatile )+', '', base)
                if b not in SIZES: return None
                sz = SIZES[b]; al = min(sz, 8); ty = base
            n = 1; dims = []
            for a in re.findall(r'\[([^\]]+)\]', arr):
                v = eval(a, {}); n *= v; dims.append(v)
            off = (off + al - 1) // al * al
            out.append((off, sz * n, al, ty, name, dims))
            off += sz * n
    return out

ispad = lambda name: re.match(r'^(pad|reserved|_pad)', name) is not None

# 1. find views
pat_def = re.compile(r'(?:typedef )?struct (%s)(_p\d+)? \{(.*?)\}\s*(\w*);\n?' % '|'.join(map(re.escape, bases)), re.S)
views = [v for v in pat_def.finditer(t0) if v.group(4) not in skip and not re.search(r'\w_p\d+\s*[;,\[]', v.group(3))]
if not views: print('no views'); sys.exit(1)
secs = [0] + [m.start() for m in re.finditer(r'^/\* ==== ', t0, re.M)] + [len(t0)]
def sec_of(pos):
    for a, b in zip(secs[:-1], secs[1:]):
        if a <= pos < b: return (a, b)
parsed = []; keep = []
for v in views:
    p = parse(v.group(3))
    if p is None: print('cannot parse view at', t0.count('\n', 0, v.start()) + 1); sys.exit(1)
    end = p[-1][0] + p[-1][1] if p else 0
    if end > size: print('skip larger view', v.group(4) or v.group(1) + (v.group(2) or ''), hex(end)); continue
    parsed.append(p); keep.append(v)
views = keep
# 2. merge
fields = {}  # off -> list of (size, type, name, dims, viewidx)
for vi, p in enumerate(parsed):
    for (off, sz, al, ty, name, dims) in p:
        if ispad(name): continue
        fields.setdefault(off, []).append((sz, ty, re.sub(r'_p\d+$', '', name), tuple(dims), vi, name))
offs = sorted(fields)
chosen = []
chosen_ty = {}
downg = collections.defaultdict(dict)  # vi -> {field(new name later): type}
for off in offs:
    c = fields[off]
    szs = {x[0] for x in c}
    if len(szs) > 1: print('size conflict at', hex(off), c); sys.exit(1)
    types = collections.Counter(x[1] for x in c)
    # prefer a non-void pointer type, then the most common
    anyptr = any('*' in x and 'void' not in x for x in types)
    ty = sorted(types, key=lambda ty: (not ('*' in ty) if any('*' in x for x in types) else False, anyptr and 'void' in ty, -types[ty]))[0]
    nvp = {x for x in types if '*' in x and 'void' not in x}
    if len(nvp) > 1:
        ty = 'void *'
    placeholder = lambda n: re.match(r'^(f[0-9A-Fa-f]+|field\w*|unk\w*|x[0-9A-Fa-f]+)$', n) is not None
    names = collections.Counter(x[2] for x in c if x[1] == ty) or collections.Counter(x[2] for x in c if '*' in x[1])
    name = sorted(names, key=lambda n: (placeholder(n), -names[n]))[0]
    if '*' in ty and not ty.startswith('FNPTR'):
        bt0 = re.sub(r'^(struct |class |union |const )+', '', ty.rstrip(' *'))
        if bt0 not in SIZES and bt0 != 'void' and not re.search(r'(struct|class|union)\s+%s\b|\}\s*%s\s*;|typedef[^;]*\b%s\s*;' % ((re.escape(bt0),) * 3), t0[:views[0].start()]):
            ty = 'void *'
    for x in c:
        if x[1] != ty: downg[x[4]][x[2]] = x[1]
    chosen_ty[name] = ty
    dims = [x[3] for x in c if x[2] == name][0]
    chosen.append((off, c[0][0], ty, name, dims))
for i in range(len(chosen) - 1):
    if chosen[i][0] + chosen[i][1] > chosen[i+1][0]: print('overlap', chosen[i], chosen[i+1]); sys.exit(1)
renames = collections.defaultdict(dict)  # vi -> {old:new}
for off in offs:
    new = [c for c in chosen if c[0] == off][0][3]
    for (sz, ty, name, dims, vi, orig) in fields[off]:
        if orig != new: renames[vi][orig] = new
# name clash: one name used at two offsets
cn = collections.Counter(c[3] for c in chosen)
if any(v > 1 for v in cn.values()): print('name used twice', [k for k, v in cn.items() if v > 1]); sys.exit(1)
# 3. emit
lines = []; cur = 0
for (off, sz, ty, name, dims) in chosen:
    if off > cur: lines.append('    unsigned char pad%02X[0x%X];' % (cur, off - cur))
    d = ''.join('[%d]' % x for x in dims)
    sp = '' if ty.endswith('*') else ' '
    if ty == 'OSTime': ty = 'long long'
    if ty.startswith('class '): ty = 'struct ' + ty[6:]
    bt = ty.rstrip(' *')
    if ty.endswith('*') and bt not in SIZES and bt != 'void' and not bt.startswith(('struct ', 'class ')): ty = 'struct ' + ty
    if ty.startswith('FNPTR:'): lines.append('    %s; /* 0x%02X */' % (ty[6:].replace('@', name), off))
    else: lines.append('    %s%s%s%s; /* 0x%02X */' % (ty, sp, name, d, off))
    cur = off + sz
if cur < size: lines.append('    unsigned char pad%02X[0x%X];' % (cur, size - cur))
uni = 'typedef struct %s {\n%s\n} %s;\n' % (target, '\n'.join(lines), target)
if not views[0].group(4): uni = 'struct %s {\n%s\n};\n' % (target, '\n'.join(lines))
# 4. rewrite: per-view member renames in its section, then delete views, insert unified
t = t0
edits = []  # (start, end, newtext) on t0 coordinates
for vi, v in enumerate(views):
    a, b = sec_of(v.start())
    edits.append((v.start(), v.end(), uni if vi == 0 else ''))
# apply renames per section (outside the view bodies) — do on section text after removing bodies
sec_ren = collections.defaultdict(dict)
sec_cast = collections.defaultdict(dict)
allspell = []
allsecs = list(zip(secs[:-1], secs[1:]))
for vi, v in enumerate(views):
    tname = v.group(4) or (v.group(1) + (v.group(2) or ''))
    spell = [tname]
    allspell_i = len(allspell)
    for o in objs:
        for m in re.finditer(r'\b%s\s+\**\s*(%s(?:_p\d+)?)\b' % (re.escape(tname), re.escape(o)), t0):
            spell.append(m.group(1)); allspell.append(m.group(1))
    for (a, b) in allsecs:
        if downg.get(vi) and any(re.search(r'\b%s\b' % re.escape(sp), t0[a:b]) for sp in spell):
            for fn, fty in downg[vi].items():
                sec_cast[t0[a:t0.index('\n', a)] if a else 0][renames.get(vi, {}).get(fn, fn)] = fty
        if any(re.search(r'\b%s\b' % re.escape(sp), t0[a:b]) for sp in spell):
            for k, val in renames.get(vi, {}).items():
                if sec_ren[(a, b)].get(k, val) != val:
                    print('conflicting renames in section', t0.count('\n', 0, a) + 1, k); sys.exit(1)
                sec_ren[(a, b)][k] = val
out = []; p = 0
edits.sort()
for (s, e, nt) in edits:
    out.append(t0[p:s]); out.append(nt); p = e
out.append(t0[p:])
t = ''.join(out)
# section renames, recompute sections by header text
def apply_sec(t, hdr_pos_text, ren):
    if not ren: return t
    if hdr_pos_text == 0:
        a = 0
    else:
        a = t.index(hdr_pos_text)
    nx = re.compile(r'^/\* ==== ', re.M).search(t, a + 5)
    b = nx.start() if nx else len(t)
    sec = t[a:b]
    for old, new in ren.items():
        sec = re.sub(r'(\.|->)\s*%s\b' % re.escape(old), lambda m: m.group(1) + new, sec)
    return t[:a] + sec + t[b:]
for (a, b), ren in sec_ren.items():
    key = 0 if a == 0 else t0[a:t0.index('\n', a)]
    t = apply_sec(t, key, ren)
tn = sorted({v.group(4) for v in views if v.group(4)} | {v.group(1) + (v.group(2) or '') for v in views}, key=len, reverse=True)
t = re.sub(r'\b(?:%s)\b' % '|'.join(map(re.escape, tn)), target, t)
for sp in sorted(set(allspell), key=len, reverse=True):
    for o in objs:
        if sp.startswith(o) and sp != o: t = re.sub(r'\b%s\b' % re.escape(sp), o, t)
# proactive casts for scalar type differences (signedness/width): rvalue reads only
for hdr, casts in sec_cast.items():
    sc = {fn: fty for fn, fty in casts.items() if '*' not in fty and not fty.startswith('FNPTR') and chosen_ty.get(fn) and '*' not in chosen_ty[fn]}
    if not sc: continue
    a = 0 if hdr == 0 else t.index(hdr)
    nx = re.compile(r'^/\* ==== ', re.M).search(t, a + 5)
    b = nx.start() if nx else len(t)
    sec = t[a:b]
    for fn, fty in sc.items():
        def wrap(mm):
            after = sec[mm.end():mm.end() + 3]
            if re.match(r'\s*(=[^=]|\+\+|--|\+=|-=|\|=|&=)', after): return mm.group(0)
            if sec[max(0, mm.start() - 1)] == '&': return mm.group(0)
            return '((%s)%s)' % (fty, mm.group(0))
        sec = re.sub(r'\b(?:\w+(?:\[[^\]]*\])?(?:\.|->))+%s\b' % re.escape(fn), wrap, sec)
    t = t[:a] + sec + t[b:]
obj = 'build/GNLJ82/' + f.rsplit('.', 1)[0] + '.o'
for it in range(200):
    open(f, 'w', newline='').write(t)
    rr = subprocess.run(['ninja', obj], capture_output=True, text=True)
    if rr.returncode == 0: break
    m = re.search(r'#\s+(\d+): .*\n#\s+Error:.*\n#\s+(.*)', rr.stdout + rr.stderr)
    if not m: break
    ln = int(m.group(1)); L = t.split('\n')
    # section header of line
    hdr = 0
    for k in range(ln - 1, -1, -1):
        if L[k].startswith('/* ==== '): hdr = L[k]; break
    rm = re.match(r"object '(\w+)\(", m.group(2))
    if rm and 'redefined' in m.group(2):
        fname = rm.group(1)
        defs = [mm.start() for mm in re.finditer(r'^[^\n;{}]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(fname), t, re.M)]
        def fbody(i):
            j = t.index('{', i); d = 0
            for k in range(j, len(t)):
                if t[k] == '{': d += 1
                elif t[k] == '}':
                    d -= 1
                    if d == 0: return k + 1
        if len(defs) >= 2:
            e0 = fbody(defs[0]); e1 = fbody(defs[1])
            if norm(t[defs[0]:e0]) == norm(t[defs[1]:e1]):
                if t[e1:e1+1] == '\n': e1 += 1
                t = t[:defs[1]] + t[e1:]; continue
        if len(defs) >= 2:
            a2 = t.rfind('\n/* ==== ', 0, defs[1]) + 1
            nx = re.compile(r'^/\* ==== ', re.M).search(t, defs[1])
            b2 = nx.start() if nx else len(t)
            k = 2
            while re.search(r'\b%s_v%d\b' % (re.escape(fname), k), t): k += 1
            t = t[:a2] + re.sub(r'\b%s\b' % re.escape(fname), '%s_v%d' % (fname, k), t[a2:b2]) + t[b2:]
            print('renamed differing duplicate', fname, k); continue
        print('dup fn differs', fname); break
    casts = sec_cast.get(hdr, {})
    line = L[ln - 1]; new = line
    for fn, fty in casts.items():
        new = re.sub(r'((?:\w+(?:\[[^\]]*\])?(?:\.|->))+)%s\s*->' % re.escape(fn), lambda mm: '((%s)%s%s)->' % (fty, mm.group(1), fn), new)
    if new == line and 'implicit conversion' in m.group(2):
        for fn, fty in casts.items():
            mm = re.search(r'((?:\w+(?:\[[^\]]*\])?(?:\.|->))+%s)\s*=\s*([^;=][^;]*);' % re.escape(fn), new)
            if mm:
                new = new[:mm.start(2)] + '(%s)(%s)' % (chosen_ty.get(fn, 'void *'), mm.group(2)) + new[mm.end(2):]
                break
            mm = re.search(r'((?:\w+(?:\[[^\]]*\])?(?:\.|->))+%s)\b(?!\s*=[^=])' % re.escape(fn), new)
            if mm:
                new = new[:mm.start(1)] + '((%s)%s)' % (fty, mm.group(1)) + new[mm.end(1):]
                break
    if new == line: print('unfixed', ln, m.group(2), line.strip()[:100]); break
    L[ln - 1] = new; t = '\n'.join(L)
open(f, 'w', newline='').write(t)
r = subprocess.run(['sh','-c','rm -f build/GNLJ82/main.dol; ninja 2>&1 | grep -o "main.dol: [A-Z]*" | tail -1'], capture_output=True, text=True).stdout
ok = 'main.dol: OK' in r
if not ok:
    open(S+'m_old.c','w',newline='').write(t0); open(S+'m_new.c','w',newline='').write(t)
    jb=open('tools/extab_user_renames.json',newline='').read()
    subprocess.run(['python3','-I',os.path.join(HERE,'renumber_literal_renames.py'),f,S+'m_old.c',S+'m_new.c'],capture_output=True)
    r = subprocess.run(['sh','-c','rm -f build/GNLJ82/main.dol; ninja 2>&1 | grep -o "main.dol: [A-Z]*" | tail -1'], capture_output=True, text=True).stdout
    ok = 'main.dol: OK' in r
    if not ok: open('tools/extab_user_renames.json','w',newline='').write(jb)
print('renames', dict(renames))
print('RESULT', 'OK' if ok else r.strip()[-300:])
if not ok:
    open(S + 'mergeviews.fail', 'w', newline='').write(t)
    open(f, 'w', newline='').write(t0)
