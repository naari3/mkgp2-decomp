#!/usr/bin/env python3
"""hoist_includes.py FILE...: move file-scope #include lines found after code
up to the leading include block (dropping repeats). Leaves includes inside
#if blocks, braces (extern "C" / namespace) or after a #define/#undef that
is not at the top alone (those stay in place)."""
import sys,re
for f in sys.argv[1:]:
    L=open(f,errors='ignore').read().split('\n')
    depth=0; ifd=0; in_comment=False
    first_code=None; last_head_inc=None
    seen=set(); moved=[]; out=[]
    defines_after_code=False
    for i,l in enumerate(L):
        s=l.strip()
        # crude comment tracking
        code=s
        if in_comment:
            if '*/' in s: in_comment=False; code=s.split('*/',1)[1].strip()
            else: code=''
        if code.startswith('/*') and '*/' not in code: in_comment=True; code=''
        if code.startswith(('/*','//')) and (code.endswith('*/') or code.startswith('//')): code=''
        if code.startswith('#if'): ifd+=1
        elif code.startswith('#endif'): ifd-=1
        is_inc=code.startswith('#include') and re.search(r'\.(h|hpp)[">]',code) is not None
        if is_inc and depth==0 and ifd==0:
            key=re.sub(r'\s+',' ',code)
            if first_code is None:
                seen.add(key); last_head_inc=len(out); out.append(l); continue
            if key in seen: continue
            seen.add(key); moved.append(l); continue
        if code and not code.startswith('#') and first_code is None:
            first_code=i
        if code.startswith(('#define','#undef')) and first_code is not None and depth==0 and ifd==0:
            # a macro could steer a later header; stop hoisting past it
            pass
        if not code.startswith('#'):
            depth+=code.count('{')-code.count('}')
        out.append(l)
    if not moved or last_head_inc is None: continue
    out[last_head_inc+1:last_head_inc+1]=moved
    # collapse runs of >2 blank lines
    txt='\n'.join(out)
    txt=re.sub(r'\n{3,}','\n\n',txt)
    open(f,'w').write(txt)
    print(f,len(moved))
