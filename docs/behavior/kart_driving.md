# Driving a kart

How a kart moves: acceleration, hops and drifts, walls, other karts and the
coins. Read from the code; names are those in the source on 2026-12-30.
The kart is `clCarObject` (src/game/car.cpp and the car_*.inc files it
includes); its physics is `KartMovement` (src/game/kartmove/KartMovement.cpp,
include/game/KartMovement.h); the computer karts drive differently
(cpu_karts.md).

## A frame

`clCarObject::MainUpdate` (car.cpp; `FrameUpdate` times it): warps and auto runs, steering, the
item lanes, `UpdateCoinBonus`, the hop input, then `PerFrameStep`, which
runs `KartMovement::PhysicsStep` and what follows from it (landing, drift,
wall bump), and finally the kart-kart collision sweep
(`clCollPlayer::RunCollisionSweep`).

`KartMovement::PhysicsStep(steering, throttle, brake, active)`: counts the
wheels off the ground (all four: airborne), turns the steering (dead zone
0.1) into a yaw turn, pulls the velocity toward the speed curve's speed along
the heading within the grip limit (the kart slides past it; the brake lowers
grip), adds the drift boost, turns the yaw, adds lift and gravity, moves the
kart, then runs `CollisionUpdate` (walls), `UpdateGroundContact`,
`UpdateSuspension` and `OrientFromCorners`.

## Speed

- The target speed comes from the kart's speed curve (`SpeedCurve`,
  src/game/kartmove/SpeedCurve.h; `KartMovement::speedCurve`), chosen by
  class (`KartSpeedClass`: normal, rocket start, dash mushroom, big dash).
  `KartBoost::Apply(level, duration)` switches the class for a time and
  `Tick` puts it back.
- Terrain scales traction and slip (`UpdateGroundContact`): one probe
  under the kart's centre gives the surface's `TerrainFlag` word, stored in
  both `terrainL` and `terrainR` (they are always equal). `spdScale`, which
  scales the velocity change each frame, is 0.56 with `TERRAINF_SLOWDOWN`,
  0.42 with `TERRAINF_SLOWDOWN2`, else 1; `mueScale`, which scales the
  lowest grip while sliding, is 0.63 with `TERRAINF_SLIP`, 0.56 with
  `TERRAINF_SLIP2` (both: their product), times 0.9 on the Donkey Kong
  cup's second course variant. In the Donkey Kong cup a `TERRAINF_SLIP2`
  surface also slows (`Terrain_PatchHi` adds `TERRAINF_SLOWDOWN`). Driving
  onto a surface with a lower `spdScale` cuts the velocity to 0.7 at once.
  A wood road surface (`TERRAINF_WOODROAD` alone) rumbles the wheel every
  third frame, as does the kart rocking *(measured: terrain, round 1 of
  the eight cups with the wheel pulled off the line now and then: 60,787
  samples, `terrainL` equal to `terrainR` in all; surfaces met: road, road
  with `SLIP` (grip floor 0.63), both wire meshes, cobblestones, mud, wood
  road, grass with `SLOWDOWN` (0.56) and, in the DK cup, mud splash with
  `SLIP2` (0.56 both ways); both scales matched the bits in every grounded
  sample; 28 velocity cuts, at 116 to 188 km/h; the wheel rumbled in 263
  of the 276 samples on the wood road)*.
- Rocket start (`clCarObject::ApplyInput`, car.cpp): frames are counted
  from Lakitu's drop; the mark is cleared every 15 frames and set when the
  kart's speed curve rises (the accelerator is pressed more) in frames 241 to
  329. If the mark is set when the race starts, the kart gets
  `SPEEDCLASS_ROCKET_START` for 1 second, with its voice and sound.
  The race starts 302 frames after the drop, and the speed curve keeps
  rising for about 80 frames after the accelerator goes down, so pressing
  it from about 1.4 s before the start (84 frames: yes; 95 frames: no)
  until the start gives a rocket start *(measured: start)*.
- The movement each frame is scaled by `10 + coinBonus`
  (`ApplyDisplacement` in `PhysicsStep`), see Coins.

## Hops and drifts

- The hop input (car.cpp, in `MainUpdate`; `TryHop` is the same as a
  function) calls `KartMovement::TryJump(1.0)`: refused with fewer than two
  wheels on the ground or while still rising; otherwise an upward speed of
  12.5 (more when tilted). Not under `ITEMFX_JUMP_FUUIN`. The input is not a
  button: it is the brake pressed while the accelerator is held
  (`InputCmd`, src/game/cmd.cpp, `JUMP_INPUT_ACCEL_ADD_BRAKE`, the default);
  the item button never hops *(measured: hop: the lift after the first
  frame is 12.5 × (2 − up) − 1.15 of gravity; a second input while rising
  is refused)*.
- A hop that lands starts a drift (`clCarObject::StartDrift`):
  `KartMovement::drifting` set, so `PhysicsStep` adds the kart's
  `driftExtraSpeed` to the target speed, scales the brake by 0.9 × drag
  and, past `yawThreshold`, turns by `yawDriftBasis` and `yawDriftGain`; the
  tyres squeal and the kart leans. While it drifts the kart holds
  `ITEMFX_SHIELD` *(measured: hop)*.
- The drift ends (`EndDrift`) once the kart points along its travel again
  (within 10 degrees: the sine of the angle is compared with 10 degrees in
  radians, so up to 10.05), once the tyres grip again
  (`KartMovement::response`, the grip, 0.2 or more), or on a wall bump
  *(measured: hop: drifts ended at 0 to 3.8 degrees or on a bump; drift,
  races of the automatic driver's hops in curves: 12 to 19 drifts a race,
  0.02 to 1.07 s long, all ended by the angle at 3.1 to 10.0 degrees; the
  grip was 0.02 or 0.03 when a drift started and 0.08 at most during it,
  and `KartMovement::drifting` was set in every drifting frame)*. The
  test runs in the frame the hop lands, so a hop on a straight ends its
  drift at once, before the shield is set: only a hop taken once the kart
  slides into the curve drifts and gets the shield.
