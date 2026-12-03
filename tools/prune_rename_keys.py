#!/usr/bin/env python3
"""Drop the keys of tools/extab_user_renames.json that name no symbol any more.

A TU's block maps symbol names of its raw object (before postprocess) to the
target's names. When a view class gets its real name, or a hand-written
extab_* helper goes away, its keys stay behind and only mislead readers.
This compiles each TU raw (as tools/at_label_remap.py does), reads its symbol
table and lists every key that is not in it. `@N` keys (renumbered by
at_label_remap.py) and `#directive` keys are left alone.

    python3 tools/prune_rename_keys.py src/game/Foo.cpp ...          # list
    python3 tools/prune_rename_keys.py --write src/game/Foo.cpp ...  # drop

The json is edited as text (never json.dump). Rebuild the TUs afterwards and
check that their objects did not change (cmp against a copy).
"""
import sys,re,json,tempfile,subprocess
sys.path.insert(0, str(__import__('pathlib').Path(__file__).resolve().parent))
import at_label_remap as A
write='--write' in sys.argv
srcs=[a for a in sys.argv[1:] if not a.startswith('--')]
J='tools/extab_user_renames.json'
text=open(J).read()
data=json.loads(text)
total=0
for src in srcs:
    key=A.tu_key(src)
    if key not in data: continue
    with tempfile.TemporaryDirectory() as d:
        obj=A.compile_raw(src,d)
        out=subprocess.run(['build/binutils/powerpc-eabi-nm',str(obj)],capture_output=True,text=True).stdout
    syms={l.split()[-1] for l in out.splitlines() if l.strip()}
    stale=[k for k in data[key] if not k.startswith(('@','#')) and k not in syms and '$' not in k]
    if not stale: continue
    total+=len(stale); print(src,len(stale),stale[:6])
    if write:
        # remove lines inside this unit block textually
        a=text.index('  "%s": {\n'%key); b=text.index('\n  }',a)
        block=text[a:b]
        lines=block.split('\n'); keep=[]
        for l in lines:
            m=re.match(r'\s+"((?:[^"\\]|\\.)*)": ',l)
            if m and json.loads('"%s"'%m.group(1)) in stale: continue
            keep.append(l)
        # fix trailing comma of last entry
        if keep[-1].endswith(','): keep[-1]=keep[-1][:-1]
        text=text[:a]+'\n'.join(keep)+text[b:]
if write:
    json.loads(text); open(J,'w').write(text)
print('total',total)
