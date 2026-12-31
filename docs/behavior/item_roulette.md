# The item roulette

How a kart gets its item from an item box. Read from the code; names are
those in the source on 2026-12-30.

## The three (or five) choices

- Before a race the player picks three items on the item select screen
  (`clFlowItem` / `ItemSelectState`, src/game/clFlowItem.cpp). The grid
  (`g_itemGridIds`) and the player data hold unlock slots, indexes of
  `kItemBaseIdTable` (src/game/card2.cpp); `PlayerData::ResolveUnlockedIdByIndex`
  turns a slot into an item id (with `kItemUnlockRemap` for the variants).
  `~ItemSelectState` stores the three item ids in `g_roundItemChoices[3]`.
- The race fills the kart's `ItemSelect` (include/game/types/ItemSelect.h,
  src/game/ItemSelect.cpp) with `AddSlotItem`:
  - `g_itemChoiceMode == ITEMCHOICE_THREE` (always, outside the debug menu):
    the three choices (clGameSingle.cpp; clGameBattle.cpp takes each
    cabinet's from its broadcast, `PcbLinkInfo::items`);
  - otherwise five: the first choice, then ITEM_MIDORI_KOURA, ITEM_TERESA,
    ITEM_DASH_KINOKO, ITEM_BANANA.
  `ItemSelect_SlotCount()` (include/game/clGame.h) is 3 or 5 accordingly.

## Starting and stopping

- An item box broken by a kart without an item calls
  `ItemSelect::StartRouletteSpin` (from `clCarObject::Respond`,
  src/game/car.cpp). It refuses (-1) while an item is held, queued or still
  rolling, or while `KartDriver::noItems` is set.
- `RollSlot` picks the slot: `ItemRoulette_TickAndGetCounter() % 3`, moved on
  by one if it equals the last slot. Note: `% 3` also in five-choice mode,
  an original slip (docs/notes/original_bugs.md).
  The counter (`g_itemRouletteCounter`) is `rand() % 100` each frame in a
  solo race (clGameSingle.cpp), and in versus it counts up by one per call.
- The spin lasts 120 frames (`timer`); the display cycles the slots every
  3 frames (`(timer / 3) % ItemSelect_SlotCount()`).
- `StopSpin`: the item button stops it on the slot shown at that moment.
  Without a press, the rolled slot is taken.
- *Measured: roulette*: without a press the item came 120 frames after the
  box; 16 of 16 presses stopped on the slot shown; in 18 spins a rolled slot
  never equalled the last one.
- At 0 (`ItemSelect::Update`): the kart equips the slot's item
  (`KartDriver::EquipItem`), the uses are set by `UsesOf` (3 for the
  ITEM_TRIPLE_* items, else 1), the stop sound and the item voice play.
- Each later press uses the item (`UseItem`); the last use empties the slot.
  The HUD shows a triple item's remaining pieces through `MultiItemIcon` and
  the table `g_multiItemByCount[13][3]` (ItemSelect.cpp).

## In a linked race

Only the host decides: it rolls the slot, and its button press stops the
spin. The host publishes each kart's `rouletteSlot` (slot + 1) and
`rouletteResult` in the race frame (`CommKartSlot`,
include/game/types/CommRing.h); the other cabinets start the spin with
`hostSlot` and stop it when `result` arrives (clGameBattle.cpp,
`StartRouletteSpin(..., rouletteSlot)`; `StopSpin`). See link_versus.md.

## Computer karts

They have no roulette: an item box hit draws from their item list (see
cpu_karts.md, "Items").
