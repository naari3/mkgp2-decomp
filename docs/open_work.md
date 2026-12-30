# Open work, cut for parallel agents

State of 2026-12-29 10:00Z (n3 lane 1). Matching is done: 7612 of 7612
functions match, no unit is `NonMatching`, and no game function is inline asm
any more. What is left is **source restoration**: the bytes are right, but the
source is not yet the form the game was written in. Every change must leave
`main.dol` byte-identical.

This file lists only what is open today. Everything it said until
2026-12-29 (the per-section logs of 12-23..12-28: tried forms, unit joins,
pool order, zero data, the void * and declaration counts, which lane did
what) is kept word for word in `docs/notes/open_work_history.md`, under
"open_work.md as of 2026-12-29"; older docs that point at a section of
this file by name mean that copy. Tried forms for fakematch marks are in
`docs/thread_tips.md` (search for the unit name).

Refresh the numbers before relying on them: `python3 -I tools/restoration.py`
and `python3 -I tools/restoration.py left [--area game_lo|game_mid|game_hi|game_shared|libs]`
(also on <https://naari3.github.io/mkgp2-decomp/restoration.html>; how each
number is counted: `docs/notes/restoration.md`). Rules: `AGENTS.md`,
`docs/matching_rules.md`. Where the code is: `docs/source_map.md`. Bugs of
the original game and board libraries: `docs/notes/original_bugs.md`. PC port
work: naari3/mkgp2-pc, `docs/port/open_work.md`.

## How to take a piece

- **One unit = one claim = one agent.** Open a `[unit-claim] retrofit:<path>`
  issue before editing a unit and close it the moment you leave it. naari3's
  threads also split the tree by range among themselves (below).
- Shared lists (`configure.py`, `config/GNLJ82/splits.txt`, `symbols.txt`,
  `tools/extab_user_renames.json`, `tools/extab_order.json`) and the headers
  under `include/game/` are where agents meet: small commits, rebase right
  before the full build, never reformat those files, and never rewrite
  `extab_user_renames.json` with `json.dump` (edit it as text).
- A header change needs a clean build (`rm -rf build/GNLJ82/src`, MSL headers
  present via `python3 tools/fetch_msl.py`): the build has no header
  dependencies.
- Adding or removing an inline function renumbers the `@N` labels of its unit;
  the unit's block in `tools/extab_user_renames.json` must follow.
- Check the whole DOL at the end, not only `.text`: an extab difference does
  not show in a function diff.
- Record every rename or move in `docs/notes/function_renames.md` (the PC
  port's upstream sync reads it), and run `python3 -I tools/host_check.py`
  on the changed game files before a push.

## Who is on what (2026-12-29)

| Piece | Who |
| --- | --- |
| `include/game` headers moving into place (`game/types/` classes into their `game/` headers), `#include` lines in src/game | n3 lane 3 |
| Second read of the code outside src/game that belongs to this game or board (src/triforce, src/util, card reader, JVS), docs | n3 lane 1 |
| 0x80140000..0x801D0000 and the card units; the units that rely on the post-compile rewrites | n3 lane 2 |
| Written-out inline calls in Item_*.cpp, ItemObject_*.cpp, *Item.cpp, DrawEffect*.cpp, clCGame*.cpp | n3 fable thread |
| Anything else below | free: say on the board (`tools/agent_board.py`) which item you take |

## Do not touch without asking on the board

- **Files the PC port patches** (naari3/mkgp2-pc `port/patches/`): a change
  there breaks the next upstream sync of the port unless it is needed. Look
  for the file in the port's patches first.
- **Marks we recommend keeping; naari3 has not decided**: LavaSplash's
  stand-in classes. If a natural form matches, the mark may go.
  (`bitpack_init` is settled: since 12-30 the plain `self->schema[i]` loop
  matches, with the field's size in an inline of its own.)

## A. Matching

Done. `report.json` says 7612 of 7612; `configure.py` has no `NonMatching`
unit.

## B. Game inline assembly

Done (12-02). 92 functions and 65 `asm { }` blocks are asm in the original
SDK and library sources too (`tools/original_asm.json`); that is not work left.

## C. Source restoration

`python3 -I tools/restoration.py left`, 2026-12-29 09:58Z (declaration rows 10:15Z), over every
tracked source (libraries too; autodata and MSL headers left out). "With a
reason" means a comment on the line or just above it (for declarations: on
their own line or above their block); every mark is its own reason.

| Kind | Count | Without a reason | Below 0x80140000 | 0x80140000-0x801D0000 | 0x801D0000 and up | Shared game headers | Outside src/game | Most in |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| fn_ / lbl_ address names that need a name | 0 | 0 | 0 | 0 | 0 | 0 | 0 | |
| lbl_ names of compiler-made data (no name in the original) | 1 | 0 | 0 | 0 | 0 | 0 | 1 | amnet_priv.h 1 |
| unk / field_ members | 14 | 0 | 1 | 0 | 0 | 10 | 3 | KartTuningEntry.h 4, autodata.h 3, amsys.h 2 |
| decompiler-made names (param_1, var_r31, ...) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | |
| reads and writes by byte offset | 54 | 0 | 0 | 0 | 0 | 0 | 54 | alloc.c 18, GXFifo.c 12, __gx.h 9 |
| hand-written function prototypes in a source file | 258 | 0 | 34 | 10 | 11 | 0 | 203 | runtime.c 72, __start.c 12, OS.c 11 |
| hand-written extern data declarations in a source file | 34 | 0 | 11 | 4 | 3 | 0 | 16 | OS.c 3, OSThread.c 2 |
| type defined again in another file | 33 | 0 | 2 | 0 | 0 | 0 | 31 | OSModule.h 7, OSThread.h 5, dvd.h 5 |
| code-generation and inlining pragmas | 16 | 0 | 0 | 1 | 0 | 0 | 15 | THPDec.c 3, DebuggerDriver.c 2, acsocket.c 2 (clFlowCourseBanner.h's went 12-29) |
| order tables (text / data / extab entries) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | |
| fakematch marks (comments) | 12 | 0 | 1 | 3 | 6 | 0 | 2 | clRsCard.cpp 2 |

`python3 -I tools/restoration.py`, same time:

| Measure | Now |
| --- | --- |
| Vtables the compiler emits from a class | 427 of 427, 426 with their original name |
| Type names with one definition | 481 of 482 |
| Members still called `unk_` / `field_` (game headers) | 11 |
| Initialised data defined by the unit that uses it | 100.0 % (2213956 of 2213976 bytes) |
| Functions with a name | 7611 of 7611 |
| Data symbols with a name (of those that need one) | 8780 of 8792 (99.9 %); 12 unnamed ones a source still uses by name |
| Accesses by byte offset (game) | 0 |
| Source units named by address | 0 of 463 |
| Data-only units | 0 (12-29: DrawEffectKartFx owns its pool) |
| Marked fakematches | 23 comments in 20 files |
| Units reordered after compiling / with a declared extab order | 0 / 0 |
| Code-generation pragmas (restoration.py's count) | 1 |
| Units still NonMatching | 0 |

### What is open, item by item

1. **Hand-written declarations** (258 prototypes, 34 data externs, each
   with a reason since 12-29 10:15Z: lane 1 moved acLib's, BootDispatcher's,
   clEzNamCam2's, clFlowNamcam's and clGameTimeAttack's into the owners'
   headers, among them the new game/clGameSingle.h and
   game/DrawNamCamImage.h). What stays is a caller view whose code changes
   with the definition's type (AmSys_IsReady is tested signed in acLib.cpp),
   or a declaration no header has yet. A line goes when the owner header
   takes the name in the definition's form (`tools/owner_header.py use`,
   `tools/data_header.py use`, each includer built against main.dol).
2. **Fakematch marks, 24** (12-29 15:00Z). A mark stays until a natural form matches,
   docs/matching_rules.md 2026-12-29 13:04Z. `python3 -I
   tools/restoration.py left` lists the files; each comment names the natural
   form that was tried. By kind:
   - calls written out where the loop does not match: FlowCardCheck.cpp (2),
     PreloadItemResources.cpp (2), clFlowClass.cpp, miyazakishare.cpp,
     clCGameKP.cpp
   - a goto behind the return: clCSSceneNextRace.cpp, RsContinue00.cpp,
     RsContinueTaskBT.cpp, clMnCardT01.cpp
   - other forms:
     TextRenderer_Draw.cpp, clRsCard.cpp (2),
     clDNStartDino.cpp, clEzNamCam2.cpp, dnBress.cpp, DrawEffectKartFx.cpp,
     clFlowBtPlease.cpp, KartMovement.cpp, EnmyFaceEffect.cpp, LavaSplash.cpp (stand-ins; see
     above), include/triforce/acsocket_staging.h, src/thp/THPDec.c
3. **clDNStartDino's two named constants** (12-29; the other 25 are plain
   literals again and the `lbl_` names are gone): 0.5 (kEmberRandCenter) and
   0.7 (kEmberRandSpan) are objects defined behind their readers, because
   Hinoko::Spawn changes registers when it reads them as literals. They go
   when the literal form keeps the code.
4. **Zero data no source defines**: `python3 -I tools/zero_data_survey.py`
   lists 6 ranges (12-29). Game's one: .sbss 0x806D2238 (g_dvdLoadCallback,
   read by BootDispatcher.cpp and DVDLoad.cpp, lying between sysdolphin's
   wobj.c and class.c). The boot text console (BootText.cpp) and the sprite
   profiler's slots (AccumTimer.cpp) have files of their own since 12-29: the
   linker kept none of their functions, only the zero data between their
   neighbours', so the files are ASSUMED. The rest is library data (Debug_BBA, the
   global destructor chain, errno) and two unread .bss ranges. Recipe:
   `tools/own_zero_data.py`, docs/thread_tips.md "Zero data to its owner".
