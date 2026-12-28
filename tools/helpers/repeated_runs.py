#!/usr/bin/env python3
"""List runs of statements that a source file writes out more than once.

Automatic inlining was on for the game (docs/thread_tips.md), so the same few
statements in several functions of a file are often one small function that
the compiler expanded. This prints the candidates; whether a run becomes a
function is decided by building it.

Usage: repeated_runs.py [-n MIN_STATEMENTS] [-c MIN_TOKENS] FILE...
Two runs are equal when they agree token by token after literals and the
names of locals (names without a call, member access or g_/k prefix) are
numbered in order of first use.
"""
import argparse
import re
from collections import defaultdict
from pathlib import Path

TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|0[xX][0-9a-fA-F]+\w*|'
                   r'(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?\w*|->|::|<<=|>>=|<<|>>|[-+*/%&|^=!<>]=|&&|\|\||\+\+|--|\S')
KEYWORDS = set('if else for while do switch case default return break continue goto new delete this sizeof '
               'int char short long float double unsigned signed bool void const static struct class'.split())


def statements(text):
    """Yield (line, tokens) per statement; braces are statements of their own."""
    text = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m[0]), text, flags=re.S)
    text = re.sub(r'^[ \t]*#(?:[^\n]*\\\n)*[^\n]*', lambda m: '\n' * m[0].count('\n'), text, flags=re.M)
    out, depth, line, start = [], 0, 1, None
    for m in re.finditer(r'\n|' + TOKEN.pattern, text):
        t = m[0]
        if t == '\n':
            line += 1
            continue
        if start is None:
            start = line
        if t == '(':
            depth += 1
        elif t == ')':
            depth -= 1
        out.append(t)
        if depth == 0 and (t in ';{}' or t == ':' and out[0] in ('case', 'default')):
            yield start, out
            out, start = [], None


def key(run):
    """The run with literals and locals replaced by numbers."""
    names, result = {}, []
    for tokens in run:
        for i, t in enumerate(tokens):
            after = tokens[i + 1] if i + 1 < len(tokens) else ''
            before = tokens[i - 1] if i else ''
            word = re.match(r'[A-Za-z_]', t)
            literal = re.match(r'["\'\d.]', t) and t != '.'
            if literal or (word and t not in KEYWORDS and before not in ('.', '->', '::') and
                           after not in ('(', '::') and not re.match(r'g_|k[A-Z]|[A-Z]', t)):
                t = names.setdefault(t, '$%d' % len(names))
            result.append(t)
    return tuple(result)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('-n', type=int, default=3)
    parser.add_argument('-c', type=int, default=24)
    parser.add_argument('files', nargs='+')
    args = parser.parse_args()
    for path in args.files:
        st = list(statements(Path(path).read_text(encoding='utf-8')))
        found = []
        for n in range(24, args.n - 1, -1):
            groups = defaultdict(list)
            for i in range(len(st) - n + 1):
                run = [s[1] for s in st[i:i + n]]
                level, ok = 0, True
                for tokens in run:
                    level += (tokens[-1] == '{') - (tokens[-1] == '}')
                    ok = ok and level >= 0
                if any(tokens[0] == ',' for tokens in run) or \
                   not any(set(tokens) & {'(', '=', 'return'} for tokens in run):
                    continue            # a table
                if ok and level == 0 and run[0][0] not in ('case', 'default', 'break', '}', '{', ';'):
                    k = key(run)
                    if len(k) >= args.c:
                        groups[k].append(i)
            for places in groups.values():
                kept = []
                for i in places:
                    if (not kept or i >= kept[-1] + n) and \
                       not any(a <= i and i + n <= b for spans in found for a, b in spans[1]):
                        kept.append(i)
                if len(kept) > 1:
                    found.append((n, [(i, i + n) for i in kept]))
        for n, spans in sorted(found, key=lambda f: -f[0] * len(f[1])):
            a, b = spans[0]
            print('%s: %d statements x%d, lines %s: %s' % (
                path, n, len(spans), ' '.join(str(st[i][0]) for i, _ in spans),
                ' '.join(' '.join(s[1]) for s in st[a:b])[:150]))


if __name__ == '__main__':
    main()
