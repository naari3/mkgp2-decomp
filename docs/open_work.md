# Open work, cut for parallel agents

State of `main` on 2026-12-01 (`31c84e6`): 7605 of 7612 functions matched.
Sections A and B were regenerated that day; section C still carries the
2026-11-12 numbers. Regenerate before relying on them:
`build/GNLJ82/report.json` after a build,
`python3 tools/nonmatching_check.py`, `python3 tools/restoration.py`,
`python3 tools/port_readiness.py`. Rules: `AGENTS.md` and
`docs/matching_rules.md`. PC port work is listed in naari3/mkgp2-pc,
`docs/port/open_work.md`.

Check the open `[unit-claim]` issues before taking a row: several of the
remaining units are claimed.

## How to run pieces in parallel

- **One unit = one piece = one claim = one agent.** Every row of the tables
  in sections A and B names a unit; rows marked "(same unit)" belong to the
  agent that has the unit.
- Two agents on different units do not touch the same source file. They do
  meet in the shared lists (`configure.py`, `config/GNLJ82/splits.txt`,
  `symbols.txt`, `tools/extab_user_renames.json`, `tools/extab_order.json`)
  and in shared headers under `include/game/types/`. So: small commits,
  rebase right before the full build, land one unit at a time, and never
  reformat those files.
- A fix often turns out to be TU ownership (a pool, a merge of over-split
  units). The moment a piece needs a second unit, claim that one too, or stop
  and write the finding into `docs/gave_up.md` if it is claimed by someone
  else.
- Pieces that are NOT independent are called out under each table.
- Hard part first: these functions are what several rounds of threads and
  sweeps left. Read the function's row in `docs/gave_up.md` and its draft in
  `docs/wip/` before anything else, and diagnose with the compiler tools
  (`AGENTS.md` section 5) instead of permuting. Blind sweeps (pragma x
  declaration order x permuter, about 1950 runs) gave 2 matches on this
  project.

## A. Functions below 100 % (7 functions in 6 units)

`%` is objdiff's fuzzy match of what is on `main`; "draft" is the best
unlanded draft named in the function's `docs/gave_up.md` row (every function
here has a row). A unit with any function below 100 % is `NonMatching` in
`configure.py`: the build links the original object for it, so check the
function with objdiff (`ninja` then the report, or `objdiff-cli diff`), not
with `main.dol: OK`, until the whole unit matches and its flag is flipped.

| Unit (claim path under `src/`) | Function | % on main | Insns | What is left | Draft | Claim (2026-12-01) |
| --- | --- | --- | --- | --- | --- | --- |
| game/clFlowCourse | `clFlowCourse_Update` | 99.89 | 1588 | Register numbers only, 24 operands at 5 places: the `selected % 2 + extra` r3/r4/r5 swap, an int-to-float conversion (r4/r5), an FPR triple (f1/f2/f3) and one address pair (r6/r7) | on main | none |
| (same unit) | `clFlowCourse_Dtor` | 99.62 | 172 | The same `selected % 2 + extra` swap; the rule is known (`extra` must be a backend temp), the source form is not | on main | none |
| game/kartmove/KartMovement_CollisionUpdate | `KartMovement_CollisionUpdate` | 96.96 | 960 | Draft 99.71: all opcodes align, 29 words of FPR numbering in the velocity rotation; one extra weak destructor in extab | `docs/wip/nearmiss/KartMovement_CollisionUpdate.cpp` | #6398 |
| game/dlistutil/fn_80184928 | `fn_80184928` | 98.66 | 383 | Saved-register numbering only (all 383 opcodes align, 70 operands in the named-matrix draft at 98.77); a rank-2 scheduler tie in stack-address discovery order | `docs/wip/dlistutil_fn_80184928/` | none |
| game/KartController_Update | `KartController_Update` | 97.61 | 1179 | Draft 98.02: same length; FPR colouring of shared matrix coefficients in four matrix products and two transformed points; extab/extabindex 85.7/66.7 | `docs/wip/nearmiss/KartController_Update.cpp` | #6396 |
| game/PCBCommBroadcast | `PCBComm_BuildBroadcastSlot` | 89.29 | 311 | Draft: 12 register-only instructions in the 18 bitfield stores of the header word | `docs/wip/pcbcomm_broadcast/` | #6383 |
| game/fn_801DEF94 | `fn_801E1870` | 79.84 | 273 | Same length; scheduling of the `self->rot = m` copy (float and word copies interleave differently) and the f0/f1 pair after it. The unit also cannot flip yet: weak-function order, `docs/notes/msl_cpp.md` | none | none |

Units where every function is at 100 % but the unit is still `NonMatching`
(flipping the flag breaks `main.dol`; they do not change the function count):

| Unit | Functions | What is left |
| --- | --- | --- |
| game/Normal3DScale | 1 | extab 95.7 %, extabindex 66.7 % |
| game/fn_801BAA88 | 67 | extab / extabindex (MSL C++ unit) |
| game/anon_8021BC44_nm1 | 13 | extab / extabindex |
| game/fn_801B7EF8 | 18 | report shows code and data at 100 %, the linked `main.dol` still differs (tried 2026-12-01); cause not looked for |
| game/fn_801DEF94 | 98 | `fn_801E1870` above, then weak-function order and extab |

