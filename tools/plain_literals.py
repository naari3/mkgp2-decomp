#!/usr/bin/env python3
"""Write float literals plainly: `(1.0f)` -> `1.0f`, `3e+02f` -> `300.0f`.

    python3 -I tools/plain_literals.py FILE...    # rewrites in place

The parentheses and the exponent spelling come from tools that replaced
`lbl_806Dxxxx` pool constants with their values (own_pool.py and older
scripts); nobody writes `step.y = (0.0f);` or `(6.4e+02f)`. Both are pure
spelling, so the object cannot change (lane 2, 12-27: 542 lines in 77 files
of 0x800D0000..0x801D0000, same main.dol). A negative literal keeps its
parentheses after a binary operator (`a - (-1.0f)`); an exponent form is
rewritten only when the decimal spelling is short (integers, values like
0.25 or 0.016666668).
"""
import re,sys
LIT=r'-?(?:[0-9]+\.[0-9]*|\.[0-9]+|[0-9]+)(?:[eE][+-]?[0-9]+)?f'
def fmt(s):
    # 3e+02f -> 300.0f when exact
    m=re.fullmatch(r'(-?)([0-9.]+)[eE]([+-]?[0-9]+)f',s)
    if not m: return s
    v=float(m.group(2))*10**int(m.group(3))
    if v==int(v) and abs(v)<1e7: return '%s%d.0f'%(m.group(1),int(v))
    r=repr(v)
    if 'e' in r: return s
    return m.group(1)+r+'f'
n=0
for f in [a for a in sys.argv[1:] if not a.startswith("-")]:
    t=open(f,encoding='utf-8',errors='surrogateescape').read(); o=t
    def rep(m):
        pre,lit=m.group(1),m.group(2)
        if lit.startswith('-') and not re.search(r'(^|[=(,?:]|return)\s*$',pre): return m.group(0)
        return pre+fmt(lit)
    t=re.sub(r'((?:^|[=,(+*/<>!?:&|-]|return)\s*)\(('+LIT+r')\)',rep,t,flags=re.M)
    t=re.sub(r'(?<![\w.])('+r'-?[0-9]+(?:\.[0-9]*)?[eE][+-]?[0-9]+f'+r')',lambda m:fmt(m.group(1)),t)
    if t!=o:
        n+=1; open(f,'w',encoding='utf-8',errors='surrogateescape').write(t)
print('files',n)
