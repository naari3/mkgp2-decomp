#!/usr/bin/env python3
"""Find hand-written copies of a real function's body: places where the
source writes out what a call of an existing function would do.

  python3 -I tools/inline_copies.py [--min-lines N] [--ratio R] [--same-file]
                                    [--top N] [FILES...]

Why: during matching, a function the target has expanded in its caller was
often written out again in the caller (or as a `static inline` copy next to
the real one), because the unit was built with `-inline noauto` or the call
was not expanded under the flags of the time. With automatic inlining the
compiler makes the same choice from a plain call (docs/thread_tips.md,
"Leaving `-inline noauto`": RaceVoice.cpp had over 15 such copies). This
lists the candidates; each one still has to be tried by building.

How: every function definition in the given sources (default: tracked
src/**/*.c, *.cpp, *.inc and include/**/*.h) is cut out with a brace
scanner. Its body lines are normalised the way tools/dup_blocks.py --names
does (comments and whitespace dropped, numbers and identifiers that are not
calls blanked, so the same code on other variables matches), and trivial
lines (braces, break, else) are dropped. A function F with at least
--min-lines such lines is then looked for in every other function G: G's
lines that share a 2-line shingle with F are collected, the best in-order
window of len(F) +- 30 % is scored with difflib, and a window at --ratio or
better is reported. A whole inline function G that matches a non-inline F
is marked "inline copy"; a window inside a bigger function "written out".

Output, best first: similarity, F (the real function, file:line), G and the
lines of G that hold the copy. Names of F that are called by G already are
not reported (G calls F; nothing to restore).
"""
import argparse
import collections
import difflib
import os
import re
import subprocess
import sys

TRIVIAL = re.compile(r'^(?:[{}]|\};?|break;|else|else\{|\}else\{|\}else|'
                     r'return;|default:|do\{|\}while\(.*\);)$')
KEYW = set('if else for while do switch case return break continue goto '
           'sizeof int float char short long unsigned signed void struct '
           'const static double bool volatile this new delete'.split())
CTRL = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'catch'}
# the text between the previous ; { or } and a {: a definition's head when it
# is `quals name(args)` with optional const, init list or exception spec
PREFIX = re.compile(r'\s*(?P<quals>[^()]*?)(?P<name>~?[A-Za-z_][\w:~]*(?:<[^()]*>)?)\s*\(', re.S)
CLOSE = re.compile(r'\)\s*(?:const\s*)?(?:throw\s*\([^()]*\)\s*)?(?::[^;]*)?$', re.S)


def strip_comments(text):
    """Comments and string contents blanked, newlines kept (lines stay put)."""
    out = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            out.append(' ' * (j - i))
            i = j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r'[^\n]', ' ', text[i:j]))
            i = j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            out.append(c + 'S' * max(0, j - i - 1) + (c if j < n else ''))
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def norm(line):
    s = re.sub(r'\s+', '', line)
    s = re.sub(r'"S*"', '"S"', s)
    s = re.sub(r'\b(0x[0-9a-fA-F]+|\d+\.?\d*(?:e[+-]?\d+)?f?)\b', 'N', s)
    s = re.sub(r'\b([A-Za-z_]\w*)\b(?!\s*\()',
               lambda m: m.group(1) if m.group(1) in KEYW else 'v', s)
    # self->x and this->x, a.x and a->x are the same code
    s = s.replace('->', '.')
    s = re.sub(r'\bthis\.', 'v.', s)
    return s


class Fn:
    __slots__ = ('file', 'line', 'name', 'inline', 'lines', 'nums', 'calls', 'asm')


