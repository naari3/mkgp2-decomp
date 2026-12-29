#ifndef GAME_ITEMHITVOICE_H
#define GAME_ITEMHITVOICE_H

/* What the thrower says when its item reaches another kart. */

#include "game/ItemAlias.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/types/ItemObject.h"
#include "game/ItemHitInline.h"

/* It hit; `lying` tells an item that lay on the road from one that was
 * thrown or dropped onto the kart. */
static inline void Item_SayHit(ItemObject *&item, KartDriver *&driver, bool lying = false) {
    RaceVoice_OnItemHitKart(driver, ItemTracker_GetTargetKart(item), ItemAlias_HitRemapLookup(item->kind), lying);
}

/* The other kart was shielded. */
static inline void Item_SayBlocked(ItemObject *&item, KartDriver *&driver) {
    RaceVoice_OnItemBlocked(driver, ItemTracker_GetTargetKart(item));
}

/* The same, if that is how the item met the kart (hit: ITEMCOLL_*). */
template <class Work>
static inline void Item_SayIfBlocked(ItemObject *&item, Work *&work, int hit) {
    if (hit == ITEMCOLL_BLOCKED) {
        Item_SayBlocked(item, work->driver);
    }
}

/* It was thrown back. */
static inline void Item_SayDeflected(ItemObject *&item, KartDriver *&driver) {
    RaceVoice_OnItemDeflected(driver, ItemTracker_GetTargetKart(item));
}

/* The other kart keeps it. */
static inline void Item_SayHeld(ItemObject *&item, KartDriver *&driver) {
    RaceVoice_OnItemHeld(driver, ItemTracker_GetTargetKart(item));
}

/* It hit the kart it was locked on, which becomes the work area's target;
 * the item goes to its reaction. */
template <class Work>
inline void ItemObject::HitKart(Work *&work)
{
    ItemObject *item = this;
    Item_SayHit(item, work->driver);
    work->target = ItemTracker_GetTargetKart(this);
    DispatchHit(0, 0, 0);
    HitOffAndReact(ITEM_REACT_HIT_KART);
}

/* The end of a hit on a kart, taken by it or by its shield: the item keeps
 * whom it struck and goes to its reaction. */
template <class Work>
inline void ItemObject::EndKartHit(Work *&work, int hit)
{
    ItemObject *item = this;
    if (hit == ITEMCOLL_BLOCKED) {
        Item_SayBlocked(item, work->driver);
    }
    EndHit(&work->target, &work->directHit, hit);
    React(ITEM_REACT_HIT_KART);
}

/* The shield stopped it: the blocked voice, and the item keeps whom it met. */
template <class Work>
inline void ItemObject::SayBlockedHitOff(Work *&work)
{
    ItemObject *item = this;
    Item_SayBlocked(item, work->driver);
    HitOffKeepTarget(&work->target);
}

/* A hit on a kart (hit: ITEMCOLL_HIT or _BLOCKED): the blocked voice, or the
 * hit itself, at `at`. */
static inline void Item_HitKart(ItemObject *&item, KartDriver *&driver, int hit, Vec *at) {
    if (hit == ITEMCOLL_BLOCKED) {
        Item_SayBlocked(item, driver);
    }
    if (hit == ITEMCOLL_HIT) {
        item->DispatchHit(0, at, 0);
    }
}

/* The same, at the item's own place. */
static inline void Item_HitKartHere(ItemObject *&item, KartDriver *&driver, int hit) {
    if (hit == ITEMCOLL_BLOCKED) {
        Item_SayBlocked(item, driver);
    }
    if (hit == ITEMCOLL_HIT) {
        item->DispatchHit(0, &item->position, 0);
    }
}

#endif /* GAME_ITEMHITVOICE_H */
