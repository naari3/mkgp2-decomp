#!/usr/bin/env python3
"""Names in comments and docs that no longer exist in the tree.

tools/stale_names.py lists comments that use a recorded old name; this one
lists names that exist nowhere at all, recorded or not.

    python3 -I tools/dead_refs.py [--docs] [--code] [--files] [paths...]

Looks at the comments of src/ and include/ (--code) and at the backticked
words of docs/*.md and docs/notes/*.md (--docs); both by default. In docs it
also checks every `tools/...` path, backticked or not: it must be a tracked
file or directory at that path, unless its line says the tool was removed or
is mkgp2-pc's. A word is
reported when it looks like a source file name (foo.c, bar.cpp, x.h, .inc)
that no tracked file has as its base name, or like a function, type or data
name (a word with an underscore or a `Class::member`) that appears nowhere:
not in any source with comments stripped, not in config/GNLJ82/symbols.txt
(mangled names are split into their class and member parts), not in tools/.

Left out on purpose: names given as former names in
docs/notes/function_renames.md, the history files (docs/notes/*history*,
docs/agents/), MSL and SDK file names that the repository does not carry
(the `--files` switch lists those too), constants of enums written as
ALL_CAPS prefixes that the SDK headers define (GX_, JOBJ_, ...), and words
in lower_snake_case (asset, joint and file stems, POSIX names). A report is
a lead: a comment may name something on purpose that no longer exists
("was fn_8017F1E8.cpp"); fix only names that are meant as current.
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)

CODE_EXT = ('.c', '.cpp', '.cp', '.h', '.hpp', '.inc')
FILE_RE = re.compile(r'\b[\w./-]+\.(?:c|cpp|cp|h|hpp|inc)\b')
ID_RE = re.compile(r'\b(?:[A-Za-z_]\w*::~?[A-Za-z_]\w*|[A-Za-z][A-Za-z0-9]*_[A-Za-z0-9_]*[A-Za-z0-9])\b')
SKIP_PREFIX = re.compile(r'^(?:JOBJ|GX|HSD|ITEM|SYNC|FLOW|RES|CUP|CHARA|CCCLASS|GAMEMODE|ANIMTRACK|SE|BGM|LANG|INPUT|'
                         r'PAD|OS|DVD|VI|SI|EXI|AI|AR|ARQ|CARD|DSP|MTX|PS|C|__)_|^[A-Z0-9_]+$')
SKIP_FILES = ('docs/notes/function_renames.md', 'docs/agents/')
HISTORY = re.compile(r'\b(?:[Ww]as|[Ww]ere|[Jj]oined|originally|[Uu]ntil|used to|formerly|[Mm]erged|renamed)\b')
TOOL_RE = re.compile(r'(?<![\w/.-])tools/[\w/.-]*\w')
GONE = re.compile(r'removed|deleted|mkgp2-pc|no longer|would|could|such as|のような|消し|削除')
COMMENT_RE = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)


def git_files():
    out = subprocess.run(['git', 'ls-files'], capture_output=True, text=True).stdout
    return [f for f in out.split('\n') if f]


def known_names(files):
    names = set()
    for f in files:
        if f.startswith(('src/', 'include/', 'tools/')) and f.endswith(CODE_EXT + ('.py', '.s', '.json')):
            try:
                t = open(f, encoding='utf-8', errors='replace').read()
            except OSError:
                continue
            if f.endswith(CODE_EXT):
                t = COMMENT_RE.sub(' ', t)
            names.update(re.findall(r'[A-Za-z_]\w*', t))
    sym = open('config/GNLJ82/symbols.txt', encoding='utf-8').read()
    for m in re.finditer(r'^(\S+) =', sym, re.M):
        n = m.group(1)
        names.add(n)
        for part in re.findall(r'(?:__|^)?(\d+)([A-Za-z_]\w*)', n):
            ln, rest = int(part[0]), part[1]
            names.add(rest[:ln])
        names.update(re.findall(r'^([A-Za-z_]\w*?)__', n))
    return names


def old_names():
    t = open('docs/notes/function_renames.md', encoding='utf-8').read()
    return set(re.findall(r'[A-Za-z_][\w:~]*', t))


def check_words(words, names, bases, old, want_files, prefixes={}):
    bad = []
    for w in words:
        if FILE_RE.fullmatch(w):
            base = w.split('/')[-1]
            if base in bases or base in old:
                continue
            if not want_files and (base.startswith(('MSL', 'ansi', 'std')) or '/' not in w and base[0].islower()
                                   and base.endswith('.h') and base[:-2] in ('stdio', 'stdlib', 'string', 'math',
                                                                            'stdarg', 'stddef', 'ctype', 'wchar')):
                continue
            bad.append(w)
            continue
        last = w.split('::')[-1].lstrip('~')
        if SKIP_PREFIX.search(last) or w in old or last in old:
            continue
        if '::' not in w and w == w.lower():
            continue    # lower_snake words: asset, joint and file stems, POSIX names, locals
        if last in names and (w.split('::')[0] in names if '::' in w else True):
            continue
        if any(n.startswith(last) for n in prefixes.get(last[:6], ())):
            continue    # a family written by its prefix (Foo_Get*, KartFx_Spin...)
        bad.append(w)
    return bad


def main(argv):
    do_docs = '--docs' in argv or not ('--code' in argv)
    do_code = '--code' in argv or not ('--docs' in argv)
    want_files = '--files' in argv
    paths = [a for a in argv if not a.startswith('--')]
    files = git_files()
    names = known_names(files)
    bases = {f.split('/')[-1] for f in files}
    fileset = set(files)
    old = old_names()
    prefixes = {}
    for n in names:
        prefixes.setdefault(n[:6], []).append(n)
    targets = []
    for f in files:
        if paths and not any(f.startswith(p) for p in paths):
            continue
        if f.startswith(SKIP_FILES) or 'history' in f:
            continue
        if do_code and f.startswith(('src/', 'include/')) and f.endswith(CODE_EXT) and '/MSL' not in f:
            targets.append((f, 'code'))
        if do_docs and f.startswith('docs/') and f.endswith('.md'):
            targets.append((f, 'docs'))
    total = 0
    for f, kind in targets:
        t = open(f, encoding='utf-8', errors='replace').read()
        hits = []
        if kind == 'code':
            for m in COMMENT_RE.finditer(t):
                line = t.count('\n', 0, m.start()) + 1
                words = set(FILE_RE.findall(m.group(0))) | set(ID_RE.findall(m.group(0)))
                text = m.group(0)
                for w in check_words(sorted(words), names, bases, old, want_files, prefixes):
                    at = text.find(w)
                    ln = text[text.rfind('\n', 0, at) + 1:text.find('\n', at) if text.find('\n', at) >= 0 else None]
                    if HISTORY.search(ln):
                        continue    # a former name, given as such
                    hits.append((line + text[:at].count('\n'), w))
        else:
            # tools/ paths anywhere in the text must name a tracked file at
            # that path, unless the line says it is gone or is mkgp2-pc's.
            for m in TOOL_RE.finditer(t):
                path = m.group(0).rstrip('.')
                if path in fileset or any(f.startswith(path.rstrip('/') + '/') for f in files):
                    continue
                ln = t[t.rfind('\n', 0, m.start()) + 1:t.find('\n', m.end()) if t.find('\n', m.end()) >= 0 else None]
                if GONE.search(ln) or HISTORY.search(ln):
                    continue
                hits.append((t.count('\n', 0, m.start()) + 1, path))
            for m in re.finditer(r'`([^`\n]+)`', t):
                line = t.count('\n', 0, m.start()) + 1
                words = set(FILE_RE.findall(m.group(1))) | set(ID_RE.findall(m.group(1)))
                for w in check_words(sorted(words), names, bases, old, want_files, prefixes):
                    hits.append((line, w))
        for line, w in sorted(set(hits)):
            print('%s:%d: %s' % (f, line, w))
            total += 1
    print('%d names not found' % total, file=sys.stderr)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
