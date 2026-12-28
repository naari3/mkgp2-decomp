#ifndef GAME_TYPES_ITEMLAUNCH_H
#define GAME_TYPES_ITEMLAUNCH_H

/* An item's work->launch, set by its kart's item slot (ISESlot) through
 * ItemObject_SetLaunch: what the kart has done with the item in hand. The
 * item's tick reads it and clears it. */
enum ItemLaunch {
    ITEM_LAUNCH_NONE = 0,
    ITEM_LAUNCH_RELEASE = 1, /* used: thrown or dropped */
    ITEM_LAUNCH_DISCARD = 2  /* taken away unused (the slot is cleared) */
};

#endif /* GAME_TYPES_ITEMLAUNCH_H */