def functions(path):
    try:
        raw = open(path, encoding='utf-8', errors='replace').read()
    except OSError:
        return []
    text = strip_comments(raw)
    # preprocessor lines out (their braces and parentheses confuse the scan)
    text = re.sub(r'(?m)^[ \t]*#.*$', lambda m: ' ' * len(m.group(0)), text)
    res = []
    header = path.endswith('.h') or path.endswith('.hpp')
    boundary = 0
    i, n = 0, len(text)
    while i < n:
        ch = text[i]
        if ch in ';}':
            boundary = i + 1
            i += 1
            continue
        if ch != '{':
            i += 1
            continue
        prefix = text[boundary:i]
        boundary = i + 1
        m = PREFIX.match(prefix)
        i += 1
        if not m or not CLOSE.search(prefix):
            continue
        name = m.group('name')
        short = name.split('::')[-1]
        quals = m.group('quals')
        if short in CTRL or short in KEYW or '=' in quals or \
                re.search(r'\b(?:return|else|new|delete|case)\b', quals):
            continue
        start = i - 1
        depth, j = 0, start
        while j < n:
            c = text[j]
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0:
                    break
            j += 1
        body = text[start + 1:j]
        f = Fn()
        f.file = path
        f.line = text.count('\n', 0, boundary - 1 - len(prefix) + m.start('name')) + 1
        f.name = name
        f.inline = header or bool(re.search(r'\binline\b', quals))
        f.lines, f.nums = [], []
        first = text.count('\n', 0, start) + 1
        for k, ln in enumerate(body.split('\n')):
            s = norm(ln)
            if s and not TRIVIAL.match(s):
                f.lines.append(s)
                f.nums.append(first + k)
        f.calls = set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', body))
        f.asm = bool(re.search(r'\basm\b', quals)) or bool(re.search(r'\basm\s*\{|\bnofralloc\b', body))
        res.append(f)
        # nested definitions (class bodies) are seen too: scanning goes on inside
    return res


def load_addresses():
    """Function name -> address from config/GNLJ82/symbols.txt. C++ names are
    found by their plain name (`Fn__...`) or `Method__<n>Class...`."""
    addr = {}
    try:
        for ln in open('config/GNLJ82/symbols.txt'):
            m = re.match(r'(\S+) = \.text:0x([0-9A-Fa-f]+);', ln)
            if not m:
                continue
            sym, a = m.group(1), int(m.group(2), 16)
            addr.setdefault(sym, a)
            mm = re.match(r'(~?\w+?)__(\d+)(\w+?)F', sym)
            if mm and len(mm.group(3)) >= int(mm.group(2)):
                cls = mm.group(3)[:int(mm.group(2))]
                meth = mm.group(1)
                if meth == '__ct':
                    meth = cls
                elif meth == '__dt':
                    meth = '~' + cls
                addr.setdefault(cls + '::' + meth, a)
            mm = re.match(r'(\w+?)__F', sym)
            if mm:
                addr.setdefault(mm.group(1), a)
    except OSError:
        pass
    return addr


def order_note(addr, f, g):
    """Automatic inlining expands only a callee generated before its caller:
    with or without -inline deferred that is a callee at a lower address in
    the same unit. A copy of a function that lies above its user (or in
    another unit) cannot become a call that the compiler expands."""
    fa = addr.get(f.name) or addr.get(f.name.split('::')[-1])
    ga = addr.get(g.name) or addr.get(g.name.split('::')[-1])
    if g.inline:
        return ''
    if os.path.splitext(f.file)[0] != os.path.splitext(g.file)[0]:
        return '  [other unit]'
    if fa is None or ga is None:
        return ''
    return '  [real fn below: call may work]' if fa < ga else '  [real fn above: copy needed]'


