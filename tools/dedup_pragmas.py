#!/usr/bin/env python3
"""Remove `#pragma NAME on|off` lines that repeat the state already in force.

Unit merges left one copy of each TU-wide pragma per merged fragment
(`#pragma use_lmw_stmw on` / `#pragma auto_inline on` eighty times in one
file).  A pragma line is redundant when the same pragma was set to the same
value earlier in the file and nothing in between could have changed it.

Conservative rules: the known state is forgotten at every `#pragma push`,
`#pragma pop`, `NAME reset`, and at every #include of a quoted file (it may
set pragmas).  Conditional blocks (#if/#else/#endif) also forget everything.
Only plain `on`/`off` forms are touched.

    python3 -I tools/dedup_pragmas.py FILE...          # report
    python3 -I tools/dedup_pragmas.py --write FILE...  # rewrite

The build must be compared afterwards (main.dol OK); the tool does not know
compiler semantics beyond the rules above.
"""
import re
import sys

PRAGMA = re.compile(r'^\s*#\s*pragma\s+(\w+)\s+(on|off)\s*$')
FORGET = re.compile(r'^\s*#\s*(pragma\s+(push|pop)\b|pragma\s+\w+\s+reset\b|include\s+"|if|ifdef|ifndef|else|elif|endif)')


def dedup(text):
    state = {}
    out = []
    removed = 0
    for line in text.split('\n'):
        m = PRAGMA.match(line)
        if m:
            name, value = m.groups()
            if state.get(name) == value:
                removed += 1
                continue
            state[name] = value
        elif FORGET.match(line):
            state = {}
        out.append(line)
    return '\n'.join(out), removed


def main(argv):
    write = '--write' in argv
    total = 0
    for path in [a for a in argv if not a.startswith('--')]:
        with open(path, encoding='utf-8', errors='surrogateescape', newline='') as f:
            text = f.read()
        new, removed = dedup(text)
        if removed:
            total += removed
            print(f'{path}: {removed}')
            if write:
                with open(path, 'w', encoding='utf-8', errors='surrogateescape', newline='') as f:
                    f.write(new)
    print(f'total {total}')


if __name__ == '__main__':
    main(sys.argv[1:])
