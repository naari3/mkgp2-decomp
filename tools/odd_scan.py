#!/usr/bin/env python3
"""odd_scan.py [DIR...]: list source tricks that are rarely what the original
programmer wrote, split by whether a fakematch mark covers them.

A hit counts as marked when a `fakematch` comment appears from 12 lines
before it to 4 lines after it. Patterns:
  loop1     for-loop that runs once (`i < 1`, `i <= 0`)
  dowhile0  do { ... } while (0)
  voidcast  `(void)expr` statement
  selfasg   `x = x;`
  plus0     `+ 0` / `- 0` / `| 0` / `^ 0` with a decimal zero
  volatile  `volatile` outside hardware/register declarations
  register  `register` storage class
  ptrint    pointer round trips through an integer, e.g. `(size_t)&`, `(uintptr_t)`
  pragma    per-function optimizer pragmas (`opt_*`, scheduling, peephole, ...)
  intrin    PowerPC intrinsics where plain C would do
Usage: python3 tools/odd_scan.py src/game [--list KIND]
"""
import re, sys, os, collections
PAT = {
    'loop1': re.compile(r'for\s*\([^;]*;\s*\w+\s*(<\s*1|<=\s*0)\s*;'),
    'dowhile0': re.compile(r'while\s*\(\s*0\s*\)\s*;'),
    'voidcast': re.compile(r'^\s*\(void\)\s*[\w(*&]'),
    'selfasg': re.compile(r'(?<![\w.>])(\w+(?:(?:\.|->)\w+)*)\s*=\s*\1\s*;'),
    'plus0': re.compile(r'[+\-|^]\s*0(?![xX\d.fF])\b'),
    'volatile': re.compile(r'\bvolatile\b'),
    'register': re.compile(r'\bregister\b'),
    'ptrint': re.compile(r'\((?:size_t|uintptr_t|unsigned long|u32|unsigned int)\)\s*\(?\s*&'),
    'pragma': re.compile(r'#\s*pragma\s+(opt_\w+|scheduling|peephole|optimization_level|global_optimizer|inline_max_size|auto_inline|optimize_for_size)\b'),
    'intrin': re.compile(r'__rlwimi|__rlwinm|__lhbrx|__stwbrx|__cntlzw'),
}
SKIP_VOL = re.compile(r'GXFIFO|WGPIPE|0xCC00|0xCC01|__asm|OSInterrupt|hw_|HW_|DSP|AI_|PI_|EXI|SI_|VI_|DI_|MI_|wgpipe', re.I)
def scan(paths):
    hits = []
    for root in paths:
        for dp, _, fs in os.walk(root):
            for f in fs:
                if not f.endswith(('.c', '.cpp', '.h', '.hpp', '.inc')): continue
                p = os.path.join(dp, f)
                try: lines = open(p, encoding='utf-8', errors='replace').read().split('\n')
                except OSError: continue
                incomment = False
                for i, l in enumerate(lines):
                    code = l
                    if incomment:
                        if '*/' in code: code = code.split('*/', 1)[1]; incomment = False
                        else: continue
                    code = re.sub(r'/\*.*?\*/', '', code)
                    if '/*' in code: code = code.split('/*')[0]; incomment = True
                    code = code.split('//')[0]
                    for k, rx in PAT.items():
                        if not rx.search(code): continue
                        if k == 'volatile' and SKIP_VOL.search(code): continue
                        if k == 'plus0' and re.search(r'[\[{,=(]\s*-\s*0\b|\b0\s*[,}]|case|#', code): continue
                        marked = any('fakematch' in lines[j] for j in range(max(0, i - 12), min(len(lines), i + 5)))
                        hits.append((k, marked, p, i + 1, l.strip()))
    return hits
if __name__ == '__main__':
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    want = sys.argv[sys.argv.index('--list') + 1] if '--list' in sys.argv else None
    if want: args = [a for a in args if a != want]
    hits = scan(args or ['src/game'])
    if want:
        for k, m, p, n, l in hits:
            if k == want: print(('M ' if m else '- ') + f'{p}:{n}: {l}')
    else:
        c = collections.Counter((k, m) for k, m, *_ in hits)
        print('%-9s %8s %8s' % ('kind', 'marked', 'unmarked'))
        for k in PAT: print('%-9s %8d %8d' % (k, c[(k, True)], c[(k, False)]))
