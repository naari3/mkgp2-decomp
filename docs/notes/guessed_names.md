# Names that are ours

Names the game does not have a string, file or table for were marked as
guesses in the code. On 2027-01-01 they were compared with the running game:
the PC port (mkgp2-pc) without graphics under gdb,
`port/tools/name_check.py` there. This page has include/ and src/game from
0x801D0000 up. "Seen" means the value was set by that function at that
moment; all runs were on Linux.

## Confirmed

Sync targets (`g_syncTarget`, the enums in `include/game/GameIds.h`), from a
run through the attract pages and the test button, a solo grand prix to the
game over, and a race of two linked copies:

| Value | Name | Seen |
| --- | --- | --- |
| 0x36, 0x37 | `SYNC_BOOT_PCB_CHECK`, `SYNC_BOOT_NOTICE` | at start-up (BootPCBCheck_Init, BootDispatcher) |
| 0x35 | `SYNC_SERVICE_MENU` | on the test button (ServiceButton_Handler, OpenFullServiceMenu) |
| 3, 4 | `SYNC_MOVIE_START`, `SYNC_ATTRACT` | at the movie's second cut; on each page |
| 5 | `SYNC_NAMCAM_END` | at the end of the NamCam page (Namcam_Step) |
| 0x2A, 0x2B | `SYNC_RACE_ENTER`, `SYNC_RACE_WAIT` | when the race scene is made; once loaded, linked race only |
| 0x2C | `SYNC_RACE_RUN` | before the countdown (`g_raceStarted` still 0), not at the start signal |
| 0x2D | `SYNC_RACE_EXIT` | with `g_raceEnded` 1 |
| 0x2F | `SYNC_COIN_MILAGE` | in the coin mileage scene, linked |
| 0x31 | `FLOW_ENTRY_BT` | on the continue screen of a linked game |
| 0x34 | `SYNC_PLAY_END` | at the game over (solo), and when a continue is declined (linked) |

Item categories (`ItemCategory`): every item handed out was followed for its
whole life, every 5 frames, along the driver's heading. Of the launches that
could be followed:

| Category | Stayed at the kart | Went ahead | Was left behind |
| --- | --- | --- | --- |
| HAMMER | 16 | 1 | 3 |
| POWERUP, FOOD, KART_GEAR, DASH | 28 | 3 | 2 |
| THROW | 4 | 92 | 1 |
| DROP | 4 | 0 | 32 |
| PIE | 0 | 0 | 5 |
| CANNON | 0 | 0 | 4 |
| BURST | 1 | 1 | 0 |

The cannon itself is let go and falls behind; its shots go ahead. BURST has two
items that share nothing but the row. `ItemUseStats` counts the same groups:
hammer, used on oneself, thrown (THROW, PIE), dropped (DROP, CANNON).

Hit forms (`ITEM_*_HIT`): the object that hits, made when the item is let
loose or bursts, not something left after a hit.

| Form | Made by |
| --- | --- |
| the three `*_HOU_2` ones, `KILLER_2` | KartDriver::UpdateEquipped: the cannon's shots |
| `PUMP` | FireShot |
| `UNIBO` | Item_Tick_Unibo |
| `ENRAKU`, `KINOKO_NO_KONA` | LeaveMovingHit: the cloud of the burst swarm |
| `BIKUURI_BALL` | BikuuriBall_Burst |
| `ITEM_BOMB_EXPLOSION` | BombItem_Explode, and GreenShell_Shatter for the black shell |
| `ITEM_SMALL_EXPLOSION` | Killer2Shot_Shatter and others |
| `ITEM_BANANA_TRAIN_CAR` | Item_Tick_BananaTrain, three per train |

Pictures: `RES_CARD_ITEM_CLASS_0` (0x503 to 0x506) really is empty, one grey
with alpha 0. `tab_credit.bin` uses 0x1D62 to 0x1D66 only, so CreditHud loads
`RES_CREDIT_LABEL` and never draws it.

## Wrong, now fixed

- The coin counter's "mark while the coin acceptor does not answer" is the
  picture "FREE PLAY", and its "separator" the picture "CREDIT(S)  /".
  `AmCoin_GetCreditString` returns null in free play and nowhere else, so
  `CreditMgr_AcceptorIsAbsent` is now `CreditMgr_IsFreePlay` and
  `CreditMgr_PollAcceptor` is `CreditMgr_IsPaidPlay`.
- `RaceContextSlot::targetDist` is read: it picks the nearest target.
- `PcbStateByte::flag5` carries `g_battleLoadDone`: now `loadDone`.

All 8,872 members of the game's own types were listed with their readers and
writers. The comments that say "never read", "nothing sets it" or "always 0"
agree with that list, except `targetDist`.

## Cannot be confirmed by running the game

- **No value to watch.** `ItemObject::released` was 0 in all 111,188 samples.
  `ITEMCAT_UNUSED` and sync target 0x2E are never set. Four members of the
  cabinets' message (`PcbLinkSlot.h`) are sent, always 0 and never read.
- **Nothing reads the data.** `g_testCourseObjects` (CourseEnvironment.cpp),
  `g_courseTablesZero` (CourseTables.cpp): the values are known, their
  meaning is not.
- **The function left no code.** Names of functions the compiler expanded
  everywhere or the linker dropped: Sci2Card, Sci2Port, PrintState, ISESlot,
  the one in KartAudioChannel.cpp, clDrawManager.cpp, clFlowNamcam.cpp,
  Draw2D.cpp, and the children of clFaceEffect (FaceEffect.cpp).
- **File names.** PrintState.cpp, Sci2CardRW.cpp, TransparentDraw.cpp,
  SceneDrawList.cpp: the game keeps no source file names there.
- **The author's intent.** "Probably meant" in clEnemyHitPosture.cpp,
  clFlowRoulette.cpp and dnBress.cpp: what the code does is certain, what it
  was meant to do is not.
- **Not reached here.** `SYNC_NEXT_RACE` (a coin on the continue screen of a
  linked game) and `SYNC_TO_CARD` (a card in the reader there) come from the
  code alone. It could be tried; it was not.
