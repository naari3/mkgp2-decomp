# Computer karts (AI)

How the computer karts drive, pace themselves and use items. Everything here
was read from the code; each point names where to look. Ids and names are
the ones in the source on 2026-12-30.

## Who runs them

- `clEnemyThinkManager` (src/game/clEnemyThinkBox.cpp) owns one
  `clEnemyThink` per computer kart (`g_enemyThinks[8]`) and one "think box"
  that decides the speeds and items:
  - `clEnemyThinkBoxGrandPrix`: solo GP and the other one-cabinet modes;
  - `clEnemyThinkBoxVSsvr`: the hosting cabinet of a linked race;
  - `clEnemyThinkBoxVScli`: the other linked cabinets. They do not think:
    they copy the host's karts (see link_versus.md).
- Per kart and frame: `clEnemyThinkBox*::UpdateKart` → `CalcTargetSpeed`
  (a speed range min..max) → `clEnemyThink::Update` (src/game/clEnemyThink.cpp)
  → `clEnemyRunInterface::UpdateMovement` (src/game/clEnemyRunInterface.cpp),
  which drives along the path, applies knock-back, resolves walls and karts,
  stands the kart on the ground and moves its speed toward the range.
- `AIPairRecord` (include/game/types/AIPairRecord.h, `g_aiPairRecords[8]`)
  is the think box's per-kart scratch: waypoint, distance to the player kart,
  nearest kart, pace state, group bonus.
- All tuning tables are in src/game/clEnemyParam.cpp (`GetEnemyParam()`),
  `clEnemyParam4Player` (the player-state rules) and
  src/game/EnemyItemTable.cpp (what a hit does).

## Racing line by lap

`PathFollower::Update` (src/game/PathFollower.cpp, GP only) picks the course
path a kart follows. A course rule (`PathRule_GetKind`) can force a path
while its condition holds: `RULE_BEHIND_PLAYER`, `RULE_AHEAD_OF_PLAYER`,
`RULE_FIRST_LAP`, `RULE_SECOND_LAP`, `RULE_FINAL_LAP`
(include/game/types/PathFollower.h). The lap rules go by laps done,
`g_totalLaps - KartDriver::lapsLeft` (`lapsLeft` counts down and is 1 on the
final lap). Otherwise the path is the one for the kart's rank. A path that
the rival avoidance asked for (`RequestPath`) is taken first; after a switch
the follower waits `g_pathFollowerCooldown` frames.

## Speed range (GP)

`clEnemyThinkBoxGrandPrix::CalcTargetSpeed` adds, to the cup and round's
base range (`GetBaseSpeedMin/Max`; the kart's own scale during the start
phase, `g_aiStartPhaseFrames`):

- near-player bonus (`NearPlayerBonus`): the kart nearest the last player
  kart gets the tuning's "ahead" or "behind" bonus while its timer runs;
