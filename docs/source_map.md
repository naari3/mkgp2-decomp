# Finding your way around the game's source

A short map of `src/game` for someone reading it for the first time: which
files run when, from power-on to the result screen, and where the items,
the computer drivers, the card and the cabinet link live. Every file named
here begins with a comment that says what it holds; read that first.
Names of functions and variables are the ones in the code today (renames
are listed in `docs/notes/function_renames.md`).

## From power-on to the game loop

| Step | File | What happens |
|---|---|---|
| Boot | `BootDispatcher.cpp` | `BootDispatcher` reads the settings, checks the boards and asks whether the service (test) mode was requested. |
| Main | `main.cpp` | `main()` builds the scene dispatcher from `g_sceneDefs` (the scene table: constructor, debug name, flags) and starts at scene 3, `kart2` (12, the test mode, when the boot asked for it). |
| Scene loop | `FlowDispatcher.cpp` | `FlowDispatcher::MainLoop`: runs the current scene's `Update` and `Draw` each frame; the number `Update` returns is the next scene (an index into `g_sceneDefs`), -2 means stay. |
| Frame base | `clJobRunner.cpp` | `clJobRunner`, the base class of every scene and of most per-frame objects. |

## The game flow (`kart2`, scene 3)

`clFlow.cpp` is the attract, title and selection flow. `clFlow::Update`
creates one step class at a time; the value a step returns names the next
one (`enum FlowStep` in `include/game/GameIds.h`):

| Step | File | Screen |
|---|---|---|
| `FLOW_TITLE` | `clFlowTitle.cpp` | The title and the attract loop (`clAttract.cpp`, `clCSSceneAttract.cpp`: title, ranking, logos, demo races) until a start press with the coins in. |
| `FLOW_FIGURE`, `FLOW_ENTRY` (and `_BT` for a linked game) | `clFlowFigure.cpp`, `clFlowEntry.cpp`, `clFlowFigureBT.cpp`, `clFlowEntryBT.cpp` | Solo play or the versus entry: the linked cabinets gather during the entry countdown. |
| `FLOW_CARD` | `clFlowCard.cpp`, `FlowCardCheck.cpp` | The card: read, create or skip. |
| `FLOW_CLASS`, `FLOW_CHARA`, `FLOW_KART` | `clFlowClass.cpp`, `clFlowChara.cpp`, `clFlowKart.cpp` | Engine class, driver and kart. |
| `FLOW_NAMCAM` | `clFlowNamcam.cpp`, `NamCam.cpp` | The cabinet camera photo. |
| `FLOW_CUP`, `FLOW_ROUND`, `FLOW_COURSE(_BT)` | `clFlowCup.cpp`, `clFlowRound.cpp`, `flow_course.cpp` | Cup, round and course. |
| `FLOW_ROULETTE`, `FLOW_ITEM` | `clFlowRoulette.cpp`, `clFlowItem.cpp` | The item roulette (three reels) and the item choice for the race. |
| `FLOW_GP_PLEASE`, `FLOW_TA_PLEASE`, `FLOW_BT_PLEASE` | `clFlowGpPlease.cpp`, `clFlowTaPlease.cpp`, `clFlowBtPlease.cpp` | The "get ready" screen before the race. |
| `FLOW_FINISHED` | `clFlow.cpp` | The flow returns 4: the race scene. |

The linked cabinets wait for each other at each step: a step hands its
own number to `SetSyncTarget` (`clGame.cpp`).

## The race (`GameMain`, scene 4)

- `clGameMain.cpp`: `GameMode_DispatchSceneInit` starts a challenge
  mini-game for cups 9 to 16 (`ChallengeDemo_Create.cpp`, then
  `clCGame.cpp` and `clCGameMR.cpp` .. `clCGameYI.cpp`, one per cup) and
  otherwise creates `clGameMain`, which holds the race scene for the
  game mode (`g_gameMode`):
  - `clGameSingle.cpp`: a Grand Prix race (`GAMEMODE_GP`);
  - `clGameTimeAttack.cpp`: a time attack (`GAMEMODE_TA`);
  - `clGameBattle.cpp`: a linked versus race (`GAMEMODE_VS`; the game
    calls it a battle).
- `clGame.cpp`: what every race shares: the race context, the scene
  state and sync targets, the card-name filter.
- One kart is a `clCarObject` (`car.cpp` and its `car_*.inc` parts): input,
  item effects, warp zones, collisions with other karts. Its parts:
  `kartmove/KartMovement.cpp` (speed, steering, ground and walls),
  `KartItem.cpp` (`KartDriver`: the models, the driver's animation and the
  held item), `KartVisual.cpp`, `KartAudioChannel.cpp`, `KartBoost.cpp`,
  `KartTireFX.cpp`, `playcamera.cpp` (the camera behind the kart).
- The course: `CourseEnvironment.cpp` (model, collision, lights, zone
  objects), `Terrain.cpp`, `CollisionFile.cpp`, `mapobject/`,
  `mapeffect/`, `PathManager.cpp` and `PathFollower.cpp` (the course path
  that ranks the karts and guides the computer drivers),
  `WarpDashMgr.cpp`.
