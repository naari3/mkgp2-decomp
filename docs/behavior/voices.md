# Character voices and the announcer

When the drivers speak and when the race announcer (実況) makes a call.
Read from the code; names are those in the source on 2026-12-30.

## Character voices

Each kart's `KartAudioChannel::PlayVoice` (src/game/KartAudioChannel.cpp)
plays a line of its character (`CharaVoice`,
include/game/types/KartAudioChannel.h), placed in 3D:

| Line | When (code) |
| --- | --- |
| `HOP` | the hop input (brake added while the accelerator is held; kart_driving.md), before the hop (`clCarObject::MainUpdate`) |
| `DRIFT_SHIELD` | a drift starts holding the shield (`PerFrameStep`) |
| `ROCKET_START` | a rocket start (`ApplyInput`) |
| `BOOST` | a boost (`clCarObject::ApplyBoost`: the dash mushrooms; not during body damage) |
| `BUMP` | a wall bump (once `wallHitCooldown` has run out: 30 frames after the kart last touched a wall) or the first kart contact of a frame (not limited by `kartHitCooldown`, which limits only the coin loss); not under the heavy mushroom or invincibility (kart_driving.md) |
| `WARP` | entering a dash zone, the player only (`ProcessWarp`) |
| `ITEM` | an item comes from a box or is granted (`GrantItem`, `PlayItemDecidedVoice`; the computer karts too) |
| `HIT_RIVAL` | its item hit another kart (`clCarObject::PlayHitSE`) |
| `TROUBLE`, `SLIP`, `SHELL_HIT`, `BLOWN_UP`, `CRUSHED`, `ITEM_HIT` | hit by an item, by kind (`KartAudioChannel::PlayItemHitVoice`): traps and odd items, bananas, green and gold shells, black shell / tornado / bomb blast, the tub and the thwomp, anything else; the high beam has none |
| `WIN` | first at the goal, or a new best lap (`clCarObject::PlayGoalVoice`, `PlayBestLapVoice` in car.cpp, called from PathManager.cpp) |
| `BLOWN_UP` / `GOAL_MAMETCH` | at the goal when not first (Mametchi has a line of its own) |
| `OVERTAKE_1/2` | meant for a gained place, but never plays (docs/notes/original_bugs.md, `PathManager::UpdateAll`) |

*Measured: voices*: items sent at the player's kart in a GP race played
`SLIP` (banana), `SHELL_HIT` (green shell), `BLOWN_UP` (bomb blast, tornado),
`CRUSHED` (washtub), `ITEM_HIT` (hammer), `TROUBLE` (thumbtack), `BOOST`
(dash mushroom) and nothing for the high beam; a wall bump played `BUMP`
and a hop `HOP`, from the functions named above; no kart played
`OVERTAKE_1/2` in a whole race.

The challenge games play a win or lose voice per character at the end
(`g_miniGameResultSounds`, clCGame.cpp; challenges.md).

## The announcer

`RaceVoice` (src/game/voice/RaceVoice.cpp) runs in GP races and versus
races (`RaceVoice_Update` from clGameSingle and clGameBattle); time attack and
the challenges have none.

- Volume: 0 when the card's LIVE setting is off, else full
  (`g_voiceStreamVolume`, `VoiceSystem_Init`), times the test mode's sound
  option × 2 (test_mode_settings.md).
- Lines wait in a queue (`VoiceQueue_Push`): a smaller priority number wins;
  a new line is refused when the queue is full or loses to the last one
  queued. Once the goal fanfare starts the queue is muted for everything but
  the goal line.
- On a linked versus guest the announcer does not decide anything; it plays
  the clip the host sends (`RaceVoice_PlaySyncRecvVoice`, SyncSlot
  `voiceId`; link_versus.md).

The calls, in race order:

| Call | When | Function |
| --- | --- | --- |
| race start | before the start, not on a versus guest: Z001, the course's name, a course line | `VoiceIntro_PushRaceStart`, `RaceVoice_PushGpCourseIntro`, `RaceVoice_PushVsCourseIntro` |
| the start | one second after the start, by each kart's start boost (level 4 = the best start) | `RaceVoice_TickOpeningCall` |
| first crossing | a kart first crosses the line after the start (GP: the player; versus: every kart) | `RaceVoice_TickFirstLapCall` |
| mid-race | twice, at set laps and course points, only while less than 3 s of speech waits | `RaceVoice_TickMidRaceCall` |
| item use | the followed kart drops an item with a kart close behind, or throws one with a kart ahead; then how it turned out (hit, blocked, taken, hit a wall) and the rank change | `RaceVoice_OnItemUse`, `RaceVoice_TickItemAttackCall`, `TickItemUseCall`, `TickHitCall`, `TickTrapHitCall` |
| super star | for 10 s after a super star the announcer follows that kart | `VoiceEvent_PushRace` |
| dimension bomb | the countdown of a bomb stuck to a kart (Z105 at 280–300 frames left, Z106 at 180, the blast) | `RaceVoice_TickCountdownCall` |
| reactions | blocked items; rivals close to the top player (at most every 3 s); then lower-priority remarks | `RaceVoice_TickReactionCalls` |
| final lap | when the leader starts the final lap; who leads and by how much | `RaceVoice_TickFinalLapCall`, `RaceVoice_TickLeaderCall` |
| final stretch | from the leader passing the goal call line (`RaceVoice_CheckGoalTrigger`) until the player finishes, while nothing plays | `RaceVoice_TickFinalStretchCall` |
| goal | half a second after the player's goal, by its place and the gap | `RaceVoice_TickGoalFanfare` |

Coins taken less than 0.8 s apart are counted as a streak for the coin
remarks (`VoiceSystem_CountCoinStreak`).

## Race sound

`RaceSound` (src/game/RaceSound.cpp) plays the cup's music, the engine and
skid sound of the nearest other kart, the loops of the speaker, power-up and
conga items (the music ducks under them), and the reverse-driving warning
from Lakitu. It mutes all sound effects at the goal.