- `EndDrift` clears `ITEMFX_SHIELD` whoever set it; a shield or food item
  held in the second lane (`ItemSecondaryLane`) is confirmed again at once,
  with its picture and sound.
- Drifts of 5 s or more are counted in the title statistics
  (`clRankLog::OnDriftEnd`). `KartBoost::CheckDriftShake` would shake the
  wheel after a drift but always answers 0 *(measured: drift: called at the
  end of every drift; no shake followed)*.
- In the air: `StepAirTime` counts the time; past `airTimeLimit` the fall
  speed limit rises from 35 to 80 (`KartMovement::maxFallSpeed`).

## Walls

`KartMovement::CollisionUpdate` pushes the kart out of the walls: first the
path from last frame's position, then each corner of its box (scaled by
`scale`, 1.5 under the giant mushroom), up to 16 times. A front corner damps
the velocity by `wallDamping` (0.7; 1.0 while the versus catch-up is on)
unless `hitTimer` still runs (15 frames after the last front hit).
In `PerFrameStep` a wall bump costs a coin and ends the drift, with a voice
and `SE_WALL_HIT`, unless `ITEMFX_HEAVY_KINOKO` or `ITEMFX_INVINCIBLE`.
`wallHitCooldown` goes back to 30 on every frame the kart touches a wall,
so a kart scraping along a wall pays once, and the next bump counts only
30 frames after it left the wall (60 at the start of the race)
*(measured: walls: 23 coins lost on a race of steering into the walls,
each where this rule says; front bumps left 0.64 to 0.71 of the speed)*.
A front corner in a wall also turns the kart by 1.5 × its steering in
degrees, the way it steers, in every frame of contact, and takes 1 % of the
speed progress above 2000 (of 5000). If the ground behind a front wall
stands 5 to 15 above the corner at a speed over 100, the speed progress
drops to 0.7 and, with two wheels down, the kart is lifted over it
*(measured: wallfront: 590 front-corner hits in a time attack race steered
into the walls, each turned by 1.5 × the steering (steering from -1 to 1);
all 590 came above progress 2000; no raised ledge was met on that course)*.

## Other karts

`clCarObject::Collide` (car.cpp): once the race has started, touching karts
push apart, except a kart under `ITEMFX_REIKONKA` (the reikonka item, and
every kart past the goal) before this kart's goal voice. On the first
contact of a frame (`ItemEffectBus::nextTarget`, cleared each frame) the
bump sound and voice play and `kartHitCooldown` goes back to 60; a coin is
lost, and the bump counted for the titles, only when that cooldown had run
out, so staying in contact costs one coin *(measured: karts)*. No sound, voice or coin loss
under the heavy mushroom or invincibility.
An invincible or heavy kart hits a plain one as an item (a hammer hit on a
kart, a green shell on anything else). A human kart takes the hammer with
the id `ITEM_EVENT_STAR_BUMP` or `ITEM_EVENT_HEAVY_BUMP`, and a plain kart
that touches a heavy one is hit the same way; a computer kart goes by the
hammer alone *(measured: heavybump: the player touching computer karts
made heavy took the hammer as `ITEM_EVENT_HEAVY_BUMP` (0x123) each time;
the same hit in the following frames was refused)*.

## Coins

- `coinCount` is the kart's coins. `UpdateCoinBonus` turns them into a
  bonus of 0.4 / 15 per coin, at most 0.4 at 15 coins, eased 0.1 a frame
  (`coinBonusSmoothed` → `KartMovement::coinBonus`). The movement scale is
  `10 + coinBonus`, so 15 coins move the kart 4 % further each frame
  *(measured: coins: distance / speed 10.0 at 0 coins and 10.4 at 15; time
  attack laps 47.90 s with 0 coins, 46.17 s with 15)*.
- In versus the catch-up is added to the same bonus
  (`KartMovement_UpdateCatchUp`, car_CatchUp.inc): +0.625 for a kart one
  path node behind the leading human, up to +1.25 at three (0.9375 at two),
  held 120 frames after it catches up, and -0.05 for the leader and once
  the hold is over *(measured: versus, two linked copies)*. `clCarObject::GetCurrentSpeed`
  (`KartMovement::CalcSpeedWithCoinBonus`) includes it.
- The chase camera pulls back further with more coins (coins / 15), but
  never further than the kart's speed ratio allows; the banana train adds
  1.5 (car.cpp, `SetTargetSpeedPull`).
- A coin is lost on a wall bump, a kart bump and an item or course-object hit
  (`clCarObject::LoseHitCoin`, `CoinSystem_RemoveCoins`, while `losesCoins`
  is set: from the start until the goal voice). The coin challenge mini game
  (clCGameYI.cpp) turns off both the coin loss and the coin bonus.
- The coins on the course are rows (CoinSystem.cpp). A kart with fewer than
  99 coins takes an idle coin within 24 units (240 with the magnet, which
  pulls it in); the coin then stays with the kart (`COIN_HELD`) and does
  not come back to its row until the kart loses it. A lost coin waits its
  turn (the kart's coins go 5 frames apart), flies out for 20 frames, waits
  300 frames and rises out of the ground for 30 before it can be taken
  again; rows refill one coin every 5 frames *(measured: coinrows: 154
  coins taken, the farthest at 23.9; each of 37 lost coins reached the
  respawn wait 20 frames after it was released and was idle again 331
  frames later; 101 of the 154 taken coins were never lost and never came
  back in that race)*.
