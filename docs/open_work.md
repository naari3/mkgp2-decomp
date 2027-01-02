# Open work, cut for parallel agents

State of 2026-12-30 14:30Z (n3 lane 3), checked against main; the numbers
checked again on 2026-12-31 23:30Z (n3 lane 2, main b22113903) and on
2027-01-02 12:10Z (n3 lane 3, main fc5e6c373): nothing in "Still workable",
the Blocked reasons still hold. Matching is
done: 7612 of 7612 functions match, no unit is `NonMatching`, and no game
function is inline asm. The work since then is **source restoration**
(bringing the source back to the form the game was written in): every
measure below is at its goal, or what is left of it is under "Blocked" with
the reason. Every change must leave `main.dol` byte-identical.

This file lists only what is open, in two parts: **still workable** (there
is a next step to try) and **blocked** (with the reason nothing more can be
done from the code and data we have). Everything it said until 12-30, the
logs of each lane's passes, the tried forms and the tables of the
post-compile rewrites, is kept word for word in
`docs/notes/open_work_history.md`, under "open_work.md as of 2026-12-30"
(older copies above it). Tried forms of the fakematch marks: the comment at
each mark and `docs/notes/fakematch_marks.md`.

Refresh the numbers before relying on them:

    python3 -I tools/restoration.py                       # the Pages "Source restoration" table
    python3 -I tools/restoration.py left [--area game_lo|game_mid|game_hi|game_shared|libs]
    python3 -I tools/oddity_census.py [--list KIND]       # kinds of odd code in src/game, include/game
    python3 -I tools/name_census.py --list check --area AREA   # placeholder names still to look at

(also <https://naari3.github.io/mkgp2-decomp/restoration.html>; how each
number is counted: `docs/notes/restoration.md`). Rules: `AGENTS.md`,
`docs/matching_rules.md`. Where the code is: `docs/source_map.md`. Bugs of
the original game and board libraries: `docs/notes/original_bugs.md`. PC
port work: naari3/mkgp2-pc, `docs/port/open_work.md`.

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

## Who is on what (2026-12-30)

| Range | Who |
| --- | --- |
| src/game below 0x80140000 (`game_lo`), and everything outside src/game (`libs`: sysdolphin, triforce, SDK, MSL, MusyX, THP) | n3 lane 1 |
| src/game 0x80140000..0x801D0000 (`game_mid`) and the card units | n3 lane 2 |
| src/game 0x801D0000 and up (`game_hi`) and the headers under include/game (`game_shared`) | n3 lane 3 |
| Item_*.cpp, ItemObject_*.cpp, *Item.cpp, DrawEffect*.cpp, clCGame*.cpp (whatever their address) | n3 fable thread |

The owners in the tables below follow this split; the coordinator may hand
an item to someone else.

## Do not touch without asking on the board

- **Files the PC port patches** (naari3/mkgp2-pc `port/patches/`): a change
  there breaks the next upstream sync of the port unless it is needed. Look
  for the file in the port's patches first.
- **Marks we recommend keeping; naari3 has not decided**: LavaSplash's
  stand-in classes. If a natural form matches, the mark may go.

## Where the numbers stand (12-31 23:30Z, main b22113903)

`python3 -I tools/restoration.py`:

| Measure | Now |
| --- | --- |
| Vtables the compiler emits from a class | 427 of 427, 426 with their original name |
| Type names with one definition | 545 of 545 (one type fewer since 12-31) |
| Initialised data defined by the unit that uses it | 100 % (2213925 bytes) |
| Functions with a name | 7611 of 7611 |
| Data symbols with a name (of those that need one) | 8764 of 8765; the 1 is a compiler-made literal (amnet_priv.h) |
| Accesses by byte offset (game) / units named by address / data-only units | 0 / 0 / 0 |
| Inline-asm functions to become C | 0 (92 functions and 65 blocks are asm in the original SDK too) |
| Units reordered after compiling / with a declared extab order / NonMatching | 0 / 0 / 0 |
| Code-generation pragmas in game code | 0 (14 in libraries, each needed) |
| Members still called `unk_` / `field_` | 11 by this count, 14 by `left` |
| Marked fakematches | 15 marks in 14 files. `restoration.py` says "17 in 16 files": it also counts the two comments that only say why something is not one (ItemViewer.cpp's `PrintTrans`, MemoryManager_Alloc.cpp's dropped heap check, added 2027-01-01). 2027-01-02: the 7 marks on calls written out one by one went (naari3's choice, `docs/notes/fakematch_marks.md`) |

`left` (every line of these kinds carries a reason except where said):

| Kind | All | No reason | game_lo | game_mid | game_hi | game_shared | libs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| hand-written function prototypes in a source file | 268 | 0 | 37 | 17 | 9 | 0 | 205 |
| hand-written extern data declarations | 30 | 0 | 8 | 3 | 1 | 0 | 18 |
| type defined again in another file | 33 | 0 | 2 | 3 | 0 | 0 | 28 |
| unk / field_ members | 14 | 0 | 1 | 0 | 0 | 10 | 3 |
| reads and writes by byte offset | 51 | 0 | 0 | 0 | 0 | 0 | 51 |
| code-generation pragmas | 14 | 0 | 0 | 0 | 0 | 0 | 14 |
| fakematch marks | 22 | 0 | 4 | 5 | 11 | 0 | 2 |

The Pages restoration table also shows "Placeholder argument names: 112 to
check" (`tools/name_census.py`, kinds `param_def` / `param_decl`, reason
`check`). Those are the names W7 below read and kept (points, pairs, texture
coordinates, one-line helpers, by area 45 / 13 / 31 / 23); the census
keeps them under `check` because none of its rules covers them. The
dashboard's "713 / 720 files complete": the 7 are the `auto_*` data ranges
of "Zero data no source defines" below, not source files.

Since 12-30 14:00Z only one library pragma went (acsocket.c's
`opt_lifetimes`, bc88cab7a); every other number is the same.

Gone since the 12-30 01:20Z list: every data name a source uses (lanes 1,
2 and 3), the 20 bytes of initialised data with no C definition (lane 1),
the prototypes without a reason in clCSResultGP.cpp, clFlowTitle.cpp,
clNormal3D.cpp, clCGameDK/KP/MR/WC.cpp and sysdolphin's cobj.c / tobj.c /
lobj.c, and 13 #pragma lines (lane 1, 13:30Z).

## Still workable

None left (12-30 16:20Z): every row of this list was taken or settled on
12-30, by lanes 1 and 3 (the fable thread's and lane 2's rows too). What
was done is below; what was tried and does not keep the object is under
Blocked. A new row belongs here only with a next step someone can take.

W7, placeholder argument names, is settled in every range: game_lo: settled (lane 1, 12-30 15:30Z: the item, mode and byte names given; the 44 left are points, sets and corners of small geometry and set helpers, the fable thread's item files, and RankSlot's unread fields); game_mid: settled (lane 1, 12-30: FlowCaption_Open's portrait, TurnBackFrom's dir, UpdateParticle's particle; the rest are points and nodes of small helpers); game_hi and game_shared: settled (lane 3, 12-30: TaRun::Set, the result scene helpers, CoinCounter, SlotIcon, PanelOffsetAt, FindNearestKart, AmJvs_DecCoin named; the 31 + 23 left are the two sides of a pair or collision (`a`, `b`), texture coordinates (`s`, `t`), copies (`o`), a render pass argument every caller passes 0 (`arg`), the C library's own names (`memset`'s `c`, `strlen`'s `s`), and one-line helpers (`Tuned(v)`, `Square(a)`)).

