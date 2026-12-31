# What the courses do

The parts of a course that act on the karts: the ground, the warp and dash
zones, the item boxes and the zones, and which moving scenery each cup has.
Read from the code; names are those in the source on 2026-12-30.

## The ground

Each course polygon carries terrain flags (`TerrainFlag`,
include/game/TerrainFlags.h). `KartMovement::UpdateGroundContact`
(src/game/kartmove/KartMovement.cpp) reads them under the kart:

- Grip (`Terrain_GetSlipFactor`, src/game/Terrain_FlagsToTypeId.cpp):
  `TERRAINF_SLIP` multiplies it by 0.63, `TERRAINF_SLIP2` by 0.56 (both: by
  both). It starts from 0.9 instead of 1 on the DK cup's second course
  variant (`g_courseVariantIdx == 1`).
- Traction (`Terrain_GetTractionFactor`): 0.56 on `TERRAINF_SLOWDOWN`, else
  0.42 on `TERRAINF_SLOWDOWN2`, else 1.
- In the DK cup a mud-splash surface counts as a water splash, and then of
  the four handling bits only `SLIP2` stays; `SLOWDOWN` is added only when
  `SLIP2` was set, so such a surface without it neither slips nor slows
  (`Terrain_PatchHi`).
- The surface type for the effects (dust, tyre marks, splashes, grass;
  `Terrain_FlagsToTypeId`, `g_terrainTypeTable`): road (road, run-off, wire
  mesh, cobblestones), mud (wood road, mud), water splash, mud splash, sand,
  grass.

The averages go to `KartMovement::mueScale` and `spdScale`
(kart_driving.md).

## Warp and dash zones

`WarpDashMgr` (src/game/WarpDashMgr.cpp) holds, per cup and round (short,
short reverse, long, long reverse), a list of warp zones and of dash zones,
each a quad on the ground. Manager 1 has the time-attack ghost's own sets
(only the Rainbow cup's differ). `clCarObject::ProcessWarp` (car.cpp):

- A dash zone starts an auto run (`clWarpAutoRun`): the kart drives at
  full throttle with no steering, its velocity growing by one unit a frame
  towards the zone's exit heading (at most 100) while its heading turns 5%
  of the way there each frame; the dash effect shows. For the player it
  plays the warp voice, `SE_BOOST` and `SE_WARP` and a 1.2 s screen effect.
  No item hits and no item use during the run (item_hits.md). The run lasts
  only while the kart is in the zone: `ProcessWarp` calls `CheckEntry` every
  frame, which sets `zone` to -1 once the kart is out, and `ProcessAutoRun`
  then ends the run; inside, `OnEnter` sets the 5-second `timer` again every
  frame, so it never runs out *(measured: course: on the Rainbow cup each run
  lasted 93 to 97 frames, all of them inside the zone)*.
- A warp zone puts the kart at the zone's exit, moved along by how far it
  was into the zone, turns the kart and the camera to the exit heading, and
  flips the lap segment (`KartDriver::ToggleLapSegment`).
- The computer karts (`clEnemyThink`), the Rainbow challenge's rival and the
  items look up the same zones: over a warp or dash zone an item stops
  following the ground and does not land (`Item_FollowGround`,
  `ItemObject::AdvanceFallingDrop`, Item.cpp).

## Item boxes

`clItemBoxManager` (src/game/clItemBoxManager.cpp) and `clItemBox`
(src/game/clItemBox.cpp):

- A kart (anything derived from `clItemBoxResponder`: the player's
  `clCarObject` and the computer karts) within 15 of a box breaks it; the
  responder then waits 60 frames before it can break another *(measured:
  course: 54 boxes broken at 7.3 to 15.0)*.
- The breaker's `Respond` decides the rest: nothing after the goal or while
  the second item lane holds a banana train, unibo, pump or magnet; a kart
  without an item starts the roulette (`clCarObject::Respond`, item_roulette.md).
- The box bursts into debris, then pops out again over one second (rising 3
  and growing), then bobs 1.8 up and down around 3 above its place every
  100 frames. Between the burst and the pop-out the box stays away only
  while a kart is within 15 of its spot (`clItemBoxManager::Update` clears
  the timer); the 3-second wait meant to follow is cut to one frame
  (`clItemBox::Idle`; docs/notes/original_bugs.md).

## Zones

- `ZoneTable` (src/game/objtable/ZoneTable.cpp): extra zones that some
  courses have. A kart inside one at less than half its top speed marks it
  touched, and leaving one at speed counts a pass (`clRankLog`,
  RankLog.cpp, for the titles).
- `ZoneVisibility` (src/game/ZoneVisibility.cpp) shows and hides course
  joints by the floor zone the camera is in (none in the Mario and DK cups);
  `clMap` (src/game/CourseEnvironment.cpp) updates and draws the zone
  objects the same way.
- `DistanceSwitch` (src/game/mapobject/DistanceSwitch.cpp): on the Mario
  highway's long round only, the jungle and the sea house switch between a
  low- and a high-detail model by camera distance.

## Moving scenery

None of these touch the karts. Files in src/game/objview/ and
src/game/mapobject/mapobject.cpp:

| Cup | Scenery |
| --- | --- |
| Mario | two airships flying closed paths (`clMRAirShip`); the lighthouse beam, night variant only, once every 1000 frames (`clMRLightHouse`); three Cheep Cheeps leaping on the long round, 90 frames in the air and 60 under water (`clMRPukupuku`); the sea surface (`clSea`) and ripples (`clRipple`); the fruit ship (mapobject.cpp) |
| DK | water: puddles, the jungle waterfall and ripples (`clWater`) |
| Wario | cherry blossom petals from seven emitters (`clWCBlossom`); snow inside two zones (`clWCSnow`); snow spirits, two on the short and four on the long course (`clWCYukinko`) |
| Pac-Man | turning fruits (`clPCFruit`); swaying grass (`clPCGrass`) |
| Rainbow | bubbles rising from vents, the nearest one with its sound (`clRBBubble`); circling satellites (`clRBSatellite`); shooting stars every 30 to 60 frames (`clRBShootingStar`) |

Placed and path-following models of every course come from `mapobject.cpp`'s
tables (by cup, course and round).