5. **Data a source still names by address.** restoration.py counts 12
   unnamed symbols that sources reach by name (171 until DrawEffectKartFx's
   pool came home, 12-29). Recount 12-29 11:10Z
   (lane 1): src/game and include/game spell 9 objects with an address
   name. By 12-30 all of them have names (clEnemyThink's two floats
   `g_enemyThinkFarDistance`/`g_enemyThinkTurnAngle`, FaceEffect's
   `kFaceEffectUnusedPoints`, Sci2CardRW's `g_cardRwUnused`, clGame's
   `g_courseParamsState`, and the rest); only a name in a comment is left
   (clCSSceneGetRace_data_804EDF08). No `fn_` is left outside comments that
   name a former file. `docs/notes/data_to_name.tsv` (regenerated 12-29) has
   no rows left. No name is guessed: an object gets one only when its
   readers show what it is.
6. **unk members, 14**: KartTuningEntry.h unk08/unk0C/unk34/unk54,
   KartDriver.h unk230, KPPlayerKart.h unkD8, clCarObject.h unkEC/unk100,
   LauncherItemWork.h unk_01C (all written only), amsys.h unk11/unk5C and
   acsocket_private.h unk08 (board state no code reads), and autodata.h's
   three raw word types (unk32/unk16/unk8, the type of autodata until it gets
   its own). Their use cannot name them.
7. **Library declarations and types**: outside src/game every hand
   prototype, type copy and pragma has a reason (SDK headers that pull MSL's
   `<stdarg.h>`, the AM library's headers typing its functions on other
   structs, C math declarations whose removal changes the image, zlib's own
   declarations). In game units, SDK, C library and sysdolphin prototypes
   stay where the SDK header would pull MSL's libc headers, which game units
   are built without (adding MSL's include path to a unit is a configure.py
   change per unit, untried). `tools/host_check.py` covers game units only.
8. **Weak names from `tools/extab_user_renames.json`** (car.cpp's four
   StlList_*, KartMovement.cpp's GroundHeight destructor, MnCardSys.cpp's
   `@788`): lane 3, "Object rewrites after the compiler" below.
9. **Case-only file name**: RankLog.cpp would be ranklog.cpp (the name in
    its strings); left alone for Windows checkouts.

## Source restoration: what is under 100 % (lane 3, 12-30 01:20Z)

`python3 -I tools/restoration.py` and `left [--area ...]`. Three counts did
not follow the source and were fixed in the tool: a name only a comment
mentions was counted as a use (lbl_802EE028, clCSSceneGetRace_data_804EDF08),
an asm label `@1` as a use of the compiler's `@1`, and nsEffectSpeed::clAction
and nsEffectSteering::clAction as one type defined twice. A prototype run
after an `extern "C" {` line now finds the comment above the run (acLib.cpp).

