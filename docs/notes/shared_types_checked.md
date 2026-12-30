# Shared types checked member by member

Types in include/game used from more than one file, checked against every
writer and reader (names and comments). Lane 3, 12-30. Card and PlayerData
types are lane 2's and are not listed. A type is listed once its members
have been traced; "guess" marks in the header say where a name is not
confirmed.

## Karts and AI (12-30 morning)

KartDriver, KartMovement, AIPairRecord, AIItemSlot, CommRing (CommKartSlot,
CommCpuSlot, CommRingEntry), PcbLinkSlot (PcbLinkInfo), MenuMode,
DriveBehavior, clEnemyRunInterface (jump members).

## Items, effects, screens, sound (from 12-30 09:20Z)

- ItemObject: `released` is only ever 0 (marked as a guess).
- SpriteSlot: `animated` -> `shown` (0 stops the animation and the draw).
- ItemWorkCommon: unions checked for the writers of tornadoWidth, raceSlot,
  trackState, hitCooldown.
- clCamera: flag9 never read; radius is used by both modes.
- clMenuInput: `held`/`edge` -> `command`/`prevCommand` (the filtered command
  and the one before); flag5 never read.
