# Removing the `_pN` renames of merged TUs

`merge_tus` joined many single-function units into one TU and kept each part's
own declarations apart by suffixing them `_pN` (either `#define X X_pN` or the
suffix written into the identifiers). `tools/extab_user_renames.json` maps the
suffixed symbols back after compiling. The scripts in `tools/merged_tu/` remove
those renames without changing main.dol; every step builds and keeps a change
only if `main.dol: OK`.

- `strip_part_renames.py FILE N...` — per part: strip the suffix, define identical
  struct copies once, put the suffix back only on names whose declarations
  really differ between parts. If the only difference is the numbering of
  anonymous `@N` literals, the rename keys are renumbered.
- `merge_struct_views.py FILE TARGET SIZE BASE... [--skip NAME...] [--obj GLOBAL]`
  — merge every in-file view of one struct (BASE, BASE_pN) into one TARGET of
  SIZE bytes, member by member at their offsets. Names that differ at one
  offset take the most common real name and the other parts' accesses are
  renamed; a type that differs (signedness, pointer target) keeps the old
  view's type through a cast at the use site. Views larger than SIZE (pages
  that extend the base) are left alone.
- `renumber_literal_renames.py FILE OLD NEW` — rewrite FILE's `@N` rename keys so
  they name the same (section, offset) in NEW's object as in OLD's.
- `prune_part_renames.py FILE` — drop rename entries nothing uses any more.

`#define X X_pN` style files were handled by trying to remove each define (and
its `#undef`) one part at a time.

Done on 2026-12-02 (suffixed identifiers before -> after):
clGame.c all removed; ThinkBoxCreate.cpp 1995 -> 254; CardCreate_Page.cpp
12162 -> 455; fn_801A1798.c 11862 -> 1191 (RaceEntry merged from 23 views);
KartDriver_InitFull.c 7413 -> 2361; Sci2Card_BuildRetryReceiptLine.c 2488 ->
421; clItemBoxManager.cpp 1140 -> 810; clGameBattle.cpp 380 -> 47 defines;
PCBCheckRecv.c 229 -> 115; clsound/fn_801913B0.c 90 -> 11 (SndSlot = ClSoundVoice).

What is left are real disagreements: per-part views of one object with
different member types (ThinkBox `Read_U32`, KartDriver `Normal3D`/`obj`),
prototypes declared with different parameter types, and `self_pN` this-cast
macros. Each needs one correct type chosen by reading the users.
