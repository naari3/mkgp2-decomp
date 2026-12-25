#!/usr/bin/env python3
"""Hill climb over ways to write one function, scored against its object.

Used from a small script that names the choices and prints the source:

    exec(open('tools/helpers/formclimb.py').read())
    DIM = {'lk': ['ref', 'cptr'], 'dot': ['three', 'one'], ...}
    def gen(cfg): ...return the whole source text for these choices
    climb('src/game/X.cpp', gen, DIM, 'Function_Symbol', [start_cfg], secs=70)

The tree's build object is the target, so start from a tree that matches.
From a start it tries every single change in parallel, takes the best, walks
sideways on ties and restarts at random. Prints each improvement; 0 means the
function has every instruction of the target (relocation names are not
compared: build the unit and main.dol afterwards). When the build renames the
function after compiling (tools/extab_user_renames.json), pass the compiler's
name as rawfn. See docs/thread_tips.md,
"Write the surroundings as functions first"."""
import difflib, glob, os, random, re, shutil, subprocess, threading, time
from concurrent.futures import ThreadPoolExecutor

ROOT = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()


def climb(src, gen, dim, fn, starts, secs=70, seed=1, workers=3, tmp='/tmp/formclimb', rawfn=None):
    unit, ext = src[4:].rsplit('.', 1)
    cmd = subprocess.run(['ninja', '-t', 'commands', 'build/GNLJ82/src/%s.o' % unit], cwd=ROOT,
                         capture_output=True, text=True).stdout.strip().split('\n')[-1].split(' && ')[0]

    def dis(obj, fn=fn):
        t = subprocess.run([ROOT + '/build/binutils/powerpc-eabi-objdump', '-d', '--no-show-raw-insn',
                            '--disassemble=' + fn, obj], capture_output=True, text=True).stdout
        m = (re.match(r'\s*[0-9a-f]+:\s+(.*)', l) for l in t.split('\n'))
        return [re.sub(r'\b[0-9a-f]+ <[^>]*>', 'L', x[1].strip()) for x in m if x]

    def build(text, i):
        d = '%s/%s_%d' % (tmp, unit.replace('/', '_'), i)
        os.makedirs(d, exist_ok=True)
        for o in glob.glob(d + '/*.o'):
            os.remove(o)
        q = d + '/v.' + ext
        open(q, 'w', errors='surrogateescape').write(text)
        c = re.sub(r' -o build/GNLJ82/src/\S*', ' -o ' + d, cmd)
        c = re.sub(r' -c src/\S+', ' -i ' + os.path.dirname(src) + ' -c ' + q, c).replace(' -MMD', '')
        p = subprocess.run(['bash', '-c', c], capture_output=True, text=True, cwd=ROOT)
        o = glob.glob(d + '/*.o')
        return dis(o[0], rawfn or fn) if o else (p.stdout + p.stderr)[80:330]

    target = dis('%s/build/GNLJ82/src/%s.o' % (ROOT, unit))
    if not target:
        raise SystemExit('%s is not in the build object' % fn)
    ids, lock, cache, end = list(range(workers)), threading.Lock(), {}, time.time() + secs

    def score(cfg):
        k = tuple(sorted(cfg.items()))
        if k in cache:
            return cache[k]
        if time.time() > end:
            return 99999, ''
        with lock:
            i = ids.pop()
        try:
            r = build(gen(cfg), i)
        finally:
            with lock:
                ids.append(i)
        if isinstance(r, str):
            v = 9999, r
        else:
            d = [x for x in difflib.unified_diff(target, r, lineterm='', n=0)
                 if x[0] in '+-' and x[:3] not in ('+++', '---')]
            v = len(d), '\n'.join(d)
        cache[k] = v
        return v

    rnd, best, starts = random.Random(seed), None, list(starts)
    with ThreadPoolExecutor(workers) as ex:
        while time.time() < end and not (best and best[0] == 0):
            if not starts and all(len(v) == 1 for v in dim.values()):
                break
            cur = dict(starts.pop(0)) if starts else {k: rnd.choice(v) for k, v in dim.items()}
            sc = score(cur)[0]
            if best is None or sc < best[0]:
                best = sc, cur
                print(*best, flush=True)
            while time.time() < end and sc:
                near = [dict(cur, **{k: o}) for k, v in dim.items() for o in v if o != cur[k]]
                if not near:
                    break
                got = [x[0] for x in ex.map(score, near)]
                m = min(got)
                if m < best[0]:
                    best = m, near[got.index(m)]
                    print(*best, flush=True)
                if m < sc:
                    cur, sc = near[got.index(m)], m
                elif m == sc and rnd.random() < 0.7:
                    cur = near[rnd.choice([i for i, x in enumerate(got) if x == m])]
                else:
                    break
    print(len(cache), 'forms built')
    print(score(best[1])[1][:2600])
    return best


