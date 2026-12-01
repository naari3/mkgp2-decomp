import re,sys,json
def chunks(src):
    lines=src.split('\n')
    out=[];cur=[];depth=0;in_c=False
    i=0
    for ln in lines:
        cur.append(ln)
        s=ln
        # strip strings/chars/comments for brace count
        j=0;t=''
        while j<len(s):
            if in_c:
                k=s.find('*/',j)
                if k<0: j=len(s); break
                in_c=False; j=k+2; continue
            c=s[j]
            if s.startswith('//',j): break
            if s.startswith('/*',j): in_c=True; j+=2; continue
            if c in '"\'':
                q=c; j+=1
                while j<len(s) and s[j]!=q:
                    if s[j]=='\\': j+=1
                    j+=1
                j+=1; continue
            t+=c; j+=1
        if ln.startswith('#') and depth==0 and not in_c:
            out.append('\n'.join(cur)); cur=[]; continue
        depth+=t.count('{')-t.count('}')
        if depth==0 and not in_c:
            st=t.strip()
            if st.endswith('}') or st.endswith('};') or st.endswith(';') or st=='' :
                out.append('\n'.join(cur)); cur=[]
    if cur: out.append('\n'.join(cur))
    return out
FUNC=re.compile(r'^(?!\s*(struct|class|union|enum|typedef|namespace|extern\s+"C"\s*\{|template))[^=;{}]*\([^;{}]*\)\s*(const)?\s*(:[^{;]*)?\{',re.S)
def is_func(ch):
    body='\n'.join(l for l in ch.split('\n') if not l.strip().startswith('//'))
    body=re.sub(r'/\*.*?\*/','',body,flags=re.S).strip()
    if not body or body.startswith('#'): return False
    if 'inline' in body.split('{')[0].split('(')[0]: return False
    return bool(FUNC.match(body))
if __name__=='__main__':
    src=open(sys.argv[1]).read()
    cs=chunks(src)
    for k,c in enumerate(cs):
        if is_func(c):
            first=[l for l in c.split('\n') if l.strip() and not l.strip().startswith(('/*','*','//'))][0]
            print(k, first[:100])
