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
by its rank in the section, and a data object with unique bytes (a string
literal) by its contents. extab / extabindex entries are matched by the
function they cover, so new weak functions (MSL list members, inline
destructors) may add entries. Keys that named no object before the edit are
dropped. Always rebuild main.dol afterwards.
"""
from __future__ import annotations

import json
import re
import struct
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


def extab_owners(obj: Path) -> dict[str, str]:
    """extab / extabindex `@N` -> the function its index entry covers."""
    rel = readelf(obj, "-r")
    if "'.relaextabindex'" not in rel:
        return {}
    part = rel.split("'.relaextabindex'")[1].split("Relocation section")[0]
    at = {}
    for line in part.splitlines():
        p = line.split()
        if len(p) >= 5 and re.fullmatch(r"[0-9a-f]{8}", p[0]):
            at[int(p[0], 16)] = p[4]
    places = anon_places(obj)
    out = {}
    for k, (sec, off) in places.items():
        if sec == "extabindex" and off in at:
            out[k] = at[off]
            tgt = at.get(off + 8)
            if tgt and re.fullmatch(r"@\d+", tgt):
                out[tgt] = at[off]
    return {k: places[k][0] + ":" + v for k, v in out.items() if k in places}


def anon_contents(obj: Path) -> dict[str, str]:
    """`@N` in a data section -> hex of its bytes (string literals, tables)."""
    data = obj.read_bytes()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", data, 0x2E)
    secs = [struct.unpack_from(">IIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    names = {}
    for line in readelf(obj, "-S").splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            names[m.group(2)] = int(m.group(1))
    relocs = {}  # section index -> {offset: target symbol}
    for part in readelf(obj, "-r").split("Relocation section")[1:]:
        m = re.match(r" '\.rela(\S+)'", part)
        if not m or m.group(1) not in names:
            continue
        rs = relocs.setdefault(names[m.group(1)], {})
        for line in part.splitlines():
            q = line.split()
            if len(q) >= 5 and re.fullmatch(r"[0-9a-f]{8}", q[0]):
                rs[int(q[0], 16)] = q[4]
    out = {}
    for line in readelf(obj, "-s").splitlines():
        p = line.split()
        if len(p) >= 8 and p[0].rstrip(":").isdigit() and re.fullmatch(r"@\d+", p[7]) \
                and p[6].isdigit() and int(p[2], 0) > 0:
            _, typ, _, _, off, size = secs[int(p[6])]
            if typ == 1:  # PROGBITS
                o, n = int(p[1], 16), int(p[2], 0)
                rs = relocs.get(int(p[6]), {})
                refs = ",".join(f"{r - o}={rs[r]}" for r in sorted(rs) if o <= r < o + n)
                out[p[7]] = data[off + o:off + o + n].hex() + "|" + refs
    return out


def snap_data(obj: Path) -> dict:
    return {"places": anon_places(obj), "owners": extab_owners(obj),
            "contents": anon_contents(obj)}


def load_snap(path: Path) -> tuple[dict, dict, dict]:
    d = json.loads(path.read_text())
    if "places" not in d:
        return {k: tuple(v) for k, v in d.items()}, {}, {}
    return {k: tuple(v) for k, v in d["places"].items()}, d["owners"], d.get("contents", {})


def tu_key(src: str) -> str:
    return src if src.startswith("src/") else "src/" + src


def snapshot(srcs: list[str]) -> int:
    SNAP.mkdir(parents=True, exist_ok=True)
    for src in srcs:
        with tempfile.TemporaryDirectory() as d:
            data = snap_data(compile_raw(src, d))
        (SNAP / (src.replace("/", "__") + ".json")).write_text(json.dumps(data))
        print(f"{src}: {len(data['places'])} anonymous symbols saved")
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
        old, old_owner, old_body = load_snap(snap)
        with tempfile.TemporaryDirectory() as d:
            data = snap_data(compile_raw(src, d))
        new, new_owner = data["places"], data["owners"]
        at = {v: k for k, v in new.items()}
        # Exception-table entries are matched by the function they cover
        # (new inline/weak functions add entries and shift the others).
        # A function the edit turned into a template member or a method keeps
        # its C name through the TU's rename entries.
        alias = json.loads(text).get(tu_key(src), {})
        def renamed(v):
            sec, _, fn = v.partition(":")
            return sec + ":" + alias.get(fn, fn)
        new_owner = {k: renamed(v) for k, v in new_owner.items()}
        old_owner = {k: renamed(v) for k, v in old_owner.items()}
        by_owner = {v: k for k, v in new_owner.items()}
        owned = {}
        for k, place in old.items():
            if old_owner.get(k) in by_owner:
                owned[k] = by_owner[old_owner[k]]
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
        # Last resort for data that moved (new MSL objects in the section):
        # a literal whose bytes occur once in the old and the new object.
        new_body = data.get("contents", {})
        def unique(body):
            seen = {}
            for k, v in body.items():
                seen.setdefault(v, []).append(k)
            return {v: ks[0] for v, ks in seen.items() if len(ks) == 1}
        old_u, new_u = unique(old_body), unique(new_body)
        for k, place in old.items():
            moved = place not in at or (k in old_body and new_body.get(at[place]) != old_body[k])
            if moved and k not in owned and old_body.get(k) in old_u \
                    and old_body[k] in new_u:
                owned[k] = new_u[old_body[k]]
        key = '"%s": {' % tu_key(src)
        if key not in text:
            print(f"{src}: no section in the rename json")
            continue
        start = text.index(key)
        if text.startswith("}", start + len(key)):
            # `"unit": {},` -- an empty section; searching on for "\n  }"
            # would take the next unit's keys for this one's.
            print(f"{src}: empty section in the rename json")
            continue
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
            nk = owned.get(k) or at.get(old[k])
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
        fresh[snap] = data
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
