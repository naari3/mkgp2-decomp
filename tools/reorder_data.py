#!/usr/bin/env python3
"""Move whole data objects of a CW .o into a declared order (fakematch).

Why: GC/2.6 and older emit a TU's class data (vtables, base lists, RTTI
records, the type names) in the order their class actions come off a stack,
which for some original TUs is the reverse of what the target shows (e.g.
game/clEzMenu.cpp: clEzMenu's base list and table come before
clIntCounter's in the target, after them in every arrangement our compilers
give; docs/thread_tips.md, "The order of class tables at the end of a
unit"). This tool only moves whole
objects inside one section; the bytes of each object are the compiler's.
Approved by the user 2026-12-01 together with tools/reorder_text.py's sibling
rule (docs/matching_rules.md §0).

An object whose original place was 8-aligned and whose own size (the symbol's
st_size, not the padding after it) is a multiple of 8 keeps 8-byte alignment;
when it lands on a 4-byte boundary, 4 zero bytes go in front of it, and a run that ends its section may then grow the section.
Before relying on that, check for a file boundary there: .rodata starts
8-aligned (docs/thread_tips.md, "A type name out of order can mean two files").

The order is declared per TU and section in tools/data_order.json:

  {
    "src/game/clEzMenu.cpp": {
      ".data": ["data_804E5248_data_804E5248", "Menu801F_vtable_804E5254", ...]
    }
  }

An optional "_align4": [names] entry of the TU lists objects that keep 4-byte
alignment even though the rule above would give them 8 (game/clFlowCard.cpp:
a 40-byte string that happened to start on 8 in our object sits on a 4-byte
boundary in the target).

An optional "_align8": [names] entry does the opposite: those objects get
8-byte alignment although their size is not a multiple of 8
(game/extlib.cpp: the 12-byte id2 table sits on 8 in the target, 4 zero bytes
after the 17-byte "clSceneInterface" name that moves in front of it).

Names are object symbols after the tools/extab_user_renames.json renames. The
listed objects must be one contiguous run of the section (each object owns
the padding up to the next symbol); they are laid out again inside that run
in the listed order, and everything outside the run stays where it is. Every
moved object must keep its alignment (4 bytes, or 8 when it started on 8).
The TU is identified by every listed name of every section being an object
of that section in the object file; other objects are never touched. A
section whose size is not a multiple of 4 is padded with zeros to one (the
next unit's data starts aligned anyway).

What is rewritten: the section bytes, the value of every symbol in the
section, the offsets of relocations applied to the section, and the addends
of relocations against the section symbol (anywhere in the object).
"""
from __future__ import annotations

import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from reorder_extab import Elf  # noqa: E402

ORDER_JSON = Path(__file__).resolve().parent / "data_order.json"

STT_SECTION = 3
SHT_RELA = 4


