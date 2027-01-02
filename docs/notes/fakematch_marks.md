# The marked fakematches, looked at again on 2026-12-30

Question for each of the 24 marks: did a type, a member's meaning or a shared
inline around it change since it was last tried, or can the data structure have
been misread? Only marks with such a reason were tried again. A mark goes only
when a natural form matches. The forms tried are in the comment at each mark.

## Taken off

- `clFlowBtPlease.cpp`, `rankingMirrorX`: the table is by course number, not a
  `[8][2]` by cup and round length. `Course_GetRecordCursorX` reads its table
  with the same index, and that table has 17 entries, which no `[n][2]` can
  have. Both now use `CourseIndex(cup, longRound)`.

## Taken off, 2027-01-02 (naari3's choice)

naari3 (2027-01-02): a mark on calls written out one by one may go when the
original source is thought to have been written so too. All seven such marks
went, each for the reasons below; main.dol stays the same (comments only).
The common reason: MWCC never unrolls a loop with a call in it
(docs/thread_tips.md), so the target's straight calls can only come from
straight lines in the source (or a macro that expands to them); every loop
tried stays a loop (table "The unrolled marks" below).

| Mark | Why the original wrote them out |
| --- | --- |
| `PreloadItemResources.cpp` (two) | every line names its own model by its own id, as in the cases that are not runs; the runs are only ids that happen to be neighbours in the table |
| `miyazakishare.cpp` quad corners | the four corners are not alike: the first uses the matrix already fetched, the other three `ToWorld`; `DList_GetWorldFaces` just above writes its corners one by one too (2, 1, 0) |
| `clFlowClass.cpp` sprite deletes | the constructor makes `sprites[0]`, `[1]`, `[2]` one by one with their own places; the destructor deletes them last to first, then `indicator` |
| `FlowCardCheck.cpp` `SetItemTexts`, `PlaceItemTexts` | the same constructors write `SpaceItemTexts` out (0, 2, 1, 3, 4) and make each sprite group with its own table |
| `clCGameKP.cpp` `StartAnim` | one line per model by name, next to the four `new clNormal3D` lines that each name their own file. Against it: the constructor and destructor of the class loop over `anims`; with the compiler's rule the target still shows four lines here |

## Had a reason, tried, still marked

- `KartMovement.cpp`, `slope`: the turn of the velocity could be
  `Matrix44::TransformPoint` or `Rotate`, which the rest of the file uses.
  33 forms: with the unused quotient 16 changed lines through
  `TransformCorner`, 32 through `TransformPoint`; without it 58.
- `clEzNamCam2.cpp`, `voiceTime`: the zero the timer is added to could be one of
  the loop's three counters, all 0 behind the loop. Nine forms: 95 at best, the
  natural call 90 (the compiler keeps the addition).

## No reason found, not tried again

| Mark | Why there is no new hypothesis |
| --- | --- |
| `THPDec.c` `__THPGetBit` pragmas | library code; nothing around it changed |
| `acsocket_staging.h` member pointer | nothing around it changed |
| `LavaSplash.cpp` stand-in classes, `clRsCard.cpp` `clDroppedScene` (two marks), `EnmyFaceEffect.cpp` `ReportLoadErrors` | invented to place what a dropped function left; no form to look for |
| `clDNStartDino.cpp` `Ember::SetPosition` | the types are the ones of the last tries |
| `clCSSceneNextRace.cpp`, `RsContinue00.cpp`, `RsContinueTaskBT.cpp`, `clMnCardT01.cpp` gotos | the block behind the return is shared by the four screens; no type or inline changes where it stands |
| `FlowCardCheck.cpp` `SetItemTexts`, `PlaceItemTexts` | other code in the class indexes `text` with a counter, so it is an array |
| `clFlowClass.cpp` sprite deletes | `sprites[i]` and `sprites[selection]` elsewhere, so it is an array |
| `clCGameKP.cpp` `StartAnim` | the constructor and destructor loop over `anims`, so it is an array |
| `miyazakishare.cpp` quad corners | the record is read as `ZoneSrc`, by a counted index |
| `PreloadItemResources.cpp` (two) | calls over runs of one table; a loop with a call is never unrolled |
| `dnBress.cpp` smoke box | one struct, one array and other table borders were tried; the sizes must stay hidden |
| `DrawEffectKartFx.cpp` shield parts | the loop compares the index with `SHIELD_WAVE`, so the parts are an array; the named steps of 12-30 are in the tries |
| `TextRenderer_Draw.cpp` `draw` | register numbers only; parameter and glyph types unchanged |

## Looked at again, lane 1, 2026-12-30 late

