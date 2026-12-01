#!/usr/bin/env python3
"""Scan committed sources for asm_fn escapes and NonMatching units.

"Matched" in dtk report.json counts every function inside an
`Object(Matching, ...)` TU — including functions written as
`asm void fn() { nofralloc ... }` (byte-identical but zero decomp value,
see docs/archive/per_fn_matching_strategy.md). This module recovers the
distinction from repo-tracked sources only, so it works both locally and
in CI:

  - asm fns:      regex scan of src/**/*.c|cpp|cp|inc for asm function
                  definitions (also `asm int Class::Method()`)
  - original:     asm that is asm in the original sources too (the SDK and
                  libraries), from tools/original_asm.json. Those are done;
                  the others are work that is left.
  - NonMatching:  Object(NonMatching, ...) entries in configure.py
  - sizes/addrs:  config/GNLJ82/symbols.txt

CLI: python tools/scan_asm_fns.py [--json]
Importable: scan_repo(root) -> dict (see below).
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any, Dict

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent

# `asm void Name(`, optionally prefixed by extern "C" / __declspec(section ...) / static / inline,
# with single- or multi-word return types (`asm unsigned char f(`, `asm struct X **f(`).
ASM_FN_RE = re.compile(
    r'^\s*(?:extern\s+"C"\s+)?(?:__declspec\([^)]*\)\s*)?(?:static\s+)?(?:inline\s+)?'
    r"asm\s+(?:[A-Za-z_]\w*(?:\s*\*+\s*|\s+))+?((?:[A-Za-z_]\w*::)*[A-Za-z_]\w*)\s*\(",
    re.MULTILINE,
)

BLOCK_COMMENT_RE = re.compile(r"/\*.*?\*/", re.DOTALL)
LINE_COMMENT_RE = re.compile(r"//[^\n]*")

NONMATCHING_RE = re.compile(
    r"Object\(\s*NonMatching\s*,\s*[\"']([^\"']+)[\"']"
)

SYM_FN_RE = re.compile(
    r"^(?P<name>\S+) = (?P<section>[.\w]+):(?P<addr>0x[0-9a-fA-F]+); "
    r"//.*type:function(?:.*size:(?P<size>0x[0-9a-fA-F]+))?"
)


def _strip_comments(text: str) -> str:
    return LINE_COMMENT_RE.sub("", BLOCK_COMMENT_RE.sub("", text))


def _load_fn_symbols(root: Path) -> Dict[str, Dict[str, int]]:
    out: Dict[str, Dict[str, int]] = {}
    sym = root / "config" / "GNLJ82" / "symbols.txt"
    if not sym.is_file():
        return out
    for line in sym.read_text(encoding="utf-8").splitlines():
        m = SYM_FN_RE.match(line)
        if not m:
            continue
        out[m.group("name")] = {
            "addr": int(m.group("addr"), 16),
            "size": int(m.group("size"), 16) if m.group("size") else 0,
        }
    return out


def load_original(root: Path = ROOT) -> Dict[str, Any]:
    """tools/original_asm.json of `root`, or this checkout's when the tree is
    older than the file (history backfill measures old trees with today's list)."""
    d = {}
    for base in (root, ROOT):
        try:
            d = json.loads((base / "tools" / "original_asm.json").read_text(encoding="utf-8"))
            break
        except (OSError, ValueError):
            continue
    return {"unit_prefixes": tuple(d.get("unit_prefixes", [])),
            "functions": set(d.get("functions", [])),
            "not_original": set(d.get("not_original", []))}


def is_original(name: str, tu: str, orig: Dict[str, Any]) -> bool:
    if name in orig["not_original"]:
        return False
    return name in orig["functions"] or tu.startswith(orig["unit_prefixes"] or ("\0",))


def _renames(root: Path) -> Dict[str, Dict[str, str]]:
    try:
        d = json.loads((root / "tools" / "extab_user_renames.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return {}
    return {k: v for k, v in d.items() if isinstance(v, dict)}


def _member_symbol(qual: str, tu: str, renames, symbols):
    """`clCab::Update` -> the symbol of that member: its mangled name starts
    with Update__5clCab; the unit's renames give the name symbols.txt uses."""
    parts = qual.split("::")
    head = parts[-1] + "__" + ("Q%d" % (len(parts) - 1) if len(parts) > 2 else "") + \
        "".join("%d%s" % (len(c), c) for c in parts[:-1])
    hits = [v.split(":")[-1] for k, v in renames.get("src/" + tu, {}).items()
            if k.startswith(head) and isinstance(v, str)]
    hits = [h for h in hits if h in symbols] or [n for n in symbols if n.startswith(head)]
    return hits[0] if len(hits) == 1 else None


def scan_repo(root: Path = ROOT) -> Dict[str, Any]:
    """{asm_fns: {name: {addr, size, tu, original}}, nonmatching_units: [tu...],
        asm_fn_count, asm_fn_code,            every asm function with an address
        original_asm_count, original_asm_code,  asm in the original sources too
        work_asm_count, work_asm_code}          asm that should become C"""
    symbols = _load_fn_symbols(root)
    orig = load_original(root)
    renames = None
    asm_fns: Dict[str, Dict[str, Any]] = {}
    src = root / "src"
    if src.is_dir():
        for path in sorted(src.rglob("*")):
            if path.suffix not in (".c", ".cpp", ".cp", ".inc"):
                continue
            text = _strip_comments(path.read_text(encoding="utf-8", errors="replace"))
            tu = path.relative_to(src).as_posix()
            for m in ASM_FN_RE.finditer(text):
                name = m.group(1)
                # a prototype (`asm void f(void);`) is not an asm body: the
                # function may be C in another unit
                depth, k = 1, m.end()
                while k < len(text) and depth:
                    depth += {"(": 1, ")": -1}.get(text[k], 0)
                    k += 1
                if text[k:k + 200].lstrip()[:1] != "{":
                    continue
                if "::" in name:
                    if renames is None:
                        renames = _renames(root)
                    name = _member_symbol(name, tu, renames, symbols) or name
                info = symbols.get(name)
                if not info:
                    # local asm helper (e.g. GetR2) — not an address-mapped
                    # function in the binary, irrelevant to matched counts
                    continue
                asm_fns[name] = {
                    "addr": info["addr"],
                    "size": info["size"],
                    "tu": tu,
                    "original": is_original(name, tu, orig),
                }
    nonmatching: list[str] = []
    cfg = root / "configure.py"
    if cfg.is_file():
        nonmatching = NONMATCHING_RE.findall(cfg.read_text(encoding="utf-8"))
    original = [v for v in asm_fns.values() if v["original"]]
    work = [v for v in asm_fns.values() if not v["original"]]
    return {
        "asm_fns": asm_fns,
        "nonmatching_units": nonmatching,
        "asm_fn_count": len(asm_fns),
        "asm_fn_code": sum(v["size"] for v in asm_fns.values()),
        "original_asm_count": len(original),
        "original_asm_code": sum(v["size"] for v in original),
        "work_asm_count": len(work),
        "work_asm_code": sum(v["size"] for v in work),
    }


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--root", type=Path, default=ROOT)
    ap.add_argument("--json", action="store_true", help="full JSON dump")
    args = ap.parse_args()
    data = scan_repo(args.root)
    if args.json:
        print(json.dumps(data, indent=2))
        return 0
    print(f"asm fns: {data['asm_fn_count']} ({data['asm_fn_code']} bytes)")
    for title, flag, n, b in (("still to become C", False, "work_asm_count", "work_asm_code"),
                              ("asm in the original too (tools/original_asm.json)", True,
                               "original_asm_count", "original_asm_code")):
        print(f" {title}: {data[n]} ({data[b]} bytes)")
        for name, v in sorted(data["asm_fns"].items(), key=lambda kv: kv[1]["addr"]):
            if v["original"] == flag:
                print(f"  0x{v['addr']:08x} {v['size']:>5}B {name}  ({v['tu']})")
    print(f"NonMatching units: {len(data['nonmatching_units'])}")
    for tu in data["nonmatching_units"]:
        print(f"  {tu}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