def section_plan(elf: Elf, syms, sec_name: str, order: list[str], align4=(), align8=()):
    secs = [s for s in elf.secs if s["name"] == sec_name and s["type"] == 1]
    if len(secs) != 1:
        return None
    sec = secs[0]
    si = sec["i"]
    # A string at the end of the section has no padding after it; give the
    # section a 4-byte multiple size so that it can move in front of others.
    if sec["size"] % 4:
        pad = -sec["size"] % 4
        sec["data"] = bytes(sec["data"]) + b"\0" * pad
        sec["size"] += pad
    objs = {}
    for s in syms:
        if s["shndx"] == si and (s["info"] & 0xF) != STT_SECTION and s["name"]:
            objs.setdefault(s["value"], s)
    by_name = {s["name"]: s for s in objs.values()}
    if not set(order) <= set(by_name):
        return None
    starts = sorted(objs)
    blocks = []
    for k, start in enumerate(starts):
        end = starts[k + 1] if k + 1 < len(starts) else sec["size"]
        blocks.append({"name": objs[start]["name"], "start": start, "end": end,
                       "size": objs[start]["size"] or end - start})
    pos_of = {b["name"]: k for k, b in enumerate(blocks)}
    idx = sorted(pos_of[n] for n in order)
    if idx != list(range(idx[0], idx[0] + len(idx))):
        sys.exit(f"{sec_name}: the objects of data_order.json are not one contiguous run")
    run = [blocks[i] for i in idx]
    pos = run[0]["start"]
    for name in order:
        b = blocks[pos_of[name]]
        # The object's own size decides, not the padding it owns: a 0x37-byte
        # string that happened to start on 8 stays 4-aligned
        # (game/auto_ONKARTHIT_block.c, lbl_802EDAA4).
        align = 8 if b["start"] % 8 == 0 and b["size"] % 8 == 0 else 4
        if name in align4:
            align = 4
        if name in align8:
            align = 8
        if b["start"] % 4:
            sys.exit(f"{sec_name}: {name} would lose its alignment at {pos:#x}")
        # An 8-aligned object that lands on a 4-byte boundary gets 4 zero
        # bytes in front of it (MWCC pads the same way when it emits it there).
        pos += -pos % align
        b["new"] = pos
        pos += b["end"] - b["start"]
    if pos != run[-1]["end"]:
        # Padding made the run longer: only possible when it ends the
        # section, which then grows (to a multiple of 4).
        if pos < run[-1]["end"] or run[-1] is not blocks[-1]:
            sys.exit(f"{sec_name}: the reordered run does not fit ({pos:#x})")
        grow = pos + (-pos % 4) - sec["size"]
        sec["data"] = bytes(sec["data"]) + b"\0" * grow
        sec["size"] += grow
    for b in blocks:
        b.setdefault("new", b["start"])
    return sec, blocks


def apply(elf: Elf, syms, sec, blocks) -> None:
    si = sec["i"]

    def remap(off: int) -> int:
        for b in blocks:
            if b["start"] <= off < b["end"]:
                return off - b["start"] + b["new"]
        if off == sec["size"]:
            return off
        sys.exit(f"{sec['name']}: offset {off:#x} is outside every object")

    old = sec["data"]
    new = bytearray(len(old))
    for b in blocks:
        new[b["new"]:b["new"] + b["end"] - b["start"]] = old[b["start"]:b["end"]]
    sec["data"] = bytes(new)

    for rs in elf.secs:
        if rs["type"] != SHT_RELA:
            continue
        data = bytearray(rs["data"])
        entries = []
        for i in range(0, len(data), 12):
            off, info, addend = struct.unpack_from(">IIi", data, i)
            sym = syms[info >> 8]
            if sym["shndx"] == si and (sym["info"] & 0xF) == STT_SECTION:
                addend = remap(addend)
            if rs["info"] == si:
                off = remap(off)
            entries.append((off, info, addend))
        if rs["info"] == si:
            entries.sort(key=lambda e: e[0])
        rs["data"] = b"".join(struct.pack(">IIi", *e) for e in entries)

    st = elf.symtab()
    sd = bytearray(st["data"])
    for s in syms:
        if s["shndx"] == si and (s["info"] & 0xF) != STT_SECTION:
            struct.pack_into(">I", sd, s["idx"] * 16 + 4, remap(s["value"]))
    st["data"] = bytes(sd)


def reorder(path: Path, per_section: dict) -> bool:
    elf = Elf(path.read_bytes())
    syms = elf.symbols()
    plans = []
    align4 = set(per_section.get("_align4", ()))
    align8 = set(per_section.get("_align8", ()))
    for sec_name, order in per_section.items():
        if sec_name.startswith("_"):
            continue
        plan = section_plan(elf, syms, sec_name, order, align4, align8)
        if plan is None:
            return False
        plans.append(plan)
    for sec, blocks in plans:
        apply(elf, syms, sec, blocks)
        syms = elf.symbols()
    path.write_bytes(elf.rewrite())
    return True


def main() -> int:
    if len(sys.argv) != 2:
        sys.exit("usage: reorder_data.py <object.o>")
    path = Path(sys.argv[1])
    if not ORDER_JSON.is_file():
        return 0
    for _src, per_section in json.loads(ORDER_JSON.read_text(encoding="utf-8")).items():
        if reorder(path, per_section):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
