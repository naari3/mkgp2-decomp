#!/usr/bin/env python3
"""Count kinds of code that do not read like a 2007 developer's source, over
src/game (lane 1, 12-29; the kinds came from reading 60 random functions).

    python3 -I tools/oddity_census.py              # one line per kind, with counts
    python3 -I tools/oddity_census.py --list KIND  # every hit of one kind
    python3 -I tools/oddity_census.py --files F... # only these files
    python3 -I tools/oddity_census.py --clang      # also clang's warnings that point
        # at the same kinds (unused locals, a non-void function that returns
        # nothing, this compared with 0), with the PC port's flags
        # (tools/host_check.py; needs the mkgp2-pc checkout it finds);
        # --clang --list=-Wreturn-type lists one of them

tools/readability_census.py counts the decompiler-shaped names, gotos and
byte offsets; this one counts the other kinds. A count is a lead: some hits
are what the original had, and a few are needed to match.
"""
import argparse
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from extern_data_check import strip_comments  # noqa: E402

RET = r'(?:int|unsigned char|unsigned int|signed char|char|short|float|double|bool|u8|u16|u32|s8|s16|s32|f32|[A-Z]\w*\s*\*|\w+\s*\*)'

KINDS = {
    # name: (description, regex, flags)
    'offset_names': ('members named by their offset or left unknown (unk34, unused30, field_1C)',
                     r'^[ \t]+[\w:<>, *]+?\b(?:unk|unused|field|_unk)_?[0-9A-Fa-f]{1,4}\b(?:\s*\[[^\]]*\])?\s*;', re.M),
    'pad_members': ('padding written out as members (pad09[3]): the compiler aligns by itself',
                    r'^[ \t]+[\w ]+?\b(?:pad|gap)_?[0-9A-Fa-f]{1,4}\b(?:\s*\[[^\]]*\])?\s*;', re.M),
    'enum_plus': ('an enum name plus a number (FLOW_ENTRY + 1, BLINK_SHOWN + 1): a value with no name yet',
                  r'\b(?![A-Z0-9_]*(?:COUNT|NUM|MAX|MIN|ENTRIES|LAST|FIRST|BASE|SIZE|LEN|END|START)\b)(?![A-Z0-9_]*_\d+\b)[A-Z][A-Z0-9]*_[A-Z0-9_]+\s*[+-]\s*\d+\b(?!\s*[*/])', 0),
    'same_if_nested': ('the same test twice in a row (if (p) { if (p) {): an inline written out',
                       r'\bif\s*\(([^(){}]+)\)\s*\{\s*if\s*\(\1\)\s*\{', 0),
    'long_float': ('float literals with 7 or more digits after the point in code (1.3000001f), not in tables',
                   r'^[^\n{]*[;(][^\n]*?\b\d+\.\d{7,}f\b', re.M),
    'this_null': ('a member that tests this against 0: a free function made a member',
                  r'\bif\s*\(\s*(?:!\s*this|this\s*==\s*0|0\s*==\s*this)\s*\)', 0),
    'free_this': ('a free function called with this as its first argument: a member not made yet',
                  r'(?<![.>:\w])(?!(?:new|delete|sizeof|memset|memcpy|if|while|switch|return|PMF_CALL)\b)[A-Za-z_]\w*\(\s*this\s*[,)]', 0),
    'extern_c_def': ('functions defined extern "C" in a C++ file',
                     r'^extern_C\s+[^{;(\n]*\b\w+\s*\([^;{]*\)\s*\{', re.M),
    'typedef_struct': ('typedef struct X { } X; in C++ (C style)',
                       r'^typedef\s+struct\s+\w*\s*\{', re.M),
    'empty_nonvoid': ('a non-void function with an empty body (returns nothing)',
                      r'^' + RET + r'\s+[\w:~]+\s*\([^;{]*\)\s*\{\s*\}', re.M),
    'brace_one': ('a block holding one statement on one line ({ f(); }): a scope kept to match',
                  r'^[ \t]*\{[ \t]*[^{};\n]+;[ \t]*\}[ \t]*$', re.M),
    'raw_sprite': ('sprite and resource ids written as hex numbers (new Sprite(0x24, ...))',
                   r'\bnew\s+(?:Sprite|SpritePairOwner|clCSPartsResultTimeNum)\s*\(\s*0x[0-9A-Fa-f]+', 0),
    'offset_in_name': ('names that carry a hex offset (fader70, timer1C): what the member holds is not said',
                       r'\b(?!(?:pad|unk|unused|field|gap|sdata|lbl|fn|data|bss|rodata|sbss|clears|ratio|cl[A-Z])\w*)(?!cl[A-Z])[a-z][a-zA-Z]*[a-z](?:[0-9][0-9A-F]{1,2}|[A-F][0-9][0-9A-F]?)\b', 0),
    'enum_literal': ('a variable with an enum compared with or set to a bare number (region == 2)',
                     r'\b(?:region|g_gameMode|g_ccClass|g_cupId|g_characterId|g_roundIndex|gameMode|ccClass)\s*(?:[=!<>]=|[<>]|=(?!=))\s*-?\d+\b', 0),
    'enum_in_comment': ('a bare number with the enum name in a comment beside it (= 1; /* GX_BM_BLEND */)',
                        r'=\s*-?(?:0x)?[0-9A-Fa-f]+;\s*/\*\s*[A-Z][A-Z0-9]*_[A-Z0-9_]+\b', 0),
    'cast_handle': ('a handle cast to unsigned int when stored ((unsigned int)rc.CreateHandle(...))',
                    r'\(unsigned int\)\s*\w+(?:\.|->)CreateHandle\w*\(', 0),
}