From the assembly and the types first, then against the comments at the
marks. Counted with the unit's own object against the target's (relocation
names ignored), the marked form 0 lines.

- `TextRenderer_Draw.cpp` `draw`: the body in a `static inline` helper
  taking `(const TextManager *, int)`, `(int, const TextManager *)` or a
  reference, so that the parameters become the helper's copies: the helper is
  too large to be inlined and stays a call (225 to 226 lines). Both copies in
  an inner block, `TextManager *const text`, the layer copied first: 54 each,
  as the earlier orders. A pointer walking `glyphs` beside `i`: 115 (the
  target's glyph cursor is the compiler's own, from `glyphs[i]`).
- `RsContinue00.cpp` (and the three other gotos): in the target the success
  block follows the `b` to the epilogue that ends the normal path, the
  layout of the goto. Nothing new to try beyond the forms in the comments.
- `clFlowClass.cpp`: the target deletes `sprites[2]`, `[1]`, `[0]` and then
  `indicator` (offsets 56, 52, 48, 44) before `SpriteSystem_ReleaseResources`.
  Members of a class with a destructor would be destroyed after the body, so
  the deletes are statements of the body; no new form.
- The other unrolled marks (`clCGameKP.cpp`, `FlowCardCheck.cpp`,
  `miyazakishare.cpp`, `PreloadItemResources.cpp`) are the same shape: one
  call per element, where every loop form stays a loop. The same files write
  other runs of per-element calls out without a mark
  (`SpriteGroup_CreateOrInit` in `clFlowCCDate::clFlowCCDate`,
  `SpaceItemTexts`).

### The "unrolled" marks: material for the decision (lane 1, 2026-12-30 late)

Counted as above (instruction lists of the function in the unit's object
and in the target, relocation names and addresses left out; the marked form
is 0). Every loop below was written in place of the marked lines and nothing
else changed.

| mark | function(s) | calls in a row | what they do | loop forms tried, lines off |
|---|---|---|---|---|
| `clCGameKP.cpp` 710 | `BossKoopa::BossKoopa` (in `__ct__9BossKoopaFii`) | 4 × `StartAnim` (2 calls each) | start the four Bowser animations | `for` 71, pointer 71, the inline body in the loop 71, counting down 70, two loops 77 |
| `clFlowClass.cpp` 105 | `__dt__11clFlowClassFv` | 3 × `delete` | free the class sprites, last first | down 99, up 100, `while (i--)` 101 (of 103) |
| `FlowCardCheck.cpp` 217 | `SetItemTexts`, inline in both item pages' constructors and `clFlowCCCharaItem::Select` | 4 × `SetText` | blank texts 4 to 7 | `for` 59 / 94 / 168, pointer 58 / 92 / 168 |
| `FlowCardCheck.cpp` 241 | `PlaceItemTexts`, inline in both constructors | 8 × `SetPos` | place the eight texts | `for` 317 / 102, through `PositionOffsetText` 321 / 282 |
| `miyazakishare.cpp` 1090 | `DList_GetWorldQuads` | 1 × `PSMTXMultVec` + 3 × `ToWorld` | four corners of a quad to world space | corners 1 to 3 in a loop 516, all four through the matrix 545, all four through `ToWorld` 317 (of 530) |
| `PreloadItemResources.cpp` 15, 186 | `PreloadEffectResources`, `PreloadItemResources` | runs of 2 to 6 `FileLoader_Open` | open the model archives a set or item uses | the three bazooka models (ids 0x5C to 0x5E) as a loop 268 |

Why no loop can give the target: MWCC does not unroll a loop that has a call
in it (docs/thread_tips.md). Every loop above stays a loop with its counter
and its branch back, so the straight lines of the target can only come from
straight lines in the source (or a macro that expands to them).

Where the same file writes runs out without a mark, and why they look
written by hand:

- `clCGameKP.cpp`, the same class: the constructor clears `anims` with a
  loop (`bdnz` in the target) and the destructor deletes them with a loop,
  then the four `new clNormal3D` lines each name their own file. So the
  author wrote loops in this class where the target has loops; the four
  `StartAnim` lines sit next to the four `new` lines that cannot be a loop.
- `FlowCardCheck.cpp`: `SpaceItemTexts` sets five spacings in the order 0, 2,
  1, 3, 4 with different values; the constructors call
  `SpriteGroup_CreateOrInit` per group with a different table each time
  (`kDateGrp0`, `kDateGrp1`, `kDateGrp2a`/`2b` under a condition, ...).
  The same constructors also have real loops (`text[i] = new TextManager`,
  the fonts), so this author used both.
- `clFlowClass.cpp`: the constructor makes `sprites[0]`, `[1]`, `[2]` one by
  one with their own positions and versus cases.
