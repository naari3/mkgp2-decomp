#ifndef GAME_ITEMHITINLINE_H
#define GAME_ITEMHITINLINE_H

/* Switching an item object's hit detection, as the item ticks write it
 * (ItemObject::hitState, ITEMHIT_*; the tracker lock of
 * game/ItemTracker.h). In their own header so that only their users
 * carry the inlines. */

#include "game/types/ItemObject.h"
#include "game/ItemTracker.h"

/* Take the tracker lock and start hitting. */
static inline void Item_HitOn(ItemObject *item)
{
    ItemTracker_AcquireLock(item);
    ItemTracker_SetTrackPhase(item, 1);
    item->hitState = ITEMHIT_ACTIVE;
}

/* Give the tracker lock back and stop hitting. */
static inline void Item_HitOff(ItemObject *item)
{
    ItemTracker_ReleaseLock(item);
    item->hitState = ITEMHIT_OFF;
}

/* Arm the item out on the course: start hitting and cast a shadow. */
static inline void Item_HitOnWithShadow(ItemObject *item)
{
    Item_HitOn(item);
    item->sprite.castShadow = 1;
}

/* The hit is over: keep the kart the tracker was locked on in `target`,
 * then give the lock back and stop hitting. */
static inline void Item_HitOffKeepTarget(ItemObject *item, struct KartDriver **target)
{
    *target = ItemTracker_GetTargetKart(item);
    Item_HitOff(item);
}

#endif /* GAME_ITEMHITINLINE_H */
