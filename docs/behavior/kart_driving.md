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
- Rocket start (`clCarObject::ApplyInput`, car.cpp): counting from
  Lakitu's drop, the accelerator must be rising within a 15-frame window
  between frames 240 and 330; that gives `SPEEDCLASS_ROCKET_START`.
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
and `SE_WALL_HIT`, unless `ITEMFX_HEAVY_KINOKO` or `ITEMFX_INVINCIBLE`; 30
frames before the next one counts (`wallHitCooldown`).

## Other karts

`clCarObject::Collide` (car.cpp): once the race has started, touching karts
push apart; the bump sound, voice and a lost coin come at most once in 60
frames (`kartHitCooldown`; none under the heavy mushroom or invincibility).
An invincible or heavy kart hits a plain one as an item (a hammer hit on a
kart, a green shell on anything else).

## Coins

- `coinCount` is the kart's coins. `UpdateCoinBonus` turns them into a
  bonus of 0.4 / 15 per coin, at most 0.4 at 15 coins (plus the versus
  catch-up), eased 0.1 a frame (`coinBonusSmoothed` → `KartMovement::coinBonus`).
  The movement scale is `10 + coinBonus`, so 15 coins move the kart 4 %
  further each frame. `clCarObject::GetCurrentSpeed`
  (`KartMovement::CalcSpeedWithCoinBonus`) includes it.
- The chase camera pulls back further with more coins (full at 15).
- A coin is lost on a wall bump, a kart bump and an item or course-object hit
  (`clCarObject::LoseHitCoin`, `CoinSystem_RemoveCoins`, while `losesCoins`
  is set: from the start until the goal voice). The coin challenge mini game
  (clCGameYI.cpp) turns off both the coin loss and the coin bonus.
