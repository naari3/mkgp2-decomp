# Open work, cut for parallel agents

State of 2026-12-23 07:00Z (n3 lane 1). Matching is done: 7612 of 7612
functions match, no unit is `NonMatching`, and no game function is inline asm
any more. What is left is **source restoration**: the bytes are right, but the
source is not yet the form the game was written in. Every change must leave
`main.dol` byte-identical.

The per-unit logs this file carried until 12-22 (what was tried and why it did
not land: float pool groups, TaPassword, extab order, the fakematch rounds of
12-01..12-04) are in `docs/notes/open_work_history.md`. Older docs that say
"see docs/open_work.md" for one of those mean that file. Tried forms for
fakematch marks are in `docs/thread_tips.md` (search for the unit name).

Refresh the numbers before relying on them: `python3 -I tools/restoration.py`
(about 5 s, also on <https://naari3.github.io/mkgp2-decomp/restoration.html>;
how each number is counted: `docs/notes/restoration.md`). Rules: `AGENTS.md`,
`docs/matching_rules.md`. PC port work: naari3/mkgp2-pc, `docs/port/open_work.md`.

## How to take a piece

- **One unit = one claim = one agent.** Open a `[unit-claim] retrofit:<path>`
  issue before editing a unit and close it the moment you leave it. On
  12-23 07:00Z the only open claim was `src/util/bitpack.c` (n3).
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
  not show in a function diff (clCGameKP, 12-23).

## Who is on what (2026-12-23)

| Piece | Who |
| --- | --- |
| Shared headers and readability outside 0x80140000..0x801D0000 (names, enums in `include/game/GameIds.h`, loops, data tables) | n3 lane 1 |
| Card / PlayerData units, partial view structs | n3 lane 2 |
| Module headers and enums for units at 0x80140000..0x801D0000 | n3 lane 3 |
| extab order, function pragmas and marks below 0x801D0000; inline emission order; `ChoicePanel` | n3 fable thread |
| Anything else in the table below | free: say on the board (`tools/agent_board.py`) which row you take |

## Do not touch without asking on the board

- **Files the PC port patches** (naari3/mkgp2-pc `port/patches/`): a change
  there breaks the next upstream sync of the port unless it is needed. Look
  for the file in the port's patches first.
- **Marks we recommend keeping; naari3 has not decided yet**: the uncalled
  stand-in functions that only place strings
  (`include/game/types/StrippedHeaderFunction.h`, csSceneCoinMilage,
  CardCreate_Page), LavaSplash and clCSSceneAccoladeTA (the stand-ins of
  clMiyazaki and clMnYesNoWindow went 12-24: every string had a real
  place, see docs/thread_tips.md). The evidence is in `docs/notes/open_work_history.md`
  ("Fakematch marks waiting for a decision"). If a natural form matches, the
  mark may go. naari3 answered only for `bitpack_init`
  (src/util/bitpack.c, 12-23 「bitpack_init外して良さそう」): it is unmarked,
  the byte offset is a variable of the original. Six natural
  `self->schema[i]` loops differ only by register numbers; the compiler's
  own induction variable takes r4, the target has the offset in r8 beside
  `bits` and `i`, a register above the parameters.
- **Units parked with an unsolved order puzzle**: clCSSceneAttract
  (since 12-23 real std::lists and every function matches; one extab
  position left, ~clTaskInterface, and with `-sym on` the text is right
  except the order of clTaskInterface's five members; thread_tips
  "clCSSceneAttract with real std::list"), car.cpp (data and extab order: one consistent generation order; MainUpdate
  has no always_inline any more, but its inline CmuStateBody and an inline
  ItemEffectTable::Apply do not go together, thread_tips "car.cpp generation
  order: one list, no contradiction"; the text order needs no table since
  12-23 night: -sym on and four files of its own, thread_tips "car.cpp
  under -sym on"; since 12-23 the unit is car.cpp
  again, C++ except CarObject_FrameUpdate and the tail, 62 of its 84
  functions members; an MslObject using the real std::vector<bool> and
  std::list, see docs/notes/msl_cpp.md. Six functions still carry a
  hand-written extab entry (Collide, ApplyImpact, Tick, PerFrameStep,
  MainUpdate, FrameUpdate); the ItemStateBlock group gets its tables from
  the compiler since 12-23 (thread_tips "Hand-written extab back to the
  compiler"). ApplyImpact's one Vec3c (sp+0x2c, the slot of `d`) is alive
  only from the EffectState_HasContent return to StrPcb_StartPulse, so it
  is a copy made inside that block; `Vec3c fwd(mtx[0..2])` there grows the
  function by 12 bytes. Tick's Vec3c sits at sp+0x14 above the sqrtf
  slot and the two terrain ints (sp+0x8..0x10): a block-scoped Vec3c gets
  the right range but the lowest slot, a function-scope one the right slot
  but a range to the end, and block-local ints go to registers. MainUpdate
  gets the right range and slots with the quaternion as a local of an
  inline that also makes the KartMovement_SetRotation call and the three
  vectors in the `if` block, but its table lists the vectors in reverse
  (target: axis 0x1c, colY 0x28, up 0x34, so axis is built last yet has
  the lowest slot); nesting the declarations swaps the slots instead.
  Doing it also means generating CmuQuat's destructor as Quat_Dtor.
  Text order: solved 12-23 night, see the first lines of this entry.
  Fable's rule on ordinary helpers checked 12-24 14:15Z: Apply as an
  ordinary function in view of MainUpdate blocks CmuStateBody the same way,
  thread_tips "car.cpp generation order".
  ThinkBoxCreate keeps its own CarObject_GetRenderObj declaration: it
  includes include/game/car.h only further down, and the line is context
  in its port patch),
  clMnPopup (data order), DbgMenu, Sci2Card, CardCreate_Page and RivalRun
  (pool order fixed by their literals). Looked at again 12-24 14:10Z (lane 1)
  with fable's rule (a non-inline helper's literals are numbered where it is
  defined) and "`-inline deferred` = last function first": clMnPopup's three
  .rodata entries are type records and names (clMnTaskManager in front of
  clYTaskManager<clMnTaskInterface>, thread_tips "clMnPopup"), not literals,
  so the rule does not reach them. DbgMenu's literal pool is the unit's own
  already; what is left is the name "clHidaka_test99" in
  autodata/rodata_8032D270.c, a class of which only the name is in the image
  (see that file), not an order question. Sci2Card has no order table, no
  autodata and owns its pool: nothing is left there. CardCreate_Page: the
  never-called stand-in CardRwStatus_DrawUnlinked is gone (lane 2, 12-24
  15:50Z): the status line the ten card pages print is CardRwStatus_Draw,
  an ordinary function defined where the string is numbered. The unit is
  `-inline deferred,noauto`, so the pages expand it only with
  `#pragma auto_inline on` around its definition (marked); `inline` numbers
  the string in each page, and the whole unit without noauto does not
  match. RivalRun: see its sdata2_806D7380
  row in section A.

## A. Matching

Done. `report.json` says 7612 of 7612; `configure.py` has no `NonMatching`
unit.

## B. Game inline assembly

Done (12-02). 90 functions and 65 `asm { }` blocks are asm in the original
SDK and library sources too (`tools/original_asm.json`); that is not work left.

## C. Source restoration

`python3 -I tools/restoration.py left`, 2026-12-25 16:20Z (lanes 1-3 moving prototypes into owner headers since 11:40Z), over every tracked
source (libraries too; autodata and MSL headers left out). "With a reason"
means a comment on the line or just above it (for declarations: on their
own line or above their block); order table entries count as explained when docs/open_work.md names
the unit, and every mark is its own reason. `left --area game_hi` (or
game_lo, game_mid, game_shared, libs) lists the files of one range, the most
unexplained first. Ranges: below 0x80140000 lane 1, 0x80140000-0x801D0000
lane 2, 0x801D0000 and up and outside src/game lane 3, marks the fable thread.

| Kind | Count | With a reason | Without | Files | Below 0x80140000 | 0x80140000-0x801D0000 | 0x801D0000 and up | Shared game headers | Outside src/game | Most in |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| fn_ address names of functions (in code) | 1 | 1 | 0 | 1 | 0 | 0 | 0 | 1 | 0 | Scene_80163C68Private.h 1 |
| lbl_ address names of data that needs a name (in code) | 49 | 10 | 39 | 9 | 10 | 2 | 3 | 7 | 27 | chorus_fx.c 25, Sci2Card_BuildRetryReceiptLine.c 7, clCSSceneAccoladeTA_rodata.inc 6, BootDispatcher.cpp 3, clCSSceneAccolade.cpp 2 |
| lbl_ names of compiler-made data (strings, float pool, jump tables; no name in the original) | 1632 | 1632 | 0 | 63 | 317 | 348 | 392 | 557 | 18 | car.cpp 237, KartMovement.cpp 227, clCSSceneAccoladeTA.cpp 126, clDNStartDino.cpp 93, clFlowCard.cpp 82 |
| unk / field_ members | 43 | 22 | 21 | 13 | 1 | 11 | 0 | 15 | 16 | stdio.h 13, KartMovement.h 11, KartTuningEntry.h 4, autodata.h 3, carobject_private.h 2 |
| reads and writes by byte offset | 54 | 54 | 0 | 10 | 0 | 0 | 0 | 0 | 54 | alloc.c 18, GXFifo.c 12, __gx.h 9, displayfunc.c 5, os.h 3 |
| hand-written function prototypes in a source file | 2079 | 1297 | 782 | 288 | 1012 | 496 | 263 | 92 | 216 | clCSSceneAttract.cpp 111, clMiyazaki.cpp 92, car.cpp 85, ItemClassTable.c 78, runtime.c 72 |
| hand-written extern data declarations in a source file | 304 | 249 | 55 | 74 | 110 | 106 | 71 | 0 | 17 | clFlowCard.cpp 67, car.cpp 40, clDNStartDino.cpp 30, KartMovement.cpp 15, clMnYesNoWindow.cpp 10 |
| type defined again in another file | 35 | 35 | 0 | 17 | 0 | 2 | 0 | 0 | 33 | OSModule.h 7, OSThread.h 5, dvd.h 5, musyx.h 3, OSMutex.h 2 |
| code-generation and inlining pragmas | 33 | 32 | 1 | 26 | 9 | 2 | 5 | 2 | 15 | THPDec.c 3, BootDispatcher.cpp 2, EnmyFaceEffect.cpp 2, Sci2Card.cpp 2, DebuggerDriver.c 2 |
| order tables (text / data / extab entries) | 336 | 336 | 0 | 5 | 108 | 219 | 9 | 0 | 0 | clCSSceneAttract.cpp 192, car.cpp 108, KartMovement.cpp 27, clEzMenu.cpp 6, clMnPopup.cpp 3 |
| fakematch marks (comments) | 37 | 37 | 0 | 29 | 7 | 9 | 17 | 1 | 3 | clCSSceneAccoladeTA.cpp 3, NamCamFlow.cpp 2, Terrain.c 2, clCSSceneAttract.cpp 2, clEzMenu.cpp 2 |

