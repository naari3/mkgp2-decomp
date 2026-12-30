#ifndef GAME_ITEMMOTIONINLINE_H
#define GAME_ITEMMOTIONINLINE_H

/* Changes to an item object's velocity that the item ticks repeat. In
 * their own header so that only their users carry the inlines. */

#include "game/types/ItemObject.h"
#include "game/clGame.h"
#include "game/MathLib.h"
#include "game/ItemTracker.h"
#include "game/GameIds.h"
#include "game/AngleTurnInline.h"
#include "game/DegToRad.h"
#include "game/voice/RaceVoice.h"

/* Stop the item: zero velocity (Vec3_Set sets a vector). */
inline void ItemObject::Stop()
{
    Vec3_Set(&velocity, 0.0f, 0.0f, 0.0f);
}

/* Move the item by one frame of its velocity. */
inline void ItemObject::Move()
{
    Vec3_Add_DestFirst(&position, &position, &velocity);
}

/* Add the push of the hit that struck the item to its velocity. */
inline void ItemObject::ApplyHitImpulse()
{
    Vec3_Add_DestFirst(&velocity, &velocity, &hitImpulse);
}

/* Slow the item down to `keep` of its speed over the ground and throw it
 * up at `up`. */
inline void ItemObject::Bounce(float up, float keep)
{
    velocity.y = up;
    velocity.x *= keep;
    velocity.z *= keep;
}

/* The same, slowed down first. */
inline void ItemObject::SlowAndThrowUp(float keep, float up)
{
    velocity.x *= keep;
    velocity.z *= keep;
    velocity.y = up;
}

/* Throw the item up (it was hit): a fixed upward speed, and the ground
 * speed cut to `keep` of what it was. */
inline void ItemObject::PopUp(float keep)
{
    Bounce(2.0f, keep);
}

/* Turns the item to face where it is going. */
inline void ItemObject::FaceVelocity()
{
    rotation.y = Vec3_ToYaw(&velocity);
}

/* Turn the item to face where it is going and take it off the track
 * phase (it now flies freely). */
inline void ItemObject::FaceVelocityOffTrack()
{
    rotation.y = Vec3_ToYaw(&velocity);
    ItemTracker_SetTrackPhase(this, 0);
}

/* Face the velocity, off the track, for `frames` frames counted down in
 * `*timer` (the tick puts the item back on the track when it runs out). */
inline void ItemObject::FlyFreeFor(unsigned int *timer, unsigned int frames)
{
    FaceVelocityOffTrack();
    *timer = frames;
}

/* The other end of FlyFreeFor: puts the item back on the track once
 * `timer` has run out. */
inline void ItemObject::BackOnTrackAfter(unsigned int timer)
{
    if (timer == 0) {
        ItemTracker_SetTrackPhase(this, 1);
    }
}

/* The item was struck: take the hit's push, then throw it up keeping
 * `keep` of its ground speed. */
inline void ItemObject::KnockUp(float keep)
{
    ApplyHitImpulse();
    PopUp(keep);
}

/* Accelerate the item, with the step and the cap of the current class:
 * 1 and `cap50` in 50cc, 2 and `cap` otherwise. */
inline void ItemObject::AccelForClass(float cap50, float cap)
{
    AccelClampVelocity(g_ccClass == CCCLASS_50 ? cap50 : cap, g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
}

/* One frame of a rolling egg or barrel: falls, speeds up, turns over and
 * faces where it goes. */
inline void ItemObject::RollOn()
{
    velocity.y += -0.2f;
    AccelForClass(12.0f, 17.0f);
    RaceVoice_OnItemMove(&position);
    Angle_TurnBy(rotation.x, 15.0f);
    rotation.y = AngleStepTowards_Shortest(rotation.y, Vec3_ToYaw(&velocity), DEG_TO_RAD(10.0f));
}

/* One frame of a thrown item that runs along the ground: speeds up, with
 * its voice line. */
inline void ItemObject::RunOn()
{
    AccelForClass(17.0f, 22.0f);
    RaceVoice_OnItemMove(&position);
}

/* One frame of a homing item in the air: falls and turns to its target. */
inline void ItemObject::FallAndSteer()
{
    velocity.y += -0.1f;
    HomingScanAndSteer(&rotation.y, 1);
}

/* Locks the item's tracker on its target and puts the item on the track. */
inline void ItemObject::BeginTracking()
{
    ItemTracker_AcquireLock(this);
    ItemTracker_SetTrackPhase(this, 1);
}

/* Turns probe by yaw and moves it to stand off origin. */
static inline void TurnAndMove(Vec &probe, float yaw, Vec &origin) {
    Vec2_RotateY(&probe, &probe, yaw);
    Vec3_Add_DestFirst(&probe, &probe, &origin);
}

/* A rolling item on a slope to the side (`tilt`) of more than 15 degrees
 * turns downhill. */
static inline void Item_TurnDownSlope(ItemObject *self, const float &tilt)
{
    if (DEG_TO_RAD(15.0f) < Math_FAbs(tilt)) {
        if (0.0f < tilt) {
            Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(tilt - DEG_TO_RAD(15.0f)));
        } else {
            Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(DEG_TO_RAD(15.0f) + tilt));
        }
    }
}

/* Where the item is as seen from the kart, for Item_StayBesideKart. */
static inline void Item_SetOffsetFromKart(ItemObject *self, KartDriver *kart, Vec &offset, Vec &kartPos)
{
    kart->GetRootPosition(&kartPos);
    Vec3_Subtract_DestFirst(&offset, &self->position, &kartPos);
}

/* Puts the item where it was beside the kart it hit: `offset` from the kart. */
static inline void Item_StayBesideKart(ItemObject *self, KartDriver *kart, const Vec &offset, Vec &kartPos)
{
    kart->GetRootPosition(&kartPos);
    Vec3_Add_DestFirst(&self->position, &kartPos, &offset);
}

#endif /* GAME_ITEMMOTIONINLINE_H */