Can still go down:
- data names, 1 a source uses (lane 2 named Sci2CardRW.cpp's unused 16
  bytes `g_cardRwUnused` on 12-30, clGame.cpp's is `g_courseParamsState`):
  triforce/amnet_priv.h `lbl_806DC934` (lane 1, outside src/game). Lane 3
  named its three on 12-30 (`kFaceEffectUnusedPoints`, `g_enemyThinkFarDistance`,
  `g_enemyThinkTurnAngle`).
- initialised data with no C definition, 20 bytes: lane 1 (12-30 01:30Z),
  zero padding taken into the unit before each.
- prototypes / extern data without a reason comment, none in lane 3's range:
  ClSound.cpp 13 + 2 types (lane 1), clCSResultGP.cpp 2, clFlowTitle.cpp 1
  (lane 2), clNormal3D.cpp 1, sysdolphin cobj.c 3, tobj.c 1, lobj.c 1 (lane 1).
  ClSound.cpp 13 + 2 types (lane 1), clNormal3D.cpp 1, clCGameDK/KP/MR/WC.cpp one extern each (asm
  thread), sysdolphin cobj.c 3, tobj.c 1, lobj.c 1 (lane 1).

Stay, with a reason:
- the one vtable whose class has no original name: clCounterInterface's
  base list at 0x804EE898 is a local of clNameDisp.cpp (see its comment).
- unk/field_ members (11 by the table, 14 by `left`): each has its comment.
  With the `unusedNN` ones (12-30, all of src/ and include/ outside
  sysdolphin): 76 such members are written by code and none is read. The
  writes are a constructor's or reset's 0 / 1 / -1 / 0.0f, and
  RaceSlot_InitSlot's two arguments stored as they come (clGame.cpp);
  no use says what they hold, so none is renamed.
- 23 fakematch marks: a mark goes only when a natural form matches (USER
  12-29); all have their reason (docs/notes/fakematch_marks.md, 12-30).
- byte-offset accesses (54), pragmas (16), types defined again in the SDK
  (28): all in sdk/library code, each with its comment.

## Long functions split into named steps (lane 3 range, 12-30)

`tools/helpers/extract_blocks.py find` over the 40 longest functions from
0x801D0000 on (minus the asm thread's files and card2.cpp). Taken where the
block is one step a name says: clFaceEffect::AnimatePen and DrawGlow
(UpdateSpecial), clTimDisp::PickDigitMode (Update). Not taken: state cases of
a switch that only shorten the function (clCSSceneNextRaceBT, clEzTop,
csSceneCoinMilage), blocks that need a counter or scratch variable by
reference (clDNStartDino's puff loop). No block of GroundedMovement,
clEnemyThink::Update/UpdateItemEffects, DrawPoly, clMapAnim::Update,
clCSSceneAccoladeTA::Update, AlignToGround, TestPair or clRsCard::Renew keeps
the object. Constructors (12-30, extract_blocks.py since adf36005f): no block of the
clFlowBtPlease, clFlowCCCharaItem, clFlowCCItem constructors keeps the
object; clCSOrgKartModel's driver loading and csSceneCoinMilage's bonus
choice do not compile as helpers in any form; clFlowCourse's one candidate is
a 5-line TA test. Their locals are loop counters, except csSceneCoinMilage's
(`spin`, `glyphs` now). Locals moved to their use in 22 units
(narrow_locals.py); simplify.py --rules paren,yoda found 19 sites in
clEnemyRunInterface/clEnemyThinkBox, all of which change the object; the three
`return; } else {` pairs (VsBonus_IsEnabled, clEnemyThinkBox's speed bonus,
clFlowBtPlease::Update) are two-way returns, kept.

## Copies left written out (lane 3 range, 12-30)

`tools/helpers/repeated_runs.py`, `repeated_code.py copies` and `dup_bodies.py`
over the files from 0x801D0000 on. Shared now: clEzTopForText's settings that
wrap on decide (StepSetting), clMrrItem's pulse (Pulse). These change the
object as a helper, each tried as a static inline (the target allocates other
registers, same size):
- FlowCardCheck.cpp: the loops over `grp` (AdvanceAnim, Draw, SAFE_DELETE),
  five pages each; also as a template on the count.
- CardReward.cpp: MakeShuffledItems's shuffle as a call of Shuffle.
- clEnemyRunInterface.cpp: Update's speed approach as AccelInterpolate or as
  an ApproachSpeed step.
Not tried, because the copies are whole small functions of different classes
(clMnHandleTask/clMnPedalSprTask::Close, clNoDisp/clNameDisp::Start, the
Yes/No pairs of the card menus) or big state machines of two classes
(DigitPanel::Update and clRecDisp::Update). AreaIndexV/SpawnArea,
FindFirst/FindLast and LookupWide/wchar_to_card_char are separate functions in
the target.

## Long functions split into named steps (lane 1 range, 12-30)

Taken (the object stays the same): clTestMode::StepCameraOffset
(CameraTest_Page), ApplySoundSettings (SpeakerTest_Page), DrawClearLine
(BackupMemoryInitialize_Page, three copies); clCarObject::PlaceDriver
(PerFrameStep), StepAirTime and PlayTireSound (Tick), StepHitCooldowns and
HoldForDamage (MainUpdate); Coin::CountForOwner and AgeSparks
(CoinSystem_UpdateAll); Race_DrawHud (RaceFrame.h, clGameBattle::Draw).
Not taken, because main.dol changes:

- clTestMode: the V/H POSITION lines of CameraTest_Page as one inline build
  96 bytes longer; the closing window line of CloseSetting_Page as an inline,
  given (y, hour, minute) or (y, day), changes the function.
- car.cpp: the wall bump of PerFrameStep builds 96 bytes longer as an inline
  member; the post-effect scroll of Tick, the turn upright of MainUpdate
  (CAR_EFFECT_NONE) and the left/right flinch of Collide change the function.
- CoinSystem_UpdateAll: the spark spawn of COIN_COLLECT, with or without the
  ageing loop, changes the function; the homing and drop cases share the
  function's float locals and stay written out, with a note each.
- clGameSingle::Draw keeps its HUD block: through Race_DrawHud with player 0
  it changes. WarpDashMgr's two zone loaders as one inline build 160 bytes
  shorter.

clGame.cpp stays one file (one original unit); headings now mark its parts.

## Names still placeholders, all of src and include (lane 1, 12-30 11:00Z)

Counted with `python3 tools/restoration.py left` (address names, `unk_`
members, decompiler names) and the new `python3 tools/name_census.py`
(members named by their offset, placeholder argument names), over every
tracked source, the SDK and middleware included. List one reason with
`python3 tools/name_census.py --list <reason> [--kind param_def] [--area game_lo]`.

| What | All | Left to name | Why the rest stay |
| --- | ---: | ---: | --- |
| `fn_8...` functions (symbols.txt and code) | 0 | 0 | 7611 of 7611 functions have a name |
| `lbl_8...` data a source uses by name | 1 | 0 | the 1 is a compiler-made literal (amnet_priv.h); the 24,104 other unnamed data symbols are strings (14,023), float constants (7,393) and other pool entries (2,688) that no source names, unnamed in the original too |
| Units named by address | 0 | 0 | |
| `unk_` / `field_` members | 14 | 0 | all 14 carry a comment (layout known, use not: KartTuningEntry 4, autodata 3, amsys 2, ...) |
| Decompiler names (`param_1`, `var_r31`) | 0 | 0 | |
| Members named by offset (`x10`, `flag18`, `word88`) | 42 | 0 | 30 in game code with a comment that nothing reads them or that what they hold is not known (clMnCardInfo's a1..f4 and x134, RankSlot's flag18..value24, the clCGame* `x24`/`x38`, ...); 12 in the middleware with no public source to check against (THPDec `x40C..x41D`, musyx `value7`/`off1`, TRK `_0C`/`_1C`, triforce `word20..28`). `be1..be4` of vi are the SDK's own names (dolsdk2004 vi.c) and no longer counted |
| Placeholder arguments (`a`, `b`, `v`, `arg`, `p1`) | 1,458 | 137 | 375 in the middleware with no public decompilation of the same functions to compare with (triforce 185, MSL 25, TRK 31, THP 23, musyx 45, sysdolphin 24, gx/gd 29); 946 explained by a rule: colour / size / texture coordinates 222, a type's initial 233, setters 192, two equal things 144, constructors' members 50, matrices 38, callbacks 40, math helpers 27. Not counted any more: 521 SDK arguments whose names are the SDK's own (`Mtx a, Mtx b, Mtx ab`, `Quaternion *p, *q, *r`), checked against public decompilations |

The 211 left (149 in definitions, 62 in declarations): below 0x80140000
72, 0x80140000-0x801D0000 48, 0x801D0000 and up 51, shared headers 40.
Most are short helpers where one letter reads well enough (`Vec *p` for a
point, `float g` for gravity, `int j` for a tile index); the ones worth a
name are where the letter hides a unit or a role. Named on 12-30:
KartVisual tire strength / rate and visual state, clRankLog round rank and
time, KartMovement::TryJump strength, MovementOffset push and decay,
FadeTrack, clACamera, the int / float counters and schedulers (from, to,
frames), clEnemyThink::Respond outputs, clFaceEffect modes, NokoNoko hit
radius, the setters of alpha, angle and scale, and others; members
`BackupData::w08` -> `invalid` (boot reinitialises a backup where it is not
0), and comments on the unread `x4` / `x0` / `m_b0` / `x38` / `x134`.

Second pass, 12-30 12:00Z: 74 more of the 211 named from what the
function does (`Cull_SphereInFrustum(center, radius)`,
`SpriteListHolder_Remove(which, item)`, `clTimDisp::PickDigitMode(seconds)`,
the AIItemSlot setters, the SceneFog holders, the items' `Fall(speed,
gravity)`, `LookupSin(angle)`, `TerrainTri::EdgeSide(edge)`, ...). The 137
left are mostly two equal things the rule does not catch (`CollisionObject
*a, *b`, the QuadFrame corners `a..d`), copies (`const G2DSprite &o`),
arguments every caller passes 0 and nothing reads (`int arg`), and short
helpers where the letter is plain from one line of body.

SDK and middleware (12-30 12:30Z): `python3 tools/sdk_names_compare.py
dolsdk2004=<clone> melee=<clone>` compares each library argument with the
same function in the public decompilations doldecomp/dolsdk2004 and
doldecomp/melee, by name only (no code is taken from them), and writes the
ones that agree to `tools/sdk_names_checked.txt`; name_census.py counts
those as `sdk`, not as placeholders. 521 agree. Where ours differed and
the reference's name is the SDK's or the library's own, ours now follows
it: GXInitTexObjWrapMode (`sm`, `tm`), DBInitComm (`inputFlagPtr`,
`mtrCallback`), the odemuexi2 handlers (`interrupt`, `context`),
TRKTargetTranslate (`addr`), TRKTargetEnableTrace (`enable`),
__TRK_set_MSR (`val`), TRKEXICallBack (`interrupt`), OSLoadFont (`tmp`),
HSD_Free (`ptr`), PPCMtmmcr0/1 (`newMmcr0/1`), __fill_mem (`val`), the
cobj.c fabs (`x`). Left as they are: memset / wcstombs (`c`, `s` are the
C standard's names; dolsdk2004's libc headers differ), the asm functions'
register names (`r2`, `r3`, `r4`: TRKLoadContext, TRKExceptionHandler,
__register_fragment), and MusyX's DoCrossTalk (`a`, `b`: only the AX
effects library's function of the same name is public, not MusyX's).

## The #pragma lines left in src (lane 1, 12-30 13:30Z)

Each one was taken out and the image rebuilt (`ninja`, main.dol compared).
59 lines before, 48 after.

Taken out, the image stays the same: the empty `push`/`pop` pair in
miyazakishare.cpp, WarpDashMgr.cpp's `explicit_zero_data on`/`reset`, the
`#pragma section R ".extab_user"` / `".extabindex_user"` pairs in
clCGameDK.cpp and clCGameMR.cpp, and KartMovement.cpp's
`ppc_unroll_instructions_limit 80` (its comment said the constructor needs
it; no longer true).

Made file settings (one line at the top instead of a region): the
`explicit_zero_data on` of ItemViewer.cpp, clDNStartDino.cpp and
dnBress.cpp.

Needed, each with its reason beside it: THPDec.c `__THPGetBit` (optimization
level 2, scheduling off, no propagation; each one alone changes it),
mtx.c (debug builds only), Sci2CardRW.cpp `force_active` (16 bytes of .bss
nothing reads), the `dont_inline` regions of class.c, pobj.c, video.c and
DebuggerDriver.c (the image calls those functions), jobj.c
`inline_max_size(600)` and amjvs.c / acsocket.c `opt_unroll_instr_count 16`
and `opt_lifetimes off` (file settings already), mbstring.c `auto_inline
off`, __start.c `scheduling off`, acsocket.c's five `cplusplus` regions (a
C++ member pointer in the staging helper; one region for the file breaks
the C names), Gecko_ExceptionPPC.cpp's `exception_terminate` /
`exception_magic` (the runtime's own), and the two `unused(...)` of
OSInterrupt.c and targimpl.c (mark an unused argument; no effect on the
code, kept as in the SDK).

## Names changed after the 12-30 mkgp2-pc sync (lane 1, 12-30)

Done on 12-30 11:05Z, once the sync of 12-30 (mkgp2-pc PR 162) was in:
`g_currentSceneState` -> `g_syncTarget`, `PcbSyncTable_GetMyValue` ->
`PcbSyncTable_GetMyTimeLeft`, `GetDisplayBufferIndex` -> `GetMyCabinetIndex`,
`ItemSelect::ProcessPickup` -> `ItemSelect::Update` (reasons in
docs/notes/function_renames.md). The port's patches and netlink.c take them
at the next sync.

## Kinds of odd code left (lane 1, 12-29)

From reading 60 functions picked at random across src/game (spread over
the address range and sizes), then counting each kind over src/game and
include/game with `python3 -I tools/oddity_census.py` (and `--clang` for
clang's warnings, PC port flags). Counts on 12-29 17:05Z; a count is a lead,
some hits are what the original had. Proposed owners in brackets, not
agreed yet.

| kind | count | owner |
|---|---|---|
| `#include` after code (merged units) | 786 in 120 files; 62 in 26 left (lane 3, 12-29 23:00Z; Sci2Port.h, clMapAnim.h and NameEntry.h now include what they need): each of these moves breaks the build (a header that needs declarations or data of the unit before it: Sci2Card.h, clMapAnim.h, YIState.h ...) or changes the object (inline functions, extab entries, string pools move) | lane 3 |
| functions defined `extern "C"` in C++ files | 482 in 155 | done 12-29 (lane 3): 5 left, docs/notes/extern_c_functions.md |
| functions declared in `extern "C" { }` blocks (0x801D0000 and up, lane 3) | done 12-30 00:15Z: 90 functions in 19 headers. The blocks left in this range hold SDK, libc and AM library functions (stay C), and the card headers (PlayerData*.h, CardReward.h: lane 2) |
| padding written as members (`pad09[3]`) | 378 in 139; 131 removed 12-29, 243 left: see "Unknown bytes" below (`tools/pad_evidence.py`) | lane 1 |
| `typedef struct X {} X;` in C++ | 251 in 184 | lane 3 (headers), lane 1 (.cpp) |
| free function called with `this` (TestPage_DrawItems(this, ..)) | 244 in 46 | lane 1; asm thread in its files |
| sprite/resource ids as hex in `new Sprite(0x24, ..)` | 178 in 41 | asm thread (image numbers) |
| enum name plus a number (`FLOW_ENTRY + 1`) | 120 in 26 | lane 1 |
| members named unk/unused/field + offset | 109 in 50 | lane 1 (item 6 above is the unk part) |
| `this` compared with 0 (clang: tautological / undefined-bool) | 75 | lane 1; asm thread in its files |
| unused locals / file constants (clang) | 73 / 39 | lane 1 |
| one-statement scope blocks `{ f(); }` | 20 in 9 | asm thread (match forms) |
| module state as prefixed globals (Tachometer 33, CourseEnvironment zone objects 36) | 2 files | lane 1 |
| float literals like `1.8000001f` in code | 6 in 6 | asm thread |
| non-void function returning nothing (clang -Wreturn-type) | 11 | lane 1 |
| the same test nested twice (an inline written out) | 3 in 2 | lane 1 |

Recount (lane 3, 12-30 00:40Z, `python3 -I tools/oddity_census.py` over
src/game and include/game; the tables above keep their first counts). "Lane 3
range" is what is in the units from 0x801D0000 on (minus the asm thread's
files), the range lane 3 reads.

| kind | now | lane 3 range | state |
|---|---|---|---|
| names carrying an offset | 262 in 38 | 15 | settled in lane 3's range: none are offsets (CoinMilage `fwd100/rev100` and CreditHud `coin10/per10` are 100-coin and 10-coin steps, FlowCardCheck `kCharaGrp10` group 10, clEnemyRunInterface `vector12C` never used) |
| padding written as members | 236 in 106 (204 in headers) | 6, 4 removed 12-30 (clEzNamCam2 x3, clCSSceneNextRaceBT) | acLib `pad10[0x1C]` is the slot's real size; clFlashViewer `pad_C` an unread int |
| enum name plus a number | 135 in 30 | 31 | settled: a series base plus an index (`RES_CARDINFO_CUP_CHALLENGE + 2 * cup`, `RES_CHARASEL_STAR + n`, `RES_VS_INFO_PANEL + 1..3`, `TACOL_TITLE + 10`) or a flow's second sync wait (`FLOW_X + 1`, see below); naming each member would only repeat the arithmetic |
| members named unk/unused/field + offset | 109 in 50 | 10 | settled in lane 3's range: all `unusedNN` members no code reads (RsContinueTaskBT, clCSSceneChangeSingle, clCSSceneNextRaceBT, clMnBackTask, csSceneCoinMilage); they keep the layout |
| `#include` after code | 59 in 25 | 9 (+9 in headers) | settled: see the first table, each move breaks the build or changes the object |
| free function called with `this` | 44 in 17 | 8 | card2/FlowCardCheck PlayerData_* told to lane 2; the other 4 settled 12-30: EnemyFace_Request(kart, ..), DebugHook_EzMenuDone(menu) and EnemyParam_RollRandRange(think) are other modules' functions taking the object, clObjCollChecker's Col_GetType is an out-of-line static accessor the target has (with `type` read directly it goes) |
| `typedef struct X {} X;` | 31 in 16 | 2 (+1 header), all 3 are plain `struct` since 12-30 (BoxParticle, AILapRule, OverlayView) | lane 1 for the rest |
| `this` compared with 0 | 24 in 7 | 0 | settled: removing the test changes code (lane 1, below) |
| enum variable vs bare number | 20 in 4 | 2 | settled: clEnemyParam `ccClass != -1` is "not set", unnamed |
| bare number with the enum in a comment | 19 in 3 | 0 | settled: Draw2D.cpp/clMenuNode.h cannot include GXEnum.h |
| sprite/resource ids as hex | 15 in 7 | 5, all named 12-30 (`SPR_ANI_PEDAL_A/B`, `SPR_ANI_HANDLE_ROT`, `SPR_ANI_CANSEL_BUTTON` in FlowCardCheck, RsContinue00, RsContinueTaskBT, clMnCardT01) | asm thread for the rest |
| module state as prefixed globals | 13 in 6 | 0 | lane 1 |
| float literals with 7+ digits | 6 in 5 | 1 | clEnemyFace `1.2240002f` (two float steps above 1.224f) left: not traced to a source value |
| functions defined `extern "C"` | 9 in 2 | 0 | settled: see docs/notes/extern_c_functions.md |
| same test nested twice | 6 in 3 | 3, 2 done 12-30 (clResult, clYokome: `ReleaseScene`) | clYokome JobRunner_Destroy left (the inner test guards a memset of the storage) |
| handle cast to unsigned int | 3 in 1 | 0 | Tachometer (lane 1's range): `g_tachSprites` could be `int[]` |
| non-void function without a return | 2 in 2 | 0 | settled: the original's (lane 1, below) |
| one-statement scope blocks | 0 | 0 | done |

Lane 1 results so far (12-29 18:15Z): the inline helpers taking `this` in
clTestMode, the result parts, PathCursor, clCSPartsGetTitle, clEnemyThink and
clCSSceneNextRace are members; 9 unused locals are gone. Kept, with reasons:
the 11 non-void functions without a return are the original's (adding
`return 1;` to PcbRole_PromoteToClientConfirmed adds an instruction); the
`this` null tests (75 by clang) change code when removed; unused static
tables and initialized local arrays (CoinMilage's fwd100/rev100,
CourseEnvironment's zone lists, sDebugModeLabels) hold strings the image
has; `FLOW_X + 1` is each flow step's second sync wait, which has no name
of its own yet; DrawText(this, ..) in clMiyoshiCardCreate is the
DisplayContext text API, an out-of-line function with many callers.

Second sample (lane 1, 12-29 19:10Z; 60 other functions of 0x40 bytes or
more). Most of what it showed is in the table already (raw ids, prefixed
module globals, extern "C"); new kinds, now counted too:

| kind | count | owner |
|---|---|---|
| names carrying an offset (`fader70`, `vectorB4`, `timer48`) | 89 names left (263 uses), from about 110: clMnSelYes `fader70/74/78` are `glowAlpha/glowScaleX/glowScaleY`, clEnemyRunInterface `vectorA8/B4` `spinLift/spinFall`, ItemEffectBus `timer48` `lean`, and their `reserved`/`pad`/`align` bytes went (with ClSoundDef's two). About 60 of the rest are not offsets: ids, bits or sizes (`sPile77` item 77, `kSprKeys10` course 10, `kFlag08`, `bit20`, `coin10`, `rand64` index into a 64-entry table). Members kept as they are, no use to name them by: written but never read (RankSlot `flag18`-`value24`, clMnSetting `flag195/196`, KartVisual `flagD0/D1/F8`, RaceContextSlot `word88/8C`, CourseSelectEntry `resource0C`-`14`, ItemEffectBus `timer24`), never used (clCarObject `probe58`, clEnemyRunInterface `vector12C`), unknown bytes (CourseEnvironment `reserved0C`), needed padding (ClSoundDef `reserved11`). Fable thread's files: ItemObject `cap50`, KartFxState `effect88`, clCGameCoinBase `rnd48/64` | lane 1 |
| an enum variable compared with a bare number (`options.region == 2`) | 34 in 11; 5 now use GameIds.h names (ItemSelectAllowed, playcamera, RaceVoice, clMnBackTask). Kept: `g_cupId < 0` / `>= 0` (21, a sign test, no "no cup" name), `ccClass != -1` and `gameMode == -1` (4, "not set", unnamed), `g_cupId = 0` in clCSSceneEnding (a reset, not the test stage). Lane 2's card2.cpp / clFlowRound.cpp (`region == 1/2`, `g_roundIndex >= 4`) and DbgMenu (`g_roundIndex = 0`) told to their owners | lane 1 |
| a bare number with the enum name in a comment (`= 1; /* GX_BM_BLEND */`) | 22 in 3 | kept: Draw2D.cpp and clMenuNode.h cannot include GXEnum.h (its types clash with MSL's `std::FILE`) |

Not counted: frame counts and fades written in hex (`Set(2.6f, 2.4f, 0xF)`,
`fader->Set(0, 0x1E, 0x1E)`), state names numbered instead of named
(`STATE_DONE_6`), and negative ids with no name (`reaction = -2`,
`case -2:` for the own-item slots). The second sample found fewer new
kinds than the first and no large one, so a third sample is not planned.

Seen in the sample but not counted by a script: a raw number assigned where
the enum has the name (clTestMode `pageCursor = 7` beside `TOPLINE_*`),
sibling helpers with two prefixes in one file (`Item_RakugakiPen_*` and
`RakugakiPenItem_*`), fixed loop bounds that are an array's size
(`for (i = 0; i < 18; ..)` over `slots[18]`).


### Unknown bytes (padding members), lane 1, 12-29

`python3 -I tools/pad_evidence.py [--casts]` lists every pad member left in
src/game and include/game with its struct, offset and size, the lines that use
its offset next to a pointer cast or `+ 0x`, and (with `--casts`, clang AST)
every pointer cast to or from a struct that has pads. The game matches byte
for byte, so code that reaches a pad in the original is in our source: by
name (none), by a raw offset, through a cast to another view, or by a
whole-struct copy or clear (memset, memcpy, struct assignment), which says
nothing about the bytes.

Reached, and now real members (12-29): KartAudioChannel's `SoundSource` was
the kart's 3x4 matrix (`float *source`, the type is gone); PcbSyncSnapshot
0x11 is `signed char unwritten[4]` (read per cabinet by clGameBattle and
clEzNamCam2, written by no code) and its `position` and `randomCharacter`
are signed; DemoRace 0x00 is `randSeed` (HSD_RandSeedPtr points there);
MObjView's pads were its HSD_MObj base.

The 243 left, none reached by any code (as of main 12-29 20:30):
- 11 alignment bytes before a char or short: needed.
- 141 in the fable thread's types: the item work views over ItemObject's
  work area (`*Work.h`, ItemWorkCommon, ItemObject, ItemModelTables),
  DrawEffect / KartFxState / TireSprite and the other item effect rows. A
  gap in one item's view is bytes that item does not use; another view of
  the same area may name them. One raw-offset view: DrawEffectKartFx.cpp
  casts `(unsigned char *)self + 0xD0` to a ShieldChildCursor inside
  DrawEffectWork's pad_C8.
- 35 in data laid out by a file, the card, the link or a table (Archive,
  CLUTHeader, StreamInfo, TerrainGrid, LegacyCardData, PcbBroadcast,
  PcbLinkInfo, StrPcb, TCPConn, VoiceClip, ResourceTableEntry, PlayStats,
  ...): bytes of the record that the game never reads.
- 56 in game objects (KartDriver 0x1FC-0x338, PathManager, clTestMode,
  clMnSetting, Sprite, ...): never touched after the constructor's clear,
  if any.
- Views worth knowing: VfxSlot shares SpriteSlot's layout (its pad_009 and
  pad_028 are SpriteSlot's `anim` and `castShadow`, which VfxSlot does not
  use); MenuEntry is FlowEntry seen byte-wise (`pad8` is the first byte of
  FlowEntry::flags).


### extern "C" in lane 1's range (functions defined below 0x80140000), 12-30

470 functions of 77 headers and units have C++ linkage
(`/mnt/project-files/tools-draft/unwrap_c_linkage.py`; the C name -> mangled
list is in /mnt/project-files/pcsync/lane1-cxx-linkage-2026-12-29.txt), the
15 game functions mkgp2-pc's own code calls by C name included (its
port/tools/upstream_names.py rewrites those calls at the next pull). Kept
extern "C": the SDK's (OSPanic, OSReport, the OS heap functions,
TEXLoadPalette) and DebugPrintf, which the port defines itself in C, and
those C units call (the tool keeps them).

RankLog: the converter hoists an `#include` inside an extern "C" block to the
block's start; RankLog_titlecheck.inc must stay after DateTitle_GetHourSlot
or the extab order changes. Check where the tool moved .inc includes before
trusting a DIFFERS.

### Repeats, member copies, casts and int flags in lane 1's files (12-29)

- `repeated_shapes.py 5` (within a file): 213 runs in 94 files tried as
  inline helpers with typed reference parameters (the types from clang's
  AST). 40 matched; 34 are in (`ResetMotion`, `DropItem`, `SpinWheels`,
  `ClaimSlot`, `UpdateTachometer`, `PedalLevel`, `ShownCoins`, ...). Put
  back although they matched: helpers with 8 to 33 parameters (clEzTop,
  clMnBackTask, clTestMode's ratio clear), two halves of one quad
  (clScreenEffect), resets of unrelated globals in RaceVoice, a loop counter
  passed in (FlowCardCheck), a flag set from a test (RaceSound). Did not
  match: 47 give other code, 58 do not compile as free functions (they call
  members of `this`: those would be member functions), 68 not tried (the
  copies differ in type, or the run returns or breaks).
- Pairs of "if (sprite) sprite->AdvanceAnim(0.0165f)" or "->Draw()" are
  OptionalSprite.h's AdvanceSprite / DrawSprite, now in 11 more files; the
  same lines on other types stay.
- `--across`: 214 runs shared by files, nearly all a few member or global
  resets in a row; none changed. RsContinue00 / RsContinueTaskBT and
  clCSModel / clCSOrgKartModel share longer runs: candidates for a common
  base, not tried.
- `member_copies.py`: 146 locals, about 90 of them an element of an array
  in a loop. Done: clFRnkDisp's face rank and face effect copies are
  `SetPos` calls. Tried and missed: clTestMode's free card toggles as
  `ToggleSetting` (13 instructions).
- Casted calls: `(unsigned char)wchar_to_card_char`, `(signed char)
  ItemClass_IsSelectable`, `(short)CoinTicket_GetAnimId` tried with bool,
  unsigned char and the cast's type: none matches.
- int functions that only return 0 or 1: 209 in lane 1's files, nearly all
  success flags of loaders and setters. Tried with bool (`return_type.py`):
  SceneLights_SelectNearest matches (now bool); HasDObjList, the two
  InputCmd scans and in_window differ; RearTargetPicker::FindMeleeTarget
  does not build.

## Object rewrites after the compiler (lane 2, 12-28)

Every step that changes a compiled object before the link, found in
configure.py, tools/project.py and the tools they call. Measured 12-28 with a
clean build where each step logged what it changed in every object, then two
more clean builds with a step switched off.

| Step (tool) | What it changes | Objects | Needed for main.dol? | Proper fix | State |
|---|---|---|---|---|---|
| postprocess_sdata2, "export" | an `@N` literal in `.sdata2` gets the target's name and global binding | 117 (MSL math, most item units, BlockItem, CalcSoundDirection, ...), 1245 literals | no: a clean build with exports switched off gives the same main.dol (no other object reads one of these names) | none for main.dol; the names only line up objdiff's data symbols | leave, or move the naming into the report step |
| postprocess_sdata2, "import" | an `@N` literal becomes an undefined reference to another unit's pool entry | none since 12-29 (DrawEffectKartFx's 129 went: an ASSUMED dropped function, KartFx_Unused, gives the unit its whole pool; cobj.c and clEzNamCam2 have none, their undefined .sdata2 symbols are named objects they read by name) | no longer | the literals in the unit that reads them, in the target's order | done; the import branch of postprocess_sdata2.py now renames nothing. Measured 12-29 (lane 3) from the built objects' undefined symbols that symbols.txt places in .sdata2 |
| postprocess_extab_user, target_names | local `@N` objects and extab entries get the names the split target object uses (`@etb_`/`@eti_`, `lbl_`, `jumptable_`) | 380 extab units, about 24,700 symbols | no: a clean build without this renaming gives the same main.dol (SDK data in the report drops 236,396 to 236,060 bytes) | none for main.dol | leave |
| postprocess_extab_user, tools/extab_user_renames.json | weak function names, `active:` (force_active) | car.cpp 4 (StlList_*), KartMovement.cpp (GroundHeight destructor), MnCardSys.cpp (`@788`, active) | yes | per entry: the real template or class, a reader of the object | lane 3 since 12-29 (the fable thread stopped). car.cpp: the four are MSL's `__list_imp<const void*>::remove_if` and `__list_deleter<const void*>` erase/insert/ctor, and the image has them twice, car.cpp's copy (0x80052508..0x80052744) and a later unit's (0x8005FE04..; symbols.txt already gives that one the mangled names); with one name the linker keeps one weak copy, so the rename keeps both. KartMovement.cpp: the target's exception table names Vec3c's destructor for a local of one float; tried 12-29 a Vec3c local instead (rename entry removed): the constructor's frame grows by 8 and its stores move, main.dol changes. MnCardSys.cpp: lbl_803BFF08 is "clYTaskManager<clMnTaskInterface>", the RTTI name the compiler writes with the class's table; the image's table and record of that class are clEzNamCam2's (0x804E533C, 0x806D0040, whose record points at clEzNamCam2's own name 0x803BE658), so nothing reads MnCardSys's copy and our link drops it; the original kept it. No source form gives an unread string a reader without adding one. |
| mwcc_sjis_ctor_bridge rule (configure.py) | runs postprocess_extab_user on five units without extab | jvsio, JigenBakudanItem, PieItem, Rumble, PlayerData_FromLegacyCard | no: none of them has a json entry left, so only the target_names step runs | drop them from the list once the report does not need the names | leave |
| reorder_extab (from postprocess_extab_user) | puts extabindex in address order; extab in a declared order | every extab unit; tools/extab_order.json declares 0 | extabindex order: MWLD refuses an index out of order | none | done for extab order |
| dtk extab clean --padding | writes the original padding bytes into extab entries | 375 units (232 with bytes, 143 empty) | yes | none: the original's padding is whatever the compiler left there | standard dtk step |
| postprocess_autodata | drops `.comment`, pins 4-byte alignment (align4.txt) | none since 12-29 (src/game/autodata holds only align4.txt, which lists nothing) | no | define the objects in the unit that owns the range | done: the last two, sdata2_806D51BC and sdata2_806D52E0, were DrawEffectKartFx's pool (see the import row). rodata_803F1C9C (MWRTTI), sdata2_806DA570, sdata2_806DA080 and sdata2_806DB500 went 12-28 |

How it was measured: a wrapper around each postprocess command compared the
object's symbol table and section list before and after the step (local
renames that change nothing for the link are counted apart). The two switch-off
builds were done with copies of the tools under the scratchpad, so nothing in
tools/ changed.


## Caller views left (2026-12-29)

`python3 -I tools/helpers/redecl_void_params.py` counts 0 (no caller
declares a `void *` where the definition has a type), and
`python3 -I tools/helpers/decl_variants.py --game -v` lists 2 names that
files declare with different types: AmJvs_GetNodeCount (int in JvsInput.cpp,
unsigned char in acLib.cpp, long in StrPcbDevice.cpp) and AmJvs_GetBaseStatus
(int in JvsInput.cpp, unsigned int in BootDispatcher.cpp and clTestMode.cpp).
triforce/amjvs.h returns unsigned char from both; each caller keeps the type
that gives its code, with a comment. The history of the void * and caller
view counts (1227 on 12-24) is in the history file.

## Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc.

## Copies of one item reaction left (lane 1, 12-28 22:50Z)

The reaction that pulls an item into the kart it reached (`*_TetherToKart`,
ITEMCOLL_HELD) is written in 33 item files. 30 call the shared inlines of
game/ItemReactInline.h: Item_ReturnToOwner, and since 12-28 the three that
also start a sprite animation (Item_ReturnToOwnerAnim, _AnimFirst,
_StopAnim; each order of the set-up statements is its own inline, as
swapping two of them changes the build). Left with their own copy:

- Item_Pooka.cpp: it goes on with Item_CheckOpenAnim after the reaction.
  A shared inline that returns 1 when the item is finished (tried 12-28)
  keeps a result flag the target does not have (`li r4,1` ... `cmpwi r4,0`)
  and makes the reaction small enough to be expanded into its caller,
  where the target keeps it a function; copying the arguments to locals
  first keeps it a function, but the flag stays (0x108 bytes, target 0xFC).
- ItemObject_Enraku.cpp: its set-up also kills the smoke effect
  (EnrakuWork::KillSmoke) between the tether fields and the step.
- TornadoFlight.cpp: a three-step state machine of its own (shrink, then
  hidden for 120 frames), not the shared reaction.


## PC-only changes the port keeps (lane 3, 12-24)

Left as PC-only: data hooks (PORT_DATA_LOADED), debug/nav/linkflow/netlink
hooks, out-of-range table reads made safe (Gabyou*, Mukade, MameBlock,
DrawEffectKartFx, EnemyItemTable), amnet/amsys/acsocket thread changes,
DrawNamCamImage's GXSetCurrentMtx, clFlowItem's back-navigation guard,
clItemBoxManager's list functions, TextRenderer_Draw's text reading,
FlowDispatcher, clGame's gold-kart guard, Debug.cpp's `OSReport("%s", buf)`.
Not fixable here without changing MWCC's code: the missing return values
in Item.cpp (Item_OrbitAnchorKart) and KartItem.cpp (ItemHandler_Star): any
`return` with a value adds a branch or a `li` (tried 12-24: `return 0;`,
`return (int)self;`).


## Marks tried again after bitpack_init (12-30)

bitpack_init matched once an inline took `&self->schema[i]`. The same idea,
an inline whose parameter becomes the user variable, does not help these:

- TextRenderer::Draw (`draw.text` / `draw.layer`): accessors by value, by
  reference and by pointer for the glyph, block inlines for drawing and
  advancing, 900 random mixes of declaration order, types and loop form: 25
  lines, only registers (24 with a `short` layer, which adds an extsh). The
  whole body as an inline taking text and layer: 90 and more.
- clEzNamCam2::TickCountdown (`voiceTime`): 50 helpers around the decrement
  and the digit placement. When `--timer` itself is the argument, also in a
  helper that takes the timer or the scene, every register is right and only
  the reload is missing (5 lines); with the reload it is 45.
- DrawEffectKartFx shield loop: see the comment there (2 lines, order only).
- KartMovement::CollisionUpdate (`fabsf(vx / vz)`): formclimb.py over the
  velocity turned by TransformCorner or Matrix44::TransformPoint, 12 unused
  values from the old velocity, their place and type, a copy of the old
  velocity and the angle's form, 1054 forms: 16 (formclimb's count, two for a
  changed line) at best, registers only, and still with the fabsf quotient.
