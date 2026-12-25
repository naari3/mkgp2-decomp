#!/usr/bin/env python3
"""Replace hand-written declarations of a unit by its owners' headers.

    python3 -I tools/helpers/decl_to_header.py [--write] [--all] SRC...

For every file-scope prototype or `extern` data declaration in SRC (with
--all also those that carry a comment with a reason), the headers that
declare the same name are tried: the owning unit's own header first
(include/game/<Unit>.h), then headers shared by many units. All names one
header covers go together; when that fails, one name at a time. A change is
kept only when the unit still compiles to the same code (numbered constants
aside). main.dol, extab keys and host_check stay the caller's job.
Prints what stays and why (no header, the compiler's message, other code).
"""
import collections
import glob
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT)
sys.path.insert(0, 'tools')
import owner_header  # noqa: E402
import restoration  # noqa: E402


def blank(t):
    return restoration.COMMENT.sub(lambda m: re.sub(r'[^\n]', ' ', m[0]), t)


def read(f):
    with open(f, encoding='utf-8', errors='surrogateescape') as h:
        return h.read()


class Unit:
    def __init__(self, src):
        self.src = src
        unit = src[4:].rsplit('.', 1)[0]
        r = subprocess.run(['ninja', '-t', 'commands', 'build/GNLJ82/src/%s.o' % unit],
                           capture_output=True, text=True)
        self.cmd = r.stdout.strip().split('\n')[-1].split(' && ')[0]

    def build(self, text):
        """(code, error) of the unit with this text."""
        with tempfile.TemporaryDirectory() as d:
            q = os.path.join(d, 'v.' + self.src.rsplit('.', 1)[1])
            with open(q, 'w', encoding='utf-8', errors='surrogateescape') as f:
                f.write(text)
            c = re.sub(r' -o build/GNLJ82/src/\S*', lambda _: ' -o ' + d, self.cmd)
            c = re.sub(r' -c src/\S+', lambda _: ' -i %s -c %s' % (os.path.dirname(self.src), q), c)
            r = subprocess.run(['bash', '-c', c.replace(' -MMD', '')], capture_output=True, text=True, errors='replace')
            o = glob.glob(d + '/*.o')
            if not o:
                m = re.search(r'Error:[^\n]*\n((?:#[^\n]*\n)+)', r.stdout + r.stderr)
                return None, re.sub(r'\s*\n#\s*', ' ', m[1])[1:200].strip() if m else 'does not compile'
            t = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-drs', '--no-show-raw-insn', o[0]],
                               capture_output=True, text=True, errors='replace').stdout
            t = t[t.index('\n', 2):]
            return norm(t), ''


def norm(t):
    """The code by function, without numbered names, .comment and the mangling
    of free functions (a unit's own namespaces are renamed back when it is
    built, tools/extab_user_renames.json)."""
    out, keep = [], True
    for line in t.split('\n')[2:]:
        if line.startswith('Contents of section'):
            keep = re.search(r'section \.(text|data|rodata|sdata2?|ctors|dtors)', line) is not None
        elif line.startswith('Disassembly'):
            keep = True
        if keep:
            line = re.sub(r'\b([A-Za-z]\w*?)__(?:Q\d\w*?|\d\w*?)?F\w*', r'\1', line)  # a namespace's C++ name
            out.append(re.sub(r'@\d+', '@', line))
    return '\n'.join(out)


def headers():
    names = subprocess.run(['git', 'ls-files', '--cached', '--others', '--exclude-standard', 'include'],
                           capture_output=True, text=True).stdout.split()
    return {h: blank(read(h)) for h in names
            if h.endswith('.h') and '/autodata/' not in h and 'rivate' not in h and '_shared' not in h
            and os.path.exists(h)}


def decls(text, everything):
    code, lines = blank(text), text.split('\n')
    out = []
    for m in restoration.FILE_SCOPE_DECL.finditer(code):
        s = m[0]
        if not everything and restoration._has_reason(lines, text.count('\n', 0, m.start()), 2, block=True):
            continue
        if 'operator' in s:
            out.append((m.start(), m.end(), ['operator']))
            continue
        if re.search(r'\bstatic\b|=|\binline\b', s):
            continue
        names = re.findall(r'(\w+)\s*\(', s) if m[2] else re.findall(r'(\w+)\s*(?:\[[^\]]*\]\s*)*(?=[,;])', s)
        names = [n for n in names if n not in ('float', 'int', 'void', 'char')]
        if m[2]:
            names = names[:1] if s.count('(') == 1 or not re.search(r'\)\s*,', s) else names
        if not names or any(re.search(r'\b%s\s*\([^;{}]*\)\s*(?:const\s*)?\{' % re.escape(n), code)
                            or re.search(r'^[^;\n]*\b%s\s*(?:\[[^\]]*\]\s*)*=' % re.escape(n), code, re.M) for n in names):
            continue
        out.append((m.start(), m.end(), names))
    return out