Hand prototypes left at 0x801D0000 and up (lane 3, 12-25 16:20Z: 263, 410
at 12:00Z; none without a reason outside the fable thread's and lane 2's units): SDK, C library and sysdolphin functions carry a one-line reason
where they stay (the SDK headers include libc/stdio.h and friends, which need
the MSL headers that game units are built without; adding `-i` for MSL to a
unit is a configure.py change per unit, untried). operator new/delete come
from game/types/operator_new.h (24 units there; 81 game units had their own
copies). The owners below 0x801D0000 got the callers' functions in their
headers (lanes 1 and 2, 12:40Z-13:30Z), and the callers here include them
where the image stays the same. A caller that keeps its own prototype says
why on the line, checked by building with the header's form: KartChoiceFinish
(GetDisplayBufferIndex as signed char: no sign extension at the call),
clCSPartsContPlayerBT (PcbSlot_GetSceneByIndex compared signed), clEzTop
(volatile g_raceCounter), clFlowItem (long g_characterId), clFlowBtPlease
(PCBCheck.h's PcbSlot_GetByIndex view), clCGameDemoYI and csSceneCoinMilage
(other views of the frustum, coin table and text objects). Scene factories
(clMnSystem_Create, clRsContinueTA/BT/00_Create, clCSSceneNextRaceBT/GP_Create,
clCSSceneChangeSingle_Create, clCSSceneAccoladeTA_Create) return the
clSceneInterface * their callers hold (same image). Left without a reason:
ThinkBoxCreate, clEnemy* (fable thread), the card units (lane 2), and
SpriteHandle users that wait for SPRITEHANDLE_RGB_INT (clCGameDN,
ItemSelectChildSprite).
Owner headers that are C++ only (ItemAliasSprite.h pulls `<memory>`) cannot
take C users.

The lbl_ names of compiler-made data stay by rule (no name in the original).
The lbl_ names of real data outside src/game are musyx chorus_fx.c's asm
labels (original asm, 25). Offsets outside src/game are the SDK's own
register and heap arithmetic (alloc.c, GXFifo.c, __gx.h), each with a
comment. Outside src/game every hand prototype and pragma has a reason
(12-25 16:00Z, lane 3): each one was checked by building without it or with
the header that has the name. What stays is mostly SDK headers that pull
libc/stdio.h (MSL's <stdarg.h>), the AM library's headers typing its
functions on other structs, C math declarations whose removal changes the
image, and zlib's own declarations; the pragmas that changed nothing
(GXPerf's scheduling, __ppc_eabi_init's peephole) are gone. tools/host_check.py
covers game units only (library units fail it unchanged).

`python3 -I tools/restoration.py`, 2026-12-23 07:00Z (updated rows dated):

| Measure | Now | What is left, and what to try next |
| --- | --- | --- |
| Vtables the compiler emits from a class | 426 of 426, all with their original name | Done |
| Type names with one definition | port_readiness counts 1 name (12-24 06:30Z) | clFlowCCInterface is one definition since 12-24 (SlideIn/SlideOut take no argument in the real header; the copy is gone). clFlowGpPlease (clFlow.cpp's size-only stand-in: the real class holds a std::list, and `<list>` makes clFlow emit std::sqrtf's weak statics ahead of their target place, see clFlow.cpp:164), ListNode (KartPreview.cpp and clCSSceneCardBrowse.cpp each spell a std::list node by hand; both lists should become std::list, which may meet the same sqrtf statics). Tried 12-24 15:30Z (lane 3) on KartPreview: `struct PreviewList : std::list<clCSModel *>` with `<list>` (MslObject) builds and puts every function in its place (the __list_deleter code goes to clItemBoxManager's copy), and with the walk taking a `const_iterator` first and an `iterator` last (the hand CIter is a const_iterator built from an iterator) PreviewModel_RenderAll comes out the same; left: PreviewModel_RenderLayer has the list and its end node in swapped registers (r30/r31) with `iterator e = l.end(); RenderRange(l.begin(), e); l.erase(l.begin(), e);`, and ~PreviewList tests `this` three times where the target tests it twice (one class level too many between PreviewList and __list_deleter). With `typedef std::list<clCSModel *> PreviewList;` the destructor has the target's size (0x78), but the compiler emits its instantiation behind PreviewModel_FreeLists, where the target has it behind clCSModel's constructor (MWCC refuses `template std::list<clCSModel *>::~list();` to place it). Merged 12-24: EffectSteering (`include/game/types/EffectSteering.h`), NameEntry (`include/game/types/NameEntry.h`, also clRsCard's SetupName), C7ItemOwners (`include/game/types/C7ItemOwners.h`), clCounterInterface. Lane 2's partial views are the section below. |
| Members still called `unk_` / `field_` | 27 (12-23 evening; 33 before) | BootState's three were AmInfo padding (now pad11/pad16/pad5C). The rest have no reader in game code: KartMovement.h (11, parked unit), KartTuningEntry 0x08/0x0C/0x34/0x54 (the three GetKartTuningEntry callers read only 0x2C, 0x30, 0x50 and the getters), CarObject unkEC/unk100 and KartDriver unk230 (set once in the ctor/Init), KartPreview unkD8 (cleared), LauncherItemWork unk_01C and MovementInit field23/24c/250 (written only). The 3 typedef lines in autodata.h are counted too. |
| Accesses by byte offset | 2 | one at a time |
| Initialised data defined by the unit that uses it | 99.3 % (2199413 of 2214186 bytes) | `tools/own_data.py`; `.sdata2` pools: `python3 -I tools/own_pool.py --list` (24 units, each fails for the reason it prints; sorted in `docs/thread_tips.md`, "own_pool.py leftovers") |
| Data-only units | 65 | they go away as their users own their data |
| Zero data (.bss / .sbss) no source defines | 14 ranges (12-25 07:05Z, `tools/zero_data_survey.py`; 19 at 01:25Z; 25 on 12-24, 33 on 12-23) | section "Zero data" below; owned on 12-25 (lane 2): g_rankLog (car.cpp), g_itemBoxManager (clItemBoxManager.cpp), g_specialFaceMesh (clPlaneHitManager.cpp), g_displayContext (DisplayContext.c); owned on 12-23: MameDrink, ModelBank (g_itemModelSet, g_modelBank), DrawEffectPool (all 0x200 slots, g_normal3DWrapMgr), WeatherSystem, clGameMain (g_objCollChecker), FlashFx |
| Functions with a name | 7602 of 7611 | done: the 9 left are compiler `@N@` thunks |
| Data symbols with a name | 8475 of 9822 that need one (86.3 %, 12-24 03:00Z; counted this way since 12-24: named + unnamed ones a source uses by name; left out as unnamed in the original too: 13707 strings, 6513 float/.sdata2 constants, 2675 other literal or pool entries, switch jump tables and .sbss2 initialiser copies; extab never counted; over every symbol it was 25.6 %) | The 1355 left: about 943 (12-24 01:30Z count) pool constants and 332 strings read by name become literals when their unit owns its pool or gets `-rostr` + `tools/str2lit.py`, so they need no name. The objects that really need a name were 261 (12-24 01:30Z); 36 clMnPopup tables are named, 11 turned out compiler-made; the rest and why are in "Objects still to name" below. |
| Source units named by address | 1 of 540 | |
| String data declared as a named object | 295 defined, 157 extern uses, in 89 files (12-24 12:30Z) | `python3 -I tools/string_objects.py`; literals go back with `tools/str2lit.py`, unit by unit (add `-rostr` first if the unit lacks it). Below 0x801D0000 and in the card / PlayerData units (lane 2, 12-24) what is left is not a literal: most are named only at their definition (PlayerData 46, BootDispatcher 13, BananaTriple 6, TornadoFlight 5, Item_WaraiBukuro 4, clKPTrap 3, ...): no code reads them, so a literal would not be emitted; the rest sit between objects in an order a literal cannot take (KartItem's bazooka and mametchi joints around sJObjNoQuatAssert, Item_WaraiBukuro's two joints before the next unit's Vec objects, CardTaskManager_RenderOverlay's message tables with padded Japanese arrays and the printer log pools). RaceVoice's g_characterVoices is a short table, not a string. At 0x801D0000 and up outside the card units (lane 3, 12-24 14:40Z): RoundResult's two log strings (with `-rostr`) and clFlashViewer's OFF/ON (a local array initializer) are literals now; left: clMnPopup's 26 messages (no code reads them), MapAnim's YIA_c_waterfall_UV_joint (a literal in kAnim_YIA_waterfall_Animated lands after the viking tracks, the target has it before), ModelBank's clCharSelTank _dt (a literal in the inline destructor goes to the start of the pool), ItemSelectChildSprite's three class names (no code reads them); clDNStartDino's and clCSSceneAccoladeTA's are autodata .sdata2 objects; the other extern hits are class names (clFlowProcess ...), not strings. `tools/str2lit.py` read another unit's copy of a static name before 12-24 (BombItem_Active's sEffectJoint came out as item_warai_effect_joint). |
| Function names declared by hand in more than one file | 384 names in 123 owners (12-25 03:20Z, lane 2 146 of them; 395 at 02:45Z, 410 at 02:15Z, 459 in 146 at 01:25Z, 544 in 157 on 12-24 12:50Z) | `python3 -I tools/owner_header.py survey`, then `write` / `use` one unit at a time. 12-25 split by the owner's .text: below 0x800DF56C lane 2 (229 names at 01:25Z, 157 left at 02:45Z after a second pass and clNormal3D.h's position functions typed `Vec *`), from there lane 1. Lane 2's pass (12-25 01:30Z..02:10Z, about 50 commits): each owner header first got the definitions' types where every includer still builds the same image (KartItem, Item, clNormal3D, SpriteSlot, PCBCheck, TornadoEffect, RankLog, clRom, ...), then each caller dropped its local copies for the include, one file at a time against main.dol, and new headers for owners that had none (Sci2Card.h, Rand.h, SoundChannels.h, bitpack.h, the Sci2Card_* and Card* single-function units). What stops the rest of lane 2's part (Item 33, MathLib 30, clNormal3D 23, KartItem 10, SpriteSlot 9): by-value `Vec` callers (port_abi.md) against the pointer definitions in Item.h and MathLib.h; callers passing `Vec3f *`, `float *` or `float[12]` where clNormal3D.h / SpriteSlot.h take `Vec *` or `float (*)[4]` (C++ refuses the conversion; a cast at each call would do); KartItem callers that pass `ISESlot *` to an `NkSlot *` view. 12-25 03:00Z (lane 2): the four SpriteSlot functions with char parameters were checked on both sides: InitNonLoop (unsigned char), SetJointVisibilityByName and SetMatrixSourceEnabled_WithReseed (signed char) are the definitions' types (every caller builds the same image with them); SetAnimFrameAndApplyScale is `int` (Item.c casts its argument to unsigned char, GabyouTriple to signed char: only an int prototype gives both, and the definition matches with int too). Object_SetJObjPositionVec takes `const Vec *`. SpriteSlot::matrix is `float[3][4]` and every Object_BindMatrixSource declaration takes the definition's types; Object_SetColorAlphaOnly takes `void *model` in clNormal3D.h. Left: Cave16ACtor's two-argument Object_SetColorAlphaOnly call (it relies on f1 still holding the alpha); SpriteSlot.c's `void Object_RenderJObjTree` (a draw callback; the definition returns int); NkSlot in clCGameDK stays because ItemObject.h brings KartDriver.h's Vec3c and a weak Vec3c_Dtor the binary lacks (comment there). 12-25 03:30Z (lane 2): no `Foo_Reordered` argument-order wrapper is left in src: PowItem, EggItem, ShellItem and GabyouTriple call GetSpawnPosition and Item_OrbitAnchorKart in the definitions' order (same image), and PowItem / Item_PumpShot pass `Vec *` without `.x` or `float *` casts. Seven MathLib callers include MathLib.h; the by-value Vec3_Lerp units do it with `#define MATHLIB_VEC3_LERP_BY_VALUE` ahead of the include, and MathLib.h must come before game/byvalue/*.h (their macros rename the header's names). GabyouTriple's `double` prototype of AngleStepTowards_Shortest went: its two pitch locals are `float` (same image). Item_RenderCharacterScaledFromJoint12 takes its two Vecs by value (Item.c); Item.h says `const void *` for the three callers that pass `&copy` (Horn, StarItem, MukadeItem, host shim `_ByAddress`). Calling by value with the source statics matches in Horn, not in StarItem or MukadeItem (99.99 %, the copies land elsewhere), so Item.h keeps the address form for now. The other Item.h callers keep their `#ifdef __MWERKS__` by-value prototypes: an unconditional wrapper over Item.h's pointer form changes their code (BananaTriple, 4 functions tried). ItemObject_Enraku and ItemObject_KuppaShell declare the SpriteSlot char parameters with the definitions' types, but keep local copies: SpriteSlot.h ahead of their by-value SpriteSlot_SetTransform prototype conflicts. 12-25 04:00Z (lane 2): KartMovement_EquipItem and KartMovement_CanReceiveItem return `unsigned char` (the definitions build the same with it; with `int` / `unsigned int` in the header ItemSelect, RivalRun, ThinkBoxCreate and car change). CanReceiveItem's parameter is `unsigned char` in the definition but `int` for the callers: clEnemyItemDegu passes its int `arg` unmasked, and the definition does not match with `int`; KartItem.h keeps `int`. clCGameDK reads the real ISESlot (game/types/ISESlot.h, no Vec3c); only the ItemObject view `NkModel` is left. Replacing the by-value `#ifdef __MWERKS__` prototypes with an inline wrapper over Item.h's pointer prototype, together with dropping the units' other Item.h copies, changed the code in BombItem, Item_Tick_BananaTrain and ItemObject_Dossun (the two causes not separated), so those prototypes stay for now. But Item_ProbeForwardGroundPitch's definition in Item.c builds the same with `Vec origin` by value: the by-value callers are probably the original form, and the pointer definitions (with the host `_ByValue` wrappers) the decomp's. Next for lane 2: try the by-value definitions in Item.c one function at a time, with the three pointer callers (PowItem, Item_KannsyakuDama, GabyouTriple pass `&copy`) changed to by-value. Tried 04:20Z for Item_ProbeForwardGroundPitch (definition, Item.h and every caller by value, no host wrapper): the ten by-value callers and ItemObjectManager build the same, but PowItem, Item_KannsyakuDama and GabyouTriple do not, whether they pass their copy by value or `self->position` directly (their stack layout moves). Left as it was; the patch is not kept. DrawEffectSpriteFx, Item_RarryX and clCSSceneCardBrowse keep their copies: with the headers the host build fails there (cLNormal3DWrap.h, SpriteSlot.h, clGame.h). A header change renumbers the anonymous labels of every includer: DOL stays the same, but objdiff's data match needs at_label snapshot/apply on the includers (clCSSceneAttract's extab keys, 12-25). Lane 1 did clGame, SpriteHandle, TextRenderer_Draw, PCBCheck, BootDispatcher, MemoryManager_Alloc, CourseTables, Backup, CoinSystem (files left and why: "clGame.c declarations left outside clGame.h" below); since 12-24 15:50Z each of these owners includes its own header, so header and definitions are compiled against each other; a caller view that the code needs and the definition does not share sits in `#ifndef <OWNER>_OWNER` (clGame.h, SpriteHandle.h, PCBCheck.h, Backup.h, CourseTables.h, BootDispatcher.h) with the reason beside it; lane 3 takes ItemAliasSprite, WeatherSystem, clMnYesNoWindow, DListUtil, PlayerDataCard, CoinMilage; lane 2 (12-24 afternoon) adopted Sci2CardRW.h, Sci2Card_Status.h, clMnPopup.h in the card units and wrote CalcSoundDirection.h and DrawEffectPoolFns.h for the scene units; left there with the reason: clMiyoshiCardCreate keeps `void` card state machine prototypes (its command table holds them as `void (*)()`), Sci2Card_BuildRetryReceiptLine.c calls Sci2Card_SendCmdSpace through an `unsigned int` prototype, SoundMgr_PlaySE_Positional takes the Vec by value while most callers pass `Vec *` (no copy in their code), and the NamCam callers' prototypes differ from NamCam.c's (`int` returns, `char **` / `unsigned int *` parameters); most other owners are item units (lane 2) or SDK/sysdolphin whose users still pass `void *`: a cobj.h with the definitions' types (HSD_CObj *, Vec *) needs Scene3D's `HSDObj` view of the camera and clCamera::cobj typed first, and OrthoCam hands HSD_CObjLoadDesc a BuiltinCObjDesc (game/types/hsd_desc.h); the GX/mtx users write `int` where the SDK header has enums or u32 | 12-25 03:40Z..03:55Z (lane 1, owners at 0x800DF56C and up, 238 names in 89 owners before, 206 after): `owner_header.py use HEADER FILE --any`, then --loose, then strict, one file at a time against main.dol, host_check and extab_renumber; 39 files switched to SpriteHandle.h, jobj.h, TextRenderer_Draw.h, cobj.h, lobj.h, SoundMgr_SE.h, UISeHelpers.h, ContinueScene.h, GXTransform.h. What stops the rest of lane 1's part: (1) the GX / mtx / OS headers in DrawEffectSpriteFx, clCGameMR, G2DLoad, RaceScene_RenderPass and clGameBattle build the same image but renumber the unit's @N so that an old extab key lands on a .sdata2/.rodata literal (extab_renumber RISKY; not written, per the rule); in the C game units (DisplayContext.c and others) GXTev.h does not compile at all: GXStruct.h brings vi/vitypes.h, then dolphin/types.h and libc/stdarg.h, which includes <stdarg.h>, not on the game units' include path; (2) SpriteHandle users that keep handles as pointers (ItemBanner, CoinChallenge, KartAlertPanel, ResultFx, Sprite.cpp, clFlowRoulette: `int` to `void *` refused) and clFlowItem (compiles with the header, image differs); (3) owners without a header (texp.c, tobj.c, memory.c, initialize.c, class.c, archive.c in sysdolphin) and callers whose declarations differ in scalar types (WeatherSystem, ClSound, CourseTables, dobj, amjvs, clMnSetting, random, amuart, amcoin, GXTexture: every file fails with --any and --loose). 12-25 04:20Z (lane 1): ItemBanner and CoinChallenge hold sprite handles as `int` now; game/SpriteHandle.h offers both forms the callers in the binary use for SetCornerAlpha (SPRITEHANDLE_ALPHA_INT: callers that pass an int; default the definition's unsigned char, which clCrsDisp, HudManager, SpeedHud and ItemBanner truncate to) and SetActiveFlag (SPRITEHANDLE_ACTIVE_UCHAR), so KartAlertPanel, clFlowRoulette and ResultFx include it; sprite/Sprite.cpp still differs (SetRGB). New sysdolphin owner headers texp/tobj/memory/initialize/class/archive.h (texp.h with the definitions' types). Scalar-type callers, checked from the definition side (give the definition the caller's parameter type and rebuild): WeatherSystem's SoundMgr_SetVolume (unsigned char in clPacnflower), SetPan / SetSurround (int in SoundMgr_SE.c, mapeffect), SoundMgr_FadeOut (int step in mapeffect) and WeatherSystem_CountDuckLoopBF change the definition's code with the caller's type, so the definitions are right and those callers really saw another prototype (both forms are in the binary); `int` versus `unsigned int` ids build the same either way. Same test with the owner's header changed too (12-25 04:50Z): the definitions' types are proven by their own code for clStream_setVolume, clStream_IsPlaying, ClSound_PlayBgmStream, clStream_fade (clCSSceneCardBrowse and WeatherSystem pass int), AmUart_SetMaxRead and AmUart_PutByte (Sci2Card); the caller's type builds the same definition for clStream_stop, ClSound_FadeOutGroup, SoundMgr_Play, ClSound_SetVolume, the AmJvs getters (clInputJAMMA), AmUart_GetRxCount / GetByte and the AmCoin functions (BootDispatcher, CreditMgr), so there the definition does not decide; those callers still fail with the owner header because of return types (`unsigned char` where the header says `long`) or `long` against `int` in C++. HSD_DObjSetFlags / ClearFlags and HSD_Randi: the definition does not compile with the caller's type (enum / header clash).
| `extern` data declared by hand in more than one file | 12 names in 8 owners (933 local lines, 12-25 07:10Z; 45 in 12 on 12-24 12:45Z) | `python3 -I tools/data_header.py survey`; `tools/dup_decls.py` (158 local copies of what an included header already says, in 58 units, 12-25 07:10Z; in lane 1's range the rest need another prototype than the header's). clGame.c (28) is lane 1's. Left on 12-24 by lane 2 because the users disagree on the type: g_drawManager (TornadoEffect.c: clCSSceneAttract says `VObj *` and deletes it, DbgMenu `DbgModel *`), g_screenEffect (car.cpp: TaMode_FrameUpdate `Deletable *`), g_courseData (PathCursor.cpp: `Deletable *` / `void *`; PathCursor.h also clashes with clEnemyRunInterface's Vec3_Normalize), __OSCurrHeap (`volatile` in NamCam and the SDK). Lines that declare several names (`extern float a[], b[];`) are not seen by the tool; clFlowCourse's g_flowHint lines stay because it re-exports them from a namespace. The card command state (once sdata_806CF0D0.c) is Sci2Card_BuildRetryReceiptLine.c's since 12-24. dup_decls in the card units: clFlowCard.cpp keeps 32 of its 33 copies because the headers that make them are included further down, after the first users; Sci2Card.cpp, Sci2Card_SendCmds.c (memset), PlayerData.cpp and Sci2Card_BuildRetryReceiptLine.c do not build or do not match without theirs (not looked into further). Lane 2, 12-24 15:15Z: removed in 15 card, menu and race units and in StrPcbDevice (33) and RivalRun (dup_decls 274 before, 191 after); left: clFlowCard (all 32 are used above the include), clCGameDK (its copies take void * where the headers take HSD_JObj * and other types), BattleContinueScene, JyugemuReverseFlag, Sci2Card.cpp, CarBodyDamage, clNormal3D, GameMode_TitleSelect (no single name builds and matches), LapBanner.c's __assert (the host build needs it). Lane 3, 12-24 20:40Z (data_header survey then 18 names in 10 owners): new include/game/clFlowItem.h (g_flowCardFader) in 11 users, new include/sysdolphin/baselib/random.h (HSD_RandSeedPtr) in 2, ThinkBoxCreate.h (g_pathSystem) in clEnemyThink/clEnemyRunInterface, clMnSetting.h in ContinueScene; clMnCardT00/T02 and BattleContinueScene keep their own g_countdownFrames/g_mnProceedButtons (other types or a clashing local type). |
| Marked fakematches | 63 comments in 48 files (12-25 11:40Z; 140 in 76 on 12-23) | see "Fakematch marks" below |
| Units reordered after compiling | text 2 units / 209 functions (car, clCSSceneAttract; STLContainer needs none since it uses the real std::map, 12-23); data 3 units / 19 symbols (auto_ONKARTHIT_block, clEzMenu, clMnPopup) | `-sym on` plus headers replaced most text orders (`docs/matching_rules.md` 12-02 line) |
| Units with a declared extab order | 2 (car.cpp, clCSSceneAttract) | not counted as fakematch; parked |
| Code-generation pragmas | 13 in src/game by restoration.py (12-25 11:40Z), 48 in 37 files over all sources with inlining pragmas (`left`); 41 in 32 on 12-23 | the unmarked 13 are file settings (BootDispatcher, clRecDisp, CollisionFile, ItemSelectAllowed, clCSOrgKartModel) or in parked units (Sci2Card, CardCreate_Page) plus Backup, CardSaveData_Parser, VolumeCalibration and two `on` lines in csSceneCoinMilage |
| Units still NonMatching | 0 | |

Fakematch marks on 12-25 00:45Z, counted as Pages counts them (`tools/restoration.py`): 105 comments in 63 files. Split for the retry after 12-24's shared inlines, members and declaration types: lane 2 takes the card / PlayerData / Item / Sprite files and the ones its own changes touched (Sprite.cpp, clPlaneHitManager, ItemAliasSprite, PowItem, TireSprite, ItemViewer, DrawEffectKartFx, CardSave_Tick_CaptureAndStart, CardSaveData_Parser, CarBodyDamage, PlayerData, Sci2Card_BuildRetryReceiptLine, Sci2Card.h, clMiyoshiCardCreate, TaPassword, bitpack.c, Backup, clMrrDisp2, RivalRun, ThinkBoxCreate, NamCamFlow); the fable thread the rest. Guessed stand-ins (StrippedHeaderFunction.h, csSceneCoinMilage, CardCreate_Page) stay marked. First retry on lane 2's side (12-25 00:55Z): the natural form written in the mark still differs for ItemAliasSprite::Draw (DrawPrimarySprite(this)), NamCamFlow (both coordinates straight from the table; UiSE_TimeVoice(self->timer)) and PowItem (`sub->child = 0; j = 0;`), with today's member calls and declaration types in place. The others on this side are register or block-shape marks inside vector, copy or card-record code that the 12-24 changes did not reach (CarBodyDamage, clMrrDisp2 RivalVector, Sci2Card / CardSave record copies, TaPassword, clMiyoshiCardCreate, PlayerData), and Sprite.cpp and Backup.cpp are pragma marks (fable thread). Second pass (01:30Z), per function with a scorer that compiles the unit and diffs one function against the target asm: clPlaneHitManager::Raycast X bound natural 18 lines, 12 after a hill climb over the float declaration order (firstX / minX trade f2 and f0; written in the mark); TireSprite_Draw indexed loop 24 to 54 lines over six spellings of the two texture sums (in the mark). DrawEffectKartFx Chain_UpdateChildren, RivalRun's two RR_FindNearest copies and speed read, ThinkBoxCreate and NamCamFlow 311 are instruction-order or saved-register marks whose 12-24 notes already list the forms tried; nothing from 12-24 (members, declaration types, shared inlines) reaches the code under them.

### Fakematch marks (140, 2026-12-23)

By kind, as the restoration page sorts them (approximate):

| Kind | Marks | State and next step |
| --- | --- | --- |
| Source shape (casts, temporaries, statement order) | 37 | Look for a cause in a type or declaration first (a `volatile` or `const` member, a parameter type, a real inline method) before trying statement shapes. |
| Compiler setting (pragma, scheduling, inlining) | 34 | The 17 function-local `opt_*` pragmas were each tried over the whole file and over wider ranges on 12-23: only BootDispatcher and clRecDisp held (now file settings). None turns off auto-inline, scheduling or peephole, so the inline size rule and asm seams do not explain them (`docs/thread_tips.md`, "The marked function pragmas and volatiles, second look"). |
| Register allocation | 26 | One function at a time; the permuter rarely helps here. |
| Permuter output | 17 | Natural forms already tried for each: `docs/thread_tips.md`, "Permuter marks: natural forms tried". Try structure (a real class, an inline, a loop) before statement order. |
| Function or data order | 16 | The reordered and extab-ordered units above. |
| Uncalled function that only places strings | 10 | We recommend keeping them (the strings show dropped code); naari3 has not decided. A natural form that matches may replace one. |

Files with the most marks: car.cpp 12, clEnemyRunInterface 6,
clEnemyThink 5, KartMovement 5 (parked), NamCamFlow 4, clFlowCourse 4, acsocket.c 4.

Marks are allowed when no natural form matches, but each must say
`fakematch (<kind>): <why> natural: <the natural form>` (`docs/matching_rules.md`
section 3). `python3 -I tools/odd_scan.py` lists tricks (one-step loops,
`do {} while (0)`, `(void)`, `x = x`, `+ 0`, `volatile`, `register`, pragmas,
intrinsics) and whether a mark stands beside each; mark any unmarked one that
cannot be made natural. On 12-23 the unmarked ones were: 3 one-step loops, 6
`do {} while (0)`, 4 `+ 0`, 1 `(void)`, 6 intrinsics and 57 volatiles, most of
which are the natural MSL `sqrtf` idiom or hardware registers.

## Low-range prototypes and data externs left (lane 1, 12-25 15:10Z)

