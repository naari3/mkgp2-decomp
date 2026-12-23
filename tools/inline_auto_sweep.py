#!/usr/bin/env python3
"""Which game units depend on automatic inlining, and on which functions?

Every unit is compiled once more with the opposite setting (`-inline noauto`
for the units built with automatic inlining, `-inline auto` for the units that
turn it off) and its functions are compared with the target object.

    python3 -I tools/inline_auto_sweep.py            # both directions
    python3 -I tools/inline_auto_sweep.py game/X     # only these units

Output, one line per unit whose object changes:
    unit  flipped-setting  N functions differ  callees: name(position) ...
`position` says whether the callee lies before or after its caller in the
target's .text, or that the target has no out-of-line copy of it. A unit that is not listed builds the same either way, so a
`-inline noauto` in its configure.py line is not needed.
Scratch objects go to build/inline_auto_sweep/. See docs/thread_tips.md,
"Automatic inlining: which units depend on it".
"""
import collections, os, re, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'build', 'inline_auto_sweep')
VER = 'GNLJ82'
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from own_pool import Elf


def functions(obj):
    """name -> (words with relocated fields blanked, called names, position)."""
    e = Elf(obj); out = {}
    rel = collections.defaultdict(dict)
    for i, sh in enumerate(e.sh):
        if sh[1] != 4: continue  # SHT_RELA; sh[7] is the section it applies to
        for k in range(sh[5] // 12):
            off, info, add = struct.unpack('>IIi', e.d[sh[4] + k * 12:sh[4] + k * 12 + 12])
            rel[sh[7]][off] = (info & 0xFF, e.syms[info >> 8][0])
    for n, v, shndx, info, z in e.symsz:
        if info & 0xF != 2 or not z or shndx >= len(e.sh): continue
        base = e.sh[shndx][4] + v; words = []; calls = set()
        for i in range(0, z, 4):
            x, = struct.unpack('>I', e.d[base + i:base + i + 4]); r = rel[shndx].get(v + i)
            if r:
                x &= 0xFC000003 if r[0] == 10 else 0xFFFF0000
                if r[0] == 10: calls.add(r[1])
            words.append(x)
        out[n] = (tuple(words), calls, (shndx, v))
    return out


def run(job):
    base, cmd, out, flip = job
    if os.path.exists(out): os.remove(out)
    subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)
    if not os.path.exists(out): return base, flip, None, []
    o = functions(out); t = functions(os.path.join(ROOT, 'build', VER, 'obj', base + '.o'))
    have = {w for w, c, p in o.values()}
    diff = [f for f in t if t[f][0] not in have]
    names = set()
    for f in diff:
        if f not in o: continue
        # noauto: the trial calls what the target expands; auto: the reverse
        extra = (o[f][1] - t[f][1]) if flip == 'noauto' else (t[f][1] - o[f][1])
        for c in extra:
            if c in t: names.add('%s(%s)' % (c, 'after' if t[c][2] > t[f][2] else 'before'))
            elif c in o: names.add('%s(not in the target)' % c)
    return base, flip, len(diff), sorted(names)


def main():
    only = [re.sub(r'\.(c|cpp|cp)$', '', a) for a in sys.argv[1:]]
    os.makedirs(OUT, exist_ok=True)
    r = subprocess.run(['ninja', '-t', 'commands'], cwd=ROOT, capture_output=True, text=True).stdout
    jobs = []
    for l in r.split('\n'):
        m = re.search(r' -c src/(game/\S+)\.(?:c|cpp|cp) ', l)
        if not m or (only and m.group(1) not in only): continue
        flip = 'auto' if 'noauto' in l else 'noauto'
        out = os.path.join(OUT, m.group(1).replace('/', '__') + '.o')
        cmd = re.sub(r' -MMD', '', l.split(' && ')[0])
        cmd, n = re.subn(r' -o \S+', ' -o ' + out, cmd)
        if n != 1: continue
        jobs.append((m.group(1), cmd.replace(' -c src/', ' -inline %s -c src/' % flip, 1), out, flip))
    with ThreadPoolExecutor(os.cpu_count() or 2) as ex: res = list(ex.map(run, jobs))
    same = collections.Counter()
    for base, flip, n, names in res:
        if n is None: print(base, flip, 'does not compile')
        elif n == 0: same[flip] += 1
        else: print(base, flip, '%d functions differ' % n, 'callees:', ' '.join(names) or '-')
    print('unchanged with noauto: %d units; unchanged with auto: %d units' % (same['noauto'], same['auto']))


if __name__ == '__main__':
    main()