def top(text):
    """Behind the includes that open the file, ahead of the first code."""
    code, pos, best = blank(text), 0, None
    for line in code.split('\n'):
        if line.startswith('#include'):
            best = pos + len(line) + 1
        elif line.strip() and not line.startswith('#'):
            break
        pos += len(line) + 1
    return best if best is not None else min(pos, len(text))


def apply(text, picks, header, at_top=False):
    """Drop the declarations in picks; the include takes the place of the
    first, or goes to the top of the file."""
    line = '#include "%s"\n' % header
    first = min(p[0] for p in picks)
    have = re.search(r'^#include "%s"' % re.escape(header), text[:first], re.M)
    for i, (a, b, _) in enumerate(sorted(picks, reverse=True)):
        b2 = b + 1 if text[b:b + 1] == '\n' else b
        text = text[:a] + (line if a == first and not have and not at_top else '') + text[b2:]
    if at_top and not have:
        t = top(text)
        text = text[:t] + line + text[t:]
    spaces = '|'.join(set(re.findall(r'^\s*namespace (\w+)', text, re.M)))
    if spaces:                          # `view::Name(` finds the global one
        names = '|'.join(n for p in picks for n in p[2])
        text = re.sub(r'\b(?:%s)::(?=(?:%s)\b)' % (spaces, names), '', text)
    return text


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    hs, own = headers(), owner_header.owners()
    gone = 0
    for src in args:
        text, unit = read(src), Unit(src)
        base, err = unit.build(text)
        if base is None:
            print(src, err)
            continue
        found = decls(text, '--all' in sys.argv)
        cands, covers = {}, {}
        for _, _, ns in found:
            for n in ns:
                if n in cands:
                    continue
                if n == 'operator':
                    cands[n] = ['include/game/types/operator_new.h']
                    covers[n] = set(cands[n])
                    continue
                stem = os.path.splitext(os.path.basename(own.get(n) or ''))[0]
                hits = [h for h, t in hs.items() if re.search(r'^(?!\s*#)[^\n]*\b%s\s*[\(\[;,]' % re.escape(n), t, re.M)]
                hits.sort(key=lambda h: (os.path.basename(h) != stem + '.h', not h.endswith('_fns.h'),
                                         not h.startswith('include/game/'), len(h)))
                cands[n], covers[n] = hits[:3], set(hits)
        why = {}
        for rank in range(3):
            groups = collections.defaultdict(list)
            for d in decls(text, '--all' in sys.argv):
                for n in d[2][:1]:
                    if len(cands.get(n, ())) > rank:
                        groups[cands[n][rank]].append(tuple(d[2]))
            for h, sets in groups.items():
                # everything this header declares goes with it, or the copies clash
                sets = list(dict.fromkeys(sets + [tuple(d[2]) for d in decls(text, '--all' in sys.argv)
                                                  if all(h in covers.get(n, ()) for n in d[2])]))
                def picks(want, t):
                    return [d for d in decls(t, '--all' in sys.argv) if tuple(d[2]) in want
                            and all(h in covers.get(n, ()) for n in d[2])]
                p = picks(sets, text)
                if not p:
                    continue
                new = apply(text, p, h[8:])
                code, err = unit.build(new)
                put_top = code != base
                if put_top:
                    new = apply(text, p, h[8:], True)
                    code, err = unit.build(new)
                if code == base:
                    text, gone = new, gone + len(p)
                    continue
                if len(p) == 1:
                    why.setdefault(p[0][2][0], []).append('%s: %s' % (h[8:], err or 'other code'))
                    continue
                with ThreadPoolExecutor(4) as ex:
                    res = list(ex.map(lambda s: unit.build(apply(text, picks([s], text), h[8:], True)), dict.fromkeys(sets)))
                ok = [s for s, r in zip(dict.fromkeys(sets), res) if r[0] == base]
                for s, r in zip(dict.fromkeys(sets), res):
                    if r[0] != base:
                        why.setdefault(s[0], []).append('%s: %s' % (h[8:], r[1] or 'other code'))
                if ok:
                    new = apply(text, picks(ok, text), h[8:], True)
                    if unit.build(new)[0] == base:
                        text, gone = new, gone + len(ok)
        for _, _, ns in decls(text, '--all' in sys.argv):
            print('  %s: %s stays (%s)' % (os.path.basename(src), ', '.join(ns), ' | '.join(why.get(ns[0], ['no header']))[:230]))
        if '--write' in sys.argv:
            with open(src, 'w', encoding='utf-8', errors='surrogateescape') as f:
                f.write(text)
    print('replaced', gone)
    return 0


if __name__ == '__main__':
    sys.exit(main())