def shingles(lines):
    return [lines[i] + '\0' + lines[i + 1] for i in range(len(lines) - 1)]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--min-lines', type=int, default=5,
                    help='non-trivial lines a real function needs (default 5)')
    ap.add_argument('--ratio', type=float, default=0.85,
                    help='difflib similarity to report (default 0.85)')
    ap.add_argument('--same-file', action='store_true',
                    help='only look for copies in the file of the real function')
    ap.add_argument('--top', type=int, default=0, help='print only the best N')
    ap.add_argument('--same-body', action='store_true',
                    help='also list two real functions with the same body (both are in the '
                         'image, so there is nothing to restore; hidden by default)')
    ap.add_argument('--range', metavar='LO-HI',
                    help='only report copies in units whose .text starts in LO..HI (hex, '
                         'config/GNLJ82/splits.txt), e.g. 80140000-801D0000; headers are '
                         'still read for the real functions')
    ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    files = a.files or [f for f in subprocess.run(
        ['git', 'ls-files', 'src', 'include'], capture_output=True, text=True).stdout.split()
        if re.search(r'\.(c|cpp|inc|h)$', f)]
    inrange = None
    if a.range:
        lo, hi = (int(x, 16) for x in a.range.split('-'))
        inrange = set()
        unit = None
        for ln in open('config/GNLJ82/splits.txt'):
            m = re.match(r'^(\S.*):\s*$', ln)
            if m:
                unit = m.group(1)
                continue
            m = re.match(r'\s+\.text\s+start:0x([0-9A-Fa-f]+)', ln)
            if m and unit and lo <= int(m.group(1), 16) < hi:
                inrange.add(os.path.splitext('src/' + unit)[0])
    fns = []
    for f in files:
        fns.extend(functions(f))
    # index of shingles -> (function index, line index)
    idx = collections.defaultdict(list)
    for gi, g in enumerate(fns):
        for li, sh in enumerate(shingles(g.lines)):
            idx[sh].append((gi, li))
    # common shingles (if/return boilerplate) are poor anchors
    limit = max(50, len(fns) // 200)
    hits = []
    seen = set()
    for fi, f in enumerate(fns):
        if f.inline or f.asm or len(f.lines) < a.min_lines:
            continue
        short = f.name.split('::')[-1]
        sh = shingles(f.lines)
        cand = collections.defaultdict(list)
        for li, s in enumerate(sh):
            occ = idx.get(s, ())
            if len(occ) > limit:
                continue
            for gi, gl in occ:
                if gi != fi:
                    cand[gi].append(gl)
        n = len(f.lines)
        for gi, gls in cand.items():
            g = fns[gi]
            if g.asm:
                continue
            if g.file == f.file and f.nums and g.nums and \
                    not (g.nums[-1] < f.nums[0] or g.nums[0] > f.nums[-1]):
                continue  # nested or overlapping definitions: the same lines
            if a.same_file and g.file != f.file:
                continue
            if inrange is not None and os.path.splitext(g.file)[0] not in inrange \
                    and not (g.file.endswith('.inc') or g.file.endswith('.h')):
                continue
            if short in g.calls and not g.inline:
                pass  # G may call F and still copy it elsewhere; keep looking
            if len(set(gls)) < max(2, (n - 1) // 3):
                continue
            # one window per cluster of anchors (anchors closer than n lines)
            gls = sorted(set(gls))
            clusters, cur = [], [gls[0]]
            for x in gls[1:]:
                if x - cur[-1] <= n:
                    cur.append(x)
                else:
                    clusters.append(cur)
                    cur = [x]
            clusters.append(cur)
            best = None
            for cl in clusters:
                if len(cl) < max(2, (n - 1) // 3):
                    continue
                lo = max(0, cl[0] - 2)
                for size in (n, int(n * 0.8), int(n * 1.25)):
                    win = g.lines[lo:lo + max(2, size)]
                    sm = difflib.SequenceMatcher(None, f.lines, win, autojunk=False)
                    if sm.real_quick_ratio() < a.ratio or sm.quick_ratio() < a.ratio:
                        continue
                    r = sm.ratio()
                    if best is None or r > best[0]:
                        best = (r, lo, lo + len(win))
            if best is None:
                continue
            r, lo, hi = best
            if r < a.ratio:
                continue
            # most of G: a whole copy (inline), or a sibling real function
            whole = (hi - lo) >= len(g.lines) * (0.9 if g.inline else 0.75)
            kind = 'inline copy' if (whole and g.inline) else ('same body' if whole else 'written out')
            if kind == 'same body' and not a.same_body:
                continue
            key = (f.file, f.name, g.file, g.nums[lo])
            if key in seen:
                continue
            seen.add(key)
            hits.append((r, n, kind, f, g, g.nums[lo], g.nums[hi - 1]))
    hits.sort(key=lambda h: (-h[0], -h[1]))
    addr = load_addresses()
    if a.top:
        hits = hits[:a.top]
    for r, n, kind, f, g, l0, l1 in hits:
        print('%.2f %3d  %-11s  %s  (%s:%d)\n                  in %s  %s:%d-%d%s' % (
            r, n, kind, f.name, f.file, f.line, g.name, g.file, l0, l1, order_note(addr, f, g)))
    print('%d candidates in %d functions of %d files' % (len(hits), len(fns), len(files)),
          file=sys.stderr)


if __name__ == '__main__':
    main()