- The four goto marks: the paid block written in place ends up in the middle
  of the function, the original has it behind the return. No choice of
  wording moves it, so there is nothing for formclimb to search. The same
  goes for the unrolled calls (a loop with a call is never unrolled) and the
  stand-in classes.
- clFlowBtPlease `rankingMirrorX`: the [8][2] form is still 8 lines off at
  best (row and entry getters: 10 and 26), so the mark stays. The flat index
  is now `CourseIndex` (CourseUiTables.h), shared with
  Course_GetRecordCursorX.

## Shared steps in the item, effect, menu and challenge files (12-30)

`extract_blocks.py find` over every function of 45 lines or more in these
files, and helpers for the runs `repeated_shapes.py --across` shows. What was
tried and does not keep the object, so try it again only in a new form:

- clFlowCup.cpp the number of cups, CreateIcons, Decide; clFlowRound.cpp the
  tiles, StartSelection, Decide; flow_course.cpp PlaceRows, StartRow while the
  rows appear, TickIntro.
- clCSScenePlayDemo.cpp LoadInputs, PlaceKart, CreateCamera; the demo scenes'
  steering angle and effect tick.
- clCGameMR.cpp loading, copying and drawing the joints of a FigureSet;
  clCGameDK.cpp through clCGame::DriveKart (it has its own NkShouldHoldBrake
  in the target).
