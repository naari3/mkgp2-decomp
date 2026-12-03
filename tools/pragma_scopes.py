#!/usr/bin/env python3
"""Close pragma scopes that were left open.

`tools/prune_pragmas.py` (before it learned about pairs) could remove the
`#pragma pop` or `#pragma NAME reset` of a per-function setting and keep the
setting, because the leaked state did not change any later function.  The
object is identical, but the source then says the setting holds for the rest
of the file.  This restores the closing line after the function that follows:

  * a `#pragma push` with no matching `pop` gets `#pragma pop`;
  * a per-function setting (optimizer, scheduling, inlining kinds) outside
    any push/pop that is never reset or set again gets `#pragma NAME reset`.

The closing line goes after the first line that is a lone `}` in column 0
(optionally followed by `;` or a comment) after the setting.

    python3 -I tools/pragma_scopes.py [--write] FILE...
"""
import re
import sys

SCOPED = re.compile(r'^(opt_\w+|scheduling|peephole|fp_contract|dont_inline|auto_inline|'
                    r'optimization_level|optimize_for_size|inline_depth|ppc_unroll\w*|global_optimizer)$')
PRAGMA = re.compile(r'^\s*#\s*pragma\s+(\w+)\b\s*(.*?)\s*$')
CLOSE = re.compile(r'^\}\s*;?\s*(/[/*].*)?$')


def function_end(lines, start):
    for i in range(start + 1, len(lines)):
        if CLOSE.match(lines[i].rstrip('\r')):
            return i
    return None


def repair(text):
    nl = '\r\n' if '\r\n' in text else '\n'
    lines = text.split('\n')
    stack = []          # indices of open pushes
    open_setting = {}   # kind -> index of a setting outside push/pop still in force
    inserts = []        # (after_index, text)
    for i, raw in enumerate(lines):
        m = PRAGMA.match(raw.rstrip('\r'))
        if not m:
            continue
        kind, arg = m.groups()
        if kind == 'push':
            stack.append(i)
        elif kind == 'pop':
            if stack:
                stack.pop()
        elif SCOPED.match(kind) and not stack:
            if arg.startswith('reset'):
                open_setting.pop(kind, None)
            else:
                open_setting[kind] = i   # a later setting replaces the earlier one
    for i in stack:
        end = function_end(lines, i)
        if end is not None:
            inserts.append((end, '#pragma pop'))
    for kind, i in open_setting.items():
        end = function_end(lines, i)
        if end is not None:
            inserts.append((end, '#pragma %s reset' % kind))
    cr = '\r' if nl == '\r\n' else ''
    for end, line in sorted(inserts, reverse=True):
        lines.insert(end + 1, line + cr)
    return '\n'.join(lines), len(inserts)


def main(argv):
    write = '--write' in argv
    total = 0
    for path in [a for a in argv if not a.startswith('--')]:
        with open(path, encoding='utf-8', errors='surrogateescape', newline='') as f:
            text = f.read()
        new, n = repair(text)
        if n:
            total += n
            print(f'{path}: {n}')
            if write:
                with open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='') as f:
                    f.write(new)
    print(f'total {total}')


if __name__ == '__main__':
    main(sys.argv[1:])
