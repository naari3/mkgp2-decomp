#!/usr/bin/env python3
"""List names in comments that no longer exist anywhere.

A comment that names `Foo_Bar` or `clFoo::Bar` after the function or type
was renamed misleads the next reader. This collects every identifier used
in code (comments stripped) under src/ and include/, plus the names in
config/GNLJ82/symbols.txt, and reports comment words shaped like a
function or type name (containing `_` with an upper-case letter, or
starting with `cl`) that appear in none of them.

Usage (repo root):
  python3 -I tools/stale_comment_names.py [FILE...]   # default: all of src/

Candidates only: a comment may name a file, a former unit or the original
game's name on purpose (`was ShellItem.c`, `formerly ...`). Lines that
say `was`, `formerly`, `renamed` or `old name` are skipped.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
STRING = re.compile(r'"(?:\\.|[^"\\\n])*"')
IDENT = re.compile(r'\b[A-Za-z_]\w*\b')
NAMEISH = re.compile(r'\b(?:[A-Za-z]\w*_\w*[A-Z]\w*|cl[A-Z]\w+)\b')
HISTORY = re.compile(r'\b(was|formerly|renamed|old name|used to)\b', re.I)


def sources():
    for base in ("src", "include"):
        for p in (ROOT / base).rglob("*"):
            if p.suffix in (".c", ".cpp", ".h", ".inc", ".hpp"):
                yield p


def main(argv: list[str]) -> int:
    known: set[str] = set()
    for p in sources():
        text = p.read_text(errors="replace")
        code = COMMENT.sub(" ", text)
        known.update(IDENT.findall(code))
        known.update(IDENT.findall(" ".join(STRING.findall(text))))
        known.add(p.stem)
    sym = ROOT / "config" / "GNLJ82" / "symbols.txt"
    if sym.exists():
        for line in sym.read_text().splitlines():
            known.add(line.split("=", 1)[0].strip())
    files = [Path(a) for a in argv] or sorted(p for p in (ROOT / "src").rglob("*")
                                             if p.suffix in (".c", ".cpp", ".inc"))
    for f in files:
        text = f.read_text(errors="replace")
        for m in COMMENT.finditer(text):
            body = m.group(0)
            start = text.count("\n", 0, m.start()) + 1
            for i, line in enumerate(body.split("\n")):
                if HISTORY.search(line):
                    continue
                for w in NAMEISH.findall(line):
                    if w not in known and not w.startswith(("lbl_", "fn_", "sub_")):
                        rel = f.resolve().relative_to(ROOT)
                        print(f"{rel}:{start + i}: {w}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