- The race screen: `HudManager.cpp` and the `cl*Disp.cpp` parts (lap,
  rank, time, coins, map), `LakituStart.cpp` (the start), `CoinSystem.cpp`.
- Sound: `clsound/ClSound.cpp` (music and effects), `voice/RaceVoice.cpp`
  (the announcer), `RaceSound.cpp`, `SoundMgr_SE.cpp`.

## After the race (`result`, scene 13)

`clResult.cpp` runs the result scene and returns 3 (back to the flow) or 4
(the cup's challenge game follows). The result screens:
`clResultType00.cpp` .. `clResultType02.cpp`, `clCSResultGP.cpp`,
`clCSResultTA.cpp`, `clCSResultChallenge.cpp`, the next-race and continue
screens (`clCSSceneNextRace*.cpp`, `clRsContinue.cpp`, `RsContinue00.cpp`,
`RsContinueTaskBT.cpp`), the accolades (`clCSSceneAccolade*.cpp`),
`csSceneCoinMilage.cpp`, the ending and the title award
(`resultscene/`). `RankLog.cpp` (`clRankLog`) counts what happened in the
race to pick the player's title.

## Items

- `ItemSelect.cpp`: a kart's item roulette; `ItemSelectAllowed.cpp`: which
  items a cup and round allow.
- `ItemObjectManager.cpp`: the pool of item objects; `ItemClassTable.cpp`:
  the tick function and data of each item kind (`enum ItemId` in
  `GameIds.h`).
- `Item.cpp`: what all items share (homing, hitting a kart, holding the
  item in the hand, bouncing, the registry of items lying on the course).
- One file per item: `Item_*.cpp`, `ItemObject_*.cpp`, `*Item.cpp`
  (`BananaTriple.cpp`, `PieItem.cpp`, ...).
- What an item does to a kart: `car_ItemEffectTable.inc`,
  `ItemEffectBus.cpp` (the kart's effect flags `ITEMFX_*`),
  `clHitReaction.cpp`.
- Effects drawn for items and karts: `DrawEffect*.cpp`.

## Computer drivers

`clEnemyThinkBox.cpp` (`AISystem`, the computer drivers of a race),
`clEnemyThink.cpp` (one computer kart), `clEnemyRunInterface.cpp`
(steering along the path), `clEnemyParam.cpp` (the speed and item tables
per cup), `clEnemyHitPosture.cpp`, `clEnemyItemDegu.cpp`,
`AIItemSlot.cpp`, `EnemyItemTable.cpp`.

## The card

The magnetic card holds the player record (`PlayerData`).
`Sci2Card.cpp` and `Sci2CardRW.cpp` drive the reader and writer (it is on
the baseboard's serial channel 1, `src/triforce/amuart.c`), `card2.cpp`
packs and unpacks the record (with `src/util/bitpack.c`) and reads cards of
the older game (`PlayerData::FromLegacyCard`),
`CardSaveData_Parser.cpp` checks a card, `CardReward.cpp` picks what a
card earns, `CardSession.cpp` and `clFlowCard.cpp` run it in the flow, and
the card menu is `clMnCardT0.cpp` .. `clMnCardT02.cpp`, `MnCardRenew.cpp`,
`MnCardSys.cpp`. `Backup.cpp` holds the cabinet's own records.

## The cabinet link and the boards

- Linked cabinets: `PCBCheck.cpp` (the messages between cabinets),
  `PcbConn.cpp` (one TCP connection), `PcbListener.cpp`, `TCPConn.cpp`
  (buffers and timer); the sockets below them are in `src/triforce/`
  (`amsock.c`, `acsocket.c`, `amnet.c`; `amsrv.c` answers the media
  board's own requests).
- Input: `InputMgr.cpp`, `JvsInput.cpp` (the JVS I/O board),
  `clInputJAMMA.cpp`, `src/triforce/amjvs.c`, `jvsio.c`.
- The steering wheel's force feedback: `StrPcbDevice.cpp` (serial
  channel 0 of the baseboard, `src/triforce/amuart.c`).
- Coins and credits: `CreditMgr.cpp`, `src/triforce/amcoin.c`; the test
  mode: `clTestMode.cpp`.

## Outside `src/game`

`src/sysdolphin` is the HAL library the game is built on (models,
animation, `HSD_*`), `src/dolphin` the console SDK, `src/musyx` the sound
library, `src/triforce` the arcade board's libraries (JVS I/O and the
baseboard: `jvsio.c`, `amjvs.c`, `amuart.c`; the media board and its
network: `amnet.c`, `amsrv.c`, `amsock.c`, `acsocket.c`; coins: `amcoin.c`;
the backup memory: `ambackup.c`; start-up: `amsys.c`, `amboot.c`), `src/util`
the card's bit packer, `src/zlib` and `src/thp` zlib and the movie player,
`src/MSL_C`, `src/Runtime.PPCEABI.H` and `src/init` the C and C++ runtime,
`src/TRK_MINNOW_DOLPHIN` and `src/odemuexi2` the debugger stub. `src/sound`
holds one game function, `ClRomTable_ClearPaths`, which has nothing to do
with sound (its file name is a leftover).
