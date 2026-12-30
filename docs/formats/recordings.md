# Recorded inputs: time-attack ghosts and the attract demo

Read from the code on 2026-12-30 and checked against the disc
(`python3 -I tools/check_disc_formats.py ISO`). Big-endian.

## Time-attack ghost (`ta_<course>_<short|long>[R].bin`)

src/game/clGameTimeAttack.cpp. At 150cc, once the player's card has
completed the course (`completed[1][0][...]`), the ghost kart replays the
file: `DVDFile_LoadSync`, then one 16-byte `TaGhostFrame` per frame:

| offset | type | field |
| --- | --- | --- |
| 0x0 | f32 | steering |
| 0x4 | f32 | accelerator |
| 0x8 | f32 | brake |
| 0xC | s8 | started: the race has started (`ApplyInput`'s active) |
| 0xD | s8 | item: 1 = use the dash mushroom now (at most 3, `g_taGhostItemUses`) |
| 0xE | s8 | coins gained this frame |
| 0xF | s8 | unused |

Which file, which character drives and how many frames are read come from
`taNormalRecords[cup][long]` and `taReverseRecords[cup][long]` (the `R`
files); after the last frame the ghost drives on the auto drive. The time
in the row is the par time: finishing under it at 150cc without the ghost
marks the course completed, which turns the ghost on
(`clGameTimeAttack::RecordCourseResult`).

On the disc every row's file is there and holds at least the frames the
row reads (ta_yi_long.bin has one more). `taNormalRecords` is declared
[16][2]; the game reads the first 8 rows, the other 8 hold older reverse
rows whose frame counts no longer match the files. `taFirstRecords` (16
rows, older counts) is not read.

## Attract play demo (`playlog7_*.bin`, `playlog8_*.bin`)

`DemoRace::DemoRace` (src/game/clCSScenePlayDemo.cpp) reads the file of
`demoEntries[demo]` (Mametchi on YI, Waluigi on DN, short and long) into
2700 frames (45 s) of `DemoInput` (include/game/types/DemoRace.h): f32
steering, f32 accelerator, f32 brake, s32 buttons (the pressed buttons
other than Cancel). A shorter file leaves the rest at 0. The files on the
disc are 2700 frames each. playlog1.bin to playlog6.bin (3600 frames) are
not named by the game.
