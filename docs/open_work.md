# Open work, cut for parallel agents

State of `main` on 2026-11-12 (`db78988`), written 2026-11-30 for
contributors who run many agents at once. Regenerate the numbers before
relying on them: `build/GNLJ82/report.json` after a build,
`python3 tools/nonmatching_check.py --list`, `python3 tools/restoration.py`,
`python3 tools/port_readiness.py`. Rules: `AGENTS.md` and
`docs/matching_rules.md`. PC port work is listed in naari3/mkgp2-pc,
`docs/port/open_work.md`.

naari3's own threads stopped matching at 7518 of 7612 functions on
2026-11-11; nothing below is being worked on by them. Check the open
`[unit-claim]` issues anyway: onmokoworks's workers are active.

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
- Hard part first: these 94 functions are what several rounds of threads and
  sweeps left. Read the function's row in `docs/gave_up.md` and its draft in
  `docs/wip/` before anything else, and diagnose with the compiler tools
  (`AGENTS.md` section 5) instead of permuting. Blind sweeps (pragma x
  declaration order x permuter, about 1950 runs) gave 2 matches on this
  project.

## A. Functions below 100 % (94 functions in 81 units)

`%` is objdiff's fuzzy match in the report. "row" means `docs/gave_up.md` has
an entry with what is left and where the draft is (92 of the 94 do). A unit
with any function below 100 % is `NonMatching` in `configure.py`: the build
links the original object for it, so check the function with objdiff
(`ninja` then the report, or `objdiff-cli diff`), not with `main.dol: OK`,
until the whole unit matches and its flag is flipped.

### Card, cabinet link, input (13 functions, 10 units)

| Unit (claim path under `src/`) | Function | % | Bytes | `gave_up.md` | Also in this unit |
| --- | --- | --- | --- | --- | --- |
| game/JvsInputPoll | `JvsInput_PollAndUpdate` | 94.68 | 692 | row |  |
| game/Sci2Card_Tick | `Sci2Card_Tick` | 99.72 | 1664 | row |  |
| game/PCBCommBroadcast | `PCBComm_BuildBroadcastSlot` | 89.29 | 1052 | row |  |
| game/PCBCheckRecv | `PCBComm_Process` | 99.95 | 1184 | row |  |
| game/CardSaveData_Parser | `Card_VerifyChecksum` | 96.49 | 564 | row |  |
| game/CardData_InitDefaults | `CardData_InitDefaults` | 99.92 | 872 | row |  |
| game/Sci2Card_BuildRetryReceiptLine | `card_force_backup_now` | 84.14 | 904 | row | asm with NON_MATCHING C: card_rw_state_machine_short, card_rw_state_machine, card_read_state_machine |
| game/NameCheck_CardName | `NameCheck_ScanBannedWords` | 99.87 | 7336 | row |  |
| game/RankLog | `get_title_name` | 98.38 | 532 | row |  |
| (same unit) | `get_title_name_global` | 98.09 | 544 | row |  |
| game/FlowCardCheck_nm2 | `fn_80234840` | 95.35 | 1692 | row |  |
| (same unit) | `fn_802353EC` | 99.97 | 2108 | row |  |
| (same unit) | `fn_80236CDC` | 99.29 | 1548 | row |  |

### Effects and items (12 functions, 12 units)

| Unit (claim path under `src/`) | Function | % | Bytes | `gave_up.md` | Also in this unit |
| --- | --- | --- | --- | --- | --- |
| game/ExplosionTumble_Init | `ExplosionTumble_Init` | 98.90 | 1736 | row |  |
| game/ItemEffectImpact_TryArmInit | `ItemEffectImpact_TryArmInit` | 99.82 | 1644 | row |  |
| game/ShadowAreaMgr | `ShadowAreaMgr_QueryPoint` | 86.64 | 336 | row |  |
| game/KartFxExhaustRay | `EffectVfx10_KartTrail_Tick` | 99.82 | 1140 | row |  |
| game/EffectItemChainIndicator_Tick | `EffectItemChainIndicator_Tick` | 99.70 | 2644 | row |  |
| game/EffectDustBurst4 | `Effect_DustBurst4_Update` | 98.43 | 856 | row |  |
| game/CoinJumpFx | `CoinJumpFx_UpdateParticleGrid` | 99.31 | 1068 | row |  |
| game/HomingMarkerUpdate | `fn_80172948` | 96.08 | 2920 | row |  |
| game/DNStartDino | `fn_80229998` | 99.19 | 596 | row |  |
| game/EnemyFace | `fn_8022ACE4` | 99.45 | 1132 | row |  |
| game/ItemSelectState | `fn_802386E0` | 97.44 | 672 | row |  |
| game/ItemAliasSpriteDraw | `fn_8023D2B8` | 97.93 | 416 | row |  |

