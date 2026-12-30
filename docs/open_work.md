# Open work, cut for parallel agents

State of 2026-12-30 14:30Z (n3 lane 3), checked against main. Matching is
done: 7612 of 7612 functions match, no unit is `NonMatching`, and no game
function is inline asm. What is left is **source restoration**: the bytes
are right, but the source is not yet the form the game was written in.
Every change must leave `main.dol` byte-identical.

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

## Where the numbers stand (12-30 14:00Z)

`python3 -I tools/restoration.py`:

| Measure | Now |
| --- | --- |
| Vtables the compiler emits from a class | 427 of 427, 426 with their original name |
| Type names with one definition | 546 of 546 |
| Initialised data defined by the unit that uses it | 100 % (2213925 bytes) |
| Functions with a name | 7611 of 7611 |
| Data symbols with a name (of those that need one) | 8764 of 8765; the 1 is a compiler-made literal (amnet_priv.h) |
| Accesses by byte offset (game) / units named by address / data-only units | 0 / 0 / 0 |
| Inline-asm functions to become C | 0 (92 functions and 65 blocks are asm in the original SDK too) |
| Units reordered after compiling / with a declared extab order / NonMatching | 0 / 0 / 0 |
| Code-generation pragmas in game code | 0 (15 in libraries, each needed) |
| Members still called `unk_` / `field_` | 11 by this count, 14 by `left` |
| Marked fakematches | 23 comments in 20 files |

`left` (every line of these kinds carries a reason except where said):

| Kind | All | No reason | game_lo | game_mid | game_hi | game_shared | libs |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| hand-written function prototypes in a source file | 268 | 0 | 37 | 17 | 9 | 0 | 205 |
| hand-written extern data declarations | 30 | 0 | 8 | 3 | 1 | 0 | 18 |
| type defined again in another file | 33 | 0 | 2 | 3 | 0 | 0 | 28 |
| unk / field_ members | 14 | 0 | 1 | 0 | 0 | 10 | 3 |
| reads and writes by byte offset | 51 | 0 | 0 | 0 | 0 | 0 | 51 |
| code-generation pragmas | 15 | 0 | 0 | 0 | 0 | 0 | 15 |
| fakematch marks | 23 | 0 | 4 | 5 | 12 | 0 | 2 |

Gone since the 12-30 01:20Z list: every data name a source uses (lanes 1,
2 and 3), the 20 bytes of initialised data with no C definition (lane 1),
the prototypes without a reason in clCSResultGP.cpp, clFlowTitle.cpp,
clNormal3D.cpp, clCGameDK/KP/MR/WC.cpp and sysdolphin's cobj.c / tobj.c /
lobj.c, and 13 #pragma lines (lane 1, 13:30Z).

## Still workable

Each row is a next step someone can take today. Counts are from the census
named in the row, 12-30.

