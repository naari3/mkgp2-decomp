# KartMovement without the size knob: trial state (12-23, lane 1)

Apply with `git apply docs/wip/kartmovement_header_trial/trial.patch` and copy
`km_speed.h` and `km_curve.h` to `include/game/kartmove/`. The patch builds
the unit with `-inline noauto -sym on` (no global `inline_max_size`) and
drops the unit's entry from `tools/extab_order.json`.

Result: the linked `.text` order and the extab order equal the target with no
declared order, and every function but `KartMovement_PhysicsStep` is
byte-identical. PhysicsStep differs in 8 words: two float registers swapped
in the ground projection (the old ProjectOntoGround, now written in the
body), see below.

What the layout says about the original:

- The helpers are inline functions in four files, generated behind
  PhysicsStep, their only caller (none is expanded there). The extab order
  is that generation order: UpdateSpeedCap, then what it calls
  (LookupFromProgress, EvalCatmullRomInverse, LookupFromSpeed,
  EvalCatmullRom), then Length, PreRotateY, Normalize.
- Under `-sym on` each file has its own `.text`, in the order of the file's
  first generated function. The vector functions (Cross, Length, Normalize,
  ~CarTrivial) must share a file with something generated early, and so do
  the matrix functions: the trial puts them in `game/types/Vec3c.h` (behind
  `KM_VEC_FUNCS`; Vec3c's destructor is generated at SetRotation) and
  `game/kartmove/rotation_private.h` (behind `KM_MTX_FUNCS`; MovementQuat's
  destructor is generated before PhysicsStep). The speed functions and the
  curve functions are two more files, in that order.
- None of them may be expanded into its caller:
  - PhysicsStep's limit falls to 128 by itself (its total), so Length,
    Normalize, TransformPoint, PreRotateY and UpdateSpeedCap are out of
    line already. Cross was 107: written with the accessors VX/VY/VZ it is
    131, same code.
  - Both curve functions must be above 512, or the lookups take them in and
    UpdateSpeedCap takes the lookups in. The weight functions take the keys
    by reference (`CurveHead(p[0], p[1], p[2], u)`) and the head case names
    its `u`: 513 each, same code.
- ApplyYaw: Turn's estimate is about 760, far above 512. The function is
  inside `#pragma push` / `#pragma inline_max_size(10000)` / `#pragma pop`,
  like clEnemyThink.cpp and BootDispatcher.cpp; every other way tried
  (the matrix part or the quaternion part as their own inlines, Turn written
  out) leaves 9 to 30 words of float registers.
- PhysicsStep: ProjectOntoGround (about 300) and ApplyLift (171) cannot be
  inline helpers there, since Cross (131) must stay out of line at the same
  limit. Written in the body, the closest form is the natural one now in the
  patch (Sub, Dot, ProjectScale, ProjectAdd): the z product of the dot and
  the projected copy's x swap f3 and f4, and the negated dot takes f3
  instead of f9. About 1000 shapes of that block were compiled
  (`Vec3c delta(...)` or Set, Sub or a loop or three subtractions, Dot or
  ProjectionDot or written out, the old pre-evaluated z product with and
  without volatile, Scale or ProjectScale, Add or ProjectAdd); none is
  closer than 8 words. tools/helpers/cperm.py on that block and the two
  Project helpers (about 10,000 rewrites) found nothing better either.
