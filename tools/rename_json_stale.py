#!/usr/bin/env python3
"""Drop keys of tools/extab_user_renames.json that name no symbol in their unit.

Each unit section renames symbols of that unit's raw object (before
postprocess_extab_user.py). After refactors many keys name classes or
functions the source no longer has (old view types, merged headers,
hand-written extab labels); they do nothing but mislead. This compiles each
matching unit to a temp dir, reads its symbol table and lists (or, with
--write, removes) the keys that are absent. Keys starting with "#" are
directives and are kept. Rebuild main.dol from clean afterwards.

Usage (repo root, after configure.py):
  python3 -I tools/rename_json_stale.py <unit-path-regex> [--write]
"""
import json,re,sys,subprocess,tempfile,shlex,os
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
ROOT=Path('.').resolve(); J=ROOT/'tools/extab_user_renames.json'
RE=ROOT/'build/binutils/powerpc-eabi-readelf'
write='--write' in sys.argv; pat=[a for a in sys.argv[1:] if a!='--write'][0]
d=json.loads(J.read_text())
units=[u for u,m in d.items() if isinstance(m,dict) and re.search(pat,u) and Path(u).exists()]
def names(src):
    built='build/GNLJ82/'+str(Path(src).with_suffix('.o'))
    out=subprocess.run(['ninja','-t','commands',built],capture_output=True,text=True).stdout.strip().splitlines()[-1].split(' && ')[0]
    with tempfile.TemporaryDirectory() as td:
        cmd=re.sub(r'(-o\s+)(\S+)',lambda m:m.group(1)+shlex.quote(td),out,count=1).replace(' -MMD','')
        r=subprocess.run(cmd,shell=True,capture_output=True,text=True)
        o=Path(td)/Path(built).name
        if not o.exists(): return None
        s=subprocess.run([str(RE),'-sW',str(o)],capture_output=True,text=True).stdout
    return {l.split()[7] for l in s.splitlines() if len(l.split())>=8 and l.split()[0].rstrip(':').isdigit()}
with ThreadPoolExecutor(8) as ex: res=dict(zip(units,ex.map(names,units)))
text=J.read_text(); total=0
for u in units:
    n=res[u]
    if n is None: print('COMPILE FAIL',u); continue
    stale=[k for k in d[u] if k not in n and not k.startswith('#')]
    if not stale: continue
    total+=len(stale); print(u,len(stale),stale[:6])
    if write:
        a=text.index('"%s": {'%u); b=text.index('\n  }',a); sec=text[a:b]
        for k in stale:
            sec2=re.sub(r'\n\s+"%s": "[^"\n]*",?(?=\n|$)'%re.escape(k),'',sec,count=1)
            assert sec2!=sec,(u,k); sec=sec2
        sec=re.sub(r',(\s*)$',r'\1',sec)
        if sec.rstrip().endswith('{'): pass
        text=text[:a]+sec+text[b:]
print('total',total)
if write: json.loads(text); J.write_text(text)