### Kart physics, AI, terrain (17 functions, 16 units)

| Unit (claim path under `src/`) | Function | % | Bytes | `gave_up.md` | Also in this unit |
| --- | --- | --- | --- | --- | --- |
| game/Terrain_GetGroundHeight | `Terrain_GetGroundHeightWithPenetration` | 98.91 | 1176 | row |  |
| game/Terrain_WallEdgeTest | `Terrain_WallEdgeTest` | 99.42 | 632 | row |  |
| game/QuadFrame_FromCornerPtrs | `QuadFrame_FromCornerPtrs` | 93.97 | 1096 | row |  |
| game/SpecialFaceMesh_Raycast | `SpecialFaceMesh_Raycast` | 94.25 | 396 | row |  |
| (same unit) | `SpecialFace_RaycastSegment` | 96.16 | 1140 | row |  |
| game/kartmove/fn_8019ADF4 | `fn_8019ADF4` | 96.07 | 652 | row |  |
| game/kartmove/KartMovement_CollisionUpdate | `KartMovement_CollisionUpdate` | 96.96 | 3840 | row |  |
| game/kartmove/KartMovement_PhysicsStep | `KartMovement_PhysicsStep` | 99.58 | 5240 | row |  |
| game/kartmove/carobject | `KartMovement_Init` | 99.76 | 1972 | row |  |
| game/KartController_Update | `KartController_Update` | 97.61 | 4716 | row |  |
| game/AI_UpdatePerFrameState | `AI_UpdatePerFrameState` | 98.28 | 2368 | row |  |
| game/AI_SystemDtor | `AI_SystemDtor` | 99.53 | 408 | row |  |
| game/PhysicsState_KartCollisionCheck | `PhysicsState_KartCollisionCheck` | 99.39 | 1376 | row |  |
| game/PhysicsState_WallCollisionCheck | `PhysicsState_WallCollisionCheck` | 99.94 | 1712 | row |  |
| game/KartPhysics_ApplyCollisionForce | `KartPhysics_ApplyCollisionForce` | 98.71 | 896 | row |  |
| game/AI_CalcRivalAvoidance | `AI_CalcRivalAvoidance` | 98.49 | 1256 | row |  |
| game/KartPhysics_GroundedMovement | `KartPhysics_GroundedMovement` | 98.46 | 4752 | - |  |

### Libraries (triforce, THP, HSD) (16 functions, 13 units)

| Unit (claim path under `src/`) | Function | % | Bytes | `gave_up.md` | Also in this unit |
| --- | --- | --- | --- | --- | --- |
| triforce/jvsio | `fn_80283154` | 98.36 | 3304 | row |  |
| (same unit) | `fn_802854B0` | 99.88 | 392 | row |  |
| triforce/random_nm1 | `fn_802867B8` | 95.23 | 172 | row |  |
| (same unit) | `fn_80286864` | 92.98 | 208 | row |  |
| triforce/ambackup_nm2 | `BackupReadRecord` | 97.46 | 668 | row |  |
| triforce/amnet_nm3 | `fn_8028CB64` | 96.55 | 284 | row |  |
| triforce/amnet_setup_nm | `fn_8028D8CC` | 99.25 | 4572 | row |  |
| triforce/amsrv_nm1 | `fn_80291134` | 98.97 | 232 | row |  |
| triforce/acsocket_nm2 | `acModifyMyIPaddr` | 97.88 | 312 | row |  |
| triforce/acsocket_nm3 | `acInetAddr` | 97.26 | 292 | row |  |
| triforce/acsocket_nm4 | `acConnect` | 97.85 | 372 | row |  |
| triforce/acsocket_nm5 | `acBind` | 97.65 | 340 | row |  |
| (same unit) | `acAccept` | 96.60 | 444 | row |  |
| triforce/acsocket_nm6 | `fn_80292AD8` | 93.42 | 292 | row |  |
| thp/THPDec | `fn_80299D58` | 99.01 | 1580 | row |  |
| sysdolphin/baselib/lobj_nm1 | `HSD_LObjSetupInit` | 99.07 | 3016 | row |  |

