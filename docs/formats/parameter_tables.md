# Parameter tables in the program

The kart, computer and item parameters are not files: they are tables in
main.dol, defined in the sources below. The main.dol on the disc (offset
0x18000 of the image, 5,275,488 bytes) has the same SHA-1 as the one this
repository builds (ea30f3b1cd90...), so the values in the sources are the
game's. Read on 2026-12-30.

## Karts

| table | source | index | row type |
| --- | --- | --- | --- |
| `g_kartParamPtrTable` | src/game/GetKartParamBlock.cpp | [character 13][cc class 3][kart: normal, original, enhanced] | `KartParamSet` (include/game/types/KartParamSet.h, 0xF8 bytes) |
| `g_kartParamCcVariantTable` | same | [cc variant 16 (8 set)][cc class] | same |
| `kKartParams_*` | src/game/KartParamSets.cpp | the rows themselves | |
| speed curves | same | `KartParamSet::speedCurves`, 7 `SpeedTable` each | `SpeedTable` (pts, count 7, maxProgress 5000, accel, coast limit and offset) of 7 `SpeedPt {key, speed}` |
| `g_kartModelFileNames` | src/game/clGame.cpp | [kart 3][character 13] | `KartModelFiles` |
| `g_kartSelectStatTable` | src/game/clFlowKart.cpp | [kart 3][character][3] | the bars on the kart select screen |

`KartParamSet` (offsets in its header): grip and slide damping (0x04,
0x08), drag (0x18), grip limit and response (0x28 to 0x40), velocity kept
ahead and sideways (0x50, 0x54), carry-over (0x60), the yaw correction
(0x64 to 0x7C), align response (0x80), boost extra speed (0x84), wheel
radii (0x88, 0x8C), the collision box (8 points at 0x90), the speed curves
(0xF0, 0xF4). Fields named `unused` are read nowhere. How they act:
docs/behavior/kart_driving.md.

## Computer karts

| table | source | index | row type |
| --- | --- | --- | --- |
| `g_kartTuningTable`, `g_kartTuningTableNonRace` | src/game/clEnemyParam.cpp | GP: (cup - 1) * 192 + class * 64 + round * 8 + kart; other modes by cup and class (`clEnemyParam::GetKartTuningEntry`) | `KartTuningEntry` (include/game/types/KartTuningEntry.h, 0x5C bytes): speed factor, accel rate, GP speed parameters, run type, steering gain, avoid mode |
| item lists | same | by mode, cup, round (`GetItemList`) | item ids |

How they act: docs/behavior/cpu_karts.md.

## Items

| table | source | index | row type |
| --- | --- | --- | --- |
| `sItemEffectDescs[58]` | src/game/car.cpp | searched by item id | `ItemEffectDesc` (0x64 bytes, defined in car.cpp): hit guard, duration, steering, speed and camera effects, impact |
| `sItemRemapTable[7]` | same | searched by item id | `ItemRemapEntry`: items `SelectAndDispatch` first turns into one of up to three others |
| `g_itemDescriptorTable[203]` | src/game/ItemModelTables.cpp | by item object kind | `ItemModelRow`: model .dat, animation ranges, scale, joint |
| `g_roundItemTable[8][4][3]` | src/game/ItemSelectAllowed.cpp | [cup][round][3] | the three items of a round without a card |
| `g_multiItemByCount[13][3]` | src/game/ItemSelect.cpp | | the triple items |

How they act: docs/behavior/item_hits.md, item_roulette.md.

## Courses and races

| table | source | what |
| --- | --- | --- |
| `g_courseParamTable[17][2]` | src/game/clGame.cpp | files and placement per course (course_files.md) |
| `g_courseCoinTables[8][2][2][2]` | same | coin rows |
| `CupRoundParamTable[8][8]` | src/game/CupRoundTable.cpp | layout, variant and direction of each round |
| `kRaceParamsDemo[8][3][2]` | src/game/clCSScenePlayDemo.cpp | laps, time limit and lap bonus of the attract races |
| `taNormalRecords`, `taReverseRecords` | src/game/clGameTimeAttack.cpp | ghost files and par times (recordings.md) |
| `g_mgTimeLimit[8][3][2]` | src/game/clCGame.cpp | challenge time limits (docs/behavior/challenges.md) |
| `g_coinMilestones[93]` | src/game/CoinMilage.cpp | coin mileage rewards (docs/behavior/card_and_unlocks.md) |
