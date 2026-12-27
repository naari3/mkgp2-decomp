#!/usr/bin/env python3
"""Drop leftover `@N` keys of units in tools/extab_user_renames.json.

Since 2026-12-27 tools/postprocess_extab_user.py names the compiler's
anonymous symbols (exception tables, strings, tables, literals) itself, from
the split target object, so the json needs no `"@N": "name"` keys; before
that they had to be renumbered after every edit, which is where this tool's
name comes from. Keys with a prefix (`active:`, `extern:`, `global:`) and
the keys of units in tools/data_order.json still do something and are kept.

Usage (repo root):
  python3 -I tools/extab_renumber.py src/game/Foo.cpp [...]     # report
  python3 -I tools/extab_renumber.py src/game/Foo.cpp --write   # remove
  python3 -I tools/extab_renumber.py --all [--write]
Exit code 1 when a report finds keys to remove.
"""
import argparse
import json
import os
import re
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RENAMES = ROOT / "tools" / "extab_user_renames.json"
BUILD = ROOT / "build" / "GNLJ82"
READELF = ROOT / "build" / "binutils" / "powerpc-eabi-readelf"


def src_to_obj(src: str) -> tuple[Path, Path]:
    rel = Path(src).with_suffix(".o")
    if rel.parts[0] != "src":
        raise SystemExit(f"{src}: expected a path under src/")
    built = BUILD / rel
    target = BUILD / "obj" / Path(*rel.parts[1:])
    return built, target


def mwcc_command(built: Path, outdir: str) -> str:
    out = subprocess.run(["ninja", "-t", "commands", str(built.relative_to(ROOT))],
                         cwd=ROOT, capture_output=True, text=True)
    if out.returncode != 0 or not out.stdout.strip():
        raise SystemExit(f"ninja has no command for {built}: {out.stderr.strip()}")
    cmd = out.stdout.strip().splitlines()[-1]
    first = cmd.split(" && ")[0]
    if "mwcceppc" not in first:
        raise SystemExit(f"unexpected compile command: {first[:200]}")
    # -o <dir> -> scratch dir; the object keeps its basename.
    first = re.sub(r"(-o\s+)(\S+)", lambda m: m.group(1) + shlex.quote(outdir), first, count=1)
    # The .d file goes next to -o; keep -MMD harmless.
    return first


def readelf(path: Path, flag: str) -> str:
    return subprocess.run([str(READELF), flag, "-W", str(path)], capture_output=True,
                          text=True, check=True).stdout


def section_names(path: Path) -> dict[int, str]:
    names = {}
    for line in readelf(path, "-S").splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            names[int(m.group(1))] = m.group(2)
    return names


def symbols(path: Path):
    """[(value, size, type, ndx, name)]"""
    out = []
    for line in readelf(path, "-s").splitlines():
        p = line.split()
        if len(p) >= 8 and p[0].rstrip(":").isdigit():
            try:
                val = int(p[1], 16)
            except ValueError:
                continue
            ndx = int(p[6]) if p[6].isdigit() else -1
            out.append((val, int(p[2], 0) if p[2].isdigit() else 0, p[3], ndx, p[7]))
    return out


def symbol_sections(path: Path) -> dict[str, str]:
    """{local @N name: section name} for a raw object."""
    secs = section_names(path)
    return {n: secs.get(nd, "?") for _, _, _, nd, n in symbols(path) if n.startswith("@")}


def is_anon(key: str) -> bool:
    return re.fullmatch(r"@\d+", key) is not None


def extabindex_entries(path: Path) -> list[tuple[str, str, str]]:
    """[(function, extab symbol, extabindex symbol)] in entry order."""
    secs = section_names(path)
    idx_sec = next((i for i, n in secs.items() if n == "extabindex"), None)
    tab_sec = next((i for i, n in secs.items() if n == "extab"), None)
    if idx_sec is None:
        return []
    syms = symbols(path)
    idx_at = {v: n for v, _, t, nd, n in syms if nd == idx_sec and t == "OBJECT"}
    tab_at = {v: n for v, _, t, nd, n in syms if nd == tab_sec and t == "OBJECT"}
    relocs: dict[int, tuple[str, int]] = {}
    cur = False
    for line in readelf(path, "-r").splitlines():
        if line.startswith("Relocation section"):
            cur = "'.relaextabindex'" in line or "'.rela.extabindex'" in line
            continue
        if not cur:
            continue
        p = line.split()
        if len(p) >= 5 and re.fullmatch(r"[0-9a-f]{8}", p[0]):
            name = p[4]
            add = int(p[6], 16) if len(p) >= 7 and p[5] == "+" else 0
            relocs[int(p[0], 16)] = (name, add)
    out = []
    for off in sorted(o for o in relocs if o % 12 == 0):
        fn, _ = relocs[off]
        tab_name, tab_add = relocs.get(off + 8, ("?", 0))
        if tab_name == "extab":  # section-relative reloc
            tab_name = tab_at.get(tab_add, "?")
        out.append((fn, tab_name, idx_at.get(off, "?")))
    return out


def droppable(src: str, renames: dict) -> list[str]:
    """The @N keys of the unit that the build derives by itself."""
    if src in json.loads((ROOT / "tools" / "data_order.json").read_text(encoding="utf-8")):
        return []
    return [k for k, v in renames.get(src, {}).items()
            if is_anon(k) and not v.startswith(("active:", "extern:", "global:"))]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src", nargs="*")
    ap.add_argument("--all", action="store_true", help="every unit in the json")
    ap.add_argument("--write", action="store_true")
    a = ap.parse_args()
    text = RENAMES.read_text(encoding="utf-8")
    renames = json.loads(text)
    units = [k for k in renames if k.startswith("src/")] if a.all else [Path(s).as_posix() for s in a.src]
    if not units:
        ap.error("give a source path or --all")
    stale = 0
    for src in units:
        keys = droppable(src, renames)
        if not keys:
            if not a.all:
                print(f"{src}: ok")
            continue
        stale += 1
        print(f"{src}: {len(keys)} @N keys {'removed' if a.write else 'not needed'}")
        if a.write:  # edited as text, so the rest of the file keeps its form
            start = text.index(f'"{src}": {{')
            end = text.index("}", start)
            block = text[start:end]
            for k in keys:
                block = re.sub(r'\n    "%s": "[^"\n]*",?' % k, "", block)
            text = text[:start] + re.sub(r",(\s*)$", r"\1", block) + text[end:]
    if a.write and stale:
        json.loads(text)
        RENAMES.write_text(text, encoding="utf-8")
    return 1 if stale and not a.write else 0


if __name__ == "__main__":
    sys.exit(main())