### Scenes, HUD, sprites, flow (36 functions, 30 units)

| Unit (claim path under `src/`) | Function | % | Bytes | `gave_up.md` | Also in this unit |
| --- | --- | --- | --- | --- | --- |
| game/BootDispatcher | `BootDispatcher` | 99.36 | 6376 | row |  |
| game/clNormal3D_Exec | `clNormal3D_Exec` | 99.47 | 1844 | row |  |
| game/Object_DriveAnimAndSkin | `Object_DriveAnimAndSkin` | 99.56 | 1848 | row |  |
| game/SetCourseParams | `SetCourseParams` | 95.44 | 992 | row | asm with NON_MATCHING C: RaceContext_InitDefaults |
| (same unit) | `RaceFlow_ResetState_FullColdInit` | 96.04 | 1404 | row |  |
| game/TaMode_FrameUpdate | `TaMode_Init` | 99.88 | 2368 | row |  |
| game/resultscene/resultscene_nm1 | `result_screen_update` | 99.93 | 2480 | row |  |
| game/Scene_801661FC | `fn_801661FC` | 98.71 | 2348 | row |  |
| game/dlistutil/fn_80184928 | `fn_80184928` | 98.66 | 1532 | row |  |
| game/bitread/fn_8018B31C | `fn_8018B31C` | 94.46 | 6472 | row |  |
| game/objview/fn_8018F8A8 | `fn_8018F8A8` | 99.05 | 844 | row |  |
| game/sprite/fn_8019F5BC | `fn_8019F5BC` | 97.79 | 1140 | row |  |
| game/sprite/fn_8019FA30 | `fn_8019FA30` | 98.44 | 1064 | row |  |
| game/sprite/fn_801A0004 | `fn_801A0004` | 96.99 | 584 | row |  |
| game/sprite/fn_801A1798 | `fn_801A6538` | 99.75 | 6100 | row |  |
| (same unit) | `fn_801B4548` | 99.93 | 5656 | row |  |
| game/clFlowCourse | `clFlowCourse_Dtor` | 99.62 | 688 | row |  |
| (same unit) | `clFlowCourse_Update` | 99.89 | 6352 | row |  |
| game/ranking_display | `ranking_display` | 96.10 | 2496 | row |  |
| game/anon_801D286C | `fn_801D286C` | 96.29 | 1696 | row |  |
| game/fn_801D4DC0 | `fn_801D4DC0` | 96.49 | 564 | row |  |
| game/fn_801D8E28 | `fn_801D8E28` | 90.10 | 856 | row |  |
| game/fn_801D92D0 | `fn_801D92D0` | 90.39 | 1472 | row |  |
| game/fn_801DEF94 | `fn_801E1870` | 79.84 | 996 | - |  |
| game/NamCamFlow | `fn_801F2BC8` | 99.79 | 1488 | row |  |
| (same unit) | `fn_801F32BC` | 99.07 | 1044 | row |  |
| (same unit) | `fn_801F3BD8` | 99.84 | 1108 | row |  |
| (same unit) | `fn_801F43F8` | 99.75 | 1044 | row |  |
| game/anon_8020314C_nm2 | `fn_80203C24` | 99.73 | 524 | row |  |
| game/anon_80209FA4_nm3 | `fn_8020A788` | 93.82 | 68 | row |  |
| game/anon_8021F088_nm_80221C94_nm1_nm1 | `fn_80222968` | 98.91 | 1880 | row |  |
| game/anon_802253EC_nm1 | `fn_80225C2C` | 94.65 | 776 | row |  |
| game/SpriteGroupCreate | `SpriteGroup_CreateOrInit` | 95.65 | 368 | row |  |
| game/fn_80243074 | `fn_80243074` | 99.85 | 1008 | row |  |
| game/HudFlow20Update | `fn_80245E6C` | 98.92 | 740 | row |  |
| game/acLib_nm1 | `fn_80255154` | 97.76 | 904 | row |  |

Not independent inside section A:

