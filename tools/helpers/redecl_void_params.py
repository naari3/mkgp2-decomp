"""List local redeclarations whose parameter is void * while the function's
own definition (in src/game) takes a pointer to a named type.

    python3 -I tools/helpers/redecl_void_params.py [TOP_N] [ROWS.tsv]

Prints the count and the files with the most such parameters; ROWS.tsv gets
one row per parameter: file, line, function, parameter index, the defined
type, the defining file. Retyping a redeclaration usually needs the callers'
locals typed too (MWCC refuses void * to T * in C++ units)."""
import re, os, glob, collections, sys
SIG = re.compile(r'^(?:extern\s+(?:"C"\s+)?|static\s+|inline\s+)*([A-Za-z_][\w\s\*:<>]*?)\b(\w+)\s*\(([^()]*)\)\s*(?:const\s*)?([;{])', re.M)
def strip(s):
    s = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), s, flags=re.S)
    return re.sub(r'//[^\n]*', '', s)
def params(p):
    p = p.strip()
    if p in ('', 'void'): return []
    return [x.strip() for x in p.split(',')]
def ptype(x):
    x = re.sub(r'\b(const|struct|class|volatile)\b', '', x)
    m = re.match(r'\s*([A-Za-z_]\w*)\s*(\*+)\s*\w*\s*$', x)
    return (m.group(1), len(m.group(2))) if m else None
defs = {}
files = glob.glob('src/game/**/*.c', recursive=True) + glob.glob('src/game/**/*.cpp', recursive=True)
hdrs = glob.glob('include/game/**/*.h', recursive=True) + glob.glob('src/game/**/*.h', recursive=True)
texts = {f: strip(open(f, encoding='latin-1').read()) for f in files + hdrs}
for f in files:
    for m in SIG.finditer(texts[f]):
        if m.group(4) == '{' and 'static' not in m.group(0).split(m.group(2))[0]:
            defs.setdefault(m.group(2), (f, params(m.group(3))))
out = collections.Counter(); rows = []
for f in files + hdrs:
    for m in SIG.finditer(texts[f]):
        if m.group(4) != ';': continue
        name = m.group(2)
        if name not in defs or defs[name][0] == f: continue
        dp = defs[name][1]; rp = params(m.group(3))
        if len(dp) != len(rp): continue
        for i, (a, b) in enumerate(zip(rp, dp)):
            ta, tb = ptype(a), ptype(b)
            if ta and tb and ta == ('void', 1) and tb[0] not in ('void', 'char', 'u8', 's8', 'int', 'float', 'f32', 'u32', 's32', 'u16', 's16', 'short', 'long', 'double', 'unsigned', 'signed') and tb[1] == 1:
                line = texts[f].count('\n', 0, m.start()) + 1
                rows.append((f, line, name, i, tb[0], defs[name][0])); out[f] += 1
print('redeclared void * params whose definition has a named type:', len(rows))
for f, c in out.most_common(int(sys.argv[1]) if len(sys.argv) > 1 else 30): print(c, f)
open(sys.argv[2] if len(sys.argv) > 2 else '/dev/null', 'w').write('\n'.join('\t'.join(map(str, r)) for r in rows))
