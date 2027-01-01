# Being hit, and the item effect states

What happens when an item or a course object reaches a kart, and how the
effects that follow are kept. Read from the code; names are those in the
source on 2026-12-30. The kart is `clCarObject` (src/game/car.cpp); the item
tables and the two effect blocks are in car.cpp and the files it includes,
src/game/car_ItemStateBlock.inc and src/game/car_ItemEffectTable.inc. The
effect flags are `ItemEffectBus` (src/game/ItemEffectBus.cpp,
include/game/ItemEffectBusPrivate.h, include/game/ItemEffectFlags.h).
Which item the roulette gives is in item_roulette.md.

## The flags

Each kart's `KartDriver::itemBus` holds a 64-bit mask, one bit per effect
(`ITEMFX_*` in ItemEffectFlags.h): the shields, invincibility, the clouds,
the face covers, tyre effects, the cooldown bits and so on. Every change goes
through `ItemEffectBus::Commit`. Other code (the AI, the face effects, the
HUD, the sounds) only reads these bits.

- `ApplyItemConfirm(item)`: the kart used an item on itself; sets that item's
  bits.
- `ApplyItemEventSet(item, mode)`: an item's hit took effect; clears the
  stuck kin and thunder bits and sets the item's own bit. `mode` is the flat
  tyre's side for the puncture (`PunctureSide`).
- `ApplyItemEventClear(item)`: the effect is over.
- `ClearGroups(groups)` clears whole groups (`ItemEffectGroup`: handling,
  weather, buffs, bombs).

## An item reaching the kart

`clCarObject::ApplyIncomingItem(item, id)` (car.cpp):

1. Nothing happens during an auto run (`autoRun->HasZone()`), while body
   damage plays, while the effect table's hit guard runs, or within 45 frames
   of the last item hit (`itemHitCooldown`) *(measured: hits: a banana 15
   frames into the cooldown was refused, one after it was taken)*.
2. `ItemEffectBus::MarkItemStruck(id)` sets `ITEMFX_ITEM_STRUCK` for the frame
   and refuses the hit under `ITEMFX_SHIELD`, `ITEMFX_HANSYA_SHIELD`,
   `ITEMFX_REIKONKA` or `ITEMFX_ITEM_HIT`. A drifting kart holds the shield
   (kart_driving.md), so a drift blocks hits; the title statistics count
   that (`clRankLog::OnShieldBlock`) *(measured: hits: a banana on a drifting
   kart was refused and took no coin)*.
3. The body-damage items go to `ItemStateBlock::TryStart` first. When one
   starts, the kart stops (`Car_ScaleSpeed(0)`), loses a coin
   (`LoseHitCoin`), its hop and its own running item are cancelled, and 45
   frames of item cooldown start *(measured: hits, for every body-damage
   item below)*.
4. Every other item goes to `ItemEffectTable::Apply`, which starts a timed
   effect from the table and also costs a coin.

`clCarObject::HandleObstacleHit` (car.cpp) is the version for course
objects, and it differs: only the banana and the electric stick count (the
stick as `ITEM_EVENT_DENGEKI_STICK_TOUCH` (0x11C), a 60-frame spin in
`sTrapItems`), only the body-damage path is tried (never the effect table), the 45-frame `itemHitCooldown` is
neither checked nor started, and the kart is not stopped; it still loses a
coin.

## Body damage (ItemStateBlock)

`ItemStateBlock::TryStartByCategory` (car_ItemStateBlock.inc) looks the item
up in five tables in car.cpp; only one body-damage action runs at a time.
The actions are in src/game/CarBodyDamage.cpp (`CarDamageActions`):

| Table | Items | Action |
| --- | --- | --- |
| `sProjectileItems` (26) | fireballs, barrel, green shell, blocks, hammers, frying pan, gold shell … | `TryArmImpact`: pushed along the item's direction, at the kart's own speed times 0.3–0.9 |
| `sTrapItems` (11) | bananas, the electric stick, Rally X … | `TryArmSlip`: a spin-out of 30–60 frames, turning away from the side the item is on |
| `sExplosionItems` (9) | Bob-omb, bomb blast, black shell, Chain Chomp, the dimension bombs … | `TryArmFly`: thrown up and tumbling; the camera rises |
| `sTornadoItems` (1) | the tornado | `TornadoLift`: circles and rises, then falls |
| `sBossGrabItems` (1) | Boss Galaga | `BossGrab` holds the kart 60 frames, then the damage lasts until it lands (75 frames in all, measured); the camera holds still |

Measured body damage, from the hit to the end of the action, on a kart
driving at speed in a GP race *(measured: hits)*: green shell 26 frames,
hammer M 78, banana 30, jumbo banana 60, electric stick 60, bomb blast 61,
tornado 96, Boss Galaga 75.

