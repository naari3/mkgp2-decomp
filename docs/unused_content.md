# Unused content

What the game carries but does not use: files on the disc the program never
names, data in the program nothing reads, and screens only the developer
menus open. Collected on 2026-12-30 from the code, the disc and the PC
port's coverage run. "Not used" always means "in the shipped program as
built here"; the main.dol on the disc is the same file (docs/formats/).

## Files on the disc

`python3 -I tools/unused_disc_files.py ISO [--all]` lists them: 658 of the
8618 files (about 55 MB) are named nowhere in the program (the table groups them by name; `--all`
prints every one). The DVD lookup
ignores case, so a name counts when it appears in any case. No code was
found that builds a disc file name at run time, so a name that is not in the
program is not opened, with two exceptions: boot.id is read by the boot ROM, and the debug
model viewer (clMiyazaki, under the developer scene list) lists every .dat
on the disc and can show any of them.

| group | files | what |
| --- | --- | --- |
| tpl2_*.tpl | 317 | sprite sheets for screens (title logos, attract, menus) |
| eff_*.dat, ef_*.dat | 58 | effect models |
| per character (`<chara>_item_*`, `_jump_l/r`, `wario_fart_*`, `donkey_banana_*`, `yoshi_bero_*`, `robo_mario_*` ...) | about 100 | character poses and item animations |
| `*_mirror*.dat` | 21 | models named mirror for MR, DK, KP, PC, RB and each kart (`cart_<chara>_mirror.dat`) |
| course models | 30 or so | DNA_dino_*, DNA_trex_a, DNA_airship_al, DNA_lake_a, DKA_kino_*, DKA_ybird, YIA_all/booB/cakeB/train_l/world_l, KPC_kame_blk, KPC_karon, RBA_anim_a, RB_road_ground, test_course_bm/ground/obj |
| mini_*.tpl, course_map_*.tpl, sprite_*.tpl | 35 | item icons, course maps, selection frames |
| select_bg_*.dat, AT_demo.dat, AT_demo_cut05/15.dat, challenge_demo_MH.dat | 9 | backgrounds and attract cuts |
| path and course data | 13 | dm_stadium_*_line.bin (a course "dm_stadium" the game does not have), grd_test.bin, mr_highway_demo_a.bin, dk_jungle_challenge.bin, yi_land_challenge.bin, playlog1.bin to playlog6.bin (older attract inputs, 3600 frames each) |
| sound | 6 | mario_scL.dsp / mario_scR.dsp (a stereo track), selist00.spd / .spt / .h (a MusyX sample list with its SE id header) |
| other | about 50 | camtest00-02.jpg, fire.* and sample030224.* (.ptl, .txg, .ref particle data), YIA_all.dat.svn-base, sp_coin_mileage.bin, sp_coin_mileage_bar.bin, preview.tpl, TevTest.tpl, EnmyFace.tpl, ezmenu.tpl, mnTitle.tpl, notice.tpl, result.tpl, and single effect and scenery models (bubble, drift, hamon, onpu, magic_cloud, under_water, tire_set, scene.dat ...) |

Files the program names but that hold nothing usable (docs/formats/):
CAM01.dsp to CAM08.dsp are all zero bytes; rb_light_Z.dat (not named) has a
broken header; the `_Auto.bin` files are loaded and freed unread, and the DN
and YI ones are copies of the RB ones.

