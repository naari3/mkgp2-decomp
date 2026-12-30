# Course files: collision, paths and placement

How the game lays out a course's data: the files it reads from the disc
(collision, path lines, auto drive path) and the tables in the program
that say which files and placements a course uses. Read from the code on
2026-12-30 and checked against the disc with
`python3 -I tools/check_disc_formats.py ISO`. All values are big-endian;
offsets are from the file start.

## Which files a course uses

`g_courseParamTable[cup][longRound]` (`CourseData`,
include/game/types/CourseData.h; defined in src/game/clGame.cpp, the
accessors after `GetCollisionBinFilename`) holds, per course and layout:

| field | what | read by |
| --- | --- | --- |
| `name` | "MR_highway : short" and so on | nothing |
| `jointNames[variant]` | the course model's joint name list | `GetJointNameTable` |
| `lightArchive[variant]` | the lights .dat (MRA_s_day.dat, _eve, _night) | `clMap::Load` through `GetCollisionBinFilename` (a misleading old name) |
| `dir[reverse]` | one `CourseDir` per direction, below | |
| `variantTable[variant]` | the shade .dat | `ShadowAreaMgr_GetOrCreate` |

`CourseDir`: `finishLine` (two points), `startPos`, `startYaw` (180 or 0),
`autoDrivePath` (the `_Auto.bin` name), `model[variant]` and
`modelTimer[variant]` (the course .dat; the second with the timer mode on),
`objectTable[variant]` (`CourseObject` rows: model file, joint, draw range;
an empty filename ends the table), `itemBoxes[variant]` (`SpawnRow`),
`coins[variant]` (not read: coins come from `g_courseCoinTables`
[cup][long][reverse][150cc time attack], `GetCoinSpawnTable`) and
`collision[variant]` (the collision file).

The variant (0..3) comes from the cup's round table
(`CupRoundParamTable[cup][round]`, src/game/CupRoundTable.cpp: long,
variant, reverse). `SpawnRow` (include/game/types/SpawnRow.h) is
`{float x, y, z; u32 flags}`; flag 1 = place on the ground (y ignored),
flag 2 = end of the table. Item boxes, coins, the banana field and the
Nokonoko troop use it.

`g_collisionFileNames` (src/game/CollisionFile.cpp) is a second list of
collision files; the game only counts it (`g_collisionFileCount`) and
loads from `CourseDir::collision`.

## Collision (`<course>_<short|long|challenge>[_a|_b|_c|_r].bin`)

Loaded by `CollisionFile` (src/game/CollisionFile.cpp), length rounded up
to 32; `CollisionFile_FixupPointers` adds the load address to the offsets.
Types: include/game/types/TerrainGrid.h, TerrainCell.h, TerrainTri.h.

Header (0x2C bytes):

| offset | type | field |
| --- | --- | --- |
| 0x00 | s32 | `width`: cells along x |
| 0x04 | s32 | `height`: cells along z |
| 0x08 | f32 | `cellWidth` (100, or 300 on DN and YI) |
| 0x0C | f32 | `cellDepth` |
| 0x10 | f32[4] | min x, min z, max x, max z of the course (`pad_10`, not read) |
| 0x20 | f32 | `offsetX` = -min x |
| 0x24 | f32 | `offsetZ` = -min z |
| 0x28 | u32 | offset of the cell table |

A position's cell is `col = (x + offsetX) / cellWidth`,
`row = (z + offsetZ) / cellDepth`, index `row * width + col`.

The cell table (at the end of the file) has `width * height` entries of 16
bytes, `{u32 triangles; s32 triangleCount; u32 walls; s32 wallCount}`,
then one entry of zeros. The fix-up stops at the first entry whose triangle
offset is 0, so every cell has a non-zero offset, even an empty one (those
point at or past the end of the file). The triangle and wall arrays of the
cells lie between the header and the table, cell by cell; some files put an
empty (zero) triangle after each cell's triangles.

Triangle (`TerrainTri`, 0x70 bytes):

| offset | type | field |
| --- | --- | --- |
| 0x00 | f32[4] | min x, min z, max x, max z |
| 0x10 | f32[3][3] | the three corners (x, y, z) |
| 0x34 | f32[3][3] | the edge normals |
| 0x58 | u32 | `wallEdges`: bit n = edge n is a wall (values 0, 1, 2, 4 on disc) |
| 0x5C | u32 | `attr`: the surface (`TerrainFlag`, include/game/TerrainFlags.h); bit 31 = a special face (`Collision_RegisterSpecialFaces` hands it to the plane hit manager) |
| 0x60 | f32[4] | the plane: unit normal and distance |

Wall (`TerrainWall`, 0x20 bytes): min x, min z, max x, max z, then the two
end points (x0, z0, x1, z1).

On the disc (33 files): every surface bit except `TERRAINF_WATER` (0x8)
occurs; 0x1000, which has no name in the game's debug strings, occurs on
449 triangles; 1620 triangles are special faces. The challenge files of
KP, RB and WC are the same 2 x 6 cell stand-in.

File names are looked up without regard to case (`DVDConvertPathToEntrynum`,
src/dolphin/dvd/dvdfs.c), so "DK_jungle_long_A.dat" finds DK_jungle_long_a.dat.
Every file the course table names is on the disc except
`dn_stadium__long.bin` (two underscores), which `CourseDir::collision[3]`
names for the long DN course in both directions. Only the debug menus
reach it: the debug race setup (clEzTop) takes DN round 8 from
`CupRoundParamTable` (long, variant 3), and DbgMenu lets any variant be
picked. GP and URA rounds come from `g_cupCourseEntries` (clFlow.cpp, DN:
variant 0) and versus and time attack from `g_courseSelectEntries`
(variant 0). On that debug path `CollisionFile::Load` leaves `collision` at
0 and `Collision_RegisterSpecialFaces` reads the grid without a check
(docs/notes/original_bugs.md).

## Path lines (`<course>_<short|long>_line.bin`, `_b_line.bin`)

Loaded by `clLineManager` (src/game/clLineManager.cpp); `_b_line` when the
round runs reversed. The kp_castle short layout, first variant, uses a
table built into the program instead (`g_coursePathTableData`,
include/game/clLineManager_kp_castle_short_line.inc, 0x7C4C bytes, 11
lines), not the 7-line file on the disc.

- A list of u32 offsets ended by 0; each leads to a line.
- A line is 16-byte points `{s32 flag; f32 x, y, z}` (`Waypoint`,
  include/game/PathCursor.h); the first negative flag ends it. On the disc
  every point's flag is 1 and the end entry's flag is minus the point
  count (one YI file differs by a few); `Path_CountWaypointsAndSnapGround`
  counts the points and moves each onto the ground below it (y = 0 where
  it finds none).
- Lines 0 to 5 are the computer karts' racing lines (`GetPath`,
  clEnemyRunInterface.cpp); line 6 is the course's progress path
  (`GetDefaultPathKey`: the `PathManager` for ranks and laps, the auto
  drive).

The dm_stadium line files (11 lines) are on the disc but no course names
them.

## Auto drive path (`<course>_Auto.bin`, `_Auto_R.bin`)

`AutoDrivePath_Load` (src/game/CalcSoundDirection.cpp) loads the file
named by `CourseDir::autoDrivePath`: 16-byte entries `{s32 0; f32 x, y,
z}`, then one `{s32 count; 0, 0, 0}`. The points are those of line 6 of the
`_line.bin` file. The game counts them (`g_autoDrivePathEmptyEntries`) and
frees the file again; it reads nothing else from it (the auto drive steers
along the `PathManager`). The DN and YI files are copies of the RB ones.