| # | What | Where (count) | Owner |
| --- | --- | --- | --- |
| W3 | **An enum name plus a number** (`--list enum_plus`) not yet read in these ranges (lane 3's range is settled, see Blocked). Give a value its own enum member where it is a value of its own (clTestMode's `pageCursor = 7` beside `TOPLINE_*`); keep the arithmetic where it is an index. | game_lo: settled (lane 1, 12-30 15:15Z: clTestMode's top menu lines and `BLINK_FIRST_HIDDEN` are members; the rest are a flow's second wait `FLOW_X + 1`, the voice series `SE_VOICE_X + 20`, and series bases plus an index); game_mid 30 (clCSPartsTARanking 7, clFlowClass 5, CSPartsResultRank 4, clFlowChara 4, ...); fable: settled (lane 1, 12-30 15:20Z: clCGame's win and lose lines are the voice series plus the line number, clFlowItem's `ASK_CARD + n` / `SELECT_PICK + n` the three cards and picks, Item.cpp's `LAID_ITEM_SLOTS - 1` the last slot) | lane 1, lane 2, fable thread |
| W4 | **A free function called with `this`** (`--list free_this`) not yet read. The rest are settled: other modules' functions taking the object, clMiyoshiCardCreate's DisplayContext text API, Bitpack's C `bitpack_init`. | game_lo: settled (lane 1, 12-30 15:15Z: `Coin::ReturnToRow` is a method, `VSMode_Init` takes `clGameBattle *`, `ItemPool_Release` is the pool's own call); card: CardSaveData_Parser 2; game_mid: Sprite.cpp 2, resultscene.cpp 1; the item inlines ItemHitInline.h 5, ItemHitVoice.h 5, ItemMotionInline.h 4 | lane 1, lane 2, fable thread (item inlines) |
| W5 | **Module state as prefixed globals** (5 or more `g_<module>_` globals in one file): a struct or class of the module's state, where the data layout allows it (the globals keep their order and sections). | ClStream.cpp (game_mid); clCGame.cpp 7, DrawEffectSpriteFx.cpp, ItemModelTables.cpp (fable) | lane 2, fable thread |
| W6 | **Float literals with 7 or more digits** one float step off a short value: find the source value (a product or sum the compiler folded). | mapobject.cpp `-2.6006978f` (game_mid), DrawEffectSpriteFx.cpp `0.072000004f`, Item_BikuriHako.cpp `1.8000001f` (fable) | lane 2, fable thread |
| W7 | **Placeholder argument names no rule explains** (`name_census.py --list check`): most read well as they are (`CollisionObject *a, *b`, `Square(const float &a)`); name the ones where the letter hides a unit or a role. | game_lo: settled (lane 1, 12-30 15:30Z: the item, mode and byte names given; the 44 left are points, sets and corners of small geometry and set helpers, the fable thread's item files, and RankSlot's unread fields); game_mid 19, game_hi 35, game_shared 32 | lane 2, lane 3 |
| W8 | **Names that carry a number** (`--list offset_in_name`) in ranges not settled yet. Most are not offsets but course, item or sprite numbers (clCSSceneAttract's `kSprKeys10..33` are the keys of course 10..33, ShellPile's `sPile43/44/77` items, clTestMode's `cardChar10..12`); rename where a name says more than the number. | game_lo: settled (lane 1, 12-30 15:00Z: ShellPile's tables are named by their item; clTestMode's `cardChar10..12` are character indexes, clGame's RankSlot `flag18..value24` are written and never read, the rest are bits, sizes and SDK names); game_mid 100 (clCSSceneAttract.cpp 87, clRBBubble.cpp 6, ...); fable: settled (clCGameKP's `rnd64` / `rnd48` are cursors into the 64- and 48-entry random tables that `NextRand64` / `NextRand48` read) | lane 2, fable thread |
| W9 | **Raw sprite ids** (`new Sprite(0x24, ..)`, `--list raw_sprite`): the resource name from the table. clFlowClass.cpp's are named (lane 1, 12-30). | ChoicePanelInline.h 4 (the fable thread's header) | fable thread |
| W10 | **Helpers not tried yet in lane 2's range**, each needing a different return or member set: Sprite.cpp's layer collection of two draws, the two clCSSceneAttract constructors' field resets, Sci2CardRW.cpp's start of the two card face line builders, the paired arrow and timer runs in clFlowChara.cpp and clCSSceneAccolade.cpp. | game_mid, card | lane 2 |