`python3 -I tools/restoration.py left --area game_lo`: hand-written
prototypes 1680 -> 1371, data externs 392 -> 173 since 11:25Z. Done by:
owner headers given the definitions' declarations (owner_header.py write
--min-users=1, each line rewritten to the definition's form, every includer
built against main.dol), new headers PcbConn.h, DrawEffectBurstFx.h,
Metrics.h, ItemEffectState.h, ShadowTree.h, KartParamSets.h, BananaTriple.h,
Item_WaraiBukuro.h, TaMode_FrameUpdate.h, RenderTargetSingleton.h,
clCGameDK.h, and the shared game/types/operator_new.h (lane 3),
mem_fns.h and math_fns.h. Many `use` attempts had failed only because the
include moved the unit's @N: when extab_renumber says stale with 0 RISKY,
`--write` and keep the change. What stops the rest:
- Item.h / MathLib.h users with by-value `Vec` prototypes (C and C++ both
  refuse the pointer form beside them; see lane 2's note above).
- SDK headers (mtx, GX, OS): units keep their own copies of SDK types
  (game/types/GXTexObj.h and others) that clash with GXStruct.h; 74 pairs
  tried, none builds.
- Scalar-type callers (u8 vs int returns and parameters) whose code changes
  with the header's type; DbgMenu / clCGame* write vtables by hand
  (`extern void *__vt__...[]`), which only a class restoration removes.
- Headers that declare memset without `extern "C"` (Scene_80164614Private.h,
  ServiceButtonPrivate.h, StrPcbLifetimePrivate.h, acLib_private.h) make
  mem_fns.h ambiguous on the host in C++ units that include both.

Lane 2, 12-25 16:50Z, 0x800D0000..0x80140000: no hand-written prototype or
data extern without a reason is left there (461 at 15:40Z). How:
- Caller-view switches in the owner headers: Item.h `ITEM_PROBE_BY_VALUE`,
  `ITEM_BEND_BY_VALUE`, `ITEM_RENDER_BY_VALUE`, `ITEM_LOCALY0_BY_VALUE`,
  `ITEM_NEAREST_BY_VALUE`; SpriteSlot.h `SPRITESLOT_TRANSFORM_BY_VALUE`;
  SoundMgr_SE.h `SOUNDMGR_PLAYSE_POS_PTR`. A unit that wraps such a call for
  the host (`Foo_ByValue`, port_abi.md) defines the switch under
  `__MWERKS__` only, and includes the header ahead of any game/byvalue/*.h
  (their macros rename the header's names).
- New shared headers: baselib/state.h, baselib/debug.h (`__assert`),
  game/types/str_fns.h (sprintf, strlen); cobj.h and fobj.h gained the
  functions game units called.
- Calls that passed `&v.x` or `(float *)&v` where Item.h takes `Vec *` now
  pass `&v` (same image).
- Removing a local prototype from a C unit without the header in place
  still builds (implicit declaration) and can even keep the image when the
  function returns int: check that the header is included above the first
  call, not only the SHA.
- What stays has a comment saying why: by-value MWCC views of pointer
  definitions, scalar-type views whose definition types change the code
  (SpriteHandle's ResourceTable_* tried), owner headers that do not build
  the same (each pair tried with owner_header.py use --any/--loose/strict).

## mkgp2-pc patches made unnecessary from here (lane 3, 12-24)

Checked against mkgp2-pc main 231c321c0 (44 files in `port/patches/`). The
source here was changed so that MWCC output stays byte-identical and the
port's clang accepts it as is; the sync thread drops the patch at the next
upstream merge.

| Patch | Change here |
|---|---|
| src/game/CoinChallenge.cpp | `include/game/car.h` declares CarObject_Init in the constructor's order (floats third to fifth); the call follows. Same code under MWCC: floats go in their own registers. |
| src/game/ThinkBoxCreate.cpp | GroupBonusRule_GetRadius takes the rule index (`int`) and is passed it (`mode` / `setting`, already in r3). |
| src/game/DrawEffectCoinFx.c | SoundMgr_PlaySE_WithChannel: the `#ifdef __MWERKS__` by-value / by-address pair of ItemObject_GreenShell.c (docs/notes/port_abi.md). |
| src/game/Item_HigeMissile.c | the existing `SoundMgr_PlaySE_Positional_ByAddress` block moved to the unit's first declaration. |
| src/game/CardCreate_Page.cpp | nothing to do: the declaration is already inside the C region (the patch looks stale). |

Left as PC-only: data hooks (PORT_DATA_LOADED), debug/nav/linkflow/netlink
hooks, out-of-range table reads made safe (Gabyou*, Mukade, MameBlock,
DrawEffectKartFx, EnemyItemTable), amnet/amsys/acsocket thread changes,
DrawNamCamImage's GXSetCurrentMtx, clFlowItem's back-navigation guard,
clItemBoxManager's list functions, TextRenderer_Draw's text reading,
FlowDispatcher, clGame's gold-kart guard, Debug.c's `OSReport("%s", buf)`.
Not fixable here without changing MWCC's code: the missing return values
in Item.c (Item_OrbitAnchorKart) and KartItem.cpp (ItemHandler_Star): any
`return` with a value adds a branch or a `li` (tried 12-24: `return 0;`,
`return (int)self;`).

## Units that need another compiler version (12-23)

One game unit matches only with a compiler other than the game's GC/2.6:
PlayerData_AllCupsCleared3rd.c (GC/1.2.5n). What was tried:
docs/thread_tips.md "Unit settings the dropped weak copies give away".
It carries no fakematch mark; a natural form under GC/2.6 is open work.

## Zero data still linked from auto objects (2026-12-18, count 12-23)

Not on the restoration page yet: .bss / .sbss that no source defines. The
unit that uses it has only `extern` declarations and dtk links the bytes
from an `auto_*` object. `python3 -I tools/zero_data_survey.py` lists the
36 ranges left (12-23; 38 on 12-18) with the units that use each symbol; `python3 -I
tools/own_zero_data.py game/<unit> <start> <end> [--write]` moves one range
(recipe and pitfalls: docs/thread_tips.md, "Zero data to its owner").
Done below 0x800A0000 (text): 25 units, .sbss 0x806D0FB0..0x806D1320 apart
from the card units and the singleton pointers. BootDispatcher.cpp owns its
.bss and .sbss since 12-22 (VBlank.c merged into it); left there:
0x806D0FC8..0x806D0FE0 (the boot text console, used by BootDispatcher only
but linked behind CObjLineBuffer's data, so another unit defines it).
Also done 12-22: PathManager, PathCursor, TornadoEffect, LObjList,
texPalette, OSAlloc_Game. Four pointers below 0x806D1140 have no owner yet
(g_vsPeerLap, g_shadowAreaMgr, g_pInputState, g_specialFaceMesh): each is
an 8-byte unit of its own, and none of the units whose text lies between
the .sbss neighbours uses it, so the defining unit only holds the pointer
(`python3 -I tools/zero_data_survey.py` shows the users; the candidates are
the units between the neighbouring .sbss owners in text order).
Open, by .sbss range: 0x806D1320..0x806D1898 (Rand, RaceScene_RenderPass,
TaMode_FrameUpdate, RankLog and on), 0x806D18A0 and up; by .bss:
0x805D2B10..0x80618C68 and the smaller ranges behind it. One unit per
piece, with a unit-claim; a clean build after the splits.txt line.
Done for text 0x800A0000..0x80140000 (lane 1, 12-18): RaceScene_RenderPass,
TaMode_FrameUpdate (.bss cameras), RankLog, Tachometer, Zlib,
ReverseChallenge, AnimState, HitMessageOverlay, DrawEffectSpriteFx,
DrawEffectKartFx, ItemObjectManager, ItemHitRegistry, SpriteHandle,
clCGameDemoKP, clCGameKP, clCGameDK, clCGameMR, BiribiriLand, RivalRun,
Cull_SphereInFrustum, CoinSystem, OrthoCam, RenderTargetSingleton,
KartPreview. Left there, with the reason:
- TaMode_FrameUpdate .sbss 0x806D1388..0x806D13D0: done 12-24 21:00Z
  (lane 3) once the namespaces were gone: the unit defines all 17 in
  address order, and g_taIdleSinceHi/Lo are one `unsigned long long
  g_taIdleSince` (OSTime). With whole-value stores the code matches when
  the pedal branch clears g_taAutoAccel before it stores the time.
- g_spriteProfileTimes (.bss 0x80657208): only SpriteHandle reads it, but
  with it inside SpriteHandle.cpp the code addresses the unit's .bss from
  0x20 further on, so the target's section starts after it.
- lbl_805DF3D0 (.bss 0x805DF3D0, 0x98 bytes): read by four of the seven
  DrawEffect*Fx files; which one defines it is open.
- Above 0x801D0000 (lane 1, 12-24 21:20Z): NamCamFlow's 0x806D1960..0x806D1968 is a function-local static with its guard (done). CupRoundTable 0x806D1980..0x806D19A8 and clYokome's 0x806D1A00..0x806D1A28 (the singleton pointer, then its storage 0x20 further on): done 12-25 06:55Z, the storage is declared `__attribute__((aligned(32)))`; nothing fills the gap.
- DbgMenu's .bss 0x80638068..0x80638300 (lane 1, 12-24 21:40Z): it follows g_dbgParticles, which DbgScene_InitAnimSlotArray.cpp (DbgMenu's own static initializer) defines, so that file is the place. Not done: the two palette sets are 0x50 and 0x54 apart while the PaletteSet the code reads is 0x14 bytes, so 0x3C bytes behind each are unaccounted for (a bigger type whose rest nothing reads, or objects nothing reads); defining only the three objects packs them.
- DemoFlow_ResetTwoFlags .sbss 0x806D14A4 shares its 8-byte slot with
  clMnYesNoWindow's g_yesNoHideButtonText (0x806D14A0).
- Shared singletons (g_drawManager, g_raceCamera, g_lakituStartAnimDone):
  several users, owner not decided.
- DbgMenu .bss 0x80638068..0x80638300 (g_dbgParticleUsed, the akabei and
  joutyuu PaletteSets): only DbgMenu uses it, but the two PaletteSets are
  0x50 apart while the code reads only 0x14 bytes of the struct (pal,
  count, rgb, ci, color), so the rest of the type is unknown (12-23).
- NamCamFlow .sbss 0x806D1960 (g_namCamLoadDelay, guard byte at +4): a
  function-local static with a run-time initialiser, but both a plain
  `static int` (no guard) and a static object with a constructor (guard
  emitted first, before the value) give another layout (12-23).
Done for text 0x801D0000 and up (lane 2, 12-18): clMnSetting, clMnLabel,
clMnPopup, clMnYesNoWindow, ItemDisplay, CardSession, CoinMilage (.sbss and
.bss), CreditHud, clButtonLamp, EnemyItemTable, EnemyItemTableAux,
PathData, PathFollowerAux, clEnemyParam (+ g_tableVariant), EnemyParamAux,
clEnemyItemDegu, TextRenderer_GetInstance, CollisionFile, clMnCardT02,
clEnemyRunInterface (two function-local statics), clEnemyFace,
CardCreditFlow. Left there, with the reason:
- g_itemModelSet / g_modelBank (0x806D19B0/19B4): two units in one 8-byte
  slot. (g_cardMenuStep is clMnCardT0's and g_cardErrorCode / Action
  clMnCardErr's since 12-24: each is the first user after the .sbss
  neighbour in text order.)
  (g_cc150RaceCount shares RoundResult's 8-byte slot, so RoundResult.cpp
  defines it since 12-22.)
- NamCamFlow's delay and guard (0x806D1960): looks like a function-local
  static, but the initializer is 0 (a static init needs no guard); the
  unit is GC/1.3.2.
- The 0x20 bytes after clEnemyFace's requests (0x80679CC0) are read by
  nothing. (RoundResult's 0x18 bytes at 0x80679DE8 were alignment: done
  12-25, see below.)
Done 12-25 (lane 1): three unnamed .bss gaps that end on a 32-byte boundary
were the alignment of the next unit's first object: RoundResult's
g_roundResultBuffer (0x80679DE8), jvsio's command buffer (0x8067E288) and
amsrv's LinkA (0x80699218) are declared `__attribute__((aligned(32)))` and
their .bss split starts at the gap. The same for the .sbss singletons of
CupRoundTable and clYokome.
Later on 12-25: dtk's zero `pad_*` objects before five more 32-byte aligned
first objects (.data / .rodata: KartItemRender, Terrain_FlagsToTypeId,
NamCamFlow, G2DLoad, hw_dolphin) and every .sbss2 object (zero initialisers
of local aggregates in NamCam, PcbConn, clCGameDN, clCSSceneAttract and
DrawEffectKartFx) are owned now; 16 `auto_*` objects are left (24 before):
the zero ranges above, MemoryManager_Alloc's dropped error strings
(0x802E9E08) and 0x18 zero bytes between clDNBress and clDNFlash (.data
0x804EDFF0).
Done 12-22 (lane 1): car.cpp (.sbss 0x806D1080..0x806D10A0),
Terrain_FlagsToTypeId (.bss g_terrainDebugString), clMnSystem (g_cardMode),
ThinkBoxCreate (.bss g_aiItemSlots..Read_U32 and .sbss 0x806D1920..),
DbgMenu.cpp (.sbss 0x806D14C0..0x806D14D0), clMiyoshiCardCreate, Rand,
FlowDispatcher, RoundResult (.sbss), CardCreate_Page (.sbss 0x806D1100..),
CardPrintFlow (g_cardFadeFrames is an `extern "C" const int` with a dynamic
initialiser, set by __sinit after printConfigInit). own_zero_data.py now
handles `extern "C" T name;`. Left: CardRegister_Session_Tick
(g_cardRegisterWaitRw 0x806D1250: layout ok but main.dol differs once
defined, probably anchor addressing); DbgMenu.cpp .bss 0x80638068..: the
two PaletteSet objects (0x14 bytes each) stand 0x50 apart, so something
unnamed sits between them.
Done for text 0x80140000..0x801D0000 (lane 3, 12-18): clMiyazaki,
PodiumPose, clCSSceneAttract, clCSSceneCourceAdj, clCSScenePlayDemo (its two
.bss vectors are the demo camera's eye and interest), Rumble, SceneFog,
clItemboxCheck, MapEffectFA, HomingMarker, ShadowTree, mapobject,
DbgMenu (.bss), DListUtil, NokoNoko, BBox, TaPassword, ZProbe, ZoneTable,
ClSound, ClStream, Sprite (.bss behind its slot manager), RaceVoice (.bss
rank entries; .sbss after its timers became whole OSTime values, 12-22), clFlow (with the three continue flags at 0x806D17F0).
Left there, with the reason:
- DbgMenu .sbss 0x806D1650..0x806D1678: g_dbgConsoleBuf is followed by 4
  bytes no unit names, then g_dbgMenuRoot on the next 8-byte boundary. In
  one object the variables come out packed, so DbgConsole (the start
  of the unit's text, "---- DbgConsole.cpp ----" in the file) was probably
  a TU of its own with an 8-byte .sbss.
- clFlowCard (.sbss 0x806D1860.., .bss 0x806792B8): the .bss is the unit's own since 12-24 (lane 2): it is the compiler's 0x1C-byte zero KeyGroup that `std::vector<KeyGroup> groups(5)` copies from (@552, 8-aligned, padded to 0x20), so splits gives clFlowCard .bss 0x806792B8..0x806792D8 and the json's `extern:` rename is gone. The 8 bytes 0x806792B0..0x806792B8 before it stay an auto pad (clFlowEntry.cpp, the unit between clFlow and clFlowCard, has no .bss).

Lane 1, 12-23 evening: g_drawEffectSlots is one 0x39800-byte array (0x200
entries of 0x1CC) owned by DrawEffectPool.cpp; symbols.txt had cut it at
0x80606060 and called the tail KartItem_FlushRender_bss_80606060.
g_drawEffectCamera in front of it stays unowned: defined in DrawEffectPool
with that file's Camera (MgrVec has a user constructor) it adds a static
initializer the original does not have. g_itemBoxManager is the
teSingleton<clItemBoxManager> instance (left with the template);
DisplayContext.c does not use g_displayContext.

Lane 2, 12-25 01:25Z: recount with `tools/zero_data_survey.py`: 19
ranges, 16 autodata files (each with its reason above and
below, none changed by the 12-24 merges and member conversions). Owned now:
the teSingleton instance pointers g_rankLog (behind car.cpp's .sbss: car.cpp
is the first unit in link order that reads it, as g_screenEffect in front of
it), g_itemBoxManager (clItemBoxManager.cpp, the class's own unit and its
first reader) and g_specialFaceMesh (clPlaneHitManager.cpp, the class's own
unit, although clRom.cpp reads it earlier); the two in the class's unit are
`template <> T *teSingleton<T>::ms_instance;` as in clGame.c. And
g_displayContext in DisplayContext.c, the only unit between the .sbss
neighbours, although it does not read the pointer. Left: g_shadowAreaMgr and
g_pInputState (0x806D1060..0x806D1070) lie between PathCursor's and NamCam's
.sbss, where only CourseEnvironment.cpp and YamanaScene_Create.c are, and
neither reads them or is the class's unit (ShadowAreaMgr.cpp, clMenuInput);
g_vsPeerLap (0x806D1050) between PathManager's and PathCursor's, where
LakituStart.cpp and KartItem.cpp read nothing of it; the other ranges keep
the reasons below. The eight remaining ranges with no symbol, or with
Debug_BBA, __global_destructor_chain and errno, are pads or runtime data.

Lane 2, 12-24 midday: Backup.cpp defines its .bss (g_backupData,
g_backupShadowCopy, g_operationClock, g_backupReadDesc, 0x80598A60..);
Sci2Card_BuildRetryReceiptLine.c the card state on both sides of its own
.sbss (0x806D1210..0x806D1258, matched at once in definition order, with
g_cardRegisterWaitRw as a plain byte); clFlowItem.cpp g_flowCardFader;
CoinSystem.c g_coinChallengeBonusPending at the end of its .sbss. Left:
g_dvdLoadCallback (0x806D2238) lies between wobj.c and class.c, and no
unit between them uses it; Debug_BBA, __global_destructor_chain and
errno belong to the runtime libraries. The race timers 0x806D1328..0x806D1358 (g_raceHud ..
g_lapChangePending) sit between Rand.c's and clGameMain.cpp's .sbss, two
units that are next to each other in text and each hold one 8-byte slot,
so no unit in text order is left to define them.

## Units that may once have been one file (lane 2, 12-24 13:20Z)

Below 0x801D0000 and the card units; from `tools/tu_audit.py` (MERGE),
docs/notes/autodata_users.md and units with no data of their own. Strongest
first. Who takes which: card and menu units lane 2, item units fable thread.

| # | Units (text order, adjacent) | Evidence | State |
|---|---|---|---|
| 1 | CardSetupFlowDraw.cpp + CardPrintFlow.cpp | `__sinit_CardPrintFlow_cpp`; contiguous text/extab; clRsCardT1 split across both; shared .sdata2 | lane 3 got it to three open points; lane 2 12-24 13:45Z solved the float order, (2) weak list extab and (3) RTTI names left (section "Card units" below) |
| 2 | clMnCardT0 + clMnCardT00 + clMnCardT01 (0x801F9F04..0x801FC614) | autodata rodata_803BFF40 read by all three | lane 2 12-24: not one file. Each class has its own file name and its own -inline / exceptions flags, and the table is not theirs: it starts 8-aligned after clCardErrCheck's .rodata, so it opens the .rodata of the next unit in text order, UISeHelpers.c, which now defines g_cardMenuTimeouts and g_cardMenuRetryTimeouts (autodata file removed) |
| 3 | clFlowEntry + clFlowCard (0x801BA1A4..0x801C1F88) | autodata sdata2_806D9960 read by both (9 + 73 objects) | no longer a reason: clFlowEntry owns .sdata2 0x806D9960..0x806D9988 since 509ea64c8 (ChoicePanelInline.h), so the two match as separate files; clFlowCard's own pool stays parked |
| 4 | Sci2Card_PollAndAdvanceState .. Sci2Card_PrintReceipt (20 units, 0x80091FD4..0x80094D80) + Sci2Card_BuildRetryReceiptLine | none of the 20 has data; all read the card state that Sci2Card_BuildRetryReceiptLine defines (.sbss 0x806D1210.., .sdata 0x806CF0D0..) | lane 2, tried 12-24 13:50Z with `join_units.py --cpp` (4 copies of Sci2Card_SetFailCode duplicate Sci2CardReceipt.h, removed): 17 of the 20 units keep their code; three do not: CardSave_Tick needs CardSave_Tick_CaptureAndStart to return int (C units saw no prototype) while its definition returns unsigned char; CardSave_Tick_CaptureAndStart's snapshot copy fakematch (its own CardPlayerSnapshot / CardBackupSnapshot views of g_playerData / g_backupData) cannot keep its view types next to PlayerData and gets a different copy when reached through a cast; CardRegister_Session_Tick swaps r30/r31 in the inlined Receipt_PollState once it is C++. WaitResetComplete's `Backup_PublishShadowCopy_Inline(&g_backupData)` has to lose the argument in C++ (same code). No shared data: the evidence stays weak; not landed. 12-24 18:00Z (lane 2), C++ evidence per unit: none of the 21 functions takes an object (all are `(void)` but card_save_trigger(mode) and PrintReceipt_StartFlow(mode, header, retry)); they work on the .sbss/.sdata card globals that Sci2Card_BuildRetryReceiptLine.c defines and reach the reader only through Sci2Card_Singleton_Get(). No mangled names, vtables or constructors. Every unit has extab, but that follows from `-Cpp_exceptions on`: the 17 .c units make the same extab as C. Three units need the C++ compiler (CardSavedata_LoadShadow_TriggerUnused, CardSave_Tick_CaptureAndStart, card_save_trigger: the PlayerData copy is a class copy assignment); they are already .cpp with their functions in `extern "C"`. So there is no class to restore here: the 17 stay C and the three keep their C names. Whether the 20 were one C++ file is still open (the three blockers above), and nothing in the code settles it. 12-24 18:55Z (lane 2), one C file? `tools/join_units.py` without `--cpp` (the three .cpp units in `#pragma cplusplus on` blocks): the four Sci2Card_SetFailCode copies are the header's (Sci2CardReceipt.h), then the join stops on CardSave_Tick_CaptureAndStart's CardPlayerSnapshot / CardBackupSnapshot views of g_playerData / g_backupData, the same blocker as the C++ join. Nothing else ties the 20 together: no data, no string, no static function that is not the header's, and their extab padding differs (CardSave_Tick `""`, the next two `"\x00\x00"`, configure.py). So no evidence either way; they stay 20 units |
| 5 | CardPrinterChecker_States .. CardPrinterChecker_Draw (6 units, 0x8008F074..0x8008FA2C) | StartCleaning reads States' state constants; three of the six have no data; the state constants are C++ pointers to members, so the file was probably C++ | lane 2, tried 12-24 with tools/join_units.py (States' `-str reuse,readonly` is `-rostr`): every function keeps its size, but .text grows by 0x40 (the static CardPrinterChecker_DrawTitle, 0x70, is still emitted) and extab by 0x20 (the extab keys of the joined units were not moved yet); not landed. 12-24 13:57Z: CardPrinterChecker_Draw.cpp is a file of its own: its .sdata2 repeats the int-to-float constant 0x43300000_80000000 that States' .sdata2 already holds, and one file pools it once. The other five (States, IsRunning_Thunk, IsSuccess, StartCleaning, InitStateVector) join as C with a `#pragma cplusplus on` block and main.dol stays the same (with `--cpp` the CardPrinterStatePtr copies change), but they are C stand-ins for C++ (PMF_CALL, `__dt__10PrintStateFv` and `__ct__10PrintStateFv` written as C functions, `__ptmf_null`), so the join would not be the original file either; not landed. The real merge is a C++ rewrite with a PrintState class and pointers to members. Landed 12-24 (lane 2): the five are one C++ file, src/game/PrintState.cpp (class in include/game/types/PrintState.h), built `-Cpp_exceptions on -rostr -inline deferred` and written ctor first (deferred emits in reverse, which gives the target's text and the .data order of the five state constants). The constants are the compiler's own pointer-to-member constants, one per assignment: the error path is an inline Fail() shared by the three waiting states, so it makes one constant where the C had three stores of g_printerCheckerStates. The title drawing is a plain global function the linker drops (DrawTitle). clCardPrinterChecker calls the methods. No marks were left on these units. CardPrinterChecker_Draw.cpp stays its own file: none of its functions takes a PrintState (they draw text and status labels) |
| 6 | CardSaveData_Parser + Items + CardData_InitDefaults (0x8008FA2C..0x80090FF0) | Items reads Parser's .rodata tables (g_cardSlotItems, g_ownedItemAliasRows) and has no data | landed 12-24 (lane 2): one file, CardSaveData_Parser.cpp. Items uses the header's tables (g_ownedItemAliasRows read as AliasRow rows), CardData_InitDefaults drops its BootDispatcher.h include (isJapanese is unsigned in this file) |
| 7 | PlayerData_FromLegacyCard + PlayerDataCard + PlayerData_AllCupsCleared3rd + PlayerData | one .sdata2 run for all four (section "Card units") | blocked: AllCupsCleared3rd is GC/1.2.5n |
| 8 | ItemHitRegistry.c + Item.c | g_itemHitKinds (.rodata) read by both | done 12-24: ItemHitRegistry.c is the head of Item.c |
| 9 | Item units 0x800E8818..0x8010BEE0 (34) | tu_audit M1: 25 .rodata objects (sHeldOffset ...) | not one file (fable thread, 12-24): each of the 34 repeats .sdata2 values of its neighbour, which one file would pool once; the tables come from a header |
| 10 | BananaTriple, HeartCompoundItem, Item_KannsyakuDama, Item_SuperStar, Item_PumpShot, Item_Tick_EiyoDrink, Item_Tick_MameDrink, ResourceTable_GetFlagsByte | autodata sdata_806CF3C0 | done 12-24 without a merge: every object has one reader, each unit defines its own |
| 11 | FlowCardCheck.cpp + FlowCardCheck_hooks.cpp (0x80232884..0x802379F8) | the four empty clFlowCCInterface hooks follow FlowCardCheck's text and have no data | lane 2 12-24 14:00Z: not one file. In the target the weak `__dt__17clFlowCCInterfaceFv` (0x802379A0) comes before the hooks; inside FlowCardCheck.cpp (built -inline deferred) the hooks land in its main .text and the weak dtor after them, wherever they are defined. clFlowItem.cpp, next in text order, is deferred too, so the hooks stay a unit of their own |
| 12 | Sci2Card.cpp + Sci2Card_SendCmds, card_send_track_data, Sci2Card_GetResponsePayload, Sci2Card_ForceFail, card_eject, Sci2Card_Status (.c, 0x8007660C..0x80077B..) | six data-less C units after the Sci2Card class file, all on the Sci2Card record | lane 2 12-24 14:02Z: the C units also match with Sci2Card.cpp's `-inline noauto`, and joined into Sci2Card.cpp (one prototype each for Sci2Card_BuildPacket, AllocArray, memcpy, memset) they compile, but six functions change: the status tests compare the m_status bytes with character literals and get `cmpwi` in C++ where C gives `cmplwi` (Sci2Card_IsStatusOk02, IsStatusOkNonTerm, IsStatus1OneTwoThree), and card_eject, SendCmdSpace and SendCmdRetry test `BuildPacket(...) & 0xFF` through an `unsigned int` prototype that C++ cannot keep next to the definition's `unsigned char`. Not landed; the C units are C stand-ins for Sci2Card methods, so the real merge is a C++ rewrite. Landed 12-24 (lane 2): the six are Sci2Card methods in Sci2Card.cpp (evidence: each takes the record as its first argument, and every sender ends with the same three stores and memset that the header's ClearRx already is, written out by hand: one inline StartCommand). BuildPacket and Tick are methods too (BuildPacket's first argument was the unused record). The status tests compare with integer values: C++ character literals are `char` and give `cmpwi`. BuildPacket returns unsigned char, which gives the C units' `& 0xFF` test without the unsigned int prototype. The file needs `-use_lmw_stmw on` (no change for the old Sci2Card.cpp functions: none saves more than four registers). No marks were added; Tick's register fakematch (hand) stays as it was. Shutdown and the two singleton getters stay `extern "C"` free functions: they take no record and nothing shows whether they were static members |
| 13 | AI_GetHitCooldown.c + PathRule.c + clEnemyParam.cpp (0x801DC888..0x801DE7B0) | their two table counts lie between clEnemyParam's ten in .sdata; no data of their own | done 12-24: one file, clEnemyParam.cpp |
| 14 | LampTester.cpp + clAdjustment.cpp (+ clButtonLamp.cpp) (0x801DAA84..0x801DAF38) | tu_audit M5: resourceIds (.rodata) read by LampTester and clAdjustment, the two lamp status bytes (.sdata2) by clButtonLamp | lane 3 12-24 14:40Z: not one file. Joined, the .sdata2 packs the two status bytes right after LampTester's three floats (0xC), where the target has them at +0x10 after the 8-aligned end of LampTester's block; all three joined also put clAdjustment's RTTI name after clButtonLamp's two log strings in .rodata, where the target has it before. resourceIds and the status bytes are globals another file declares `extern` |
| 15 | clFlowItem.cpp + ItemSelectChoiceInit.cpp (tu_audit M10 above 0x801D0000) | g_itemGridIds read by both; the second unit is RefillChoice's constructor with no data | done 12-24: one file, clFlowItem.cpp (the constructor is its first definition) |
| 16 | clEnemyParam.cpp + EnemyParamAux.c (tu_audit M9 above 0x801D0000) | the getter returns clEnemyParam's kAIKartSpeedScales | not one file (fable thread, 12-24): .sbss has a four-byte hole between g_tableVariant (0x806D18B8) and g_enemyParamAux (0x806D18C0), the first unit's end padding |

Done on 12-24 without a merge (the data's owner was clear): rodata_803BFF40 to UISeHelpers.c, sdata_806CF0D0
to Sci2Card_BuildRetryReceiptLine.c, data_803FE8D8 to
CardPrinterChecker_States.c (now src/game/PrintState.cpp).

## C units that may be class methods (lane 2, 12-24 18:20Z)

Found by scanning the 191 .c units under src/game for definitions whose
first argument is a pointer to a class (a type with a constructor,
destructor or vtable in symbols.txt, or a header with C++ methods), then
reading each hit. No .c unit holds a pointer to member. Left out on
purpose: KartAudioChannel.c and DListUtil.c (docs/thread_tips.md, "Stay
C"), the Sci2Card units (section above). Owner = the thread that takes the
row; tell the board or the thread before taking another lane's row.

| # | Unit | Evidence | Owner / state |
|---|---|---|---|
| 1 | TornadoEffect.c (0x80056CB0..0x80058DE8) | holds the C++ constructor `__ct__13TornadoEffectFUcP10KartDriverffiUcf` in a `#pragma cplusplus on` block; 25 C functions take TornadoEffect * (TornadoEffect_Tick, _SetSteer, _ApplyItemVisual_*, ...) | stays C (lane 2, 12-24): ApplyItemVisual_Primary is called without a prototype with two arguments (the inlined compact step at 0x80058884: nothing in r5) and with three (Compact and Secondary: `eq` computed into r5 right before the call), and the C++ units call it with two. Only C allows one function to be called both ways, and a member cannot be; so the item-visual functions were C. The constructor block stays as it is |
| 2 | Terrain_FlagsToTypeId.c, first function RaceContextSlot_Init (0x800A51C4) | RaceContext.cpp, the unit right before it, calls it as `__ct__15RaceContextSlotFv` (json rename); so it is RaceContextSlot's constructor and maybe RaceContext.cpp's last function | done 12-24 (lane 2): the constructor is the last function of RaceContext.cpp, after the destructor; the split moved |
| 3 | ShadowBillboard.c: PlayCamera_Dtor, PlayCamera_Init, Camera_RotateByYaw | PlayCamera_Dtor has the deleting destructor's shape (`short flags`, tests `this`) | done 12-24 (lane 2): RotateByYaw and the destructor are clPlayCamera members before the constructor; the destructor is the implicit one (its PCMtxBuf member frees the buffer) |
| 4 | Scene3D.c: the CObj_* functions of its C region (11 take clCamera *) | the same file defines clCamera's constructor, destructor, Ready, DebugFlush and Render | done 12-24 (lane 2): clCamera members in the same place |
| 5 | kartmove/KartMovement_SetReverse.c | one setter on KartMovement, the unit right before KartMovement.cpp | done 12-24 (lane 2): KartMovement::SetReverse, the first function of KartMovement.cpp |
| 6 | ItemUseStats.c (10 functions on ItemUseStats) | a header type with C++ parts; follows KartItem.cpp | done 12-24 (lane 2): methods at the end of KartItem.cpp (its .data continued KartItem.cpp's, four-byte aligned) |
| 7 | Terrain.c (5 functions on TerrainStepper) | a header type with C++ parts | stays C (lane 2, 12-24): as TerrainStepper methods four of the five match, but WallEdgeTest's `seg = emptyWallSegment` (four floats) is copied with lwz/stw in the target, which is C; C++ copies the struct with lfs/stfs. A method cannot be C, so these were C functions that the C++ raycast (and the stepper's inline constructor) call |
| 8 | Item.c: KartDriver_GrantItemIfBounded, KartDriver_CancelItem (+2 on KartDriver) | KartDriver is a class (ctor/dtor in symbols.txt); weaker: a free function can take a class too | stays (lane 2, 12-24): all four test the kart pointer for null before anything else (FinalLapCoinJump_CheckActiveForObject twice), the shape of a wrapper that callers use on possibly-null drivers (ItemTracker_GetTargetKart results), not of a member |
| 9 | CoinSystem.c (CoinSystem_RemoveCoins), CalcSoundDirection.c | one function each on KartDriver; weak | lane 1, 12-24: left as free functions. Both sit among their own module's free functions (the coin rows, the course BGM loader), far from KartDriver's unit, and use the kart only through its pointer (RemoveCoins compares it with each coin's owner; CalcSoundDirection reads its root matrix through KartDriver_GetKartRootMtx). |
| 10 | MiniGame.c (4 NokoNokoChallenge_* on clCGame), clGame.c (SetCourseScene3D, SetPlayerCarObject), clFlowKart_Init.c (SetupDrivers) | already built as C++ (`-lang=c++`); free functions that take a class | lane 1. clGame.c's SetCourseScene3D / SetPlayerCarObject stay: setters of clGame.c globals, called with 0 too. Done 12-24: clFlowKart::SetupDrivers; clCGame::HandleBrakeInput(bool), SaveResult, CalcResultText, TransitionToResult (MiniGame.c's C region is C++ now; `afterFinal = g_roundIndex > 3 ? 1 : 0` keeps the C code, and the callers' brake flags are bool) |
| - | DisplayContext.c (5 functions incl. _Init/_Dtor) | no mangled names, built without exceptions; a C-style object | lane 1, done 12-24: the unit is C++ (`#pragma cplusplus on`, the drawing functions in `extern "C"`), DisplayContext_Init / _Dtor are DisplayContext's constructor and destructor (renamed through extab_user_renames.json; configure.py gives the unit `extab_padding=b""` so the renames run). The GX calls had no prototypes in C; they are declared with int parameters as the C calls passed them. |

The same scan over the .cpp units (lane 2, 12-24 19:40Z): about 40 files
define functions under a C name whose first argument is a class. Our names
are not the original's, and a member compiles to the same code as such a
function, so the codegen rarely decides. One test does: when a C++ caller
needs a prototype that differs from the definition (an `int` where the
definition takes `unsigned char`, a missing argument) to match, the
original cannot have been mangled, so the function had C linkage and was
no member (the `#ifndef <UNIT>_OWNER` "callers' view" lines in the owner
headers list them).

| Class (unit) | Functions | State |
|---|---|---|
| clObjCollChecker (clObjCollChecker.cpp) | CollisionTest_CalcPenetration, Col_SphereBox, CollisionTest_TestPair | done 12-24 (lane 2): members. CollisionMgr_Render stays C (callers pass an argument the definition lacks) |
| clRankLog (RankLog.cpp) | 22 RankLog_* / TitleStats_* / TitleTracker_* | done 12-24 22:00Z (lane 2) for 17: the debug strings "clRanklog::initStartRace" and "clRanklog::Reset" name two of them as members, and all 17 compile the same as members (list in docs/notes/function_renames.md), called as members from 8 units. Free functions still: TitleStats_AccumDistanceCounter, get_title_name and RankLog_OnRoundComplete (the callers' own prototypes), get_title_result, get_title_name_global and race_result_handler (C-style names). car.cpp keeps the C names: its calls come before its own teSingleton variant, which clRankLog.h needs. |
| PathManager (PathManager.cpp) | 6 Path_* / PathManager_* | 12-24 (lane 2): LookupMaxProgressOffset, GetEntry (was PathManager_GetEntrySubStruct), RefreshFinishPositions, CompareKartProgress and ResetCursorForKart are members in types/PathManager.h, called as members from 7 C++ units; CalcSoundDirection.c and lane 1's clEnemyThink / clEnemyRunInterface still call the C names, which the symbols keep. Stay: Path_LookupCheckpointOffset and PathManager_UpdateAll need the callers' prototypes |
| clCamera (CObjLineBuffer.cpp) | CObj_SetMode, CObj_GetLineBufferPtr | 12-24 (lane 2): SetMode is a member, called from 11 units; the unit has no extab, so configure.py runs the rename step for it the way it does for triforce/jvsio, and the member has to follow IsDisplayModeEnabled and precede CObj_GetLineBufferPtr. CObj_GetLineBufferPtr stays: it needs the callers' prototype |
| PlayerData (PlayerData*.cpp, CoinMilage.cpp) | about 12 | stay: see thread_tips "Free functions left as they are" (GetStreak, HasReachedRound) |
| clNormal3D (clNormal3D.cpp) | 20 Object_* / JObj_* | lane 1, 12-23: C regions call them |
| clEnemyThink, clEnemyRunInterface | 24 AI_*, 11 | lane 1 (thread_tips) |
| clPlaneHitManager (clPlaneHitManager.cpp) | SpecialFaceMesh_Raycast, SpecialFace_RaycastSegment (+ AddFace, RaycastThunk, _Create) | done 12-24 (lane 2): Raycast and SpecialFaceNative::RaycastSegment are members; RaycastThunk is the C wrapper that calls the member, so it and AddFace / _Create stay C (their callers, clRom, clKPTrap, CarBodyDamage and Terrain.c, are built without the MSL C++ headers the class needs) |
| TextManager (TextRenderer_Draw.cpp) | 9 TexMgr_* setters | done 12-24 (lane 2): SetPos, SetPosZ, SetScale, SetAngle, SetAlign, SetMode, SetTexture, SetTextureW (its format is `const void *`: callers pass SJIS strings and the UTF-16 player name alike) and ApplyAlign are members; 29 units and 8 headers call them. Left on the C names: PCBCheck.c and clFlowKart_Init.c (C), csSceneCoinMilage (TextSprite view, see below), clMnYesNoWindow, clCSSceneAttract, ChoicePanelInline.h (fable thread) and anon_8021BC44Types.h (fails to build as members). TexMgr_Apply as a member `Apply()` makes TextRenderer_Draw.cpp emit a weak ResCtrl destructor that the target does not have, so it stays a C function, like TexMgr_Init (the inline constructor calls it with `this`). |
| clMapAnimManager (MapAnim.cpp) | 6 TaskBucket_* / MapAnim_* | done 12-24 (lane 2): members (LoadCupGroup, LoadGroup, AddInstances, UpdateGroup, DrawGroup, SeekMapAnims); clDNStartDino's `Load(..., const void *)` view is gone, and DinoMotionFile was the same struct as TrackGroup (types/TrackGroup.h) |
| StrPcb (StrPcbDevice.cpp) | 30 StrPcb_* in an `extern "C"` block | lane 1 looked 12-24 20:10Z, not converted: every one of the 18 caller files calls `StrPcb_X(StrPcb_GetInstance(), ...)` through StrPcbDevice.h, which only forward-declares the struct; a member call needs class StrPcb, which lives in StrPcbLifetimePrivate.h together with its own `typedef unsigned char u8` and C declarations of memset / OSGetTick / Clamp_Int, so the class has to move to a plain header first (include/game/types/StrPcb.h) and the callers take that. No caller holds a prototype that differs from the definition (clCGameKP's `CoinStrPcb *StrPcb_GetInstance(void)` is only a pointer view), so nothing says they were C. Tried 12-24 20:20Z: the class moved to a plain header (types/StrPcb.h, StrPcbDevice.h includes it under C++), the 30 functions as members (same code, same offsets in StrPcbDevice.o) and the 18 callers as `StrPcb_GetInstance()->X(...)`. The callers' objects then change: their extab grows (clMnSystem 0x2AC -> 0x38C, clCSSceneAttract 0xB18 -> 0xB88, EffectSteering 0x3E8 -> 0x418) and clMnSystem's ~clIntCounter is 4 bytes longer, so main.dol moves. Making the class visible is enough for that: with only types/StrPcb.h included by StrPcbDevice.h and no function changed, clMnSystem's extab is already 0x38C and ~clIntCounter already 4 bytes longer. So the callers in the original did not see this class definition (its inline StrPcbBuffer destructor and the `delete` in it are the likely cause, not checked). Reverted. |
| KartDriver (KartItem.cpp 50, RaceVoice.cpp 10, KartVariantBindings, clEnemyFace) | item handlers, voice cues | weak: the class's own methods are in car.cpp, these sit in other units |
| clFlowCourse (clFlowCourse.cpp) | CourseSel_SetCourse | done 12-24 (lane 2): member SetCourse (uncalled) |
| CreditHud (CreditHud.cpp) | CreditHud_Draw | done 12-24 (lane 2): member Draw beside Update; callers call the members |
| KartInfoPanel, SwitchList | ItemInfoPanel_SetItem, DistanceSwitchList_Update | done 12-24 (lane 2): members (each sits among its class's own methods) |
| clCSAnim (csAnim_Reset.cpp) | CSAnim_Reset | stays its own unit (lane 2, 12-24): as an inline member (or the inline C function) csAnim.cpp emits the out-of-line copy right after ResetTrack, its first user that needs one, where the target has it after the constructor |
| ItemSelect (ItemSelect.cpp) | ItemSelect_DrawUIHelperIfActive, ItemBox_ProcessPickup | done 12-24 (lane 2): members |
| SpriteAnimHandle (SpriteAnimParamBlock.cpp) | SpriteAnimParamBlock_SetAnimParamCached, SpriteAnimHandle_Flush | done 12-24 (lane 2): SetAnimParamCached is a member (98 calls in 7 units). Flush open: the header's inline Flush and this strong out-of-line C copy both exist |
| clCGameKP (clCGameKP.cpp) | clCGameKP_DrawRace, CGameCoin_InitFields | done 12-24 (lane 2): members |
| LObjList (LObjList.cpp) | LObjList_ApplyForCObj | done 12-24 (lane 2): member; clCSSceneAttract and clFlowKart_Init.c still call the C name |
| clRom (clRom.cpp) | Archive_GetCurrent | done 12-24 (lane 2): member GetCurrent; Scene3D.c and clMiyazaki.cpp keep the C name |
| clHidaka_test02 (DbgMenu.cpp) | 3 DbgScene03_TplTest_* | done 12-24 (lane 2): members |
| C7ItemOwners (ItemStateGuard.cpp, CarBodyDamage.cpp) | ItemStateGuard_IsActive, _PruneIfDeadAndReport; 4 ItemEffect* in CarBodyDamage | done 12-24 (lane 2) for the two guards, and ItemStateGuard.cpp is the start of CarBodyDamage.cpp (the class's file, in address order, matched as one unit); the four effects wait for car.cpp's float * / void * views to go. Tried 12-24 23:50Z (lane 2): KartMovement::orientation as Matrix44 (its type in kartmove/carobject_private.h; car.cpp, car_clCollPlayer.inc and KartMovement.cpp then write .m[r][c] / .v, and the three calls pass &movement->orientation) compiles to the same code in every unit, but car.cpp's .rodata puts the RTTI names clCarObject and clItemBoxResponder later and its .data shifts, so main.dol changes; reverted. ItemEffectDamp_TryArm also gets one argument fewer from car.cpp than the definition takes |
| clTimerDisp (TimerDisp.cpp) | clTimerDisp_Draw, clTimerDisp_SetTime | done 12-24 (lane 1): the definitions were already members under C names (json); the 18 calls in 11 files call the members now |
| Sprite (sprite/Sprite.cpp) | 17 SpriteAnim_* / Sprite_* | done 12-24 (lane 2): members of Sprite (list in docs/notes/function_renames.md), 46 units and 7 headers call them; the constructors call `Load()` so it is still inlined into them as in the target (calling the C name instead leaves it out of line and the constructors shrink and the .text comes out 0x25C short). Left: clFlowKart_Init.c (C), clCSSceneAttract, ChoicePanelInline.h (fable thread). The SpriteAnim_SampleTree / DrawFrames helpers and SprSlot_* / SpriteAnimData_* stay free functions (no Sprite argument, or static helpers). |
| others (SpriteHandle ResCtrl, CarBodyDamage C7ItemOwners, clCSSceneAttract SceneCache_*, DbgMenu, ThinkBoxCreate, single functions) | 1 to 4 each | thread_tips reasons for most; clCSSceneAttract is avoided |

## Card, PlayerData and Item sources: unnamed members and literal ids (lane 2, 12-25 00:10Z)

Counted before starting, over include/game{,/types}/{PlayerData,*Card*,Item*,Sci2*}*.h and the
146 src/game files named *Item*, *Card*, *card*, PlayerData*, Sci2*, CoinMilage*, clFlowCard* (plus KartItem.cpp, car.cpp for ids):

| What | Count | Notes |
|---|---|---|
| `unk_` / `field_` members | 0 in the headers; 2 uses in src (Item_PumpShot.c `sub->unk_01C`, KartItem.cpp `unk230`) | both are written once and never read (LauncherItemWork::unk_01C = 0 at init, KartDriver::unk230 = 1 at Init), so they stay unnamed; the two comments in ItemAliasSprite.cpp name a field, not a member |
| `pad` members | 41 (33 after the removals below) | most are alignment tails after a char (`pad1D[3]`); the ones that may hold data: ItemEffectBusPrivate.h pad0C, ItemModelTables.h pad10, ItemSelect.h pad_68 / pad_74, ItemSelectRefillPrivate.h pad00[0xc0], ItemObject.h pad_00[0x20] / pad_080 / pad_0E8. 12-25 (lane 2): ItemSelectView.h and ItemUseVoiceItem.h had no user left (clGameBattle included the first and read nothing from it) and are gone; ItemSelect.h pad_68 / pad_74 are only zeroed by the constructor, so they stay unnamed |
| literal ids compared with an id field that GameIds.h has constants for (character, cup, item id, game mode) | 20 sites; 10 have a constant (CHARA_COUNT x6, CHARA_MAMETCH, ITEM_DASH_KINOKO, ITEM_BLOCK_L / _M, ITEM_TRIPLE_TERESA) | the others are loop bounds (cup < 8) or flags |
| literal state / mode / phase comparisons (`!= 0` left out) | 481, plus 2122 `case N:` | per-class state machines; GameIds.h has no enum for them, so a new one only where the meaning of each value is checked |
| lane 3's list, second half (file names from clG on, 12-25 00:50Z) | 5 cup / character literals named (CourseTables, CourseEnvironment, PathData, RoundResult, clMrrDisp2) | left: clGame.c cup >= 17 / chara >= 15 (lane 1's file; 15 is no CHARA_ value), MiniGame.c course >= 9 (lane 1). Placeholder members in that half: HSD_MObj x23 (SetMObjFlag writes it for the adjust-colour class only, the reader is in sysdolphin), ClStream x68 and TornadoEffect x14 (only cleared; x14 is tested by SpawnHitEffect but nothing sets it), KartPreviewObj unkD8 (written only) |

## Card units: pool order and the PlayerData file (lane 2, 12-23)

Tried on 12-23 evening; none landed. No stand-in functions or pragmas were
used to force an order.

- **PlayerData is one file.** PlayerData_FromLegacyCard.cpp (0x801D4118),
  PlayerDataCard.cpp, PlayerData_AllCupsCleared3rd.c and PlayerData.cpp
  have no data of their own except PlayerData.cpp, whose .rodata,
  .data and the .sdata2 run 0x806DA080..0x806DA120 cover all four; the run
  holds PlayerData's eight names first and PlayerDataCard's field names
  (VERSION .. MISS-GP, "MKA", "%c", "\n") after them, the reverse of
  their text order, which only one file explains. The merge waits on
  AllCupsCleared3rd: under GC/2.6 the plain loop gives `lbz 442..449(r3)`;
  the target (GC/1.2.5n) keeps `lbz 443(r3); addi r3,r3,1`. About 30 forms
  were tried under GC/2.6 (C and C++, -inline deferred, every single
  opt_* pragma off, -O3/-O2/size, index types, pointer walks, while/do,
  the CupRank inline): the best is the plain loop, 9 instructions off.
  The four units also differ in flags (-Cpp_exceptions, -rostr,
  -inline deferred,noauto, -use_lmw_stmw), which a merged file has to
  settle with the original's pragmas.
- **CardSetupFlowDraw.cpp + CardPrintFlow.cpp are one file, named
  CardPrintFlow.cpp** (lane 3, 12-24 12:00Z; not landed). Their extab,
  extabindex and .text are contiguous (0x8024B77C), CardPrintFlow has no
  data of its own, its float literals are sdata2_806DBFA0.c right after
  CardSetupFlowDraw's .sdata2, the static initializer is called
  `__sinit_CardPrintFlow_cpp`, and clRsCardT1's methods are split across
  the two. Tried: CardSetupFlowDraw.cpp's text followed by CardPrintFlow.cpp's,
  with CardSetupFlowDraw's flags (-RTTI on -rostr -use_lmw_stmw on) and
  literals in place of the lbl_806DBFxx externs. Every non-weak function
  keeps its size and the unit's own extab matches, but three things are
  left: (1) the float pool comes out 640, 480, 320, 240, 1.0 (order of use
  in DrawError) where the target has 1.0 first, so some earlier code in the
  original file used 1.0f; (2) the TU's weak `erase` / `insert` of
  std::__list_deleter<const void *> keep their extab in the output (0x10
  bytes after 0x8001E26C) because other units rename those functions in
  tools/extab_user_renames.json; (3) the `extern:` keys for the RTTI names
  (`@1619`, `@1621` in the merged numbering) make mwldeppc fail with an
  internal error at ELF_linker.c line 1993.
  For (1), 12-24 13:15Z (fable thread): an ordinary (not `inline`)
  function in front of DrawError that holds the 1.0f gives the target
  order; CardPrintFlow.cpp as its own unit now has such a helper
  (`ShowFullSize`, ASSUMED) and owns .sdata2 0x806DBFA0..0x806DBFC8. In
  the merged file the 1.0f more likely belongs to one of
  CardSetupFlowDraw.cpp's helpers written without `inline`
  (docs/thread_tips.md, "Literals out of order inside one function").
  Lane 2, 12-24 13:45Z, on main after the ShowFullSize change (not landed):
  the two files joined in that order with CardSetupFlowDraw's flags compile
  after one duplicate `extern PrintErrorCaption g_printErrorCaptions[]` is
  dropped, and every `@N` key of both json blocks maps to the merged
  numbering by the extab owner or the bytes recorded in the
  tools/at_label_remap.py snapshots (the old keys of CardPrintFlow.cpp's
  DrawError, CheckErrors and ~clRsCardT1 become `@1491/1492`, `@1587/1588`,
  `@1623/1624`). Point (1) is gone and .text matches. Still open:
  (2) the separate CardSetupFlowDraw.o emits the same `erase` / `insert`
  extab entries (same bytes, `20080000`, `28180000`) and mwldeppc drops them,
  but from the merged object it keeps them (`@1723`, `@1956`, 0x10 bytes
  after 0x8001E26C), with the mangled names and also after renaming them to
  SpriteHandle.cpp's DoublyLinkedList_EraseRange / PushBefore; the weak
  KillAll, Add and vector_deleter entries next to them are dropped. (3) With
  the `extern:` keys left out it links, but the compiler's own "clRsCard",
  "clSceneInterface" names and their .sdata/.data records stay (+0x20 in
  .rodata/.data). The hand-written names cannot simply give way to the
  compiler's: the target has "clSceneInterface" before the two
  `clRsCardT1::run` strings, while the compiler emits it after "clRsCard"
  at the end of the unit, so the original emitted clSceneInterface's RTTI
  earlier (a dynamic_cast or vtable of it before clRsCardT1::Update).
  Measured 12-24 15:45Z (lane 2, the merged file compiled alone, .rodata
  strings read): without the two hand-written names the compiler gives
  ..., clMnCardRenew, run x2, "clRsCard", "clSceneInterface",
  "clYTaskManager<clMnTaskInterface>"; with CLSCENEINTERFACE_WEAK_TABLE
  ..., run x2, "clSceneInterface", "clRsCard", "clYTaskManager<...>"
  (the two class names in the target's order, but behind the run strings).
  The run strings as literals in clRsCardT1::Update (not named objects)
  give the same order; `inline` on Update drops them. Two things stay:
  the scene interface's name has to be emitted before Update's literals,
  and the target has no "clYTaskManager<clMnTaskInterface>" name in this
  unit, which the inline clMnTaskManager constructor brings (the base
  vtable it stores).
- **The caption strings at the head of sdata2_806D9988.c (clFlowCard) and
  sdata2_806DBFE0.c (ContinueScene)** are the same six (" ", "%d00円",
  "作る", "する", "しない", "Please"), each at its pool's start: a header of
  `static const char` captions that both files include. Taking them needs
  the pools first, and own_pool.py refuses both (12-24 12:05Z): clFlowCard's
  run holds the g_flowCardKeys*Ptr pointers (not a float, double or ASCII
  string), and ContinueScene's .data changes with the literals.
  clFlowCard's floats 640, 480, 320, 240, 1.0, -2, 270, 300, "E%d" are the
  error panel's in the order DrawError uses them, the order the
  CardPrintFlow merge above produces but its target does not.
  Measured 12-24 20:45Z (lane 2): with the whole pool moved into
  clFlowCard.cpp as named objects in address order, the unit compiles but
  twelve values (1.0, 0.0, 0.5, -1, 20, 255, 0.25, 1/60, 0.05, 0.025, pi and
  the int-to-float constant) are also the compiler's own literals, so they
  have to be literals; and the unit then also emits std::sqrtf's weak
  _half / _three statics at the pool's start and nine unnamed literals
  after the named objects. The 8 keyboard pointers and the three caption
  arrays sit between 8-aligned doubles, so own_pool.py cannot start the
  run behind them either.
- **PlayerDataCard's .sdata2 strings**: they are this pool's tail, so they
  come with the merge above; as their own unit the order cannot match.
- **clMnCardT01 (.sdata2 0x806DA7E4..0x806DA830)**: with the labels as
  literals (-inline deferred, so functions are generated last-defined
  first) the constructor's six prompt positions land at the end, in the
  order 814 818 7EC 7E8 810 7E4. The target puts 7E4 7E8 7EC first and
  810 814 818 just before the function at line 158's 81C, as if the two
  halves of the prompt setup were two functions defined late in the file
  (an inline of the prompt class?). Not found.
- **CardPrintFlow (.sdata2 0x806DBF80..)**: the run starts with the eight
  name-key page pointers (`g_nameKeys*Ptr`, const pointers with
  initialisers in autodata sdata2_806DBF80.c), which own_pool does not
  handle. Defined in the file they land first, but then 1.0 still comes
  before DrawError's 640/480/320/240 (docs/thread_tips.md, "CardPrintFlow.cpp
  (not landed)"). The run sits in link order right after clRnkDisp and
  before CardSetupFlowDraw, which has no .sdata2 and defines the kana rows
  the pointers point to: one more sign that CardSetupFlowDraw and
  CardPrintFlow are one file (thread_tips, "CardSetupFlowDraw (+
  CardPrintFlow)"); CardSetupFlowDraw reads no float, so the 1.0 is not
  explained by the merge alone. Done 12-24 13:15Z for the floats: the
  unit owns 0x806DBFA0..0x806DBFC8 (an ordinary helper in front of
  DrawError holds the 1.0).
- **CardCreditFlow**: the compiled pool is 0x58 bytes against a 0x2C run;
  the extra literals come from inlines whose copies the linker drops.
- **CardTaskManager_RenderOverlay strings**: "Device Check" and
  "MK2100-1-NA-MPR0-A36" stand before the nsWakeup checkers' debug
  strings, but MWCC emits literals after every named .rodata object, so
  they become literals only if the checkers' strings do too. All of those
  are used only by the nsWakeup headers this unit includes, but two of the
  objects (`..._rodata_80312E40`, `..._rodata_80312E9C`) hold three
  strings each that no code reads (dropped code), so they stay data, and
  with them the two strings in front.
- **Gotos below 0x80140000 that stay** (readability pass, 12-23; the
  goto form is the one that matches): WarpDashMgr's zone search (a
  `zone = -1; ... break;` loop changes code), CoinSystem_Init's error exit
  and its byte-offset row walk (a `CoinRowAt(offset)` inline changes code),
  Terrain_WallEdgeTest's `goto tested` (an inline helper per triangle
  returning 1 changes code; the shape still looks like an inlined
  function, so its exact form is open), clMnCardT01's `goto purchase`
  (the block moved under its `if` with a `return` changes code),
  csAnim/Cull_SphereInFrustum (loop escapes, natural), DVDLoad (error
  path), ClRomTable_PurgeAll's `goto found_entry` (a find-by-path inline
  returning the entry, over the local table or g_clRomTable, changes code). SuikaBallObj's goto went away (an `if` around the block).
- **Hand-copied blocks left as they are** (12-23, lane 2): ShadowBillboard's
  camera step computes the far distance and its fade twice (coin-jump
  branch and the smoothed branch); an inline helper, with pointer outs or
  returning the distance, changes code.
- **void * tables left in lane 2's range** (12-23, after typing clGame.c's
  spawn/finish/start tables, PlayerData's BitpackEntry layouts and the
  card checker texts): clGame.c has none left (the 88-word
  `g_kpCastleChallengeJointNames` was the 18 joint names plus an unreferenced
  `CourseObject g_testCourseObjects[10]`, split in symbols.txt on 12-23).
  CardCreate_Page's step tables cast only the two PostRace_StartScoreEntryFlow
  functions now (they really return void; the other prototypes match their
  unsigned char definitions since 12-23 evening). MiniGame.c's
  g_nokoNokoCoinTables mixes step tables with plain int arrays (YI), so its
  casts stay (g_miniGameCourseData lost the casts on its plain float
  arrays; DK, KP and RB are other types). clGame.c's g_courseCoinTables is
  `CoinSpawn *` and Sci2Card_ReceiptTables' g_printGlyphs `unsigned char *`
  since 12-23 evening.
  FlowDispatcher.cpp's debug messages are string literals since 12-24;
  "application\n" stays a named object (the constructor loads it by its own
  address and it lies ahead of the literals; as a literal of the inline
  constructor it comes out last, also with the constructor defined first).
- **Owner header prototypes that differ from their definitions** (12-23,
  lane 2): `python3 -I tools/proto_mismatch.py` lists 130. Most are the
  Vec / Vec3 / Vec3f / float * family or int vs unsigned char (the second
  changes callers' code, so leave it); the ones with real type mix-ups are
  few (Sci2Card_IsStatus1Zero `int *` vs `Sci2Card *`, ShellPile_Spawn
  TaruState vs ItemWorkCommon, Tween_GetValue, TEXLoadPalette_Retry).
  SpriteGroup_CreateOrInit's was fixed on 12-23.

## Fakematch marks, count by kind (lane 1, 12-23 21:40Z)

145 marks in 80 files at main 1368816f8+ (tools/restoration.py
`fakematch_numbers`, the number Pages shows as "Marked fakematches"): one per
comment that says `fakematch`, in src/ and include/, libraries included.
Comments that only say "not a fakematch" are left out. By the words of each
comment (restoration.py FAKEMATCH_KINDS, first hit wins):

| Kind | Marks |
|---|---|
| Compiler setting (pragma, scheduling, inlining) | 35 |
| Source shape (casts, temporaries, statement order) | 32 |
| Register allocation | 30 |
| Function or data order (reorder tool, specialization, deferred codegen) | 18 |
| Permuter output | 17 |
| Uncalled function that only places strings or literals | 13 |

By area: src/game 119, include 12, triforce 9, sysdolphin 2, thp 2, dolphin 1.
Most marks: car.cpp 12, clEnemyRunInterface 6, clEnemyThink 5,
KartMovement 5, NamCamFlow 4, DListUtil 4, acsocket 4.
Not in the 145: the reorder tables, tools/text_order.json (clCSSceneAttract;
96 entries) and tools/data_order.json (car.cpp, clMnPopup, clEzMenu;
21 entries). Pages lists them apart. tools/extab_order.json is a repair of
hand-written tables and is not a fakematch.

The count was 122 at 04:52Z and has gone up, not down, during 12-23:
pragmas that used to carry no comment got one (amsrv, amnet, THPDec,
cobj/texp, OSAudioSystem), and so did the .rodata-offset reads in
clEnemyRunInterface/DListUtil. The "about 90" figure counted something
narrower. `git grep -i "fakematch ("` (comments that name a kind in
parentheses) gives 100, and src/game alone gives 119.

## Order tables and hand-written order left (lane 1, 12-24 00:10Z)

Every unit whose layout still comes from a declaration rather than the
compiler. Method for all of them: read the target's extab (generation order)
next to its text order; under `-sym on` each file gets its own .text in the
order its first function was generated (thread_tips "car.cpp under -sym on").

| Unit | What is declared | Entries |
|---|---|---|
| clMnPopup.cpp | data_order .rodata | 3 |
| clEzMenu.cpp | data_order .data/.rodata/.sdata | 13 |
| HudFlow, HudResultFlow, HudAlternate, resultscene, clGame.c | StrippedHeaderFunction stand-in (thunk / static initializer placement) | 5 units |
| car.cpp | data_order (.data 13, .rodata 11, .sdata 7) | 31 |
| car.cpp | hand-written extab (`.extab_user`): KartItem_Tick, MainUpdate (ApplyImpactImpulseAndRumble's is compiler-made since 12-24 18:00Z) | 2 |
| car.cpp | extab_order | 95 |
| clCSSceneAttract.cpp | extab_order, text_order | 94, 96 |

## Pool order above 0x801D0000 (lane 1, 12-23)

Landed: clMnPopup, clFlowBtPlease, KartInfoPanel, clTPLLoad, clMnBackTask,
MapAnim
(see docs/notes/function_renames.md). Tried and left as autodata:

- **clMnCardT01** (0x806DA7E0..0x806DA830), **clFlowEntryBT**: the weak
  ChoicePanel copies they emit add 12.0, 1.0 and 0.8 to the raw pool (the
  link drops literals only the dropped copies use, so the order still
  counts where 1.0 is shared), which the target run does not
  have; ChoicePanel belongs to the fable thread. Its own constants also come
  out in another order (target: " " 244 450 400 213 270 426 0.5 -1, sconv,
  193 346 454 60 116 92 140 -2).
- **NamCamFlow**: as literals, `(int)lbl` folds at compile time and the
  stack frame changes; named kNamCamNamePos/kNamCamModePos objects and
  literals in NamCamCountTask.h did not help.
- **clDNStartDino**: tools/own_pool.py gets the pool right (all but the named
  eight-byte lbl_806DB500 in front), but Hinoko::Spawn changes registers
  around the inlined SetEmberPosition: the half constant loads into f2 instead
  of f5. Not fixed by dropping `half`, by moving its assignment, or by folding
  `sample` into one expression.
- **ChoicePanel units (12-24):** ChoicePanelInline.h uses literals now;
  BattleContinueScene, clMnCardT01, clFlowEntryBT, CardCreditFlow,
  clFlowEntry, resultscene_nm1 and ContinueScene own their pools.
  clFlowCard is left (docs/thread_tips.md, "ChoicePanelInline.h with
  literals").
- **ContinueScene, CardCreditFlow, clMnCardT01** share one pool shape (244 450
  400, conversion, 193 346 454, 60): the prompt layout calls. ContinueScene
  is done (12-24: one file with its scene, task Update and Draw; see
  docs/thread_tips.md "A unit that reads its strings off another unit's
  first object is the tail of that file"). MapAnim landed (an ordinary
  StepTrack after Update).
- **CardPrintFlow**: its autodata defines named g_nameKeys*Ptr objects.
- **clEnemyRunInterface**: a dynamic initializer reads lbl_806DA548.
- **clCardErrCheck**: needs the RTTI string clYTaskManager<clMnTaskInterface>;
  its __FILE__ is "MnCardSys.cpp".

## unk members left in include/game (lanes 1 and 3, 12-23)

Checked 12-23: every remaining `unk` member in include/game has no reader in
the source, so its use cannot name it. KartMovement.h unk34, unk1C0, unk1D4,
unk1EC, unk24C, unk250, unk2C0, unk2CC, unk2FD and unk31C are not accessed at
all; unk2D0 is only cleared next to jumpBoost when a drift ends (car.cpp).
KartTuningEntry.h unk08/unk0C/unk34/unk54, KartPreview.h unkD8 and
KartDriver.h unk230 are written only. CarObject.h/clCarObject.h unkEC and
unk100, LauncherItemWork.h unk_01C: written only (lane 3).

## Local structs that copy a shared type (lane 2, 12-23)

`python3 -I tools/partial_views.py --md` lists structs defined inside a .c/.cpp whose
named members sit at the offsets and sizes of a type in include/game. Count on 12-23
before the folding pass: 63 local structs in 43 files looked like partial copies of 49 shared types.
Earlier on 12-23 the objview headers and 17 item/effect views were folded already
(Gabyou*, GabyouTriple, TaruItem, Item_FireBall, PowItem and friends), so they are not
in it. A hit is a lead: several are unrelated records that happen to share offsets
(Bitpack, ShadowEntry, FadeTrack...), and item work-area views match whichever kind's
work type comes first (StarWork, TaruState, BananaState) when the real home is
ItemWorkCommon or the kind's own work. Folding method: docs/thread_tips.md, "Folding
per-file item and effect views". Units owned elsewhere (auto_ONKARTHIT_block,
clCSSceneAttract, DbgMenu, clFlow, the 0x80140000-0x801D0000 screens) wait.

Folding pass on 12-23: 63 → 35. Folded (each byte-identical): PcbConn/PcbListener
(derive from TCPConn/TCPListenState), clEnemyParam CourseTuning (AICourseTuning),
HitEffect.h users (DrawEffect), DrawEffectItemFx and Onchi Speaker effects (DrawEffect),
KartEffectFadeTransit (KartMovement), ThinkBoxCreate FramePairRecord (AIPairRecord),
ReverseChallenge/BiribiriLand hit info (ItemObject), KartItem AnimStateObj (KartDriver),
csAnim_Reset (clCSAnim), ClStream StreamBuf, DrawEffectKartFx trail payload (KartFxState),
Item.c GabyouSprite (ItemObject), the twelve Gabyou/Onchi work-area contexts
(ItemWorkCommon, which gained u00 flag names, children[2] at +0x5C and a DrawEffect
view of +0x4C) and clRipple/clSea vertex attributes (VtxDesc).

What the 35 left are:

- Units owned elsewhere (13): car.cpp ×7 (CarObjectManager, KartDriverBusView,
  KartDriverHitView, CarHeadView, OnHitEvent → ItemObject, ItemStateBlock, ItemEffectLaneRun),
  DbgMenu.cpp ×2, clCGameKP.cpp ×2, clFlow.cpp, clCSSceneAttract.cpp (ListValueNode → clCSAnim).
- 0x80140000-0x801D0000, third lane (9): clFlowChara CharaJoint (HSD_JObj), clFlowCourse,
  CourseMarker, DebrisBurst, SceneFog, clDKOstrich, MapEffectFA, clRBBubble, clWater.
  Checked 12-23 (lane 3): the eight still listed are unrelated records that share offsets
  (EffectKey is a five-word magic-stick key, not CSAnimKey; BubbleParticle is not Ember;
  DKBirdMarker / JDCamera, Debris / KartTireFX, ArrowLayout / RivalAvoidanceCandidate,
  WaterItem / ShadowEntry, Ostrich / clWarpAutoRun likewise), so nothing to fold.
- SpriteSlot.c SpriteSlotInit: folded into SpriteSlot (lane 2, 12-24 10:07Z). Its
  "scale" at 0x18 and "position" at 0x1C are the alpha and r, g, b the initialisers set
  to 1 (Object_SetColorRGBA reads them), and its completed flag at 0xA is SpriteSlot.state.
- Kept, kartmove/KartMovement.cpp SpeedCurve / SpeedCurveTbl (MovementSettings /
  KartSpeedCurve): the file's views are tied to KartMovement_Dtor matching (see
  docs/thread_tips.md, the reverted KartMovement view unification); fold them together with that.
- False positives, offsets only (10): ESRing (Bitpack) and ActionShakeResetState in
  EffectSteering.c, SpecialFaceNative in clPlaneHitManager.cpp, TextureBank801F in G2DLoad.cpp,
  ShowAnimCommand in ItemShowcase.cpp (a keyframe table), PCShake in ShadowBillboard.c,
  DisplayBufferState in DisplayBuffer.c, OrthoCamObj and CamView in OrthoCam.c, RIFollower in
  RivalRun.c.

Not in the count: auto_ONKARTHIT_block.h still declares CarObject_HandleObstacleHit with
`struct BiribiriHitInfo *`; the type is ItemObject (owned unit, left as is).

## Data left in src/game/autodata, and why (lane 3, 12-24)

55 files, 13,682 bytes; less clCGameDK's 128 bytes since 12-24 03:40Z ("Data in its own unit" on Pages: 99.4 %). Each one
belongs to the units that read it (users from the built objects' undefined
symbols; the full table with object counts is
`docs/notes/autodata_users.md`). Nothing here can
be moved by hand today: moving a pool needs the unit to compile the same
literals in the same order (`tools/own_pool.py --all`, run on all 21
candidates 12-24 01:30Z: only MnPromptPair passed, and it gives a dtk
link-order cycle; reasons below), and moving an object needs its unit's
boundaries.

**.sdata2 pools read by one unit** (own_pool's reason, 12-24):

| autodata | Unit | Why it stays |
|---|---|---|
| sdata2_806D2380 | Terrain.c | the `const volatile float &` sentinel read needs an object, not a literal |
| sdata2_806D26E0 | car.cpp | generation order: the item-effect handlers' constants open the target's pool (thread_tips "car.cpp data order"); the four non-float entries are a local `static const int` and three constants no code reads |
| sdata2_806D4E48 | Tachometer.c | only the six constants of Tachometer_RenderDigits are left (0.5, 1.6, 612, 443, 559, 427 at 0x806D4E48..0x806D4E60); the unit owns the rest of its pool from 0x806D4E60 since 12-24. The six sit in front of the literals of UpdateDisplaySpeed, which is generated first (its exception table is the unit's first), in the order RenderDigits reads them, and are read with direct loads. Tried 12-24 (fable thread): file-scope `const float` objects defined at the top give the place, but C folds a const float whose value is visible, so RenderDigits reads fresh literals and the pool has the six twice; three 8-byte const objects (`float[2]`, `{x, y}`) give the pool exactly but their second members are read through `li rN, sym@sda21`; `-sym on` with RenderDigits' file included first gives text and pool but the exception tables come out in the wrong order. What fits all of it: objects that RenderDigits sees only as `extern` declarations and that are defined ahead of UpdateDisplaySpeed, so in another object file linked in front, or a function that is not in the image. Measured 12-24 13:25Z: the whole body as an ordinary function defined ahead of UpdateDisplaySpeed gives the pool exactly (0.5 1.6 612 443 559 427 1.08 15 0 ...), but nothing expands a 230-instruction function into Tachometer_RenderDigits: with `-inline noauto` it is a call, with `-inline auto` too (and Init changes), and with the `inline` keyword the literals are numbered in the caller again. So the six belong to a second, dropped copy of that code, not to a helper |
| sdata2_806D51BC, sdata2_806D52E0 | DrawEffectKartFx | literal order. Tried 12-24 with the two files joined and `OWN_POOL_EXTEND=1`: the compiled pool matches through 0x806D51BB (the owned part), then the target goes on with 2.0, 1.0, 0.1, 3.0, 0.2, 0.05 (first read by DrawEffect_Cb_WheelSpark_Bind4D and the KartItem/KartTrail callbacks) and ours with 15.0, 500.0, -20.0; 2.0 and 3.0 come only at +0x88/+0xC4. Looked at again 12-24 (fable thread): the source already has every constant as a literal, and the compiled pool is the target's with eight entries moved: the target has 2.0, 0.0, 1.0, 0.1, 5.0, 3.0, 0.2, 0.05 right after the initialiser objects and then exactly our order without them. KartFx_MasterTick is the last function of the file and so the first one generated, and it starts with 15.0, 0.0, 500.0, -20.0; no function of the unit reads the eight in that order (2.0 is first read by the 13th function, 3.0 by the 23rd). Small aggregate initialisers are written when parsed and are not shared with literals, so they are not it either. What fits is one or more functions defined after KartFx_MasterTick that are not in the image (thread_tips "A pool constant no function order explains"); their bodies would be a guess |
| sdata2_806D7380 | RivalRun | `*(const volatile float *)&0.0f` read (tried with `OWN_POOL_EXTEND=1`). Tried 12-24 14:05Z (lane 1) in the RIRival constructor (RivalRun.cpp, `fast = driftBoost > 0`), each compared with the target: the comparison as an ordinary non-inline helper `int RR_IsPositive(float)` defined in front (fable's rule), the plain `if (courseInfo->driftBoost > 0.0f)`, `driftBoost` read into a local first, the two loads in their own block, the two stores moved into both branches, and a `bool` kept in a local. The target interleaves the two loads with the `holdFrames`/`itemCooldown` copies, `driftBoost` first and 0.0 second; every natural form loads 0.0 first and `driftBoost` only after the copies (with the copies in the branches they are duplicated). Only the volatile reads give that order, so the pool stays here |
| sdata2_806D96D0 | KartMovement | the source has plain literals since 12-25; the compiler's pool equals the target's except that 10.0 and 0.1 (0x6C / 0x70) are swapped, so the named pool stays |
| sdata2_806DA570 | NamCamFlow | the pool was numbered in two passes, and the first belongs to code that is not in the image. Measured 12-24 (fable thread): the `(int)lbl` reads no longer block it (four `float` locals with the literal values keep the run-time conversion and give the same code), and `OWN_POOL_RUN=0x806DA570 python3 -I tools/own_pool.py game/NamCamFlow.cpp` writes every label as a literal (the unit's object also reads 0x806DA84C..0x806DA85C, so the run has to be named). The compiled pool then follows the functions from the last to the first, as `-inline deferred` does: capture rectangle, 640, 480, 320, 240, 1.0, 0.0, 160, 0.25, 1.1, ... The target has, behind the two position pairs: 640, 480, 320, 240, 1.0 (read by Update), 160 (DrawPrompt), 144 (DrawLabels), 0.0, the int conversion constant (only NamCamImage::Draw, the unit's first function), 0.75 (DrawLabels, which reads it before 144), the string and 1.25 (constructor); then a second pass in the same last-to-first order with what is left: capture rectangle (Update), 0.25, 1.1, 108, 180, 532 (TickCountdown), 0.85, 1.5 (clEzNamCamCount::Update), 16, 12, 305, 140, 0.8, 1.0667, 120 (NamCamImage::Draw). Strings, named `const float`, function-local `static const float` and the conversion constant are all numbered when code is generated (measured), and literal arguments of inline setters are numbered with their caller, so the first pass is functions generated ahead of clEzNamCam2::Update: defined behind it in the file and removed by the linker (my reading: an earlier version of the screen, clEzNamCam2 being the second). Only guessed stand-ins would reproduce it; not written. Second look 12-24 16:35Z (fable thread, `OWN_POOL_KEEP=1` leaves the literal form to look at): the unit's .text is in the reverse of the source order, so the numbering order is the address order (clEzNamCam2::Draw, Update, DrawPrompt, TickCountdown, DrawLabels, ..., the constructor, then the header sections with clEzNamCamCount::Update and NamCamImage::Draw). Read as one pass in that order the target differs from our pool in four places only: Update does not number the capture rectangle or 0.0 (it reads both), TickCountdown numbers nothing (it reads 0.0 four times, 0.25, 1.1, 108, 180, 532), 0.0 and the conversion constant come between DrawLabels' 144 and its 0.75, and the capture rectangle and TickCountdown's five values come behind the constructor's 1.25, where only ~clNamcamMenuInterface and functions the linker dropped are generated. The tail (0.85, 1.5, then NamCamImage::Draw's seven) is ordinary. Tried, each with the pool printed: the capture helper as an ordinary function defined in front of the constructor (Update still expands it, same size, and numbers the rectangle first); the helper in a header of its own (no change); integer zeros in the GXInitTexObjLOD call (folded at parse, no change); dead `(float)player` code between the two DrawLabels calls (leaves nothing); the rectangle as function-local `static const float` (folded, Update 0x40 shorter). 640, 480, 320, 240, 1.0 stand together in eight units' pools (the full-screen sprite calls), so that group is not special to this unit Third look (12-24 16:15Z): the capture rectangle as named constants. `static const float` is folded to ints and leaves the pool; `extern const float` defined before the helper keeps only 100.75, at the pool front; declared before and defined after the functions keeps all four at the pool front and makes Update 0x40 longer (run-time conversion). None puts them after the constructor's 1.25. |
| sdata2_806DB018 | clCSSceneAccoladeTA | two runs: 6 entries in the middle (0x806DB038..0x806DB064) are read by no code (weak ChoicePanel copies' constants, fable thread) |
| sdata2_806DB500 | clDNStartDino | Hinoko::Spawn changes registers (section above) |

**.sdata2 pools read by several units**: sdata2_806D8798 (ChoicePanel's
constants: resultscene_nm1, BattleContinueScene, CardCreditFlow, AccoladeTA,
NextRaceBT, clFlowCard; waits for ChoicePanelInline.h literals, fable
thread), sdata2_806D9960 (clFlowCard + clFlowEntry; clFlowCard's keyboard
pointers are not floats, clFlowEntry's order fails), sdata2_806DA080
(PlayerData + PlayerDataCard, lane 2's card section), sdata2_806DA268
(DisplayContext.c alone since 12-24; the lamp status bits in front of it are
defined in clAdjustment.cpp now. With prototypes for C_MTXOrtho,
GXSetViewport and PSMTXScale, added 12-24, the literals compile as floats and
the pool has the target's seven values, but as 0.0, signed conversion,
unsigned conversion, 480, ... where the target has unsigned conversion, signed
conversion, 0.0, 480, .... In C a function's float literals are numbered
first and its conversion constants after them (measured), and
TextRenderer_DrawEntry, the first function, converts signed first, so the two
conversion constants were made by a function ahead of it that is not in the
image; integer zeros for the three LOD arguments change nothing),
sdata2_806DBFE0 is gone (12-24: ContinueScene.cpp owns it).

**.data/.rodata/.sdata objects**:
- Remnants with no reader, kept for their bytes: none left as files
  since 12-24. data_8049B550, rodata_8039C600, data_80491200 and
  rodata_803F1048 were weak class tables and names (clFlowBtPlease.cpp,
  clKPChara.cpp and KartAlertPanel.cpp declare the classes with inline
  virtuals and the compiler writes them), data_803F776C was the linker's
  padding in front of KartItemRender.cpp's 32-aligned image
  (docs/thread_tips.md, "Zero words behind a unit's tables"). Also the unread entries of rodata_803EFEA0 (17)
  and rodata_803F0824 (1).
- Read by units named after one function, whose original TU is not known
  yet: none left in .sdata since 12-24 (sdata_806CF198 is
  TaMode_FrameUpdate.cpp's own, sdata_806D09C8 RoundResult.cpp's).
  (sdata_806CFEF0 went 12-24 with PathRule.c and AI_GetHitCooldown.c
  joined into clEnemyParam.cpp; rodata_8032D9C8 went to Item.c, ItemObject_Tick.c and
  ItemObject_Teresa.c on 12-24: each unit owned a part of it. sdata_806CF0D0,
  the card command settings, is Sci2Card_BuildRetryReceiptLine.c's .sdata
  since 12-24: its strings are that unit's and it lies between
  KartJointData's and clGame's .sdata. data_803FE8D8, the printer checker's
  state constants, is CardPrinterChecker_States.c's .data: the unit defines
  all four handlers. sdata_806CF3C0 went to its eight item units the same
  day without a merge, docs/thread_tips.md "Initialised small data in
  autodata".)
  file. (rodata_8032D9C8 went to Item.c, ItemObject_Tick.c and
  ItemObject_Teresa.c on 12-24: each unit owned a part of it. sdata_806CF0D0,
  the card command settings, is Sci2Card_BuildRetryReceiptLine.c's .sdata
  since 12-24: its strings are that unit's and it lies between
  KartJointData's and clGame's .sdata. data_803FE8D8, the printer checker's
  state constants, is CardPrinterChecker_States.c's .data: the unit defines
  all four handlers. sdata_806CF3C0 went to its eight item units the same
  day without a merge, docs/thread_tips.md "Initialised small data in
  autodata".)
- Debug menu: rodata_8032D270 only (the class names of DbgMenu.cpp's type
  records). Everything else is defined in DbgMenu.cpp since 12-24 (fable
  thread). The names stay because "clHidaka_test99" sits between
  clHidaka_base's and clHidaka_test13's and no such class is in the image:
  it was defined behind clHidaka_test13 and dropped by the linker; writing
  it would be a guessed stand-in. Also open: the scene constructors are
  named one row off (DbgScene01_SprMng2Test_Ctor builds clHidaka_test00,
  whose label is "00:Spr Viewer", ..., TestMenuRaceStart_Ctor builds
  clHidaka_test13 "13:Prx Test2", and DbgScene00_SpriteViewer_Ctor builds
  the menu itself); so are the helpers named after them
  (DbgScene03_TplTest_* work on clHidaka_test02, the map viewer).
- Continue screen: done 12-24. rodata_803EFEA0, rodata_803F0824,
  rodata_803F08B4, sdata_806D0970 and sdata2_806DBFE0 are ContinueScene.cpp's
  own sections (shared header tables, string literals, pool).
- rodata_803BFEF8 ("MnCardSys.cpp" and the weak template's type name) is
  clCardErrCheck.cpp's since 12-24 (lane 2; thread_tips, "clCardErrCheck.cpp is MnCardSys.cpp").
- rodata_803BFF40 (the card menu timeouts) is UISeHelpers.c's since 12-24:
  it opens the .rodata after clCardErrCheck's, 8-aligned (lane 2).
- Others with one reader but outside its unit's range: rodata_802E9828
  (Terrain; measured 12-24 by the fable thread: Terrain_WallEdgeTest
  matches only when the zero segment is declared without `const`. Every
  const form, static, global, array, function-local, or extern const with
  the definition behind the function, gives the same 19 different
  instructions, and a local `= { 0 }` initialiser copies with four lwz.
  So Terrain.c saw a non-const declaration while the object lies in
  .rodata: it is defined `const` in another file. By link order that file
  is one of the data-less units between clRom.cpp and StrPcbDevice.cpp:
  CollisionFile_FixupPointers.c, TerrainStepperDtor.c and Vec3cDtor.c (StrPcb_988.c and StrPcb.c until 12-24), QuadFrame.cpp;
  nothing yet says which),
  rodata_803F1C9C (MWRTTI bad_cast
  strings, runtime library).

## Objects still to name (lane 3, 12-24)

Recount at 0x801D0000 and up, outside the card and PlayerData units (lane 3,
12-24 21:30Z): `fn_` 16, all comments that name a former file; `lbl_` 428,
nearly all `.sdata2` pool constants (they become literals with their pool,
`own_pool.py`, not names); 63 other address names, of which clMnPopup's
msgString_ texts and the hand-built RTTI objects stay for the reasons below.
Named now: g_dnLensflareHideArea, the row type EnemyItemReaction
(g_enemyItemTable), clCSSceneGetRace_private.h (was anon_80224ECC), clCSSceneAccoladeTA_types.h (was anon_8021BC44Types.h); lane 1
named g_enemyKartHitRadius and keeps clEnemyHitPosture_bss_806D18D8..1900
(no reader). No `param_N` or Ghidra locals are left in these units.

The 261 initialised and zero-data objects a source still spells by an
address name (01:30Z): 36 clMnPopup tables are named by their text
(docs/notes/function_renames.md), 11 were compiler-made (6 switch jump
tables, 5 .sbss2 initialiser copies) and no longer count. The 214 left are
listed with their source read/write counts in `docs/notes/data_to_name.tsv`.
No name is guessed: an object gets one only when its readers show what it
is.

- **74 with no reader in any source** (defined, or only written): their
  meaning cannot be checked, so they keep the address name. Kinds: variables
  only ever set (SetCourseParams_data_806CF10C, BtMode_Init_*, VSMode_Init_*,
  NamCam_GetImageHandle_bss_806D1074, DMAChannelManager_Init_data_806CEF20,
  DemoFlow_ResetTwoFlags_bss_806D14A4, the TornadoEffect_bss_806D10A8
  counter); hand-built type_info of the
  stand-in view classes (*_RTTI_*, whose real class names are not known);
  tables kept for their bytes (sUnusedDefs_803733D8, BootDispatcher's three,
  the autodata remnants in "Data left in src/game/autodata").
- **140 with readers** (03:00Z): 19 more are named (items, checker lines,
  course display, cobj's ref size, AccoladeTA's keyboard pages;
  function_renames.md "second batch"), and the 26 ChoicePanel string copies
  in AccoladeTA and the continue screen are tagged `data:string` (as strings
  read by name they still count until they become literals). Kept by
  address, with the reason:
  - the attract screen's 33 sprite key tracks: each is only the track of the
    sprite whose resource id stands beside it in a script table;
  - CourseEnvironment's 15 zone object tables: near-identical variants of
    the Yoshi land (YIA_*) and dino stadium (DNA_*) objects, told apart only
    by the zone row (course layout) that points at them;
  - item ids without an enum name (CardSaveData_Parser/PlayerData_GrantItem
    pools 2 and 6: ids 159..258);
  - compiler aggregate copies a source still spells (zero Vec3 in Scene3D.c
    and car.cpp) and the amcoin/clEzMenu objects that already have readable
    aliases (`#define Coin ...`, the PMF tables in clEzMenu's data order).
  - the continue screen's .sdata/.data pairs in autodata (lbl_806D0978,
    clRsContinue00_Update_data_806D0980/0988 and the base lists 804EEF78/84)
    are hand-built type_info of clYTaskInterface, clMnTaskInterface and
    clMnCardT0Interface. Their real names are `__RTTI__16clYTaskInterface`
    and so on, local in every unit; here two autodata files refer to each
    other, so a local name cannot link until the objects move into their
    unit (ContinueScene, "Data left in src/game/autodata");
  - PCB broadcast flag bytes (PCBComm_BuildBroadcastSlot_bss_806D12A0/12C4,
    clGame_bss_806D12AE): copied into the slot header's flag fields, never
    tested, so what they flag is not known; the THP decoder's timing array
    (THPDec_bss_806A4A40, read only by the THP_PERF macros); the 99-entry
    popup text copies (lbl_803F0470/0618, lbl_803C5F40/60E8: weak copies of
    ChoicePanel's tables, fable thread).

## void * left above 0x801D0000 on purpose (lane 3, 12-24)

- csSceneCoinMilage.cpp declares the TexMgr_* setters and TextRenderer_Draw
  with void *, because it passes both TextManager (texts[7]) and TextSprite
  (the per-row `text`/`tmp` members). TextSprite is a TextManager under its
  own name so that the weak constructor and destructor stay where the
  original has them (types/TextSprite.h). Including game/TexMgr.h needs
  `.tm()` at about 30 TextSprite call sites, or TextSprite folded into
  TextManager with the weak copies checked. Both tried 12-24: TextSprite
  members as TextManager make the scene's earlier functions 0x2C bytes
  longer (the inline constructor), and `.tm()` at the 32 calls costs
  StateLines a saved register (12 bytes) through the inlined clGetCoinLine
  constructors.
- HudManager's part slots are HudPart * (types/HudPart.h), a stand-in for
  clCDispInterface; the As* helpers still go through void *. Replacing
  HudPart needs clCDispInterface's weak-table switch
  (CLCDISPINTERFACE_WEAK_TABLE) worked out for HudManager and the
  TitleNameHud headers.
- clEzTop/clFlow/CardSetupFlowDraw/clCGameDK/clCGameMR/ReverseChallenge
  still call some destructors by their mangled names; clEzTop's three
  became `delete` with main.dol unchanged, so the others are worth the same
  test. CardSetupFlowDraw's receipt is a SetupReceipt * passed to
  CardEntry's destructor (card area, lane 2).
- GetRaceContextPtr (0x8009C15C), CollisionTest_CalcPenetration's checker
  and the SpriteHandle/clNormal3D re-declarations are below 0x801D0000 or
  shared with lane 2's files; lane 2's tools/helpers/redecl_void_params.py
  lists them.
- SteerMgr::ApplyItemHit(int, char *other) reads the item's velocity at
  other + 0xB8. As ApplyItemHit(int, ItemObject *) with other->velocity the
  code is the same, but clEnemyHitPosture.cpp then has to include
  types/ItemObject.h, which adds objects to the TU and moves its @N extab
  labels so that the old keys cannot be mapped (remap.sh: MISSING); the
  mangled name would also change (symbols.txt). Needs ItemObject's
  velocity reachable without that header, or the keys rebuilt by hand.
- ThinkBoxCreate's start-phase speed setters read
  EnemyParam_GetKartSpeedScales() at the byte offset kart * 4, shared with
  the Read_U32 index; `[kart]` for both changes the code.
- The Terrain functions: Terrain.h matches Terrain.c, but about 20 files
  keep their own copies with Vec3 / Vec / Vec3f / float * positions and
  int / void * outputs. Terrain_GetGroundHeight(WithPenetration) take
  float * and carry volatile fakematches, so retyping the definitions to
  Vec * was left alone; including Terrain.h needs `&pos.x` or casts at the
  callers.
- ObjectChainRenderPrivate.h keeps void * for Object_DriveAnimMatrix /
  Object_RenderJObjTree: CourseEnvironment.cpp first meets the clNormal3D
  tag inside its C region, and a struct clNormal3D * there clashes with the
  C++ class defined later.
- DrawEffect callbacks defined on their own views keep a
  (DrawEffectCallback) cast at DrawEffect_SpawnDirect: TripleBladeRing_Update
  (the ring's tail from 0xD4 is not DrawEffect's) and DrawEffect_NoopUpdate
  (void). CharaPop12_SpawnAll and CelebPop17_Update take the DrawEffect
  since 12-24 11:30Z (lane 2).
  Item_Tick_Magnet.c still declares TripleBladeRing_SetWorldYaw with
  DrawEffect * for the same reason.

## Not remaining work

- Asm that is asm in the original sources (Dolphin OS/mtx, TRK, MusyX
  runtime, `HSD_SaveContext`): `docs/agents/asm_fn_split_20261109.md`.
- PC-only behaviour, renderer or platform code: that is mkgp2-pc.

## void * redeclarations left (lane 1, 12-24 09:50Z, updated 11:10Z)

`python3 -I tools/helpers/redecl_void_params.py` counts 39 at 21:45Z (clLineManager's Waypoint view typed then; most of the rest are rows below, other lanes' card/sprite units, or Item.c's HitItem), 127 at 11:05Z (229 at
09:50Z, 1227 at 07:08Z). Lane 1's types that stay, with the reason (details
in docs/notes/function_renames.md, 12-24 lines):

| Type / functions | Count | Why it stays |
|---|---|---|
| clCSSceneAttract.cpp: RaceCam (RaceCamera is clShadow, and clItemBoxManager / SetActiveCamera come from their headers since 13:50Z), FlashOverlay, NamCamTexture | ~10 | RaceCam's comment: typed as clACamera the unit emits clACamera's inline destructor elsewhere. The clNormal3D, LObjList, TextManager, CObj_*, SprScene, CoinSystem and get_title_name ones are typed since 11:00Z. |
| csSceneCoinMilage.cpp TexMgr_* / TextRenderer_Draw | 6 | Its TextSprite members passed as `text.tm()` move the DOL (12-24 11:08Z try); a plain cast would only hide the view. |
| ClSoundVec (clsound_spatial_private.h, ClSound.h) | 1 type | ClSound.h with `struct Vec` clashes on the host with dolphin/mtx.h's anonymous `Vec` typedef (CardCreate_Page.cpp, ClSound.c). |
| WeatherSystem.cpp SoundMgr_* / ClSound_* | 3 | Including ClSound.h there gives a multiply-defined g_weatherSystem at link; ClSound.h's comment says the unit keeps its own prototypes. |
| clRom / Archive_GetCurrent, clRom_Release | 5 | Lane 2 types the archive fields of clNormal3D, clCamera and LObjList as clRom * (push 12-24 11:37Z). |
| PathManager_UpdateAll | (counted) | Callers now use PathManager * as PathManager.h; the definition keeps its UpdateManager view, so the tool still counts them. |
| NamCamTexture / NamCamTexture_Restore (clTPLLoad.h void *) | 4 | Each caller passes its own wrapper of the 0x4C-byte texture state: TransitionRenderState<T> (opaque bytes with an inline constructor), NamCamFlow's NamCamByteHolder (deletes it as bytes, so no destructor call), G2DLoad's G2DGXState (out-of-line destructor) and a clCSSceneAttract local. NamCamTexture has a user destructor, so putting it in those places changes what each unit emits; take each wrapper with its unit's order work. |
| Single prototypes tried 12-24 12:20Z (lane 3) | ~20 | Typing the parameter fails because the caller holds another view of the object, so each needs that view replaced first: MJObj_SetColorRGBA_Float (clNormal3D.cpp passes void *), Waypoint_FindBestAhead (PathManager's UpdateManager), RankSlot_AppendOrUpdate (KartItem), ShadowBillboard_Tick / CObj_* (car.cpp's and ShadowBillboard's LineCam), PlayerData_LoadFromCard (CardReadPlayer), Path_CountWaypointsAndSnapGround (clLineManager's void * table), Item_PropagateHitToDriversInRadius / ItemHitRegistry_RemoveEntry (ItemObject passed as HitItem), StrPcb_ForceRun_Neutral (CoinStrPcb), clMnPedalSprTask_Close (ResultFx's HandleF; CardSetupFlowDraw's three take hand-written __dynamic_cast results), SpecialFaceMesh_AddFace (clKPTrap's void * mesh), MObj_SetRenderModeFlags (LensFlare), FlashFadeOverlay_Draw, PreviewModel_Queue, SpriteAnim_Draw, KartController_GetRenderObj (clEnemyRunInterface's Read_U32 table). |
| Item* / SpriteHandle* / card declarations (lane 2, 12-24 23:00Z) | 91 files-by-function left | tools/helpers/decl_variants.py --game: each caller's own prototype was replaced by the definition's, one file at a time, kept where main.dol stayed the same (ItemHit_Dispatch and 51 more functions, about 180 files). Left: the callers that pass another type the compiler needs (a Vec by value, a float timer, an int where the definition takes unsigned char, void * handles), most in Item_ComputeYawRelativeApproach (12), Item_ProbeLateralGroundPitch (10), Item_ProbeForwardGroundPitch (9). Those three are the by-value pattern of docs/notes/port_abi.md: the callers pass `Vec` by value (MWCC passes the address of a copy) while other callers pass a plain address, so neither form fits all and the wrapped prototypes stay. |
| SoundMgr_* (lane 3, 12-24 15:10Z) | WeatherSystem 8 + SE ~25 units | SoundMgr_SE.h now has the definitions' types (position by value; SoundMgr_PlaySE_WithChannel's definition took it as `int`, now `Vec`, with a host `_ByAddress` entry like Positional's) and 20 units use it. Left: (1) the WeatherSystem.cpp wrappers return int, but clPacnflower, mapeffect, MapEffectFA, KartAudioChannel and SoundMgr_SE.c read the result as unsigned char (the target masks it, e.g. clPacnflower::Update after SoundMgr_IsReady / SoundMgr_PlaySE) and pass the pan as int (no mask), so the original callers had their own prototypes too; returning unsigned char from the definitions adds the mask to the ~20 WeatherSystem.h users instead. (2) Callers that copy the position into a named local and pass its address (Item_UsaMimi, Item_GunyaGummi, ShellItem, Item_PrincessBird, Item_ItemFuuinMisile, Item_Kamen, Item_OjamaFrame, Item_Explosion, Item_PetitMonster, StarItem, Item_BikuriHako, Item_BossGaraga, PowItem, ItemObject_ChainShellPair, ItemObject_Teresa, ti_flight / ti_active): passed by value, the compiler's copies take other stack slots (ShellItem_TickActive: the two copies swap places), so these keep the pointer prototype; ItemObject_Tick, Item_Kumo, Item_PumpShot, TaruItem and Item.c mix both forms in one file. |
| MathLib.h / clNormal3D.h users (lane 3, 12-24 15:45Z) | 11 + ~45 | `owner_header.py use --loose` one file at a time: BananaTripleDispatchPrivate.h and 16 clNormal3D users switched. The MathLib ones left hold another view that MWCC needs (Mtx44_TransformVec3 / Vec3_Lerp with the vector by value, GetSpawnPosition with reordered parameters, AngleStepTowards_Shortest with a `double` target in GabyouTriple, DrawEffectAccess.h's 15); the clNormal3D ones mostly fail with "illegal function overloading" (their own prototype returns another type, e.g. `void Object_RenderJObjTree` or `int clNormal3D_Exec`, or takes `HSD_JObj *` where the header has `void *`), Cave16ACtor.cpp builds but its host compile meets dolphin's Vec typedef. Item.h (24 users), KartItem.h (44) and SpriteSlot.h (30) the same way at 16:00Z: none of Item.h's, 16 of KartItem.h's and 7 of SpriteSlot.h's switch; the rest keep a by-value or reordered MWCC view (SpriteSlot_SetTransform with the Vec by value, Item_ProbeForwardGroundPitch, Item_CheckWallCollision, ItemHit_Dispatch) or a prototype with another return type ("illegal function overloading": KartDriver_GetKartRootMtx and others in the race scene units). jobj.h (16:45Z) now declares the 13 jobj.c functions game units call, with the definitions' types (HSD_JObjDispAll takes the view matrix; mapobject.h and clMRAirShip_inlines.h say so too) and 41 of 66 users include it (three more wait for open unit-claims); the rest declare another return or parameter type (model.c `HSD_JObjLoadJoint(void *)`, HSD_JObjGetDObj returning a local DObj view, clMiyazaki's namespaces). New include/sysdolphin/baselib/cobj.h (17:00Z, the callers' `void *` view of HSD_CObj; cobj.c itself takes HSD_CObj *) in 6 users (clCGameMR and clCSSceneCourceAdj wait for open unit-claims); DListUtil.c keeps its own. GX SDK headers (17:40Z): only ConfettiField.cpp could drop its local GX prototypes; in the other 13 users `dolphin/gx/*.h` pulls dolphin/types.h, whose libc/stdio.h needs `<stdarg.h>` on a path game units do not have (or clashes with their own INT_MAX/va_list/GXColor), and DbgMenu, DrawEffectSpriteFx, G2DLoad declare GXLoadTlut/GXLoadPosMtxImm/GXPosition3f32 with other types. DrawEffectPool.h (17:30Z) now declares the pool's 8 entry points (SpawnByType/WithDescriptor/WithMatrix/Direct, Free, SetFlagsByte, TickAndCull, VfxSlotMgr_Shutdown) and is used by 9 more units; DrawEffect_NoopUpdate (defined `(void)`, called as a `(DrawEffect *)` callback) and VfxSlotMgr_Update (MgrVec vs Vec3) stay local; clCSSceneAttract and mapeffect have other types; DrawEffectAccess.h/DrawEffectSpawn.h/DemoKartScene.h keep their copies because including the pool header there renumbers @N in ~45 item units. 18:20Z: ItemObjectManager.h in 17 more users (the rest declare AllocFromPool with `void (*)(void)`/`void *` or GetGroundTypeAt with a by-value Vec / other third argument: Item_UsaMimi, OjamaFrame, RarryX, BananaTrain, ShellItem, PowItem, BombItem, KannsyakuDama, Item_MameBlock, GabyouItemHeld, tornado fragments); MemoryManager_Alloc.h in 46 (CardCreate_Page, Sci2Card, Rumble, ef_speed, BBox, Sci2Card_SendCmds declare AllocArray/Alloc with other types; CoinSystem.c calls MemoryManager_Free undeclared); BootDispatcher.h in 11. New include/sysdolphin/baselib/lobj.h (18:55Z, callers' view) in 13 users (clCSSceneAttract, TransparentDraw, RenderTargetSingleton, KartPreview, LObjList declare HSD_LObj* functions with other types; Scene3D.c left for lane 2's C++ rewrite) and new include/game/NamCam.h in 3 (nsWakeup.h and NamCamFlow_missing_private.h differ). 19:35Z, existing owner headers in more users: DrawEffectHitFx.h 3, ItemAlias.h 6, SoundMgr_SE.h 1 (ItemObject_Teresa waits for an open unit-claim), PathManager.h 1, CreditMgr.h 6, Cull_SphereInFrustum.h 21; new include/sysdolphin/baselib/mobj.h in 5. Left: Effect_SparkSpray_PlaceChildren `(unsigned char *, Vec *, …)` views (GreenShell, BananaTripleDispatchPrivate.h), clDrawMan_Buckets_Reset called with VObj */DbgModel *, ItemAlias_DestToSource with signed char */int * out (PlayerData, ItemBanner), Cull_SphereVisible with float[3] (clKPThunder), g_noCreditAtTitle and the CreditMgr views in clFlowCard/ChoicePanelInline/ContinueScene/FlowScene. OSAlloc_Game.h (19:55Z) gained the callers' `void *heap` view of OSAllocFromHeap/OSFreeToHeap/MemoryHeap_GetStats (the definitions take `int heap`, so OSAlloc_Game.c does not include it) and replaces 6 users' copies. CourseTables.h: the 4 remaining scene users declare Chara_GetName/Item_GetDisplayXform with other types. bitpack.c users are card units (lane 2). |
| Item.h users (lane 2, 12-24 20:25Z) | 22 files, 2 to 21 names each | `owner_header.py use --loose include/game/Item.h` fails in all 22 (BananaTriple, GabyouItem, ShellItem, ItemObject_GreenShell, the other item units, DrawEffectKartFx, DrawEffectCallbacks): each also holds a by-value `Vec` view of a function the header declares with `const Vec *` (Vec3_AddNormalizedXZ, Item_ComputeYawRelativeApproach, KartDriver_TransformWorldToLocalY0, Item_ProbeForwardGroundPitch, FindNearestDriverWithinConeAndRadius, ...), with a host `_ByValue` shim. MWCC copies the struct in the caller for the by-value form, so both forms were in the original callers; the include would need the header to hide those names per file. |
| SpriteSlot.h, ItemObjectManager.h, DrawEffectPool.h, ItemAliasSprite.h, KartItem.h, clDrawManager.h users (lane 2, 12-24 20:20Z) | 78 files tried | `owner_header.py use --loose` one file at a time: only Item.c took one (DrawEffectPool.h). 48 fail to build or change the DOL (their own view differs: SpriteSlot * vs the item's sprite view, ItemObject held as another struct, signed / unsigned returns), the other 29 hold copies the tool does not treat as the same name. |
| Caller views checked per function at 0x801D0000 and up (lane 3, 12-24 22:00Z) | 70 functions where two or more callers agree on a declaration the definition does not have (tools: a scan of file-scope prototypes against the definition line) | Changing the definition to the callers' type keeps main.dol for six: GetCourseShortIdByCupAndMirror and Course_GetPreviewAnimId return `short`, FaceEffect_GetRes and FaceEffect_GetSlotRes `unsigned char`, Fraction_GetDigit takes and returns `int`, YesNo_IsOpen returns `unsigned char`; their `#ifndef <UNIT>_OWNER` caller views are gone and 9 callers use the owner header. Kept: FaceEffect_GetNameRes (a third `int` parameter changes FaceEffect.cpp), clFlowGpPlease's `int` view of Course_GetPreviewAnimId (with the short the caller sign-extends). The `void` views of YesNo_Close/Finish, MsgPopup_Close/Finish, AcLib_Update, CalcEarnedCoins only drop a return value the definitions compute. clEnemyThink/KartController (lane 1), TexMgr (lane 2) and the card/PlayerData functions were left to their lanes. |
| Offset accesses and casts at 0x801D0000 and up (lane 3, 12-24 23:00Z) | offsets 3 sites (PlayerDataCard: lane 2; clEnemyHitPosture:637: lane 1; UISeHelpers.c writes clMnSetting::cup from C); casts 318 in 50 units | Each cast was taken out alone and kept only when the unit's object stayed byte-identical (then main.dol, host_check): 32 casts gone in 10 units (ThinkBoxCreate 10: AIPairRecord::driver is already KartDriver *; clMnPopup 8; clMnBackTask, clMnLabel, TextRow, HudManager users, ...). Kept: clEzMenu's sprite loops walk `(char *)sprites + offset` with offset += 0x94; as `sprites[i]` ten functions change (the target steps a byte offset); clTPLLoad's `(NamCamTexture *)self_` (the host build needs it, void * in C++). The rest convert between distinct types (view structs, float arrays used as Vec2f / G2DRectEntry, `char *` byte steps) and need the types unified first. clEnemy* is lane 1's, card units lane 2's. |
| Casts below 0x801D0000 (lane 3, 12-24 23:30Z) | 66 game units with 3 or more pointer casts (card/PlayerData units and claimed units left out) | Same method: 92 casts gone in 27 units (Vec3 / Vec views of one struct, `void *` returns in C, KartDriver * returns, `delete` through the declared type) plus the parentheses they left. Six units passed MWCC but failed the host build (C sources compiled as C++ by host_check: AnimState, CourseEnvironment, DrawEffectSpriteFx, SpriteSlot, extlib, DListUtil), so they keep their casts. ChallengeGoalCamera.cpp is left alone: extab_renumber already reports it stale and RISKY on main (@108 would land on a .rodata object). Then by type: ModelEntry / ModelPath / ModelDef point to const (mapobject, 363 casts; clModel's constructors keep ModelDef *, as their mangled names say); clCSPartsSales_Create / clCSPartsExplain_Create / SceneCache_AcquireNormal return their real types. Left: car.cpp's ItemLaneCursor / ItemLaneRunCursor walks (the target keeps displacement +0x28 from the table base, so `lanes[i]` or a lane pointer changes the code), Attract's CourseCamAnim / clACamera / RaceCam views of one camera, MiniGame's course table (each cup points to a different struct; MiniGame_GetCourseData's users read float; its six `(const float *)&array` casts can simply name the arrays, not done while another lane holds the unit), DrawEffect* Vec3 / Vec / TBRVec3. Duplicate inlines: ThinkBoxCreate's three SetSpeed copies merged (clCGameDN's GetTransition = getTransition is left while another lane holds the unit); clEzMenu DrawFirstSprites into DrawSprites6 changes ~clEzMenu, and clMnYesNoWindow LocalX/Y into SpriteX/Y shifts its `active:` string renames in extab_user_renames.json, so both stay. |
| Placeholder members and literal ids in game sources (lane 3, 12-25 00:20Z; card, PlayerData and item units left to lane 2) | members: 45 unk/field names in 12 headers (KartMovement.h 11, its private views carobject_private.h 5 and carobject_init_private.h 4, KartTuningEntry.h 4, CarObject / clCarObject 2 each, ...) plus about 60 offset-style names (f_04, b_00, x1C; MiniGame.c 8, car.cpp 12, RaceVoice.cpp 5, clTestMode.h 5, clDNBress.h 5); 322 pad members (no reader by definition). Literal ids: g_gameMode / g_ccClass / g_cupId / g_characterId compares are done (1 left, RankLog_titlecheck.inc); about 50 left on locals and fields named cup / chara (clCrsDisp 12, clEnemyParam 7, clFlowCourse 7, FaceEffect 6, ...), mkgp2-pc patched files left out | Names only where a reader or writer shows the meaning; enum_apply output checked by hand (`x < 0` stays 0, FaceEffect's `chara = 13` is a fallback row, not CHARA_COUNT; clEnemyParam's `if (cup > 9) cup -= 9` stays). 12-25 00:40Z: KartMovement.cpp's private views take KartMovement.h's names (jumpBoost, terrainL/R, wallPoint); clDNBress::breathFrame; clMapEffectDK seDelay / volumeRand / panRand; cup and chara literals named in clCrsDisp, clEnemyParam, PathData, RankLog, RoundResult, clCSSceneAccolade, FaceEffect, KartPreview, RankLog_titlecheck (42; ContinueScene.cpp waits for the lane holding it). Left: most other unk/field/xNN members are only set by a constructor or Init (KartTuningEntry unk08/0C/34/54, CarObject unkEC/unk100, KartMovement unk2C0/2D0/2FD..., clCSSceneChangeSingle, clCSSceneNextRaceBT, BootTextBuffer); DemoKartScene.h's `struct DrawMan` view is gone: the demo units include game/types/clDrawManager.h and read DrawManager_Get() (their `delete g_drawManager` needs the complete class; a bare `struct clDrawManager` makes MWCC emit an extra ~clSceneInterface). clCGameDK x34/x36/x38/x3C (started, cleared, result delay, result frame) and clFlowCourse's cup cases wait for the lane holding those units. |
| Partial views standing in for real classes (lane 3, 12-25 01:30Z) | 30 vtable-only structs in game sources (a class reduced to `virtual ~X();` or a few virtual slots, used to delete or call through a pointer): RRVirtual, RCVirtual / RCCarVirtual, BiribiriCarVirtual, VObj / VObject / VObjSub / CoinVObj, Deletable, Handle, DeleteObject162 / DeleteCar162, HudDeleteView / HudEnterView, DemoDeleteView, CarDeletable, Destroyable, ItemMsgTarget, BootInput, BootShutdownObject, PhysicsCollisionCar, C7Effect, Runner, ModeTaskBase, TitlePreview, Scene, HudModeInput, InputStateObject, VtableSlot2 | Replaced so far: DemoKartScene.h's DrawMan and clCSSceneAttract's VObj g_drawManager by clDrawManager (game/types/clDrawManager.h + DrawManager_Get; the deletes need the complete class); RivalRun's RRVirtual and RaceScene_RenderPass's Deletable for g_courseData by clLineManager (class moved to game/types/clLineManager.h). An include that adds a class renumbers the unit's @N names: when main.dol differs after such a change, run extab_renumber --write (and data_key_check --write) before judging it. g_pInputState (12-25 02:10Z): game/types/InputState.h defines clMenuInput and InputState is its other name (C units keep a plain struct); constructing units define CLMENUINPUT_CONSTRUCTED for the inline constructor/destructor (clMiyazaki and clCGameKP at their top, because an earlier header includes InputState.h; with the constructor defined out of the class, teSingleton's constructor came out as a weak function). CoinInput, InputOwner, InputStateObject, HudModeInput, C8Input, char *, VObject and InputImpl are gone; the hand-built inputs (clFlow, clMnSystem.h, RaceHudSceneCtorPrivate.h, GameMode_TitleSelect, clFlowTitle) keep storing both tables themselves through `*(void **)p`, since `new clMenuInput` would add the weak tables and type names the target has only in clMiyazaki. clCGameKP keeps a no-op `(InputState *)` cast on one load (without it the load goes to r0). Kept: clCSSceneAttract's `VObj *g_pInputState`, which fixes where the weak clMenuInput tables are generated (see the comment there). 12-25 02:30Z: g_itemBoxManager is clItemBoxManager in ReverseChallenge, clCGameMR and clCGameKP (RCVirtual, Deletable, CoinVObj views gone); TaMode_FrameUpdate, clCSScenePlayDemo and clGameBattle delete the real clScreenEffect, clLineManager and clCarObject (Deletable, DeleteObject162 and DeleteCar162 gone, game/types/Deletable.h removed); HudDeleteView, HudEnterView, DemoDeleteView, Destroyable, LoaderDelete162 and Trace162 were unreferenced and are removed. Do not match a real class: PhysicsCollisionCar (clEnemyRunInterface calls slot 0x3C of what GetPlayerCarBySlot returns, but clCarObject's primary table ends at 0x10) and RaceScene_RenderPass's CarDeletable (`g_carObjects[0]->Destroy(1)` through slot 0xC, not the destructor).. Also replaced: ZoneList_Attract's ModeTaskBase / ModeTask by clSceneInterface, clCSSceneTest's TitlePreview by HudPart (TitleNameHudUpdate.h), PCBCheck's BootInput by clInputInterface (its slot 0x24 "IsPressed" is IsHeld); a clCDispInterface with CLCDISPINTERFACE_WEAK_TABLE in clCSSceneTest moved data (1609 misplaced keys), HudPart did not. Left on purpose: C7Effect (the template only gives each owner its own EH region), VtableSlot2 (generic slot-2 call helper), CoinVObj (clCGameKP m60 is only cleared and deleted, never set), BootShutdownObject / ServiceOwned (g_clGameInstance is never assigned in the source, its class is unknown), clCSSceneAccolade's Runner (the object is DbgMenu's opaque MenuJointView), RCCarVirtual / BiribiriCarVirtual (see CarObject below), ItemMsgTarget (car.cpp, lane 2). Lane 2 (12-25 03:00Z): ItemMsgTarget is gone (car.cpp's ItemEffectTable::SelectAndDispatch builds a stack ItemObject and calls clCarObject::ApplyIncomingItem, the primary table's slot 0x34). Handle / HandleF (ResultFx.cpp, clCSPartsChallenge::handle) is clMnPedalSprTask (Stop = Finish, x/y at 0x1C/0x20, made by clMnPedalSprTask_Create); not replaced yet: clMnPedalTasks.h needs `<memory>` (ResultFx.cpp would become an MslObject) and then ResultFx's C++-linkage SpriteHandle_SetActiveFlag(int, unsigned char) clashes with SpriteHandle.h's extern "C" one (lane 1's owner). |
| CarObject | 2 units | BiribiriLand and ReverseChallenge build the kart through BLPlayerCar / RCPlayerCar on the CarObject view: their targets read g_characterId before GetDisplayBufferIndex. |
| clMiyazaki.cpp (PcbLink, DbgMenu Menu, RankSlot, Archive_GetCurrent) | ~6 | Debug console with per-function view namespaces. |
| TaMode_FrameUpdate namespaces | 0 | Gone 12-24 13:40Z: the tafu / tadtor namespaces of the three merged units are removed, every name has one global declaration (clGame.h, TaModeInitPrivate.h), and the two views that were left are casts at their one use: `HsdRef_Unref((HsdRefObj *)g_taShadowLight)` and `delete (Deletable *)g_screenEffect` (typing g_screenEffect as clScreenEffect needs types/clScreenEffect.h, which moves this unit's data). |
| clEnemyThink | | Postponed (12-24 split). SpriteSlotInit is gone (lane 2, 12-24 10:07Z): the initialisers take the SpriteSlot. |

## Prototypes with more than one form (lane 1, 12-24 23:20Z)

`python3 -I tools/helpers/decl_variants.py --game [-v]` lists every game function that files declare with different types (401 names on 12-24 23:00Z). Lane 1 takes them from the top, minus Item*, SpriteHandle*/Sprite*, card, DrawEffect and SoundMgr names (lanes 2 and 3) and the rows below that were tried. Done: KartDriver_GetKartRootMtx, ReleaseResource, PreloadResource, GetTextureByIdAndLang, clNormal3D_SetAnimLoop, GetDisplayBufferIndex, Object_RenderJObjTree, clNormal3D_Exec, Object_SetColorAlphaOnly (details in docs/notes/function_renames.md). Left on purpose: DemoKartScene.h's DrawMan (taking types/clDrawManager.h shifts every demo unit's @N keys by 16), DbgMenu's DbgModel and clCSSceneAttract's VObj views, Object_DtorWithGXSync (the clNormal3D destructor called by its C name; `delete` would be a virtual call).

Casts in the clEnemy* units (lane 1, 12-24 23:10Z): clEnemyHitPosture.cpp:637 `(Vec3f *)(other + 0xb8)` is the ItemObject's velocity; `ApplyItemHit(int, ItemObject *)` with `&other->velocity` keeps the code, but including types/ItemObject.h moves data by 0x20. clEnemyRunInterface's `((float*)&self->previous)[0]` is needed (previous.x changes the code). clEnemyThink's `(clEnemyItemDegu *)item.p` calls Degu's non-virtual members: a real downcast.

## Units that do not include their own header yet (lane 1, 12-24 16:10Z)

Since 12-24 afternoon 64 game units include `include/game/<Unit>.h` themselves (the eight owners above, 35 that needed nothing, 21 where a caller view that the code needs is hidden from the owner by `#ifndef <UNIT>_OWNER`, with the definition's signature in the comment). A unit compiled against its own header cannot drift from it. Tachometer.c and Cull_SphereInFrustum.cpp joined 12-24 20:40Z (the headers now give the definitions' types; clCamera::projection is `float[18]`, the frustum Cull_BeginFrame takes; clCGameDemoYI, clKPThunder and DrawEffectPool keep their own views, which pass a local LineBuffer, a `float[3]` and a `Vec *`), ChallengeGoalCamera.cpp joined 22:20Z (KartDriver_GetKartRootMtx is `float *` everywhere now, so the update takes `const float *`); StrPcb.c is now Vec3cDtor.c (it holds only Vec3c_Dtor; game/StrPcb.h is the StrPcb controller's), and TimerDisp.h has no C declarations left (the callers call clTimerDisp::Draw / SetTime as members, so the header only includes the class). Not done, with the reason: Terrain.c (its header's `Vec` tag clashes with the unit's), TornadoEffect.c (the header and the unit both define struct TornadoEffect), clFloatCntScheduler.cpp (Tween_Set is Tween::Set called through a C view with the frame count first, which fixes the argument load order, see types/tween_set_order.h; Tween_GetValue is clFloatCounter::Value under a C name, and its ~100 callers hold clCounterInterface pointers); and the single-function units whose only declaration is a caller view (Mtx4x4_TransposeTo4x3, DbgScene_CopyMatrix3x4Transpose, Mtx_TransposeToMtx44, ChallengeDemo_Create, SpriteGroupCreate, acLib), where hiding it would check nothing. Item, card, DrawEffect and 0x80140000..0x801D0000 units were not tried (other lanes). Tool: `python3 -I tools/helpers/self_include.py src/game/Unit.cpp` (one unit at a time; it builds and checks the SHA-1 itself).

## clGame.c declarations left outside clGame.h (lane 1, 12-24 12:25Z)

`owner_header.py use include/game/clGame.h FILE` was run on every file that
declares a clGame.c name by hand; 49 files now take clGame.h, after
ProcessSystemTick, GetStartPosition, RaceSlot_InitSlot,
GetKartModelNameEntry and g_playerRenderObj were made to agree with
clGame.c. `data_header.py use` then moved 55 files' own `extern` lines for clGame.c data to clGame.h (12-24 13:35Z; data_header survey 59 names / 18 owners before, 35 / 14 after). Since 12-24 14:40Z clGame.c includes clGame.h itself, so the header and the definitions are checked against each other (SetRaceResultLatestPtr's REG_ARGS view is hidden there by `CLGAME_OWNER`). The rest keep their own lines because the header and the file
disagree, and the caller's type is what produces its code:

| Name | clGame.h / clGame.c | Files that differ |
| --- | --- | --- |
| `Input_IsItemButtonPressed` | `(int buttons)`; both it and IsRaceStarted are defined `unsigned char` since 12-24 14:40Z (same DOL) | KartItem (ItemHandler_Star passes its `void *input` handler argument, which holds the buttons) |
| `GetDisplayBufferIndex` | `(void)`; clEnemyFace.h says `(KartDriver *)`, KartChoiceFinish `signed char` | clEnemyFace.h (clEnemyFace.cpp passes `e->kart`, which loads it), KartChoiceFinish |
| signedness / volatile of data | `g_raceCounter` (volatile in clEzTop), `g_ccClass` (`long` in clCSSceneAccolade), `g_characterId` (`long` in clFlowItem, changes the DOL) | clEzTop, clCSSceneAccolade, clFlowItem. clCSSceneAttract takes clGame.h since 12-24 15:05Z (its `unsigned` g_courseVariantIdx / g_longRoundFlag views gave the same DOL as `int`) |