- KartItem.cpp the three held turns of ItemStateMachine; the item bus's
  "raise this effect" (`itemBus->OrMask`) as a helper.
- DrawEffectKartFx.cpp the pair Mtx44_TransformVec3 + subtract the origin: a
  helper matches in 2 of its 10 places.
- SpriteHandle.cpp the TEV stages of DrawDefault (the texture generators, the
  channels and the vertex format do match as steps).
- mapobject.cpp clModelPR's placed drawing.
- The deflected item (`SayDeflected`, Item_ComputeYawRelativeApproach on its
  own position and velocity, `FlyFreeFor`) in 30 item files: as a helper the
  two Vec copies for the call change places on the stack (20 or more lines
  everywhere, ten forms tried).

### Lane 2's range (0x80140000-0x801D0000 and the card files), 12-30

`inline_calls.py` (also `--own`) and `repeated_shapes.py [--across] 5` over
the range: DrawSprite, Timers_Start, DK_TickRandomCall (mapeffect.cpp) and
FindCloseChasers (RaceVoice.cpp) are calls now. Repeats kept as they are,
because a helper changes the object:

- clCSSceneAttract.cpp the logo draw of clCSPartsNintendo and clCSPartsNamco
  (`Logo_Draw`): the three Vec initialisers and the two matrices take other
  stack slots (13 to 26 lines, also with the matrices passed in).
- RaceVoice.cpp: in RaceVoice_Update the call-state block after
  VoiceEvent_PushRace, in RaceVoice_OnItemHitKart the calls once the named
  target is hit, in RaceVoice_CheckGoalTrigger the Z166 call with three
  endings. Each helper stays an out-of-line function (the caller is past the
  inliner's size limit), 96 to 387 lines.
- FlowCardCheck.cpp clFlowCCCharaItem::SetPageCharaGroup as a call of
  SetCharaGroupForPlayer or SetCharaGroup: 75 and 87 lines in Select.
- Not tried, each needs a different return or member set: Sprite.cpp the
  layer collection of two draws (`return;` against `return 0;`), the two
  clCSSceneAttract constructors' field resets, Sci2CardRW.cpp the start of
  the two card face line builders, the paired arrow and timer runs in
  clFlowChara.cpp and clCSSceneAccolade.cpp.

Comments: the 19 functions of 40 lines or more without one (all
constructors) have one now.
