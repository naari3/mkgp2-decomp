#!/usr/bin/env python3
"""List file-local by-value wrappers: the triple

    extern void X(..., Vec *, ...);           (optional)
    static inline void X_ByValue...(..., Vec v, ...) { X(..., &v, ...); }
    #define X X_ByValue...

that MWCC callers of a by-address function keep (docs/notes/port_abi.md).
include/game/byvalue/X.h holds the shared copy for some functions; a unit
whose wrapper has the same shape can include that header instead (the
helper's parameter names and a `void *` first parameter do not matter,
see thread_tips "include/game/byvalue/").

Usage (repo root):
  python3 -I tools/byvalue_wrappers.py [FILE...]    # default: all of src/
  python3 -I tools/byvalue_wrappers.py --summary    # count per function

Each line: file:line, the function, and "header" when include/game/byvalue/
already has one for it. A wrapper that is not a plain forward (it does more
than call X once) is skipped, and so is one under `#ifndef __MWERKS__` or
in the #else of `#ifdef __MWERKS__` (the host build's view; MWCC passes the
struct by value there). Check each change with the full build: a unit
that calls X both by value and by address cannot use the header's #define.
"""
from __future__ import annotations

import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HDR = ROOT / "include" / "game" / "byvalue"

WRAP = re.compile(
    r"^static inline [\w ]+?\*?\s*(?P<name>\w+?)_ByValue\w*\s*\((?:[^()]|\([^()]*\))*\)\s*\{\s*"
    r"(?:return\s+)?(?P=name)\s*\([^;]*\);\s*\}\s*$", re.M)


def scan(path: Path):
    text = path.read_text(errors="replace")
    for m in WRAP.finditer(text):
        name = m.group("name")
        rest = text[m.end():m.end() + 400]
        if not re.search(rf"#define\s+{name}\s+{name}_ByValue\w*", rest):
            continue
        line = text.count("\n", 0, m.start()) + 1
        # Host-only blocks (`#ifndef __MWERKS__`, or the #else of
        # `#ifdef __MWERKS__`) are the host build's view: under MWCC those
        # units pass the struct by value to the extern itself.
        if host_only(text, m.start()):
            continue
        yield line, name


def host_only(text: str, pos: int) -> bool:
    stack: list[str] = []   # per open #if: "mw", "host" or "other"
    for raw in text[:pos].splitlines():
        s = raw.strip()
        if not s.startswith("#"):
            continue
        d = s[1:].strip()
        if d.startswith(("ifdef", "ifndef", "if")):
            mw = "__MWERKS__" in d
            neg = d.startswith("ifndef") or "!" in d
            stack.append(("host" if neg else "mw") if mw else "other")
        elif d.startswith(("elif", "else")) and stack:
            top = stack[-1]
            stack[-1] = {"mw": "host", "host": "mw"}.get(top, "other") if d.startswith("else") else "other"
        elif d.startswith("endif") and stack:
            stack.pop()
    return "host" in stack


def main(argv: list[str]) -> int:
    summary = "--summary" in argv
    files = [Path(a) for a in argv if not a.startswith("--")]
    if not files:
        files = sorted(p for p in (ROOT / "src").rglob("*") if p.suffix in (".c", ".cpp"))
    have = {p.stem for p in HDR.glob("*.h")}
    count: Counter[str] = Counter()
    for f in files:
        for line, name in scan(f):
            count[name] += 1
            if not summary:
                rel = f.resolve().relative_to(ROOT) if f.is_absolute() or f.exists() else f
                print(f"{rel}:{line}: {name}{'  header' if name in have else ''}")
    if summary:
        for name, n in count.most_common():
            print(f"{n:4} {name}{'  header' if name in have else ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
