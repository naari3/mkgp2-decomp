#!/usr/bin/env python3
"""First step of merging over-split units by hand: join the sources as they
are and rewire the build, so that the compiler and the main.dol compare tell
what still has to be fixed by hand.

    python3 -I tools/hand_merge.py OUT.c PIECE.c PIECE.c ...   (paths under src/, address order)
    python3 -I tools/hand_merge.py --dedupe OUT.c              (drop helpers, typedefs and externs repeated word for word)
    python3 -I tools/hand_merge.py --tidy OUT.c                (once it matches: drop markers and repeated includes)

- OUT gets the pieces one after another under a `/* ---- name ---- */` line;
  a piece that switches `#pragma cplusplus on` gets a `reset` after it
  (push/pop does not restore the language). OUT may
  be one of the pieces. The other pieces are `git rm`ed.
- config/GNLJ82/splits.txt: one block, each section the union of the pieces'
  ranges (refused unless they touch end to start).
- configure.py: the first piece's Object line is kept under the new name; the
  pieces must have the same flags (when only -use_lmw_stmw differs, drop the
  flag first and wrap that piece in `#pragma push` / `#pragma use_lmw_stmw on`
  / `#pragma pop`).
Units with entries in tools/extab_user_renames.json are refused (merge those
entries by hand first). Unlike tools/merge_tus.py nothing is renamed: clashes
between the pieces (two `static inline` helpers of one name, a different
`extern`) show up as compile errors and are settled in the source. If the
result does not match, a wrong .bss/.data order means the pieces were not one
translation unit (docs/open_work.md, TaPassword). Small data (.sbss/.sdata)
comes out in reverse order of definition: put the definitions of all pieces
together, last address first (amjvs).
"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
def chunks(text):
    out=[];cur=[];depth=0
    for line in text.split('\n'):
        cur.append(line)
        st=line.strip()
        if st.startswith('#') and depth==0 and len(cur)==1 and not st.endswith('\\'):
            out.append('\n'.join(cur));cur=[];continue
        code=re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|//.*|/\*.*?\*/','',line)
        depth+=code.count('{')-code.count('}')
        if depth==0 and (code.rstrip().endswith(';') or code.rstrip().endswith('}') or st=='' or st.endswith('*/')):
            out.append('\n'.join(cur));cur=[]
    if cur: out.append('\n'.join(cur))
    return out
def dedupe(path):
    s=open(path).read()
    seen=set();keep=[];n=0
    for c in chunks(s):
        key=re.sub(r'\s+',' ',c).strip()
        if re.match(r'(static inline|static __inline|typedef|extern|struct|union|enum|#define)\b',key) and '{' in key or re.match(r'(typedef|extern|#define)\b',key):
            if key in seen: n+=1; continue
            seen.add(key)
        keep.append(c)
    open(path,'w').write(re.sub(r'\n{3,}','\n\n','\n'.join(keep)))
    return n

if sys.argv[1] == '--dedupe':
    # drop the later copies of definitions the pieces repeat word for word
    for arg in sys.argv[2:]:
        print(arg, dedupe('src/' + arg), 'repeated definitions dropped')
    sys.exit(0)
if sys.argv[1] == '--tidy':
    # once it matches: drop the piece markers and the repeated #include lines
    path = 'src/' + sys.argv[2]
    seen, keep = set(), []
    for line in open(path).read().split('\n'):
        if re.match(r'/\* ---- \S+ ---- \*/$', line) or (line.startswith('#include') and line in seen):
            continue
        if line.startswith('#include'):
            seen.add(line)
        keep.append(line)
    open(path, 'w').write(re.sub(r'\n{3,}', '\n\n', '\n'.join(keep)).lstrip('\n'))
    sys.exit(0)
out, pieces = sys.argv[1], sys.argv[2:]
ren = open('tools/extab_user_renames.json').read()
for p in pieces:
    if '"src/%s"' % p in ren and p != out:
        sys.exit('%s has extab renames; merge them by hand first' % p)
cfg = open('configure.py').read()
lines = {}
for p in pieces:
    m = re.search(r'^ *Object\(\w+, "%s"(.*?)\),(?: *#.*)?\n' % re.escape(p), cfg, re.M)
    if not m:
        sys.exit('no Object line for ' + p)
    lines[p] = m
if len({m.group(1) for m in lines.values()}) != 1:
    sys.exit('flags differ:\n' + '\n'.join(m.group(0).strip() for m in lines.values()))
sp = open('config/GNLJ82/splits.txt').read()
secs = {}
order = []
for p in pieces:
    m = re.search(r'^%s:\n((?:\t.*\n)+)\n?' % re.escape(p), sp, re.M)
    if not m:
        sys.exit('no splits block for ' + p)
    for name, a, b in re.findall(r'\t(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)', m.group(1)):
        a, b = int(a, 16), int(b, 16)
        if name in secs:
            if secs[name][1] != a:
                sys.exit('%s of %s does not continue at 0x%X (previous end 0x%X)' % (name, p, a, secs[name][1]))
            secs[name][1] = b
        else:
            secs[name] = [a, b]
            order.append(name)
    if p == pieces[0]:
        first = m
    else:
        sp = sp.replace(m.group(0), '')
block = out + ':\n' + ''.join('\t%-11s start:0x%08X end:0x%08X\n' % (n, secs[n][0], secs[n][1]) for n in order) + '\n'
m = re.search(r'^%s:\n((?:\t.*\n)+)\n?' % re.escape(pieces[0]), sp, re.M)
sp = sp.replace(m.group(0), block)
text = ''
for p in pieces:
    s = open('src/' + p).read().strip('\n')
    if 'cplusplus on' in s:
        s += '\n#ifdef __MWERKS__\n#pragma cplusplus reset\n#endif'
    text += '/* ---- %s ---- */\n%s\n\n' % (os.path.basename(p), s)
for p in pieces:
    if p != pieces[0]:
        cfg = cfg.replace(lines[p].group(0), '')
cfg = cfg.replace('"%s"' % pieces[0], '"%s"' % out)
for p in pieces:
    subprocess.run(['git', 'rm', '-q', '--cached', 'src/' + p], check=True)
    os.remove('src/' + p)
open('src/' + out, 'w').write(text)
subprocess.run(['git', 'add', 'src/' + out], check=True)  # rename_fn.py only sees tracked files
open('config/GNLJ82/splits.txt', 'w').write(sp)
open('configure.py', 'w').write(cfg)
print(block)