def scorer(src, fn, workers=3, tmp='/tmp/formclimb'):
    """(score(text), diff(text)) for whole source texts, safe to call from `workers` threads;
    `over` = {header path: text} compiles with changed headers"""
    unit, ext = src[4:].rsplit('.', 1)
    cmd = subprocess.run(['ninja', '-t', 'commands', 'build/GNLJ82/src/%s.o' % unit], cwd=ROOT,
                         capture_output=True, text=True).stdout.strip().split('\n')[-1].split(' && ')[0]
    ids, lock = list(range(workers + 1)), threading.Lock()

    def dis(obj):
        t = subprocess.run([ROOT + '/build/binutils/powerpc-eabi-objdump', '-d', '--no-show-raw-insn',
                            '--disassemble=' + fn, obj], capture_output=True, text=True).stdout
        m = (re.match(r'\s*[0-9a-f]+:\s+(.*)', l) for l in t.split('\n'))
        return [re.sub(r'\b[0-9a-f]+ <[^>]*>', 'L', x[1].strip()) for x in m if x]

    target = dis('%s/build/GNLJ82/src/%s.o' % (ROOT, unit))
    if not target:
        raise SystemExit('%s is not in the build object' % fn)

    def diff(text, over=None):
        with lock:
            i = ids.pop()
        try:
            d = '%s/%s_s%d' % (tmp, unit.replace('/', '_'), i)
            os.makedirs(d, exist_ok=True)
            for o in glob.glob(d + '/*.o'):
                os.remove(o)
            q = d + '/v.' + ext
            open(q, 'w', errors='surrogateescape').write(text)
            c = re.sub(r' -o build/GNLJ82/src/\S*', ' -o ' + d, cmd)
            c = re.sub(r' -c src/\S+', ' -i ' + os.path.dirname(src) + ' -c ' + q, c).replace(' -MMD', '')
            shutil.rmtree(d + '/include', ignore_errors=True)
            for h, body in (over or {}).items():
                os.makedirs(os.path.dirname(d + '/' + h), exist_ok=True)
                open(d + '/' + h, 'w', errors='surrogateescape').write(body)
            if over:
                c = c.replace(' -i include ', ' -i %s/include -i include ' % d, 1)
            p = subprocess.run(['bash', '-c', c], capture_output=True, text=True, cwd=ROOT)
            o = glob.glob(d + '/*.o')
            r = dis(o[0]) if o else None
        finally:
            with lock:
                ids.append(i)
        if not r:
            return None, (p.stdout + p.stderr)[80:400]
        return [x for x in difflib.unified_diff(target, r, lineterm='', n=0)
                if x[0] in '+-' and x[:3] not in ('+++', '---')], ''

    def score(text, over=None):
        d, e = diff(text, over)
        return 9999 if d is None else len(d)

    def show(text, over=None):
        d, e = diff(text, over)
        return e if d is None else '\n'.join(d)
    return score, show
