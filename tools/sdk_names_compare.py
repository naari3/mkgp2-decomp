#!/usr/bin/env python3
"""Compares the placeholder argument names of the SDK and middleware sources
(tools/name_census.py's reason `lib`) with the same functions in public
decompilations, and writes the names they agree on to
tools/sdk_names_checked.txt, which name_census.py then counts as `sdk`.

Only names are compared: no code is taken from the references. Clone them
first, anywhere, and pass name=path pairs:

    git clone --depth 1 https://github.com/doldecomp/dolsdk2004.git /tmp/ref/dolsdk2004
    git clone --depth 1 https://github.com/doldecomp/melee.git /tmp/ref/melee
    python3 tools/sdk_names_compare.py dolsdk2004=/tmp/ref/dolsdk2004 melee=/tmp/ref/melee
    python3 tools/sdk_names_compare.py --show diff dolsdk2004=... melee=...

A reference counts only where it defines or declares the function (in a .h)
with the same number of arguments; call sites, literals and the references'
own placeholders (arg0, unk..., r3) are skipped. `diff` lines are names our
source gives differently: rename them by hand after reading both (a name of
the C standard, or an asm function's register name, stays).
"""
import re, os, sys, subprocess, collections, argparse
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ap=argparse.ArgumentParser(); ap.add_argument('--show'); ap.add_argument('--no-write',action='store_true'); ap.add_argument('refs',nargs='+')
args=ap.parse_args()
REFS=dict(r.split('=',1) for r in args.refs)
STRIP=re.compile(r'/\*.*?\*/|//[^\n]*',re.S)
DEF=re.compile(r'(?:^|\n)[^\n#;{}]*?\b([A-Za-z_]\w*)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*(\{|;)')
def pnames(plist):
    out=[]
    plist=plist.strip()
    if plist in ('','void'): return []
    for piece in plist.split(','):
        piece=re.sub(r'\[[^\]]*\]','',piece).strip()
        m=re.search(r'\(\s*\*\s*(\w+)\s*\)',piece)
        if m: out.append(m.group(1)); continue
        if len(re.findall(r'\w+',piece))<2 or piece=='...' or re.search(r'->|[.&+\-]|^\d|\(',piece): out.append(None); continue
        m=re.search(r'(\w+)\s*$',piece)
        out.append(m.group(1) if m else None)
    return out
def index(root):
    idx=collections.defaultdict(list)
    for dp,dn,fn in os.walk(root):
        if '/.git' in dp: continue
        for f in fn:
            if not f.endswith(('.c','.h','.cpp','.hpp')): continue
            p=os.path.join(dp,f)
            try: s=STRIP.sub('',open(p,errors='replace').read())
            except: continue
            for m in DEF.finditer(s):
                name=m.group(1)
                if name in ('if','for','while','switch','return','sizeof'): continue
                idx[name].append((os.path.relpath(p,root),pnames(m.group(2)),m.group(3)=='{'))
    return idx
idxs={k:index(v) for k,v in REFS.items()}
lines=[l for why in ('lib','sdk') for l in subprocess.run(['python3','-I',ROOT+'/tools/name_census.py','--list',why],cwd=ROOT,capture_output=True,text=True).stdout.splitlines()]
res=collections.Counter(); rows=[]
for ln in lines:
    parts=ln.split(' ',2)
    if len(parts)<3 or not parts[0].startswith('param'): continue
    kind,loc=parts[0],parts[1]; rest=parts[2]
    m=re.match(r'([A-Za-z_][\w:~]*)\((.*)\) (\S+)$',rest)
    if not m: res['unparsed']+=1; continue
    fn,pl,name=m.groups(); fn=fn.split('::')[-1]
    ours=pnames(pl)
    if name not in ours: res['unparsed']+=1; continue
    pos=ours.index(name)
    found=None
    for k,idx in idxs.items():
        for path,ref,isdef in sorted(idx.get(fn,[]),key=lambda t:not t[2]):
            if not (isdef or path.endswith('.h')): continue
            if len(ref)==len(ours) and ref[pos] and not re.match(r'^(arg\d+|unk\w*|_?[a-z]\d|HSD_\w+|r\d+|[A-Za-z]\w*_[0-9A-F]{6,})$',ref[pos]):
                found=(k,path,ref[pos]); break
        if found: break
    if not found: res['noref']+=1; rows.append(('noref',loc,fn,name,'')); continue
    st='same' if found[2]==name else 'diff'
    res[st]+=1; rows.append((st,loc,fn,name,found[2]+' '+found[0]+':'+found[1]))
# members named like offsets (x40C, be1, _1C): kept when a reference declares
# a member of the same name
texts={}
for k,root in REFS.items():
    for dp,dn,fn in os.walk(root):
        if '/.git' in dp: continue
        for f in fn:
            if f.endswith(('.c','.h','.cpp','.hpp')):
                p=os.path.join(dp,f)
                try: texts[(k,os.path.relpath(p,root))]=open(p,errors='replace').read()
                except OSError: pass
for ln in lines:
    parts=ln.split(' ')
    if len(parts)!=3 or parts[0]!='offset_member': continue
    loc,name=parts[1],parts[2]
    hit=next((kp for kp,t in texts.items() if re.search(r'^\s*[\w ]+\s+'+re.escape(name)+r'\s*;',t,re.M)),None)
    if hit: res['same']+=1; rows.append(('same',loc,'-',name,name+' '+hit[0]+':'+hit[1]))
    else: res['noref']+=1; rows.append(('noref',loc,'-',name,''))
print(dict(res))
for r in rows:
    if r[0]==(args.show or 'diff'): print(*r)
if not args.no_write:
    with open(os.path.join(ROOT,'tools','sdk_names_checked.txt'),'w') as f:
        f.write('# path:line function argument  reference (written by tools/sdk_names_compare.py)\n')
        for r in sorted(set(r for r in rows if r[0]=='same')):
            f.write('%s %s %s %s\n'%(r[1].split(':')[0],r[2],r[3],r[4].split(' ',1)[1]))
