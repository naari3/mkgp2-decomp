#ifndef GAME_ITEMHITINLINE_H
#define GAME_ITEMHITINLINE_H

/* Switching an item object's hit detection, as the item ticks write it
 * (ItemObject::hitState, ITEMHIT_*; the tracker lock of
 * game/ItemTracker.h). In their own header so that only their users
 * carry the inlines. */

#include "game/types/ItemObject.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/ItemStateInline.h"
#include "game/ItemMotionInline.h"

/* Take the tracker lock and start hitting. */
inline void ItemObject::HitOn()
{
    ItemTracker_AcquireLock(this);
    ItemTracker_SetTrackPhase(this, 1);
    hitState = ITEMHIT_ACTIVE;
}

/* Give the tracker lock back and stop hitting. */
inline void ItemObject::HitOff()
{
    ItemTracker_ReleaseLock(this);
    hitState = ITEMHIT_OFF;
}

/* Arm the item out on the course: start hitting and cast a shadow. */
inline void ItemObject::HitOnWithShadow()
{
    HitOn();
    sprite.castShadow = 1;
}

/* A dropped item starts to slide, for 10 frames, and hits from now on until
 * the laid item registry drops it (the 900 it sets is never tested). */
template <class Work>
inline void ItemObject::BeginSlide(Work *&work)
{
    HitOnWithShadow();
    work->timers[0] = 900;
    work->timers[1] = 0;
    work->timers[2] = 10;
    work->phase = 0.0f;
    subStep++;
    RegisterLaid();
}

/* Stop hitting and stop moving. */
inline void ItemObject::HitOffAndStop()
{
    HitOff();
    Stop();
}

/* Stop hitting and go to reaction `mode`. */
inline void ItemObject::HitOffAndReact(int mode)
{
    HitOff();
    React(mode);
}

/* The item meets something that stops it: it no longer hits, stands still and
 * goes to the reaction `reaction`. */
inline void ItemObject::StopAndReact(int reaction)
{
    HitOffAndStop();
    React(reaction);
}

/* The chase is over once its time has run out. */
inline void ItemObject::TimeOutChase(unsigned int &timer)
{
    if (timer == 0 && subStep == ITEM_CHASE_RUN) {
        HitOffAndReact(ITEM_REACT_TIMEOUT);
    }
}

/* The item gives up once its time has run out. */
inline void ItemObject::TimeOut(unsigned int &timer)
{
    if (timer == 0) {
        HitOffAndReact(ITEM_REACT_TIMEOUT);
    }
}

/* Something struck the item: react to another item or to a kart. */
inline void ItemObject::ReactToHit()
{
    if (hitSource == ITEMHIT_SRC_ITEM) {
        React(ITEM_REACT_ITEM_HIT);
    } else {
        React(ITEM_REACT_TORNADO);
    }
}

/* The same, stopping the item when another item struck it. */
inline void ItemObject::ReactToHitStopping()
{
    if (hitSource == ITEMHIT_SRC_ITEM) {
        Stop();
        React(ITEM_REACT_ITEM_HIT);
        return;
    }
    React(ITEM_REACT_TORNADO);
}

/* The hit is over: keep the kart the tracker was locked on in `target`,
 * then give the lock back and stop hitting. */
inline void ItemObject::HitOffKeepTarget(struct KartDriver **target)
{
    *target = ItemTracker_GetTargetKart(this);
    HitOff();
}

/* The item reached the kart it was locked on: tell the announcer
 * (`*driver` used it on that kart; read after the tracker, as the item
 * ticks do), keep that kart in `target`, give the lock back and stop
 * hitting. */
inline void ItemObject::ReportHitKeepTarget(struct KartDriver **driver, struct KartDriver **target)
{
    RaceVoice_OnItemHeld(*driver, ItemTracker_GetTargetKart(this));
    HitOffKeepTarget(target);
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
inline void ItemObject::EndHit(struct KartDriver **target, unsigned char *directHit, int hit)
{
    HitOffKeepTarget(target);
    Item_NoteDirectHit(directHit, hit);
}

/* The item reached a kart: hits it (unless what the kart held stopped it),
 * keeps the kart in `target` and stops hitting. */
inline void ItemObject::StrikeAndEnd(int hit, struct KartDriver **target, signed char noEffect, Vec *pos)
{
    if (hit == ITEMCOLL_HIT) {
        DispatchHit(noEffect, pos, 0);
    }
    HitOffKeepTarget(target);
}

/* The kart it struck keeps the item, which goes to the kart. */
template <class Work>
inline void ItemObject::TetherToKart(Work *&work)
{
    ReportHitKeepTarget(&work->driver, &work->target);
    React(ITEM_REACT_TETHER);
}

/* A rolling item stops hitting and rolling, sound included, and goes to its
 * reaction. */
template <class Work>
inline void ItemObject::StopRolling(Work *&work, int reaction)
{
    HitOff();
    work->StopRollSE();
    React(reaction);
}

#endif /* GAME_ITEMHITINLINE_H */
