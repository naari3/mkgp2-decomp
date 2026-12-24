"""List functions that different files declare with different types.

    python3 -I tools/helpers/decl_variants.py [--game] [-v] [TOP_N]

Reads every prototype (a declaration ending in `;`) under src/game and
include/game, normalises the return and parameter types (drops names,
const, struct; Vec3f counts as Vec3) and prints, per function name with
more than one form: the number of forms, the number of declarations, the
name. -v lists each form with its files. --game leaves out the SDK and
C library names (PS*, GX*, OS*, DC*, VI*, PAD*, HSD_*, mem*, str*, ...).
Parameter names are stripped by pattern, so an unnamed `float [4][4]` and a
named `float m[4][4]` come out the same, but a few odd spellings still count
as a form of their own; read -v before acting."""
import re,glob,collections,sys
SIG=re.compile(r'^(?:extern\s+(?:"C"\s+)?|static\s+|inline\s+)*([A-Za-z_][\w\s\*]*?[\s\*])(\w+)\s*\(([^()]*)\)\s*;',re.M)
def strip(s):
    s=re.sub(r'/\*.*?\*/',' ',s,flags=re.S); return re.sub(r'//[^\n]*','',s)
def norm_t(t):
    t=re.sub(r'\b(struct|class|extern|const|volatile)\b','',t)
    t=re.sub(r'\s+',' ',t).strip(); t=t.replace(' *','*').replace('* ','*')
    t=re.sub(r'\bVec3f?\b','Vec',t)
    return t
def ptype(p):
    p=p.strip()
    if p in('','void'):return ''
    out=[]
    for x in p.split(','):
        x=x.strip()
        x=re.sub(r'\b(?!(?:int|char|float|double|short|long|void|unsigned|signed)\b)[A-Za-z_]\w*\s*(\[)', r'\1', x) if re.search(r'\w\s+\**\s*\w+\s*\[',x) else x
        x=re.sub(r'\(\*\s*\w+\s*\)', '(*)', x)
        x=re.sub(r'\b\w+\s*$', '', x) if re.search(r'[\w\*]\s+\**\w+\s*$',x) and not re.fullmatch(r'(unsigned|signed)?\s*\w+',x) else x
        out.append(norm_t(x))
    return ','.join(out)
files=glob.glob('src/game/**/*.c*',recursive=True)+glob.glob('include/game/**/*.h',recursive=True)+glob.glob('src/game/**/*.h',recursive=True)+glob.glob('src/game/**/*.inc',recursive=True)
d=collections.defaultdict(lambda: collections.defaultdict(set))
kw={'return','else','if','while','for','switch','case','goto','sizeof','typedef','new','delete','operator'}
for f in files:
    s=strip(open(f,encoding='latin-1').read())
    for m in SIG.finditer(s):
        rt,name,ps=m.groups()
        if any(k in rt.split() for k in kw) or name in kw: continue
        if '::' in name: continue
        sig=norm_t(rt)+'('+ptype(ps)+')'
        d[name][sig].add(f)
SDK=re.compile(r'^(PS|GX|OS|DC|VI|PAD|AR|AI|DVD|CARD|EXI|SI|HSD_|mem|str|sprintf|printf|abs|sqrt|sin|cos|tan|atan|fabs|floor|ceil|pow|__)')
rows=[(len(v),sum(len(x) for x in v.values()),n) for n,v in d.items() if len(v)>1 and not ('--game' in sys.argv and SDK.match(n))]
rows.sort(reverse=True)
print('names with differing declarations:',len(rows))
for nv,nf,n in rows[:([int(a) for a in sys.argv[1:] if a.isdigit()] or [40])[0]]:
    print(nv,nf,n)
    if '-v' in sys.argv:
        for sig,fs in d[n].items(): print('   ',sig,len(fs),sorted(fs)[:3])