Named but missing: `dn_stadium__long.bin` (below, "Debug-only course
settings").

## Data in the program that nothing reads

| what | where | note |
| --- | --- | --- |
| `taFirstRecords[16]`, rows 8..15 of `taNormalRecords` | clGameTimeAttack.cpp | older ghost tables (docs/formats/recordings.md) |
| `g_collisionFileNames` | CollisionFile.cpp | only counted; collision comes from the course table |
| `CourseData::name`, `CourseDir::coins` | clGame.cpp | coins come from `g_courseCoinTables` |
| `CupRoundParamTable` | CupRoundTable.cpp | read only by the debug race setup (clEzTop) and the debug next-race screen; GP rounds use `g_cupCourseEntries` (clFlow.cpp), which differs for YI, DN and RB |
| `g_mgCoinMR` | clCGame.cpp | MR counts coins by gate (docs/behavior/challenges.md) |
| `MiniGame_GetTargetDistance` | clCGameDN.cpp | always 0 |
| `sUnreadCameraScales`, camera shake | playcamera.cpp | the shake is never started (docs/behavior/camera.md) |
| OVERTAKE voice lines | voice tables | never played (original_bugs.md, `PathManager::UpdateAll`) |
| the second `ITEM_KINOKO_HAMMER` row | `sItemRemapTable`, car.cpp | the first match wins (docs/behavior/item_hits.md) |
| rows 8..15 of `g_kartParamCcVariantTable` | GetKartParamBlock.cpp | not set |
| fields named `unused*` / `unk*` | `KartParamSet`, `KartTuningEntry`, `CupRoundParams::unused6`, `CourseSelectEntry` sprite ids | read nowhere |
| `PcbSyncSnapshot::unwritten[4]` | PcbLinkSlot.h | read, never written: always 0 |
| sprite animation header floats | .bin files | the first five (8, frame rate, 1, 640, 480) |
| `g_demoFlowUnreadFlag` | main.cpp | only cleared |

## Code nothing calls, and screens only the developer menus open

The PC port's coverage run of 12-29 (sanitizer build, every mode, test mode,
attract, versus, card faults, all items; full list with reasons in
docs/reports/coverage_unreached_2026-12-29.txt, in Japanese) reached 5966 of
7371 functions. Of the 1405 it did not reach, 209 have no caller anywhere in
the program (by instruction and table addresses); without the libraries and
board code, 95 remain, among them:

- clEzMenu (19 functions of its title and menu), Draw2D's text variants (18),
  13 kart effect ticks in DrawEffectKartFx.cpp (mud, drift blur, fire ...),
  further effect callbacks (Dossun press, Koopa fire, water ring and tip,
  toon smoke), the ItemUseStats counters, the green shell render hooks,
  `CreateFaceNamida`, `SpriteListHolder_*`, `SB_Zoom`, `SB_YawFlipped`,
  `ISESlot::Launch`, `KartAudioChannel_DebugPrint`, `BackupBuffer_Unused`,
  `ClStream_FillCallback`, PrintState's card waits, test-mode pages 24 and
  25 (`CardRW_Renew_Page`, `CardCreate_Page`, not in the menu).

Screens (scenes) only the developer scene list or its menus open
(`g_sceneDefs`, src/game/main.cpp; no scene change in the game names them):

- Title, ModeSelect, Game (clEzTop, the debug race setup), Cab
  (volume calibration), Miyoshi and Miyoshi->main, Yamana, Hidaka (the
  clHidaka_test00..13 scenes in DbgMenu.cpp), Yokome (with the item viewer),
  Miyazaki (the debug console and model viewer), miyazaki>cdemo, Sprite
  Viewer, Flash Viewer, Live Test, Ending (plays ending 0 with Mario; the
  game shows its endings from the result screen).
- From the Miyazaki console only: clCSSceneCardBrowse, clCSSceneCourceAdj,
  clCSSceneNextRace (shows the next round from `CupRoundParamTable`; for YI
  and DN it shows MR's course pictures, and none for variant 3),
  clCSScenePlayDemo (the attract uses `clCSPartsPlayDemo` instead) and
  clCSSceneTest.

## Debug-only course settings

The course table has a variant 3 for every course, and some point at files
the shipped game never opens through play:

- `dn_stadium__long.bin` (DN, long, variant 3) is not on the disc. Only the
  debug race setup (clEzTop, round 8 of the DN cup, from
  `CupRoundParamTable`) and the debug menu's free variant choice (DbgMenu)
  select DN long with variant 3; GP, URA, versus and time attack use
  variant 0 for DN (`g_cupCourseEntries`, `g_courseSelectEntries`).
  On the console the race would then read a null collision grid
  (docs/notes/original_bugs.md has the row); the PC port refuses to start
  that race and goes back to the menu.
