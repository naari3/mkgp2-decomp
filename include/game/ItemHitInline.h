#ifndef GAME_ITEMHITINLINE_H
#define GAME_ITEMHITINLINE_H

/* Switching an item object's hit detection, as the item ticks write it
 * (ItemObject::hitState, ITEMHIT_*; the tracker lock of
 * game/ItemTracker.h). In their own header so that only their users
 * carry the inlines. */

#include "game/types/ItemObject.h"
#include "game/ItemTracker.h"
#include "game/ItemStateInline.h"
#include "game/ItemMotionInline.h"

extern "C" {
int RaceVoice_OnItemHeld(struct KartDriver *kart, struct KartDriver *target);
}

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

/* Stop hitting and stop moving. */
static inline void Item_HitOffAndStop(ItemObject *item)
{
    Item_HitOff(item);
    Item_Stop(item);
}

/* Stop hitting and go to reaction `mode`. */
static inline void Item_HitOffAndReact(ItemObject *item, int mode)
{
    Item_HitOff(item);
    Item_React(item, mode);
}

/* The item meets something that stops it: it no longer hits, stands still and
 * goes to the reaction `reaction`. */
static inline void Item_StopAndReact(ItemObject *item, int reaction)
{
    Item_HitOffAndStop(item);
    Item_React(item, reaction);
}

/* The chase is over once its time has run out. */
static inline void Item_TimeOutChase(ItemObject *item, unsigned int &timer)
{
    if (timer == 0 && item->subStep == ITEM_CHASE_RUN) {
        Item_HitOffAndReact(item, ITEM_REACT_TIMEOUT);
    }
}

/* Something struck the item: react to another item or to a kart. */
static inline void Item_ReactToHit(ItemObject *item)
{
    if (item->hitSource == ITEMHIT_SRC_ITEM) {
        Item_React(item, ITEM_REACT_ITEM_HIT);
    } else {
        Item_React(item, ITEM_REACT_PUSHED);
    }
}

/* The same, stopping the item when another item struck it. */
static inline void Item_ReactToHitStopping(ItemObject *item)
{
    if (item->hitSource == ITEMHIT_SRC_ITEM) {
        Item_Stop(item);
        Item_React(item, ITEM_REACT_ITEM_HIT);
        return;
    }
    Item_React(item, ITEM_REACT_PUSHED);
}

/* The hit is over: keep the kart the tracker was locked on in `target`,
 * then give the lock back and stop hitting. */
static inline void Item_HitOffKeepTarget(ItemObject *item, struct KartDriver **target)
{
    *target = ItemTracker_GetTargetKart(item);
    Item_HitOff(item);
}

/* The item reached the kart it was locked on: tell the announcer
 * (`*driver` used it on that kart; read after the tracker, as the item
 * ticks do), keep that kart in `target`, give the lock back and stop
 * hitting. */
static inline void Item_ReportHitKeepTarget(ItemObject *item, struct KartDriver **driver, struct KartDriver **target)
{
    RaceVoice_OnItemHeld(*driver, ItemTracker_GetTargetKart(item));
    Item_HitOffKeepTarget(item, target);
}

/* Notes in `*directHit` whether the item hit the kart itself (1) or was
 * stopped by what the kart held (0). `hit` is an ITEMCOLL_*. */
static inline void Item_NoteDirectHit(unsigned char *directHit, int hit)
{
    if (hit == ITEMCOLL_HIT) {
        *directHit = 1;
    } else {
        *directHit = 0;
    }
}

/* The hit (`hit`, an ITEMCOLL_*) is over: keeps the kart in `target`, stops
 * hitting and notes a direct hit. */
static inline void Item_EndHit(ItemObject *item, struct KartDriver **target, unsigned char *directHit, int hit)
{
    Item_HitOffKeepTarget(item, target);
    Item_NoteDirectHit(directHit, hit);
}

/* The item reached a kart: hits it (unless what the kart held stopped it),
 * keeps the kart in `target` and stops hitting. */
static inline void Item_StrikeAndEnd(ItemObject *item, int hit, struct KartDriver **target, signed char kind = 0, Vec *pos = 0)
{
    if (hit == ITEMCOLL_HIT) {
        item->DispatchHit(kind, pos, 0);
    }
    Item_HitOffKeepTarget(item, target);
}

#endif /* GAME_ITEMHITINLINE_H */
