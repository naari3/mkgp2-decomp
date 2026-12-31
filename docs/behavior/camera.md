# The race camera

How the camera follows the player's kart in a race. Read from the code;
names are those in the source on 2026-12-30. The camera is `clPlayCamera`
(src/game/playcamera.cpp, include/game/types/clPlayCamera.h), stepped each
frame by `clCarObject::UpdateCamera` (src/game/car.cpp); the view itself is a
`clCamera` (include/game/types/clCamera.h).

## The intro

For the local player the constructor looks for a course camera in
`g_pcCourseCams` (66 entries) that fits the game mode, cup, class and round
(GP: the round; otherwise short/long and forward/reverse as rounds 0, 1, 4,
5; an entry may match any of them). With one, the race opens with three
shots of the course of 120 frames each (`clPlayCamera::Tick`: the eye moves
from one point to another while looking at a third), each fading in and out
over 20 frames (`FadeAtCut`). Without one there is no intro. The fade out
starts after frame 100 of a shot at 0.05 a frame, so it reaches 0.9, not
full black, by the cut. Time attack has no intro: clGameTimeAttack makes the
player's kart with the camera argument 0, which the camera takes as
`isPlayer` *(measured: camera: GP 361 frames, shots of 120, 120 and 121;
black 0 on frame 20 of a shot; time attack none)*.

## Following the kart

`clPlayCamera::Tick` places the chase camera behind the kart:

- Its look-at height, eye height, near distance and the extra far distance
  come from `g_playCamCharaTable[character][row]`, times 5/6. Row 1 is used
  for kart types 2 and up (`typeRow`): eye 30 instead of 25, near distance
  57 instead of 50 (60 for Waluigi, 55 for Mametchi).
- It pulls back with speed and coins: `UpdateCamera` sets the target pull to
  coins / 15, at most the speed against the top speed (both 0 to 1), plus
  1.5 on the banana train; each unit is 15 further. The pull eases a
  twentieth of the way each frame (`EaseSpeedPull`).
- A boost (`KartBoost::Apply`) swings the camera out to the far distance in
  30 frames (`BeginPullBack`) and, for the player, lowers it by 3 and shakes
  the screen for 0.25 s; the height comes back over 8 frames, and the
  distance over 60 frames once the boost ends (`BeginReturn`).
- The view turns towards the kart's heading a share each frame
  (`LerpView`, 0.075 a row, scaled by the kart's response).
- When the eye would go under the ground, it is lifted (`groundBump`: set
  to 2 when the eye is 2 or more below the ground, else raised by 1.2 times
  the depth) and brought closer by the same amount; the lift shrinks to 0.8
  of itself each frame.
- A spin hit tips the camera over the kart by up to 70 degrees and back
  (`TriggerSpinFlash`, `StepSpin`), with an iris effect on screen
  (item_hits.md, `ITEMCAM_SPIN`).

## While hit

During body damage (`clPlayCamera::StepSimple`) there is no speed pull; the
hold mode set by the damage (`SetHoldMode`, item_hits.md) decides:

| Mode | Used for | The camera |
| --- | --- | --- |
| `CAMHOLD_FOLLOW` | (normal) | follows the kart's matrix |
| `CAMHOLD_KART` | | stays put and looks at the kart |
| `CAMHOLD_FIXED_XZ` | tornado | looks at the fixed point at the kart's height |
| `CAMHOLD_RISE` | explosion | rises 20 above the kart and looks down at it |
| `CAMHOLD_FIXED` | Boss Galaga | looks at the fixed point |

## First-person view

With 4000 coins of mileage on the card (`COINS_VIEW_UNLOCK`), Cancel during a
race switches to the first-person view and back
(`clCarObject::ToggleFirstPersonView`; clGameSingle, clGameTimeAttack,
clGameBattle). The view sits 8 above the kart; it snaps to place when it is
far from the last frame's. The goal switches it off again
(`clGameSingle::StepLapOrGoal`).

## After the goal

The race and challenge scenes put the camera in `CAMERA_ORBIT`, which circles
the kart (`clCamera::SetMode`, `clCamera::LinePath_Step`).

## Notes

- Nothing starts a camera shake (`shake` timer stays 0); the screen shake of
  a boost is a screen effect (`SCREENFX_SHAKE`), not the camera's.
- `sUnreadCameraScales` is never read.
