#ifndef GAME_ITEMMOTIONINLINE_H
#define GAME_ITEMMOTIONINLINE_H

/* Changes to an item object's velocity that the item ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/ItemObject.h"
#include "game/GameIds.h"

extern "C" {
extern enum CcClass g_ccClass;
float Vec3_ToYaw(const Vec *v);
void Vec3_Set(Vec *dst, float x, float y, float z);
void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);
void ItemTracker_SetTrackPhase(struct ItemObject *self, int enable);
}

/* Stop the item: zero velocity (Vec3_Set sets a vector). */
static inline void Item_Stop(ItemObject *item)
{
    Vec3_Set(&item->velocity, 0.0f, 0.0f, 0.0f);
}

/* Move the item by one frame of its velocity. */
static inline void Item_Move(ItemObject *item)
{
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
}

/* Add the push of the hit that struck the item to its velocity. */
static inline void Item_ApplyHitImpulse(ItemObject *item)
{
    Vec3_Add_DestFirst(&item->velocity, &item->velocity, &item->hitImpulse);
}

/* Slow the item down to `keep` of its speed over the ground and throw it
 * up at `up`. */
static inline void Item_Bounce(ItemObject *item, float up, float keep)
{
    item->velocity.y = up;
    item->velocity.x *= keep;
    item->velocity.z *= keep;
}

/* The same, slowed down first. */
static inline void Item_SlowAndThrowUp(ItemObject *item, float keep, float up)
{
    item->velocity.x *= keep;
    item->velocity.z *= keep;
    item->velocity.y = up;
}

/* Throw the item up (it was hit): a fixed upward speed, and the ground
 * speed cut to `keep` of what it was. */
static inline void Item_PopUp(ItemObject *item, float keep)
{
    item->velocity.y = 2.0f;
    item->velocity.x *= keep;
    item->velocity.z *= keep;
}

/* Turn the item to face where it is going and take it off the track
 * phase (it now flies freely). */
static inline void Item_FaceVelocityOffTrack(ItemObject *item)
{
    item->rotation.y = Vec3_ToYaw(&item->velocity);
    ItemTracker_SetTrackPhase(item, 0);
}

/* Face the velocity, off the track, for `frames` frames counted down in
 * `*timer` (the tick puts the item back on the track when it runs out). */
static inline void Item_FlyFreeFor(ItemObject *item, unsigned int *timer, unsigned int frames)
{
    Item_FaceVelocityOffTrack(item);
    *timer = frames;
}

/* The other end of Item_FlyFreeFor: puts the item back on the track once
 * `timer` has run out. */
static inline void Item_BackOnTrackAfter(ItemObject *item, unsigned int timer)
{
    if (timer == 0) {
        ItemTracker_SetTrackPhase(item, 1);
    }
}

/* The item was struck: take the hit's push, then throw it up keeping
 * `keep` of its ground speed. */
static inline void Item_KnockUp(ItemObject *item, float keep)
{
    Item_ApplyHitImpulse(item);
    Item_PopUp(item, keep);
}

/* Accelerate the item, with the step and the cap of the current class:
 * 1 and `cap50` in 50cc, 2 and `cap` otherwise. */
static inline void Item_AccelForClass(ItemObject *item, float cap50, float cap)
{
    float step = (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f;
    float speedCap = (g_ccClass == CCCLASS_50) ? cap50 : cap;
    item->AccelClampVelocity(speedCap, step);
}

#endif /* GAME_ITEMMOTIONINLINE_H */
