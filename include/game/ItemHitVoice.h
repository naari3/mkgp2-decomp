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
inline void ItemObject::SayHit(KartDriver *&driver, bool lying)
{
    RaceVoice_OnItemHitKart(driver, ItemTracker_GetTargetKart(this), ItemAlias_HitRemapLookup(kind), lying);
}

/* The other kart was shielded. */
inline void ItemObject::SayBlocked(KartDriver *&driver)
{
    RaceVoice_OnItemBlocked(driver, ItemTracker_GetTargetKart(this));
}

/* The same, if that is how the item met the kart (hit: ITEMCOLL_*). */
template <class Work>
inline void ItemObject::SayIfBlocked(Work *&work, int hit)
{
    if (hit == ITEMCOLL_BLOCKED) {
        SayBlocked(work->driver);
    }
}

/* It was thrown back. */
inline void ItemObject::SayDeflected(KartDriver *&driver)
{
    RaceVoice_OnItemDeflected(driver, ItemTracker_GetTargetKart(this));
}

/* The other kart keeps it. */
inline void ItemObject::SayHeld(KartDriver *&driver)
{
    RaceVoice_OnItemHeld(driver, ItemTracker_GetTargetKart(this));
}

/* It hit the kart it was locked on, which becomes the work area's target;
 * the item goes to its reaction. */
template <class Work>
inline void ItemObject::HitKart(Work *&work)
{
    SayHit(work->driver);
    work->target = ItemTracker_GetTargetKart(this);
    DispatchHit(0, 0, 0);
    HitOffAndReact(ITEM_REACT_HIT_KART);
}

/* After EndHit: the kart it struck itself takes the hit. */
template <class Work>
inline void ItemObject::HitIfDirect(Work *&work)
{
    if (work->directHit != 0) {
        DispatchHit(0, &position, work->target);
    }
}

/* The end of a hit on a kart, taken by it or by its shield: the item keeps
 * whom it struck and goes to its reaction. */
template <class Work>
inline void ItemObject::EndKartHit(Work *&work, int hit)
{
    if (hit == ITEMCOLL_BLOCKED) {
        SayBlocked(work->driver);
    }
    EndHit(&work->target, &work->directHit, hit);
    React(ITEM_REACT_HIT_KART);
}

/* The shield stopped it: the blocked voice, and the item keeps whom it met. */
template <class Work>
inline void ItemObject::SayBlockedHitOff(Work *&work)
{
    SayBlocked(work->driver);
    HitOffKeepTarget(&work->target);
}

/* A hit on a kart (hit: ITEMCOLL_HIT or _BLOCKED): the blocked voice, or the
 * hit itself, at `at`. */
inline void ItemObject::HitOrBlocked(KartDriver *&driver, int hit, Vec *at)
{
    if (hit == ITEMCOLL_BLOCKED) {
        SayBlocked(driver);
    }
    if (hit == ITEMCOLL_HIT) {
        DispatchHit(0, at, 0);
    }
}

/* The same, at the item's own place. */
inline void ItemObject::HitOrBlockedHere(KartDriver *&driver, int hit)
{
    if (hit == ITEMCOLL_BLOCKED) {
        SayBlocked(driver);
    }
    if (hit == ITEMCOLL_HIT) {
        DispatchHit(0, &position, 0);
    }
}

#endif /* GAME_ITEMHITVOICE_H */
