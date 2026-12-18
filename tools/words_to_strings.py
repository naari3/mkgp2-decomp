#!/usr/bin/env python3
"""Rewrite string data stored as word or byte arrays as string literals.

    python3 -I tools/words_to_strings.py FILE...

Handles `const unsigned int NAME[N] = { TEXT_WORD(...), 0x0, ... };` and
`const unsigned char NAME[N] = { 0x82, 0x4F, ... };` (optionally static or
extern) when the bytes are one NUL-terminated string padded with zeros.
Shift-JIS text is written as UTF-8 (sjiswrap converts it back), but only when
the cp932 round trip gives the same bytes; anything else is left as it is.
Build and check the DOL afterwards: a char array can change alignment.
"""
import re
import sys

def tw(args):
    out=[]
    for a in re.findall(r"'(?:\\.|[^'])'|0x[0-9A-Fa-f]+|\d+",args):
        if a.startswith("'"):
            c=a[1:-1]; c={'\\\\':'\\',"\\'":"'",'\\0':'\0','\\n':'\n','\\t':'\t','\\"':'"'}.get(c,c)
            out.append(ord(c))
        else: out.append(int(a,0))
    assert len(out)==4,args
    return out
def conv(m):
    pre,name,n,body=m.group(1),m.group(2),int(m.group(3),0),m.group(4)
    bs=[]
    for item in re.findall(r"TEXT_WORD\(((?:'(?:\\.|[^'])'|[^)'])*)\)|(0x[0-9A-Fa-f]+|\b0\b)",body):
        if item[0]: bs+=tw(item[0])
        else: bs+=list(int(item[1],16 if item[1].startswith('0x') else 10).to_bytes(4,'big'))
    if len(bs)!=n*4: return m.group(0)
    txt=bytes(bs).rstrip(b'\0')
    if b'\0' in txt or len(txt)==len(bs): return m.group(0)
    try: dec=txt.decode('shift_jis')
    except: return m.group(0)
    if any(ord(c)<0x20 and c not in '\n\t' for c in dec): return m.group(0)
    lit=''
    utf=None
    try:
        if dec.encode('cp932')==txt and not all(b<0x80 for b in txt): utf=dec
    except Exception: pass
    if utf is not None:
        lit=utf.replace('\\','\\\\').replace('"','\\"')
        return '%sconst char %s[%d] = "%s";'%(pre,name,n*4,lit)
    for b in txt:
        ch=chr(b)
        if b<0x80 and ch.isprintable() and ch not in '"\\': lit+=ch
        elif ch=='"': lit+='\\"'
        elif ch=='\\': lit+='\\\\'
        elif ch=='\n': lit+='\\n'
        else: lit+='\\x%02X'%b
    # avoid hex escape swallowing following hex digits
    lit=re.sub(r'(\\x[0-9A-F]{2})(?=[0-9A-Fa-f])',r'\1""',lit)
    cm='' if all(b<0x80 for b in txt) else '/* %s */\n'%dec.replace('*/','* /')
    return '%s%sconst char %s[%d] = "%s";'%(cm,pre,name,n*4,lit)
WORD_PAT=re.compile(r'^((?:static |extern (?:"C" )?)?)const (?:unsigned )?int (\w+)\[(0x[0-9A-Fa-f]+|\d+)\] = \{(.*?)\};',re.M)

BYTE_PAT=re.compile(r'^((?:static |extern (?:"C" )?)?)const unsigned char (\w+)\[(\d+)\] = \{ ?((?:0x[0-9A-Fa-f]{2}, ?)*0x[0-9A-Fa-f]{2},? ?)\};',re.M)
def conv_bytes(m):
    pre,name,n,body=m.groups()
    b=bytes(int(x,16) for x in re.findall(r'0x([0-9A-Fa-f]{2})',body))
    if len(b)!=int(n): return m.group(0)
    t=b.rstrip(b'\0')
    if len(t)==len(b) or b'\0' in t or not t: return m.group(0)
    try: d=t.decode('cp932')
    except Exception: return m.group(0)
    if d.encode('cp932')!=t or any(ord(c)<0x20 for c in d): return m.group(0)
    d=d.replace('\\','\\\\').replace('"','\\"')
    return '%sconst char %s[%s] = "%s";'%(pre,name,n,d)

def main():
    for p in sys.argv[1:]:
        s = open(p, encoding="utf-8").read()
        s2 = BYTE_PAT.sub(conv_bytes, WORD_PAT.sub(conv, s))
        if s2 != s:
            open(p, "w", encoding="utf-8").write(s2)
            print(p)


if __name__ == "__main__":
    main()