Done on 12-30 from this list by lane 1 (byte-identical): W1; W2 (every `typedef struct` of the C++ game units but the C SDK's own, ClSound.cpp's `SND_*` and extlib.cpp's `HSD_VtxDescList`); clFlowClass's sprite ids; the game_lo parts of W3, W4, W7 (what is left there is settled, see each row); W8 in every range (the names left with a number are course numbers, `kSprKeys10..33`; item and character indexes; bit groups, `kGroup02..40`; cursors into the 64- and 48-entry random tables, `rand64` / `rand48`; and members nothing reads), and W5 / W6 of game_lo moved to Blocked. W3 is settled everywhere (read 12-30): clTestMode's top menu lines and `BLINK_FIRST_HIDDEN` became members; the rest are a flow's second sync wait (`FLOW_X + 1`), a resource or voice series plus an index (`RES_CHARASEL_STAR + n`, `SE_VOICE_MARIO + 19`), a group or column plus an index (`ASK_CARD + n`, `TACOL_TITLE + 10`), or one past or before the last (`ATTRACT_KINDS + 1`, `DEMO_FRAMES - 1`). W4 is settled everywhere (read 12-30): `Coin::ReturnToRow` became a method and `VSMode_Init` takes `clGameBattle *`; the rest pass the object to another module's function (`ItemPool_Release`; the ItemTracker calls of the item inlines; Sprite.cpp's `SpriteAnim_DrawFrames` / `SampleTree`, the C side's SpriteAnim API, see Sprite.h), to a function that does not read it (`EndingText_Draw`, `Card_VerifyChecksum`, both `void *unused`), or to the card parser that fills it (`CardSaveData_Parser(LegacyCardData *dest, ..)`, the C parser of the old card layout).

Done on 12-30 from this list (lane 3, byte-identical): clMrrDisp2's
`Pulse(this, ..)` is `clMrrItem::Pulse`; clRsContinue.cpp's hand prototype
of `clRsCard_Create` is in game/clRsCard.h; clYokome's doubled null test is
the static release helper CupRoundTable.cpp has (`DestroyInstance`);
`NameBuf::Get` reads `c[i + 1]` instead of a byte offset from `this`;
ChoicePanelInline.h (W9, the fable thread's header) names its sprite ids
(`SPR_ANI_BLUE_PLATE02_START`, `SPR_ANI_SP_CURSOL_START`, ...) and has its
includes out of the `extern "C"` blocks, which also took its 5 late includes.
W10 (lane 2's range, taken by lane 3): Sci2CardRW.cpp's two card face
builders share `ClearFaceUnlessRewrite`; clFlowChara.cpp draws its header,
arrows and bars through OptionalSprite.h's `DrawSprite`; clCSSceneAccolade
has `GoAfterPrize` (the state after the prize, two places) and
`FadeTitleIn(next)` (the title and coin fade-ins).
Arguments named from their use (W7): `TaRun::Set` (kart, chara, cc,
reverse, longRound, cup, time), the result scene helpers (`flakes`, `star`,
`panel`, `half_`), `CoinCounter` and `SlotIcon` (`slot`), `PanelOffsetAt`
(`base`), FindNearestKart's `scratch`, acLib's `AmJvs_DecCoin` (`index`).

## Blocked, with the reason

Nothing more can be done for these from the code and data we have. Look
again only if the reason stops holding.

| What | Count | Why it stays |
| --- | ---: | --- |
| Fakematch marks | 15 (by range as in the table above; 22 until the 7 written-out calls went on 01-02) | A mark goes only when a natural form matches (naari3, 12-29), or, for calls written out one by one, when the original was written so too (naari3, 01-02: the 7 such marks went). Searched again 12-31, none went. `docs/notes/fakematch_marks.md`: KartMovement's `slope` and clEzNamCam2's `voiceTime` were tried again on 12-30 and stay; the other 13 have no new hypothesis: stand-ins invented to place what a dropped function left (LavaSplash, clRsCard `clDroppedScene`, EnmyFaceEffect `ReportLoadErrors`), the four gotos whose block the original has behind the return (no wording moves it), and library code (THPDec.c, acsocket_staging.h). Try one again only when a type, a member's meaning or a shared inline around it changes. |
| The vtable whose class has no original name | 1 | clCounterInterface's base list at 0x804EE898 is a local of clNameDisp.cpp; no string names it (see its comment). |
| `unk` / `field_` and `unusedNN` members, members named by offset | 14 `unk`; 119 `unused` / offset names (57 in shared headers) | Written by a constructor or reset (0, 1, -1, 0.0f) or by a file record, and read by no code (KartTuningEntry, KartParamSet, PathEntry, KartMovement, the clGame* scenes, ...): no use says what they hold. autodata.h's three are raw word types; amsys.h's and acsocket_private.h's are board state no code reads. |
| Padding written as members | 232 in 105 files (169 in shared headers) | `tools/pad_evidence.py`: no code reaches any of these bytes by name, offset or cast. Most are gaps in the item work views over ItemObject's work area, bytes of file / card / link records the game never reads, and object bytes no code touches after the constructor's clear. |
| `ASSUMED` comments | 91 (2027-01-01; what was tried for the dropped functions: docs/notes/assumed_functions.md) | Guesses the image can neither confirm nor refute, kept as the dead-stripped rule says (matching_rules.md §0, naari3 12-02): functions the linker dropped that only place literals or strings, function boundaries inside one pool (clFlowRound, clCSResultChallenge, clEnemyThinkBox, clFlowBtPlease, clDNStartDino), file names of units with no text (BootText, AccumTimer, CoinInputConst), names of inlined helpers, and the uncalled `CheckType` checks. |
| `#include` after code | 56 in 24 files | Checked one by one (lane 3, 12-29 23:00Z): a data header placed at its table's place in the data order (CupOrder.h, CourseNameAnims.h, DnStartGateArea.h, AI_CalcLapSpeedBonus_pool.h), an `.inc` whose `.text` must be created at that point under `-sym on` (NamCamFlow_mntask.inc, clTimeupDisp_dtor.inc), or a header that needs the unit's declarations above it. Moving any breaks the build or changes the object. |
| An enum name plus a number in lane 3's range | 33 | A series base plus an index (`RES_CARDINFO_CUP_CHALLENGE + 2 * cup`) or a flow's second sync wait (`FLOW_X + 1`); a member per value would only repeat the arithmetic. |
| `this` compared with 0 | 24 (Item.cpp 17, FlowDispatcher.cpp 2, ...) | Removing the test changes the code: the original tests it. |
| Non-void functions with no return | 2, and Item_OrbitAnchorKart, ItemHandler_Star | The original's: any `return` with a value adds an instruction. |
| `extern "C"` function definitions | 4 (OSAlloc_Game.cpp) | SDK heap functions the port defines in C (docs/notes/extern_c_functions.md). |
| Module state as one struct (`g_<module>_` globals) | 2 files | Tachometer.cpp's ten: two in .sdata and eight in .sbss with `g_tachUnit` between them. ClStream.cpp's three (`g_ClStream_Initialized`, `SavedInterruptLevel`, `LockDepth`) are .sbss too. A struct of more than 8 bytes leaves .sbss for .bss, which moves them. The other files the census names hold tables by course, round or animation (CourseEnvironment's `g_zoneObjects_*`, clCGame's `g_mgCourseKP_cc0h0` ..., DrawEffectSpriteFx's `g_inkDripAnimA/B`, ItemModelTables' `g_itemAnimRanges_*`), not module state (lane 1, 12-30). |
| Float literals one step off a short value | 4 | HitMessageOverlay.cpp's `0.78999996f`: no product or ratio of short values gives it, and dozens of short sums and differences do (0.29f + 0.5f, 1.79f - 1.0f, ...). DrawEffectSpriteFx.cpp's `0.072000004f` (0.06f * 1.2f, 0.12f * 0.6f, 0.09f * 0.8f, ...) and Item_BikuriHako.cpp's `1.8000001f` (1.2f * 1.5f, 0.6f * 3.0f, 0.72f * 2.5f, ...) have many short products. Nothing around any of them picks one. mapobject.cpp's `-2.6006978f` is a placement angle in radians (-149.008 degrees) among other unrounded ones, not a short value (lane 1, 12-30). |
| clDNStartDino's `kEmberRandCenter` / `kEmberRandSpan` | 2 | Objects behind their readers: as literals Hinoko::Spawn takes other registers. |
| clEnemyFace `1.2240002f` | 1 | Two float steps above 1.224f; no product or sum of the file's values gives it. |
| Copies left written out in lane 3's range | FlowCardCheck's `grp` loops, CardReward's shuffle, clEnemyRunInterface's speed approach | Tried as helpers and templates: the target allocates other registers. Whole small functions of different classes (clMnHandleTask / clMnPedalSprTask::Close, clNoDisp / clNameDisp::Start, the card menus' Yes/No pairs) cannot share code without a common base the RTTI does not have. |
| clYokome / CupRoundTable release as `delete` | 2 | A class `operator delete` that clears the static storage (the natural form of "if (p) memset") changes the image. |
| Two pairs of classes that share long runs (RsContinue00 / RsContinueTaskBT, clCSModel / clCSOrgKartModel) | 2 pairs | Looked at 12-30 (lane 3): the copies are out-of-line members of classes with different bases (clSceneInterface and clMnCardT0Interface; ChooseYes, Draw), each in the image as a function of its own, in two units; clCSOrgKartModel's constructor hides another joint list and loads the driver only on request. The original copied the code; there is nothing to share. |
| W10 helpers that change the object | 3 | Tried 12-30 (lane 3): Sprite.cpp's layer collection and sort of SpriteAnim_DrawFrames / SampleTree as inline helpers (a sort helper, or a collect helper returning whether it fit in 120): both change the image. clFlowChara's three star rows as one `HideMissingStars(bar, marks, level)`: changes it (each row has its own pointer and counter form). The two clCSSceneAttract logo constructors (clCSPartsNintendo, clCSPartsNamco) are two classes with no common base in the RTTI; their resets are the original's copies. |
| Long functions not split | the 40 longest from 0x801D0000, and lane 1's list | No block keeps the object as a helper (lists in the history copy, "Long functions split into named steps"). |
| Shared steps of the item, effect, menu and challenge files | the history copy, "Shared steps ..." | Each tried and changes the object (stack slots, an extra flag). |
| Weak names from `tools/extab_user_renames.json` | car.cpp 4, KartMovement.cpp 1, MnCardSys.cpp 1 | car.cpp: two copies of MSL's list helpers the linker keeps only with two names; KartMovement.cpp: a Vec3c local grows the frame; MnCardSys.cpp: an RTTI name nothing reads, which our link drops and the original kept. |
| Post-compile object rewrites (sdata2 export names, target names) | 2 steps | They do not change main.dol; they only line up objdiff's symbol names. |
| Zero data no source defines | 2 ranges (40 bytes), and 176 bytes of strings | `tools/zero_data_survey.py`, the 3 units the dashboard counts as not complete (2027-01-01, lane 3). .bss 0x806792B0 (8 bytes, between clFlow and clFlowCard, not alignment: 0x806792B0 is already 8-aligned and clFlowEntry.cpp between has no .bss) and 0x80679CC0 (0x20 bytes behind clEnemyFace's four requests, in front of EnmyFaceEffect, already 32-aligned): no code reads them, so no declaration can be checked. The strings at .rodata 0x802E9E08 are the messages of a checking heap in MemoryManager_Alloc.cpp whose functions the linker dropped; a stand-in that only prints them matches, but is an invented function that only places strings, a fakematch by docs/matching_rules.md (2026-12-02 12:55Z), so it is not in the source. None of the three is made by the linker or a library, so the dashboard keeps counting them. Owned the same day: Debug_BBA (init/__start.c, whose .sbss links after OSThread.c's like the SDK's os library), __global_destructor_chain (global_destructor_chain.c), errno (a new MSL_C/errno.c between alloc.c and e_log.c) and g_dvdLoadCallback (sysdolphin perf.c: melee's perf.c has its one 8-byte .sbss object, start_time, at the same place between wobj.c and class.c; mkgp2's linker dropped start_time's readers). |
| Hand prototypes and type copies with a reason | 266 prototypes, 30 data externs, 32 types | A caller view whose code depends on the declared type (AmSys_IsReady tested signed in acLib.cpp, AmJvs_GetNodeCount / GetBaseStatus), SDK and libc functions in game units built without MSL's headers, MusyX of another version (ClSound.cpp), and the SDK's own copies. |
| Byte-offset accesses and pragmas in libraries | 51, 14 | SDK and library code as its own sources have it (alloc.c, GXFifo.c, THPDec.c's `__THPGetBit`, ...). |
| RankLog.cpp would be ranklog.cpp | 1 | The name in its strings; a case-only rename breaks Windows checkouts. |
| Middleware placeholder names | 375 | No public decompilation of the same functions to compare with (triforce, TRK, THP, MusyX, ...). |

## Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc. What the
  port keeps PC-only is listed in the history copy, "PC-only changes the
  port keeps".
