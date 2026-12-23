"""Rewrite a .c file that mixes C and C++ as one C++ text, in place.

usage: python3 -I tools/c_to_cpp.py src/game/X.cpp   (after `git mv X.c X.cpp`)

The C parts (the start of the file up to `#pragma cplusplus on`, and what
follows `#pragma cplusplus reset/off`, also across `#pragma push`/`pop`) are
put in `extern "C" { ... }` blocks, so their functions and data keep their
unmangled names; the `cplusplus` pragmas and the C_REGION markers go. Then
rename the unit in configure.py, splits.txt and extab_user_renames.json, copy
the at_label_remap snapshot to the .cpp name, build, and keep it only on
`main.dol: OK`. What breaks and why: docs/thread_tips.md, "C units that hold
C++ become .cpp".
"""
import sys, re
p = sys.argv[1]
lines = open(p).read().split('\n')
out = []
mode = 'C'
opened = False
started = False
incomment = False
stack = []
for ln in lines:
    st = ln.strip()
    if st in ('C_REGION_BEGIN', 'C_REGION_END', '#include "game/types/c_region.h"'):
        continue
    if st == '#pragma push':
        stack.append(mode)
        out.append(ln)
        continue
    if st == '#pragma pop' and stack:
        prev = stack.pop()
        if prev != mode:
            if mode == 'C' and opened:
                out.append('} /* extern "C" */'); opened = False
            out.append(ln)
            if prev == 'C':
                out.append('extern "C" {'); opened = True
            mode = prev
            continue
        out.append(ln)
        continue
    if st == '#pragma cplusplus on':
        if opened:
            out.append('} /* extern "C" */')
            opened = False
        mode = 'CPP'; started = True
        continue
    if st in ('#pragma cplusplus reset', '#pragma cplusplus off'):
        mode = 'C'
        out.append('extern "C" {')
        opened = True
        continue
    if mode == 'C' and not started and not opened:
        if incomment:
            if '*/' in st: incomment = False
        elif st == '' or st.startswith('//'):
            pass
        elif st.startswith('/*'):
            if '*/' not in st: incomment = True
        else:
            out.append('extern "C" {')
            opened = True
    out.append(ln)
if opened:
    while out and out[-1] == '':
        out.pop()
    out.append('} /* extern "C" */')
    out.append('')
# drop empty extern "C" blocks
txt = '\n'.join(out)
txt = re.sub(r'extern "C" \{\n(\s*\n)*\} /\* extern "C" \*/\n', '', txt)
open(p, 'w').write(txt)
