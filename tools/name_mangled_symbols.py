#!/usr/bin/env python3
"""Give vtable / RTTI symbols their real mangled names.

usage: python3 -I tools/name_mangled_symbols.py <unit.ext> [...]   (names under src/game/)

For every "__vt__..." / "__RTTI__..." entry of the unit in
tools/extab_user_renames.json that maps one-to-one onto an address-named
symbol, the symbol is renamed to the mangled name in symbols.txt and the
name tables, and the rename entry is dropped. Weak copies that several
units emit (one mangled name, several symbols) are left alone. Prints what
still mentions the old name. Needs a clean build afterwards.
"""
import json,re,sys,subprocess
units=sys.argv[1:]
p='tools/extab_user_renames.json'; s=open(p).read(); d=json.loads(s)
pairs=[]
for u in units:
    for k,v in d['src/game/'+u].items():
        if (k.startswith('__vt__') or k.startswith('__RTTI__')) and ':' not in v and re.search(r'80[0-9A-Fa-f]{6}$',v):
            n=sum(1 for m in d.values() if isinstance(m,dict) for kk,vv in m.items() if vv.split(':')[-1]==v or kk==k)
            if n==1: pairs.append((k,v))
for k,v in pairs:
    line='    "%s": "%s",\n'%(k,v)
    if s.count(line)!=1:
        line=',\n    "%s": "%s"\n'%(k,v); assert s.count(line)==1,k; s=s.replace(line,'\n')
    else: s=s.replace(line,'')
json.loads(s); open(p,'w').write(s)
files=['config/GNLJ82/symbols.txt','tools/data_names_manual.tsv','tools/data_names_map.tsv','tools/extab_order.json','tools/data_order.json','docs/notes/rtti_classes.tsv']
for f in files:
    t=open(f).read()
    for k,v in pairs:
        if f.endswith('.tsv') and v.startswith('lbl_'): continue
        t=re.sub(r'(?<![\w@])'+re.escape(v)+r'(?!\w)',lambda _:k,t)
    open(f,'w').write(t)
for k,v in pairs:
    r=subprocess.run(['grep','-rlw',v,'src','include','tools','config'],capture_output=True,text=True).stdout.split()
    print(k,v,r)