- `miyazakishare.cpp`: `DList_GetWorldFaces` just above writes its corners
  one by one in reversed order (2, 1, 0), and the marked quad itself is not
  uniform (the first corner uses the matrix already fetched, the other three
  fetch it again).
- `PreloadItemResources.cpp`: every line names its model by its own id, as
  in the cases that are not runs; the runs are only the ids that happen to be
  neighbours in the table.

The difference between marked and unmarked: in the marked places all the
lines are the same except for the index, so a loop could have been written;
in the unmarked ones something else differs (a constant, a file name, the
order).

## Looked at again, fable thread, 2026-12-31

All marks but the six "unrolled" places (a decision for naari3). No mark went.
About 7,500 more forms; the forms are described at the marks.

- `DrawEffectKartFx.cpp`, shield parts: the byte cursor with its casts is
  gone. `work->children[i]` matches when a loop of one turn stands around it
  (`for (k = 0; k < 1; k++)`, counted up or down, around this loop or the
  whole rest of the function). Reason, `StrengthReduction.c`,
  `initializeinductionvariable`: the start of a walking pointer goes behind the
  `li` of its counter, or in front of the outer loop when there is one. Marked
  still: other one-turn loops of the game (`RainScreen::Draw`,
  `~clCSSceneGetRace`, `PCBCheck.cpp`, `ambackup.c`) run over an array of
  one, and here there is none.
- `KartMovement.cpp`, `slope`: the rows are a call of `TransformCorner`, the
  file's own helper, and the unused quotient stands inside it; both functions
  that use it match. Which value was computed can't be told, several match.
- `TextRenderer_Draw.cpp`: only the text pointer needs the struct, not the
  layer. What is missing is a text variable numbered behind the compiler's
  glyph cursor.
- `dnBress.cpp`: the tables' sizes were unknown to the compiler when it wrote
  the initializer (`Alias.c`, `make_alias`), so only a declaration without a
  size can match, and the tables are defined in this very file.
- The four gotos: the target leaves nested tests for a block behind the
  function's return. In C++ only goto, or break out of a `do` / `for (;;)`
  around the whole rest, makes that jump; an inline function's return value
  is kept in a register and tested again.
- `clEzNamCam2.cpp`: a one-turn loop's counter gives the added zero too, no
  more natural. `clDNStartDino.cpp`: one-turn loops make it worse (27, 43).
- `acsocket_staging.h`: the data member pointer is gone. The added 0 also
  survives when a sum comes out of an unrolled loop and the last step is taken
  off again (`end += 4; *off = base + (end - 4);`), and the same helper gives
  acAccept its second word, once that function reads `k->bufAddr` and `*len`
  where it uses them. With it `opt_lifetimes off` and four C++ regions of
  acsocket.c went. Marked still: `base + n * 4` is what one would write.
- Not searched again: `THPDec.c` (12,000 forms) and the stand-ins for dropped
  functions.

## Looked at again, fable thread, 2027-01-01

Question: 14 assumed functions turned out to be steps of surviving code,
written as ordinary functions (docs/thread_tips.md, "A dropped function is
often a part of the surviving code"). Does the same view help a mark? The six
"unrolled" places are left out (naari3 decides). No mark went.

Tried, about 50 forms, words that differ in the function:

- `TextRenderer_Draw.cpp` `draw`: the cell sizes, the glyph and both as steps,
  in front of or behind Draw: 32 each, or 7 instructions short with the glyph
  by value. The glyph loop, or the whole body, as a step stays a call, also
  when its own parts are steps.
- `DrawEffectKartFx.cpp`, shield parts: the loop as a step, without the
  one-turn loop, with the work, the children, the first index or the matrix as
  parameters: 48 to 62. The expanded function has no loop around it, and the
  outer loop is what places the pointer.

No hypothesis from this view:

- `clRsCard.cpp` `clDroppedScene`: the unit is built with `-inline noauto`, so
  an ordinary function is not expanded into its caller and a step would show as
  a call.
- `EnmyFaceEffect.cpp` `ReportLoadErrors`: no surviving function prints, so the
  text belongs to none of them. `LavaSplash.cpp`: two whole classes with files
  of their own.
- The four gotos: a step that returns whether the block runs keeps the answer
  in a register and tests it again; the target jumps.
- `clEzNamCam2.cpp`, `clDNStartDino.cpp`, `KartMovement.cpp`: no constant or
  string order is open there, only registers; steps are among the forms at the
  marks.
- `dnBress.cpp`, `acsocket_staging.h`, `THPDec.c`: data declarations, a macro
  like helper and a library function; there is no step to cut out.