`game/clFlowCourse`: one agent for both functions, they share the difference.

## B. Game functions that are still inline asm (27 functions in 14 units)

The report counts these as matched, because the asm assembles to the right
bytes. Each has an equivalent C side under `NON_MATCHING` for the PC port
(`docs/nonmatching_c.md`). Matching one for real means: the C reaches 100 %,
then the guard and the asm are deleted together. `%` is the C side against
the target, `python3 tools/nonmatching_check.py` on 2026-12-01.

| Unit | Functions (% of the C side) | Claim (2026-12-01) |
| --- | --- | --- |
| game/RaceHud_80147470_tail | `fn_80147900` 99.52, `fn_80148A44` 92.29 | none |
| game/CGameCoin_8012BF5C | `CGameCoin_Update` 99.30 | none |
| game/ItemEffectBus | `ItemEffectBus_ApplyItemEventClear` 98.45 | none |
| game/KartDriver_InitFull | `KartDriver_InitFull` 96.26 | #6400 |
| game/TornadoItem | `Tornado_FlightTick` 96.27, `TornadoItem_HoldTick` 95.59 | none |
| game/VSMode_FrameUpdate | `VSMode_FrameUpdate` 94.59 | none |
| game/Sci2Card_BuildRetryReceiptLine | `card_rw_state_machine` 93.56, `card_rw_state_machine_short` 93.37, `card_read_state_machine` 62.19 | none |
| game/TornadoEffect | `TornadoEffect_ComposeRenderMatrix` 92.70 | none |
| game/csAnim | `fn_8013AE20` 90.48 | none |
| game/clsound/fn_801913B0 | `SoundMgr_Play` 88.59 | #6399 |
| game/CardSave_Tick_CaptureAndStart | `CardSave_Tick_CaptureAndStart` 82.97 | none |
| game/auto_ONKARTHIT_block | `KartItem_Tick` 98.68, `KartItem_PerFrameStep` 98.14, `KartItem_OnKartHit` 96.53, `CarObject_MainUpdate` 80.61, and six two-instruction this-adjusting thunks / getters at 0 (`fn_8005249C`, `KartItem_TryDropCoinsAndPlaySE_AdjThunk`, `fn_800524AC`, `fn_800524B4`, `KartItem_PlayHitSE_DifferentVictim_AdjThunk`, `KartItem_ApplyEffectToVictim_AdjThunk`) | none |
| game/card_save_trigger | `card_save_trigger` 21.58 | none |
| game/ZoneList | `fn_801232E0` 7.36 | none |

Independent of each other, one unit per agent. `game/auto_ONKARTHIT_block`
is ten functions in one unit, the largest piece of the project, with
`CarObject_MainUpdate` in it; give it one agent and plenty of time. Drafts
and hand-off notes: `docs/gave_up.md` section "Still inline asm", `docs/wip/`,
`docs/archive/drafts/`.

## C. Source restoration (matched already; the form is not the original's)

`python3 tools/restoration.py` on 2026-11-12, also on the Pages site
(<https://naari3.github.io/mkgp2-decomp/restoration.html>). Every change here
must leave `main.dol` byte-identical, and must be checked on a unit that is
`Matching`.

| Measure | Now | Piece size | Parallel? |
| --- | --- | --- | --- |
| Vtables the compiler emits from a real class | 257 of 416 (159 hand-written arrays left) | one class family per agent; recipe `docs/notes/rtti_classes.md`, list `python3 tools/rtti_classes.py` | Yes, one unit-claim per unit. onmokoworks converts these in rounds and posts each family on the board: read the board and the claims before picking a family |
| Type names with one definition | 3490 of 3820 (330 names, 770 extra copies) | one type name per commit; `tools/struct_merge.py`, `tools/struct_dedup.py`, `docs/notes/struct_dedup.md` | Poorly. Each merge edits many units and a shared header; run ONE agent on this, in batches, and announce batches on the board |
| Members still called `unk_` / `field_` | 762 | one struct per agent | Yes per struct, but a rename touches every user of the header: land quickly, small commits |
| Accesses by byte offset | 3022 | one unit per agent (replace `*(T *)((char *)p + N)` by a typed member; must stay 100 %) | Yes, by unit, with a claim |
| Functions with a name | 4281 of 7611 | one unit or one class per agent | Conflict-prone: every rename edits `config/GNLJ82/symbols.txt`. Batch by address range, one agent per range, rebase before each push |
| Source units still named by address | 813 of 2122 | follows naming | Same as naming; a unit rename also edits `configure.py` and `splits.txt` |
| Data symbols with a name | 979 of 32393 | by owning unit | Same as naming |
| Marked fakematches | 75 comments in `src/` | one function per agent: find the natural form (`docs/matching_rules.md` section 3) | Yes, by unit, with a claim |

The PC port benefits most from the first row (each real class removes a
piece of the port's C++ ABI bridge) and from typed members.

## Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc.