- `triforce/acsocket_nm2` .. `acsocket_nm7` are six pieces of one library
  file and share one difference family (a kept `+ 0` copy of the buffer
  offset; `docs/gave_up.md` rows for acBind, acInetAddr, acAccept,
  fn_80292AD8). Give all six to ONE agent: the fix for one is the fix for
  the others, and the right answer may be to merge the units.
- `game/kartmove/*`, `KartController_Update`, `KartPhysics_*`,
  `PhysicsState_*` are separate units but read the same structs
  (`KartMovement`, `CarObject`, `KartDriver` in `include/game/types/`). They
  can run in parallel as long as nobody changes those headers; a header
  change is its own small commit, landed first.
- `game/sprite/fn_8019F5BC`, `fn_8019FA30`, `fn_801A0004`, `fn_801A1798` are
  neighbours in one address range and the same sprite code; parallel is fine,
  but a merge of any two needs both claims.
- `game/NamCamFlow` (4 functions), `game/FlowCardCheck_nm2` (3),
  `game/SpecialFaceMesh_Raycast`, `game/SetCourseParams`, `game/RankLog`,
  `game/clFlowCourse`, `triforce/jvsio`, `triforce/random_nm1`,
  `triforce/acsocket_nm5` (2 each): one agent per unit, the functions share
  locals, pools and inlines.
- `game/SetCourseParams` and `game/Sci2Card_BuildRetryReceiptLine` also hold
  inline-asm functions of section B. Same unit, same agent.

Suggested split for a first wave of five agents, one lane each: the five
headings above. Inside a lane, take units in ascending size of the remaining
diff (highest % first); the last instruction or two is usually a single
compiler rule.

## B. Game functions that are still inline asm (30 functions in 20 units)

The report counts these as matched, because the asm assembles to the right
bytes. Each has an equivalent C side under `NON_MATCHING` for the PC port
(`docs/nonmatching_c.md`, percentages there). Matching one for real means:
the C reaches 100 %, then the guard and the asm are deleted together.

| Unit | Functions |
| --- | --- |
| game/CGameCoin_8012BF5C | `CGameCoin_Update` |
| game/CardSave_Tick_CaptureAndStart | `CardSave_Tick_CaptureAndStart` |
| game/ItemEffectBus | `ItemEffectBus_ApplyItemEventClear` |
| game/KartDriver_InitFull | `KartDriver_InitFull` |
| game/PodiumPose | `__ct__8PoseCharFiiP4Vec3P4Vec3Pf` |
| game/RaceHud_80147470_tail | `fn_80147900`, `fn_80148A44` |
| game/RivalRun | `RivalRun_RivalInit` |
| game/Sci2Card_BuildRetryReceiptLine | `card_rw_state_machine_short`, `card_rw_state_machine`, `card_read_state_machine` |
| game/SetCourseParams | `RaceContext_InitDefaults` |
| game/TornadoEffect | `TornadoEffect_ComposeRenderMatrix` |
| game/TornadoItem | `Tornado_FlightTick`, `TornadoItem_HoldTick` |
| game/VSMode_FrameUpdate | `VSMode_FrameUpdate` |
| game/ZoneList | `fn_801232E0` |
| game/auto_ONKARTHIT_block | `KartItem_OnKartHit`, `KartItem_Tick`, `KartItem_PerFrameStep`, `CarObject_MainUpdate`, `fn_8005249C`, `KartItem_TryDropCoinsAndPlaySE_AdjThunk`, `fn_800524AC`, `fn_800524B4`, `KartItem_PlayHitSE_DifferentVictim_AdjThunk`, `KartItem_ApplyEffectToVictim_AdjThunk` |
| game/card_save_trigger | `card_save_trigger` |
| game/clsound/fn_801913B0 | `SoundMgr_Play` |
| game/csAnim | `fn_8013AE20` |

Independent of each other, one unit per agent, except
`game/auto_ONKARTHIT_block` (ten functions, one unit, the largest piece of
the project, with `CarObject_MainUpdate` in it; give it one agent and
plenty of time) and the two units shared with section
A. Drafts and hand-off notes: `docs/gave_up.md` section "Still inline asm",
`docs/wip/`, `docs/archive/drafts/`. onmokoworks's workers improve these C
sides too (CGameCoin_Update went 91.7 to 99.2 % on 2026-11-12), so check
claims.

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
