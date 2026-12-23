#!/usr/bin/env python3
"""repeat_decls.py FILE...: drop later file-scope prototypes of a function already
declared earlier in the file with the same return and parameter types
(names, `void` and `extern`/`extern "C"` ignored), and repeated identical
`extern` data declarations. Skips #if blocks and
lines inside braces other than extern "C" { }.

For merged units, whose pieces each declared what they called (the
header-based tools/dup_decls.py does not see these). MWCC takes the
linkage of a redeclaration that clang refuses, so build, check the sha
and run tools/host_check.py after it. Empty `extern "C" { }` blocks it
leaves are removed.

Not everything is free: in Terrain.c the second `extern const float
lbl_806D2388;` (and its neighbours) cannot go, the code changes without
it (12-23). Check the sha after every run."""
import re,sys
KW={'const','unsigned','signed','int','char','short','long','float','double','void','struct','volatile','bool'}
def norm_param(p):
    p=p.strip()
    if p in ('','void'): return ''
    if p=='...': return '...'
    p=re.sub(r'\s+',' ',p)
    # array / function pointer: leave as is minus a name before [ or in (*name)
    p=re.sub(r'\(\s*\*\s*\w+\s*\)','(*)',p)
    p=re.sub(r'\b(\w+)\s*(\[)',lambda m: m.group(2) if m.group(1) not in KW else m.group(0),p)
    toks=re.findall(r'\w+|[^\w\s]',p)
    if len(toks)>1 and re.match(r'\w+$',toks[-1]) and toks[-1] not in KW and (toks[-2] in '*&' or re.match(r'\w+$',toks[-2])):
        toks=toks[:-1]
    return ' '.join(toks)
def sig(line):
    m=re.match(r'^(?:extern\s*(?:"C"\s*)?)?(.*?)\b(\w+)\s*\((.*)\)\s*;\s*$',line)
    if not m: return None
    ret=re.sub(r'\s+',' ',m.group(1).strip()).replace(' *','*').replace('* ','*')
    params=[]; depth=0; cur=''
    for ch in m.group(3):
        if ch=='(' : depth+=1
        if ch==')' : depth-=1
        if ch==',' and depth==0: params.append(cur); cur=''
        else: cur+=ch
    params.append(cur)
    ps=tuple(norm_param(p).replace(' *','*').replace('* ','*') for p in params)
    if ps==('',): ps=()
    return m.group(2),(ret,ps)
def run(p):
    lines = open(p).read().split('\n')
    seen = {}
    out = []
    depth = brace = n = 0
    in_c = False
    for l in lines:
        s = l.strip()
        if re.match(r'#\s*if', s):
            depth += 1
        elif re.match(r'#\s*endif', s):
            depth -= 1
        top = brace == 0 or (brace == 1 and in_c)
        if (depth == 0 and top and l and not l[0].isspace()
                and (l.endswith(');') or l.startswith('extern')) and '=' not in l
                and not l.startswith(('return', '#', 'typedef', 'static', 'inline'))):
            r = sig(l)
            if not r and re.match(r'^extern\s+(?:"C"\s+)?[^(){}=]*;\s*$', l):
                r = ('data:' + re.sub(r'\s+', ' ', re.sub(r'^extern\s+(?:"C"\s+)?', '', l)).strip(), ())
            if r:
                name, sg = r
                if seen.get(name) == sg:
                    n += 1
                    continue
                seen.setdefault(name, sg)
        out.append(l)
        if re.match(r'extern\s+"C"\s*\{\s*$', l):
            in_c = True
            brace += 1
            continue
        brace += l.count('{') - l.count('}')
        if brace == 0:
            in_c = False
    text = '\n'.join(out)
    text = re.sub(r'\nextern "C" \{\n\}\n', '\n', text)
    text = re.sub(r'\n{4,}', '\n\n\n', text)
    open(p, 'w').write(text)
    print(p, n, 'removed')


if __name__ == '__main__':
    for path in sys.argv[1:]:
        run(path)
