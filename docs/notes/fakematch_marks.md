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
