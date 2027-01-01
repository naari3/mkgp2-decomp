# docs/wip: drafts and working notes

Every function matches since 2026-12-01, so the near-miss drafts that lived
here (about 280 files from 2026-11: whole-TU drafts, patches against main of
their day, per-range notes, permuter shards) were removed on 2027-01-01. Git
has them: `git show b221139036:docs/wip/<path>`, or
`git ls-tree -r --name-only b221139036 docs/wip` for the list.

What is left is what other pages still point at:

| Path | Cited by |
| --- | --- |
| `notes/card/` (`mkgp2card.py`, `cardrw_host.py`, `card_feasibility.md`) | magnetic card format and the card tool; mkgp2-pc uses `mkgp2card.py` |
| `linker/` | a link test of how mwld keeps copies (docs/notes/rtti_classes.md) |
| `flip_hints/` | docs/reports/flip_hints.md |
| `classes/std_exception_STLContainer.cpp`, `real_classes/clTPLLoad.md` | docs/notes/rtti_classes.md |
| `clEnemyHitPosture/genmap.py` | docs/notes/msl_cpp.md |
| `asm-a/`, `shadowbillboard_tick/`, `notes/r1/`, `RankLog_DetermineTitle_99.71.patch`, `soundmgr_play_280lines.c` | evidence in docs/notes and docs/regalloc_patterns.md |

New drafts (a natural form of a fakematch that does not match yet, a
restoration attempt) can go here in a topic subdirectory.
