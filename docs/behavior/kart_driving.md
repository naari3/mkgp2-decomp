# Driving a kart

How a kart moves: acceleration, hops and drifts, walls, other karts and the
coins. Read from the code; names are those in the source on 2026-12-30.
The kart is `clCarObject` (src/game/car.cpp and the car_*.inc files it
includes); its physics is `KartMovement` (src/game/kartmove/KartMovement.cpp,
include/game/KartMovement.h); the computer karts drive differently
(cpu_karts.md).

## A frame

`clCarObject::MainUpdate` (car.cpp; `FrameUpdate` times it): warps and auto runs, steering, the
item lanes, `UpdateCoinBonus`, the hop button, then `PerFrameStep`, which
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
- Terrain scales traction and slip (`UpdateGroundContact`: `mueScale`,
  `spdScale`).
- Rocket start (`clCarObject::ApplyInput`, car.cpp): frames are counted
  from Lakitu's drop; the mark is cleared every 15 frames and set when the
  kart's speed curve rises (the accelerator is pressed more) in frames 241 to
  329. If the mark is set when the race starts, the kart gets
  `SPEEDCLASS_ROCKET_START` for 1 second, with its voice and sound.
- The movement each frame is scaled by `10 + coinBonus`
  (`ApplyDisplacement` in `PhysicsStep`), see Coins.

## Hops and drifts

- The hop button (car.cpp, in `MainUpdate`; `TryHop` is the same as a
  function) calls `KartMovement::TryJump(1.0)`: refused with fewer than two
  wheels on the ground or while still rising; otherwise an upward speed of
  12.5 (more when tilted). Not under `ITEMFX_JUMP_FUUIN`.
- A hop that lands starts a drift (`clCarObject::StartDrift`): `jumpBoost`
  set, so `PhysicsStep` adds the kart's `boostExtraSpeed`; the tyres squeal and
  the kart leans. While it drifts the kart holds `ITEMFX_SHIELD`.
- The drift ends (`EndDrift`) once the kart points along its travel again
  (within 10 degrees), or on a wall bump. Drifts of 5 s or more are counted in
  the title statistics (`clRankLog::OnDriftEnd`).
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
30 frames after it left the wall (60 at the start of the race).

## Other karts

`clCarObject::Collide` (car.cpp): once the race has started, touching karts
push apart, except a kart under `ITEMFX_REIKONKA` (the reikonka item, and
every kart past the goal) before this kart's goal voice. On the first
contact of a frame (`ItemEffectBus::nextTarget`, cleared each frame) the
bump sound and voice play and `kartHitCooldown` goes back to 60; a coin is
lost, and the bump counted for the titles, only when that cooldown had run
out, so staying in contact costs one coin. No sound, voice or coin loss
under the heavy mushroom or invincibility.
An invincible or heavy kart hits a plain one as an item (a hammer hit on a
kart, a green shell on anything else).

## Coins

- `coinCount` is the kart's coins. `UpdateCoinBonus` turns them into a
  bonus of 0.4 / 15 per coin, at most 0.4 at 15 coins, eased 0.1 a frame
  (`coinBonusSmoothed` → `KartMovement::coinBonus`). The movement scale is
  `10 + coinBonus`, so 15 coins move the kart 4 % further each frame.
- In versus the catch-up is added to the same bonus
  (`KartMovement_UpdateCatchUp`, car_CatchUp.inc): +0.625 for a kart one
  path node behind the leading human, up to +1.25 at three, held 120 frames
  after it catches up, and -0.05 for the leader and once the hold is over. `clCarObject::GetCurrentSpeed`
  (`KartMovement::CalcSpeedWithCoinBonus`) includes it.
- The chase camera pulls back further with more coins (coins / 15), but
  never further than the kart's speed ratio allows; the banana train adds
  1.5 (car.cpp, `SetTargetSpeedPull`).
- A coin is lost on a wall bump, a kart bump and an item or course-object hit
  (`clCarObject::LoseHitCoin`, `CoinSystem_RemoveCoins`, while `losesCoins`
  is set: from the start until the goal voice). The coin challenge mini game
  (clCGameYI.cpp) turns off both the coin loss and the coin bonus.