- pacing (`CatchUpBonus`, `HoldBackBonus`, `AIPairRecord::paceState`):
  the kart looks up the ranks ahead of it, skipping human karts, for the
  nearest computer kart. If only human karts are ahead up to first place it
  catches up. Otherwise, while it is free and the kart ahead has had no item
  effect flag, it holds back when closer than `followDistance` (a tenth of
  the course's path points) and catches up when further. Catching up gives
  +4.2 per waypoint past `followDistance` (written 2.4 × 1.75) for 240
  frames, holding back -2.4 per waypoint for 120 frames; the bonus is added
  only on the frame the pace state starts. The pace timer counts only while
  the kart is not first (rank 0 keeps it where it is), so a kart that leads
  stays in its state: catch-ups of 252 to 320 frames were seen, and a kart
  leading from the start stayed in its state 2586 frames, its timer at 1
  *(measured: cpu)*;
- lap bonus (`AI_CalcLapSpeedBonus`, clEnemyParam.cpp): by laps done,
  waypoint range and rank, from the course's table or the fallbacks;
- player-state bonus (`CalcItemSpeedBonus`): + boost bonus while the last
  player kart leads 2nd by `GetLeadGap` (`useBoost`), - brake penalty while it
  is 6th and `GetTrailGap` behind 5th (`useBrake`), and a slowdown for a while
  after the player bonks (`bonkTimer`) or is struck by an item (`hitTimer`);
- rank bonus (`AI_CalcDistanceSpeedBonus`): by the player's rank and the
  kart's own rank (no distance is measured, despite the name);
- group bonus (`clEnemyThinkBoxGrandPrix::Update`, `GroupBonusRule_*`): when
  more than the rule's `minCount` karts are within its radius of the player,
  the ones that just came in get `groupBonus` (`AIPairRecord::inGroupRange`).

The linked host (`clEnemyThinkBoxVSsvr::CalcTargetSpeed`) uses only the
rank, lap and group bonuses.

The human karts in a versus race get a catch-up of their own
(`KartMovement_UpdateCatchUp`, src/game/car_CatchUp.inc, from
`clCarObject::UpdateCoinBonus`): while `KartDriver::gapToLeader` > 0 (path
nodes behind the leading human) it raises boostSpeed/Accel/Grip, turns off the wall slowdown
(`wallDamping` 1.0) and adds
0.625 to the kart's speed bonus at a gap of 1, growing to 1.25 at a gap of 3
(`sCatchUpSteps`, car.cpp); the first step holds 120 frames after the kart
has caught up (`clCarObject::catchUpFrames`); after that the kart gets
-0.05 (kart_driving.md; *measured: versus*).

## Items

- Getting one: an item box hit (`HasItemBoxHit`) draws from the kart's list
  (`clEnemyParam::GetItemList`, `ReplayRandCursor_Advance`). The linked host
  draws every kart from kart 0's list. The draw does not depend on the
  kart's rank: one cursor shared by all the computer karts moves one step a
  draw, and the kart gets `list[cursor % 3]` *(measured: cpuitems: 74 draws
  in a GP race, all five karts on list 1 = items 93, 57, 148)*.
- Using it (`clEnemyThinkBoxInterface::UpdateItemUseLogic`, GP;
  `DecideAndUseItem`, linked host):
  - nothing while `AI_IsItemUseAllowed` says no (a rule by lap and waypoint
    range) or while `clEnemyThink::holdTimer` runs;
  - used when the item timer (`itemTimer`) runs out, at any target;
  - or when the target (GP: the last player kart; host: the nearest kart) is
    in the item's reach (`AI_CheckTargetInRange`: range, and angle ahead or
    behind) and the rank's chance roll succeeds (`AI_RollItemUseProbability`);
    a failed roll holds the item 120 frames;
  - hammers, power-ups, food and kart gear are used on the kart itself.
- Keeping it: when the last player kart is struck by an item, the kart holds
  its item at least `AI_GetHitCooldown` frames (`holdTimer`).
- A dash mushroom used by a computer kart (`EFFECT_DASH` in
  `clEnemyThink::UpdateItemEffects`, `clEnemyRunInterface::SetItemBoost`)
  does not change its speed: from the next frame `UpdateMovement` scales
  each frame's movement by 1 + 0.0125 × `boostTimer`, the timer running down
  from 120, so about 2.5 times at first and back to normal after two
  seconds *(measured: cpuboost: the step was 2.4 times speed / 60³ in the
  first boosted frame, about 1.5 at the half and back to 1 at the end)*.
  (`clEnemyRunInterface::speed` is in units an hour: `TravelForward` moves
  speed / 60³ a frame, about 8 units at racing pace.)

## Being hit, jumps and slowdowns

- `clEnemyThink::ApplyIncomingItem` looks the item up in
  `g_enemyItemTable` (src/game/EnemyItemTable.cpp): posture, duration,
  cooldown, speed factor, reaction, drive type, push-back, effect.
- The posture (`HitPostureMgr`, src/game/clEnemyHitPosture.cpp:
  `clEnemyHitNormal` .. `clEnemyHitJump`) and `DriveBehavior` scale the
  speed range: `clEnemyThink::Update` multiplies min/max by the drive's
  `GetSpeedFactor` (the table's driveParam) and the posture's scale; below 1
  the speed is set at once (`SetSpeedImmediate`), else eased
  (`AccelInterpolate`, the tuning's accelRate). `AccelInterpolate` moves the
  range's min and max by 10 × 1000 × accelRate a frame, and
  `clEnemyRunInterface::UpdateMovement` moves them by the same step again in
  the same frame, so a range far from its target moves twice that step a
  frame *(measured: cpu)*.
- Drive types (`EnemyDriveType`, include/game/EnemyItemTable.h): weaves and
  veers bias the yaw; `DRIVE_ITEM_LOCK` locks the item; `DRIVE_SHRINK` /
  `DRIVE_SQUASH` scale the model; `DRIVE_JUMP` (ITEM_USA_MIMI) makes the kart
  hop (`clEnemyRunInterface::StartJump`: upward speed 2.5 and the jump
  animation, only in the normal posture and on the ground);
  `DRIVE_NO_JUMP` (ITEM_JUMP_FUUIN_MISILE) forbids it.
