"""atremap.py SRC OLDFILE NEWFILE -> rewrites the @N keys of SRC's block in
tools/extab_user_renames.json so they point at the same (section, offset)
in NEWFILE's raw object as in OLDFILE's. Leaves SRC holding NEWFILE."""
import re, sys, subprocess, shutil, os
import os, tempfile
S = tempfile.gettempdir() + '/merged_tu_'
HERE = os.path.dirname(os.path.abspath(__file__))
src, old, new = sys.argv[1:4]
obj = 'build/GNLJ82/' + src.rsplit('.', 1)[0] + '.o'
cmd = subprocess.run(['ninja', '-t', 'commands', obj], capture_output=True, text=True).stdout.strip().split('\n')[-1]
cc = cmd.split(' && ')[0]
def raw(text, tag):
    shutil.copy(text, src)
    out = S + 'raw_%s.o' % tag
    c = cc.replace('-o ' + os.path.dirname(obj), '-o ' + S + 'rawdir_' + tag)
    os.makedirs(S + 'rawdir_' + tag, exist_ok=True)
    r = subprocess.run(c, shell=True, capture_output=True, text=True)
    if r.returncode: print(r.stdout[-500:]); sys.exit(1)
    o = S + 'rawdir_' + tag + '/' + os.path.basename(obj)
    nm = subprocess.run(['llvm-nm', '-n', '--defined-only', o], capture_output=True, text=True).stdout
    # need section per symbol: use llvm-objdump -t
    od = subprocess.run(['llvm-objdump', '-t', o], capture_output=True, text=True).stdout
    m = {}
    for line in od.split('\n'):
        p = line.split()
        if len(p) >= 5 and re.match(r'^[0-9a-f]{8}$', p[0]):
            name = p[-1]; sec = p[-3] if p[-3].startswith('.') or p[-3] in ('extab', 'extabindex') else p[-3]
            m[name] = (sec, p[0])
    return m
keep = open(src, newline='').read()
mo = raw(old, 'old'); mn = raw(new, 'new')
shutil.copy(new, src)
inv = {}
for k, v in mn.items():
    if k.startswith('@'): inv.setdefault(v, []).append(k)
J = 'tools/extab_user_renames.json'
L = open(J, newline='').read().split('\n')
s = L.index('  "%s": {' % src); e = s + 1
while not L[e].startswith('  }'): e += 1
changed = 0; missing = []
for i in range(s + 1, e):
    m = re.match(r'(\s*)"(@\d+)": (.*)$', L[i])
    if not m: continue
    k = m.group(2)
    if k not in mo: missing.append(k); continue
    cand = inv.get(mo[k], [])
    if len(cand) != 1: missing.append(k); continue
    if cand[0] != k:
        L[i] = '%s"%s": %s' % (m.group(1), cand[0], m.group(3)); changed += 1
open(J, 'w', newline='').write('\n'.join(L))
print('remapped', changed, 'unresolved', missing[:10], len(missing))