# `new Foo(this)` and `new(__FILE__, 390) Foo(this)` build an object: not a call.
NEW_BEFORE = re.compile(r'\bnew\s*(?:\([^()]*\))?\s*$')


def late_include(text):
    """#include lines after the first line of code (not at the top)."""
    hits = []
    seen_code = False
    depth = 0
    for n, line in enumerate(text.split('\n'), 1):
        s = line.strip()
        if not s:
            continue
        if s.startswith('#'):
            if s.startswith('#include') and seen_code and depth == 0:
                hits.append((n, s))
            continue
        if s.startswith('extern_C') and s.endswith('{') or s == '}' and depth == 0:
            continue
        seen_code = True
        depth += line.count('{') - line.count('}')
        depth = max(depth, 0)
    return hits


def module_globals(text):
    """Groups of 5 or more global definitions sharing a g_<module>_ prefix:
    a module's state kept as globals (a class or a file-static struct?)."""
    pre = {}
    for m in re.finditer(r'^(?:static\s+)?[\w ]+?\s\**(g_([a-zA-Z]+)_\w+)\s*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;', text, re.M):
        pre.setdefault(m.group(2), []).append(m.group(1))
    return [(0, '%s: %d globals' % (k, len(v))) for k, v in pre.items() if len(v) >= 5]


def census(path):
    raw = open(path, errors='replace').read()
    text = strip_comments(raw)
    text = text.replace('extern "C"', 'extern_C')
    text = re.sub(r'"(?:\\.|[^"\\\n])*"', '""', text)
    out = {}
    for k, (_, rx, fl) in KINDS.items():
        if k == 'enum_in_comment':
            out[k] = [(raw.count('\n', 0, m.start()) + 1, m.group(0).strip()[:80])
                      for m in re.finditer(rx, raw, fl)]
            continue
        if k == 'extern_c_def' and not path.endswith('.cpp'):
            out[k] = []
            continue
        out[k] = [(text.count('\n', 0, m.start()) + 1, m.group(0).strip()[:80])
                  for m in re.finditer(rx, text, fl)
                  if k != 'free_this' or not NEW_BEFORE.search(text[max(0, m.start() - 40):m.start()])]
    out['late_include'] = late_include(text)
    out['module_globals'] = module_globals(text)
    return out


DESC = dict((k, v[0]) for k, v in KINDS.items())
DESC['late_include'] = '#include lines after the first line of code'
DESC['module_globals'] = 'files with 5 or more globals of one g_<module>_ prefix (module state as globals)'


CLANG_WARNINGS = ["-Wunused-variable", "-Wunused-but-set-variable", "-Wreturn-type",
                  "-Wunused-value", "-Wself-assign"]


def clang_census(listing):
    """clang's warnings per kind for every src/game unit (host_check's flags)."""
    import collections
    import subprocess
    from concurrent.futures import ThreadPoolExecutor
    import host_check as h
    cc = h.load_census(h.pc_checkout(False))
    units = [u for u in h.all_units() if u.startswith("src/game/")]

    def run(path):
        cmd = ["clang", "-target", cc.TARGET] + [f for f in cc.base_flags(path) if f != "-w"]
        cmd += ["-include", cc.COMPAT]
        cmd += ["-x", "c++", "-std=gnu++98"] if cc.is_cxx(path, cc.TARGET) else ["-x", "c", "-std=gnu99"]
        r = subprocess.run(cmd + CLANG_WARNINGS + [path], cwd=h.ROOT, capture_output=True, text=True,
                           errors="replace")
        return [l for l in r.stderr.splitlines() if ": warning:" in l and l.startswith("src/game/")]
    with ThreadPoolExecutor(16) as ex:
        lines = sorted(set(l for r in ex.map(run, units) for l in r))
    count = collections.Counter()
    for l in lines:
        m = re.search(r"\[(-W[\w-]+)\]", l)
        kind = m.group(1) if m else "?"
        count[kind] += 1
        if listing == kind:
            print(l)
    if not listing:
        for k, v in count.most_common():
            print('%6d  clang %s' % (v, k))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--list')
    ap.add_argument('--files', nargs='*')
    ap.add_argument('--dir', default='src/game')
    ap.add_argument('--clang', action='store_true')
    a = ap.parse_args()
    if a.clang:
        clang_census(a.list)
        return
    files = a.files or sorted(glob.glob(a.dir + '/**/*.c*', recursive=True) +
                              glob.glob('include/game/**/*.h', recursive=True))
    files = [f for f in files if f.endswith(('.c', '.cpp', '.h', '.inc'))]
    tot = dict((k, 0) for k in DESC)
    nfiles = dict((k, 0) for k in DESC)
    for f in files:
        r = census(f)
        for k, hits in r.items():
            tot[k] += len(hits)
            nfiles[k] += bool(hits)
            if a.list == k:
                for n, s in hits:
                    print('%s:%d: %s' % (f, n, s))
    if a.list:
        return
    for k in sorted(DESC, key=lambda k: -tot[k]):
        print('%6d in %4d files  %-15s %s' % (tot[k], nfiles[k], k, DESC[k]))


if __name__ == '__main__':
    main()