Done on 12-30 from this list by lane 1 (byte-identical): W1; W2 (every `typedef struct` of the C++ game units but the C SDK's own, ClSound.cpp's `SND_*` and extlib.cpp's `HSD_VtxDescList`); clFlowClass's sprite ids; the game_lo parts of W3, W4, W7, W8 (what is left there is settled, see each row), and W5 / W6 of game_lo moved to Blocked.

Done on 12-30 from this list (lane 3, byte-identical): clMrrDisp2's
`Pulse(this, ..)` is `clMrrItem::Pulse`; clRsContinue.cpp's hand prototype
of `clRsCard_Create` is in game/clRsCard.h; clYokome's doubled null test is
the static release helper CupRoundTable.cpp has (`DestroyInstance`);
`NameBuf::Get` reads `c[i + 1]` instead of a byte offset from `this`.
Arguments named from their use (W7): `TaRun::Set` (kart, chara, cc,
reverse, longRound, cup, time), the result scene helpers (`flakes`, `star`,
`panel`, `half_`), `CoinCounter` and `SlotIcon` (`slot`), `PanelOffsetAt`
(`base`), FindNearestKart's `scratch`, acLib's `AmJvs_DecCoin` (`index`).

## Blocked, with the reason

Nothing more can be done for these from the code and data we have. Look
again only if the reason stops holding.

| What | Count | Why it stays |
| --- | ---: | --- |
| Fakematch marks | 23 (game_hi 12, game_mid 5, game_lo 2, fable 3, libs 2) | A mark goes only when a natural form matches (naari3, 12-29). `docs/notes/fakematch_marks.md`: KartMovement's `slope` and clEzNamCam2's `voiceTime` were tried again on 12-30 and stay; the other 21 have no new hypothesis: stand-ins invented to place what a dropped function left (LavaSplash, clRsCard `clDroppedScene`, EnmyFaceEffect `ReportLoadErrors`), the four gotos whose block the original has behind the return (no wording moves it), calls written out over arrays where a loop with a call is never unrolled (FlowCardCheck, clFlowClass, clCGameKP, PreloadItemResources, miyazakishare), and library code (THPDec.c, acsocket_staging.h). Try one again only when a type, a member's meaning or a shared inline around it changes. |
| The vtable whose class has no original name | 1 | clCounterInterface's base list at 0x804EE898 is a local of clNameDisp.cpp; no string names it (see its comment). |
| `unk` / `field_` and `unusedNN` members, members named by offset | 14 `unk`; 119 `unused` / offset names (57 in shared headers) | Written by a constructor or reset (0, 1, -1, 0.0f) or by a file record, and read by no code (KartTuningEntry, KartParamSet, PathEntry, KartMovement, the clGame* scenes, ...): no use says what they hold. autodata.h's three are raw word types; amsys.h's and acsocket_private.h's are board state no code reads. |
| Padding written as members | 232 in 105 files (169 in shared headers) | `tools/pad_evidence.py`: no code reaches any of these bytes by name, offset or cast. Most are gaps in the item work views over ItemObject's work area, bytes of file / card / link records the game never reads, and object bytes no code touches after the constructor's clear. |
| `ASSUMED` comments | 102 (game_lo 35, game_mid 24, game_hi 19, shared 17, fable 7) | Guesses the image can neither confirm nor refute, kept as the dead-stripped rule says (matching_rules.md §0, naari3 12-02): functions the linker dropped that only place literals or strings, function boundaries inside one pool (clFlowRound, clCSResultChallenge, clEnemyThinkBox, clFlowBtPlease, clDNStartDino), file names of units with no text (BootText, AccumTimer, CoinInputConst), names of inlined helpers, and the uncalled `CheckType` checks. |
| `#include` after code | 61 in 25 files | Checked one by one (lane 3, 12-29 23:00Z): a data header placed at its table's place in the data order (CupOrder.h, CourseNameAnims.h, DnStartGateArea.h, AI_CalcLapSpeedBonus_pool.h), an `.inc` whose `.text` must be created at that point under `-sym on` (NamCamFlow_mntask.inc, clTimeupDisp_dtor.inc), or a header that needs the unit's declarations above it. Moving any breaks the build or changes the object. |
| An enum name plus a number in lane 3's range | 33 | A series base plus an index (`RES_CARDINFO_CUP_CHALLENGE + 2 * cup`) or a flow's second sync wait (`FLOW_X + 1`); a member per value would only repeat the arithmetic. |
| `this` compared with 0 | 24 (Item.cpp 17, FlowDispatcher.cpp 2, ...) | Removing the test changes the code: the original tests it. |
| Non-void functions with no return | 2, and Item_OrbitAnchorKart, ItemHandler_Star | The original's: any `return` with a value adds an instruction. |
| `extern "C"` function definitions | 4 (OSAlloc_Game.cpp) | SDK heap functions the port defines in C (docs/notes/extern_c_functions.md). |
| Tachometer.cpp's `g_tachometer_*` as one struct | 10 | Two in .sdata and eight in .sbss with `g_tachUnit` between them; a struct of more than 8 bytes leaves .sbss for .bss (lane 1, 12-30). CourseEnvironment.cpp's `g_zoneObjects_*` / `g_courseZones_*` are per-course tables, not module state. |
| HitMessageOverlay.cpp's `0.78999996f` | 1 | One float step below 0.79f. No product or ratio of short values gives it, and dozens of short sums and differences do (0.29f + 0.5f, 1.79f - 1.0f, ...); nothing around it picks one (lane 1, 12-30). |
| clDNStartDino's `kEmberRandCenter` / `kEmberRandSpan` | 2 | Objects behind their readers: as literals Hinoko::Spawn takes other registers. |
| clEnemyFace `1.2240002f` | 1 | Two float steps above 1.224f; no product or sum of the file's values gives it. |
| Copies left written out in lane 3's range | FlowCardCheck's `grp` loops, CardReward's shuffle, clEnemyRunInterface's speed approach | Tried as helpers and templates: the target allocates other registers. Whole small functions of different classes (clMnHandleTask / clMnPedalSprTask::Close, clNoDisp / clNameDisp::Start, the card menus' Yes/No pairs) cannot share code without a common base the RTTI does not have. |
| clYokome / CupRoundTable release as `delete` | 2 | A class `operator delete` that clears the static storage (the natural form of "if (p) memset") changes the image. |
| Two pairs of classes that share long runs (RsContinue00 / RsContinueTaskBT, clCSModel / clCSOrgKartModel) | 2 pairs | Looked at 12-30 (lane 3): the copies are out-of-line members of classes with different bases (clSceneInterface and clMnCardT0Interface; ChooseYes, Draw), each in the image as a function of its own, in two units; clCSOrgKartModel's constructor hides another joint list and loads the driver only on request. The original copied the code; there is nothing to share. |
| Long functions not split | the 40 longest from 0x801D0000, and lane 1's list | No block keeps the object as a helper (lists in the history copy, "Long functions split into named steps"). |
| Shared steps of the item, effect, menu and challenge files | the history copy, "Shared steps ..." | Each tried and changes the object (stack slots, an extra flag). |
| Weak names from `tools/extab_user_renames.json` | car.cpp 4, KartMovement.cpp 1, MnCardSys.cpp 1 | car.cpp: two copies of MSL's list helpers the linker keeps only with two names; KartMovement.cpp: a Vec3c local grows the frame; MnCardSys.cpp: an RTTI name nothing reads, which our link drops and the original kept. |
| Post-compile object rewrites (sdata2 export names, target names) | 2 steps | They do not change main.dol; they only line up objdiff's symbol names. |
| Zero data no source defines | 6 ranges | `tools/zero_data_survey.py`: g_dvdLoadCallback sits between sysdolphin's wobj.c and class.c; the rest is library data (Debug_BBA, the global destructor chain, errno) and two unread .bss ranges. |
| Hand prototypes and type copies with a reason | 266 prototypes, 30 data externs, 32 types | A caller view whose code depends on the declared type (AmSys_IsReady tested signed in acLib.cpp, AmJvs_GetNodeCount / GetBaseStatus), SDK and libc functions in game units built without MSL's headers, MusyX of another version (ClSound.cpp), and the SDK's own copies. |
| Byte-offset accesses and pragmas in libraries | 51, 15 | SDK and library code as its own sources have it (alloc.c, GXFifo.c, THPDec.c's `__THPGetBit`, ...). |
| RankLog.cpp would be ranklog.cpp | 1 | The name in its strings; a case-only rename breaks Windows checkouts. |
| Middleware placeholder names | 375 | No public decompilation of the same functions to compare with (triforce, TRK, THP, MusyX, ...). |

## Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc. What the
  port keeps PC-only is listed in the history copy, "PC-only changes the
  port keeps".
