#!/usr/bin/env python3
"""Carry the `@N` keys of tools/extab_user_renames.json across a source edit
that does not change the emitted bytes (renames, header moves, type merges).

Why: CW numbers its anonymous objects `@N` (string literals, pooled floats,
extab entries) with a counter that every declaration, inline function or
literal in the TU and its headers advances. A refactor that keeps the code
byte-identical still renumbers them, and the TU's `"@547": "global:foo"` /
`"@12": "@etb_..."` entries then name the wrong objects, so main.dol breaks.
tools/extab_renumber.py fixes only the extab entries; this tool maps every
`@N` key through the object's layout: an anonymous symbol is identified by
(section, offset), which a byte-identical edit keeps.

Usage (repo root, after configure.py):
  python3 tools/at_label_remap.py snapshot src/game/Foo.cpp [more TUs]   # before the edit
  ... edit sources / headers ...
  python3 tools/at_label_remap.py apply src/game/Foo.cpp [more TUs]      # dry run
  python3 tools/at_label_remap.py apply --write src/game/Foo.cpp ...
Snapshots live in build/at_label_snapshots/. `apply` refuses a TU whose
remapped key has no symbol at the same place (the edit changed the bytes),
unless the TU keeps the same number of anonymous symbols per section; then a
key whose place moved (a dropped weak vtable shifted the section) is matched
by its rank in the section. Always rebuild main.dol afterwards.
"""
from __future__ import annotations

import json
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
SNAP = ROOT / "build" / "at_label_snapshots"


def compile_raw(src: str, outdir: str) -> Path:
    built = BUILD / Path(src).with_suffix(".o")
    out = subprocess.run(["ninja", "-t", "commands", str(built.relative_to(ROOT))],
                         cwd=ROOT, capture_output=True, text=True)
    if out.returncode != 0 or not out.stdout.strip():
        raise SystemExit(f"ninja has no command for {built}: {out.stderr.strip()}")
    first = out.stdout.strip().splitlines()[-1].split(" && ")[0]
    if "mwcceppc" not in first:
        raise SystemExit(f"unexpected compile command: {first[:200]}")
    first = re.sub(r"(-o\s+)(\S+)", lambda m: m.group(1) + shlex.quote(outdir), first, count=1)
    r = subprocess.run(first, shell=True, cwd=ROOT, capture_output=True, text=True)
    obj = Path(outdir) / built.name
    if r.returncode != 0 or not obj.exists():
        raise SystemExit(f"{src}: compile failed\n{r.stdout[-2000:]}{r.stderr[-2000:]}")
    return obj


def readelf(path: Path, flag: str) -> str:
    return subprocess.run([str(READELF), flag, "-W", str(path)], capture_output=True,
                          text=True, check=True).stdout


def anon_places(obj: Path) -> dict[str, tuple[str, int]]:
    secs = {}
    for line in readelf(obj, "-S").splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            secs[int(m.group(1))] = m.group(2)
    out = {}
    for line in readelf(obj, "-s").splitlines():
        p = line.split()
        if len(p) >= 8 and p[0].rstrip(":").isdigit() and re.fullmatch(r"@\d+", p[7]):
            if p[6].isdigit():
                out[p[7]] = (secs.get(int(p[6]), "?"), int(p[1], 16))
    return out


def tu_key(src: str) -> str:
    return src if src.startswith("src/") else "src/" + src


def snapshot(srcs: list[str]) -> int:
    SNAP.mkdir(parents=True, exist_ok=True)
    for src in srcs:
        with tempfile.TemporaryDirectory() as d:
            places = anon_places(compile_raw(src, d))
        (SNAP / (src.replace("/", "__") + ".json")).write_text(json.dumps(places))
        print(f"{src}: {len(places)} anonymous symbols saved")
    return 0


def apply(srcs: list[str], write: bool) -> int:
    text = RENAMES.read_text()
    bad = 0
    fresh = {}
    for src in srcs:
        snap = SNAP / (src.replace("/", "__") + ".json")
        if not snap.exists():
            print(f"{src}: no snapshot, run `snapshot` on the unedited tree first")
            bad = 1
            continue
        old = {k: tuple(v) for k, v in json.loads(snap.read_text()).items()}
        with tempfile.TemporaryDirectory() as d:
            new = anon_places(compile_raw(src, d))
        at = {v: k for k, v in new.items()}
        # Fallback: a weak object the linker drops anyway (an inline class's
        # vtable another unit emits) can vanish and shift the offsets after
        # it; match those by their rank among the section's anonymous symbols.
        def ranks(places):
            out = {}
            for sec in {v[0] for v in places.values()}:
                ks = sorted((v[1], k) for k, v in places.items() if v[0] == sec)
                out.update({k: (sec, i) for i, (_, k) in enumerate(ks)})
            return out
        old_rank, new_rank = ranks(old), ranks(new)
        by_rank = {v: k for k, v in new_rank.items()}
        if len(old_rank) == len(new_rank):
            for k, place in old.items():
                if place not in at and old_rank[k] in by_rank:
                    at[place] = by_rank[old_rank[k]]
        key = '"%s": {' % tu_key(src)
        if key not in text:
            print(f"{src}: no section in the rename json")
            continue
        start = text.index(key)
        end = text.index("\n  }", start)
        sec = text[start:end]
        changed, missing, stale = 0, [], 0

        def sub(m):
            nonlocal changed, stale
            k = m.group(2)
            if k not in old:
                # A stale key names no object before the edit; after the
                # renumbering it could name a real one, so drop it.
                stale += 1
                return m.group(1) + '"\0STALE":'
            nk = at.get(old[k])
            if nk is None:
                missing.append(k)
                return m.group(0)
            if nk != k:
                changed += 1
            return m.group(1) + '"' + nk + '":'

        sec2 = re.sub(r'(\n\s+)"(@\d+)":', sub, sec)
        sec2 = re.sub(r'\n\s+"\0STALE":[^\n]*', '', sec2)
        sec2 = re.sub(r',(\s*)$', r'\1', sec2)
        if missing:
            print(f"{src}: REFUSED, no symbol at the old place for {', '.join(missing[:8])}")
            bad = 1
            continue
        print(f"{src}: {changed} keys renumbered" + (f", {stale} stale keys dropped" if stale else ""))
        text = text[:start] + sec2 + text[end:]
        fresh[snap] = new
    if write and not bad:
        json.loads(text)
        RENAMES.write_text(text)
        # The json now uses the new numbers: re-base the snapshots so a
        # second `apply` is a no-op instead of renumbering again.
        for snap, places in fresh.items():
            snap.write_text(json.dumps(places))
    return bad


def main() -> int:
    args = sys.argv[1:]
    if not args or args[0] not in ("snapshot", "apply"):
        print(__doc__)
        return 2
    if args[0] == "snapshot":
        return snapshot(args[1:])
    write = "--write" in args
    return apply([a for a in args[1:] if a != "--write"], write)


if __name__ == "__main__":
    sys.exit(main())