Mario and Luigi are not hit by the M and L blocks (TryStartByCategory).
While an action plays the kart takes no input (`clCarObject::HoldForDamage`)
and items pass it by (`ITEMFX_UNHITTABLE`, `StepHitCooldowns`).

## Timed effects (ItemEffectTable)

`ItemEffectTable` (car.cpp, car_ItemEffectTable.inc) has two lanes, so two
effects can run at once; a lane above holds the one below, which comes back
when it ends (`TickLanes`, `ItemEffectLane::Resume`).

- `SelectAndDispatch` first turns some items into others (`sItemRemapTable`):
  the mystery egg (by the item's work byte), the poison mushroom (at random,
  a hit or a dash) and the mushroom hammer, the monster hammer and the mushroom powder (at
random).
  A black shell coming out of the remap is sent back as a body-damage hit.
- The dash mushroom just boosts (`ApplyBoost(SPEEDCLASS_DASH, 3 s)`), with
  no coin lost *(measured: hits)*.
- Any other item with a row in `sItemEffectDescs` (58 rows) starts it in the
  row's lane (`OnHit`, `ItemEffectLane::Start`). A row gives: frames the kart
  is guarded against further hits (`hitGuardFrames`: 30 in 53 rows, 10 for the washtubs and the bean
  block, 24 and 1 in one row each), the length
  (`defaultDuration`, in frames: 300, 480 or 600 for most rows, up to 840,
  1800 for five (the graffiti pen, big pencil, mask, frame and mustache
  missile), short ones of 6
  to 180 for 17 rows, and 0 for the two that only call their function),
  whether the kart is slowed to 0.35 of its speed and hops (`slowsKart`), a
  steering effect (`steerKind`: locked, shaking, sticky, split, delayed …),
  a speed or grip scale, a screen effect (fade, flash, spin), whether the
  kart stops dead (`impactKind`), and an extra function (the mushroom boost,
  the thwomp, the klaxon's jump). A lane lasts its row's length, and each
  such hit costs a coin *(measured: hits: the lane's timer ran 479 frames
  for Teresa, 179 for the thumbtack, 11 for the washtub, 299 for the
  genkaku mushroom, 119 for the high beam, 1799 for the graffiti pen: the
  length less the frame it starts on)*.
- `TickStatus` runs the effects that need a frame each: the thunder cloud
  strikes, big tyres grow and shrink at random every 21 frames, the gummy
  squashes the kart over 120 frames, the bunny ears hop every half second,
  the handle kin shakes the wheel and the memai kin blurs the screen.

## Items used on oneself

`ItemSecondaryLane::Handle` (car_ItemEffectTable.inc) takes 38 items: the
dash mushrooms boost, the star items and the food items end every running
effect, body damage included, and clear all the flags with `SE_RECOVER`
(`clCarObject::CancelEffects`), the giant mushroom makes the kart 1.5 times
bigger, and the shields, invisibility, heavy mushroom, high beam, magnet,
pump, banana train and so on start their own state. Under the shrinking
potion or the gummy only 13 items can be used
(`g_itemsUsableUnderTibikkoGunya`), and none while body damage plays.

The lane holds one item at a time, for the seconds `Handle` gives it
(`secondsLeft`, counted down by `TickTimeout`; the banana train also ends
when the train has run out): the dash mushroom none (the lane empties the
next frame), the food items 0.5, the heavy mushroom, the reflecting shield,
reikonka and the sea urchin 5, the star items 6, the shield 7, the
giant, slippery, magnet-coin and invisibility mushrooms 8, the high beam,
super star, magnet, pump and banana train 10 *(measured: lane, frames in the lane: the
shield 420, with `ITEMFX_SHIELD` in all of them, the reflecting shield 300,
the heavy mushroom 300, the giant mushroom 480, the invisibility mushroom
480, the star 360, the cake 30 and the magnet 600; the star and the cake held `ITEMFX_SHIELD`
too)*. An item that hits the kart clears the lane early *(measured: a giant
mushroom ended after 194 frames, from `clCarObject::ApplyIncomingItem`)*. The shield, the food items and the star hold `ITEMFX_SHIELD`
so items do not hit the kart while they last. The end of a drift clears
`ITEMFX_SHIELD` and then confirms a held shield or food item again, picture
and sound included, so the shield stays *(measured: lane: drifts that
ended during a shield confirmed `ITEM_SHIELD` again from
`clCarObject::EndDrift`, and the flag held all 420 frames)*.

## Hitting others by touching them

An invincible or heavy kart hits a plain one it touches as an item
(`clCarObject::Collide`, kart_driving.md).

## Note

`sItemRemapTable` lists `ITEM_KINOKO_HAMMER` twice. `RemapItem` takes the
first match, so the second row (hit, hit, dash) is never used.
