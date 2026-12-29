#!/usr/bin/env python3
"""Replace a repeated piece of code by a call, file by file, keeping what
leaves main.dol identical.

A module for one-off scripts, run from the repository root with a built tree:

    import sys; sys.path.insert(0, 'tools/helpers')
    from sweep_inline import *
    # add the inline to its header first, then
    sweep(r"(\\w+)->a \\+= ([^;]+);\\n\\s+if \\(...", r"Float_StepUp(&\\1->a, \\2);",
          '#include "game/FloatStep.h"\\n')

sweep() tries all places of a file at once, then one by one, adds the
include where a call stays, and prints what was kept and refused. A refusal
can be a compile error (a missing include): look before believing it.

fast_sweep() does the same for all files in one build (about 10 s for 40
files): it compares the disassembly of each object with the one from before
and puts back only the files that changed. fast_sites() then goes through the
files that refused, one place per file and round. Use these first.

    fast_sweep([(r"(\\S+) = Angle_Wrap\\(DEG_TO_RAD\\(([^()]+)\\) \\+ \\1\\);",
                 r"Angle_TurnBy(\\1, \\2);")], '#include "game/AngleTurnInline.h"\\n')
"""
import concurrent.futures, glob, re, subprocess, time

SHA1 = 'ea30f3b1'  # the start of main.dol's (config/GNLJ82/build.sha1)


def rd(path):
    return open(path, encoding='utf-8', newline='').read()


def wr(path, text):
    open(path, 'w', encoding='utf-8', newline='').write(text)


def sh(command):
    r = subprocess.run(command, shell=True, capture_output=True)
    return (r.stdout + r.stderr).decode('utf-8', 'replace')


def ok():
    """Build; true when nothing failed to compile and main.dol is identical."""
    out = sh('ninja -k0 2>&1')
    return 'Error:' not in out and sh('sha1sum build/GNLJ82/main.dol').startswith(SHA1)


def addinc(f,line):
    e=rd(f)
    if line in e: return
    b=re.search(r'^[ ]*\}',e,re.M); b=b.start() if b else len(e); j=[m.end() for m in re.finditer(r'^#include "[^\n]*\n',e,re.M) if m.end()<=b] or [e.index('#include')]; j=j[-1]; wr(f,e[:j]+line+e[j:])
def sweep(pat,rep,line,files=None,budget=105):
    """try all sites of a file at once, then one by one"""
    t0=time.time(); P=re.compile(pat); T=F=0
    for f in files or sorted(glob.glob('src/game/**/*.cpp',recursive=True)):
        if re.search('clFlow|card2|flow_course',f): continue
        o0=rd(f)
        if not P.search(o0): continue
        if time.time()-t0>budget: print('LEFT',f); continue
        addinc(f,line); o=rd(f); n=len(P.findall(o))
        wr(f,P.sub(rep,o))
        if ok(): print('all',n,f,flush=True); T+=n; continue
        wr(f,o); hit=0
        if n>1:
            for m in list(P.finditer(o))[::-1]:
                k=rd(f); wr(f,k[:m.start()]+(rep(m) if callable(rep) else m.expand(rep))+k[m.end():]); q=ok(); hit+=q
                if not q: wr(f,k)
        print(hit,'/',n,f,flush=True); T+=hit; F+=n-hit
        if not hit: wr(f,o0)
    print('total',T,'kept',F,'refused',ok())


OBJDUMP = 'build/binutils/powerpc-eabi-objdump'
SKIP = r'card2|flow_course|clFlow\.|clFlowCup|clFlowRound'


def code_of(path):
    """The disassembly of the file's object, compiler labels (@N) made equal."""
    obj = 'build/GNLJ82/' + path[:-4] + '.o'
    out = subprocess.run([OBJDUMP, '-dr', '--no-show-raw-insn', obj],
                         capture_output=True, text=True, check=True).stdout
    return re.sub(r'@\d+', '@', out)


def code_of_all(files):
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        return dict(zip(files, pool.map(code_of, files)))


def users(patterns, skip):
    return [f for f in sorted(glob.glob('src/game/**/*.cpp', recursive=True))
            if not re.search(skip, f) and any(re.search(p, rd(f), re.S) for p in patterns)]


def compile_errors():
    return [l for l in sh('ninja -k0 2>&1').splitlines() if 'rror:' in l]


def fast_sweep(subs, include, skip=SKIP):
    """Rewrite every file, build once, put back the files whose code changed.
    subs is a list of (pattern, replacement). Returns the files that refused."""
    files = users([p for p, _ in subs], skip)
    old = {f: rd(f) for f in files}
    before = code_of_all(files)
    for f in files:
        addinc(f, include)
        for pattern, rep in subs:
            wr(f, re.sub(pattern, rep, rd(f), flags=re.S))
    if compile_errors():
        print('\n'.join(compile_errors()[:5]))
        for f in files:
            wr(f, old[f])
        return files
    after = code_of_all(files)
    refused = [f for f in files if before[f] != after[f]]
    for f in refused:
        wr(f, old[f])
    print('kept', len(files) - len(refused), 'refused', refused, 'main.dol', ok())
    return refused


def fast_sites(pattern, rep, include, skip=SKIP, rounds=40):
    """One place per file and round, all files in the same build."""
    find = re.compile(pattern, re.S)
    files = users([pattern], skip)
    old = {f: rd(f) for f in files}
    before = code_of_all(files)
    for f in files:
        addinc(f, include)
    start = dict.fromkeys(files, 0)
    kept = dict.fromkeys(files, 0)
    refused = {f: [] for f in files}
    for _ in range(rounds):
        tried = {}
        for f in files:
            text = rd(f)
            m = find.search(text, start[f])
            if m:
                tried[f] = (text, m)
                wr(f, text[:m.start()] + m.expand(rep) + text[m.end():])
        if not tried:
            break
        if compile_errors():
            print('\n'.join(compile_errors()[:5]))
            for f in files:
                wr(f, old[f])
            return
        after = code_of_all(list(tried))
        for f, (text, m) in tried.items():
            if after[f] == before[f]:
                kept[f] += 1
                start[f] = m.start() + 1
            else:
                wr(f, text)
                start[f] = m.end()
                refused[f].append(text.count('\n', 0, m.start()) + 1)
    for f in files:
        if not kept[f]:
            wr(f, old[f])
        print(kept[f], 'kept', f, 'refused at', refused[f])
    print('main.dol', ok())
