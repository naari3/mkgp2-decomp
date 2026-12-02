#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern signed char ItemObject_GetGroundTypeAt(float *pos, float *outGroundY, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void fn_801B129C(float *pos);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern void fn_801B1D5C(void *driver, void *target, int remap, int flag);
extern void fn_801B1660(void *driver, void *target);
extern void fn_801B158C(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern void *ItemObject_AllocFromPool(void (*fn)(void));
extern void KartPair3ArmUpdate(void);
extern void EffectActor_BindKartTargetPair(void *o, void *a, void *b);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern float Vec3_ToYaw(float *v);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, float *pos, int flag);
extern void Vec3_Add_DestFirst(float *dst, float *a, float *b);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern void Item_BounceOffWall(ItemObject *self, float *normal, int se, int flag, float k1, float k2);
extern int Item_AdvanceProjectileSimple(ItemObject *self, float *anchor, float k1, float k2);
extern int g_ccClass;

void fn_8011A184(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    Vec sePos3;
    Vec sePos4;
    Vec wallVec;
    Vec sePos7;
    float range;
    void *o;
    float speedCap;

    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case 1:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == 0) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    fn_801B129C(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
    switch (ItemCollision_Check(self)) {
    case 1:
        fn_801B1D5C(sub->driver, ItemTracker_GetTargetKart(self), 0x94, 0);
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        if (sub->target->visible_238 != 0) {
            o = ItemObject_AllocFromPool(KartPair3ArmUpdate);
            EffectActor_BindKartTargetPair(o, sub->driver, sub->target);
        }
        if (sub->target->visible_238 == 0) {
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        }
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    case 2:
        fn_801B1660(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->velocity.x *= 0.2f;
        self->velocity.z *= 0.2f;
        self->velocity.y = 2.0f;
        self->state = 2;
        self->step = 0;
        self->mode = 1;
        return;
    case 3:
        fn_801B158C(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        localVel = self->velocity;
        localPos = self->position;
        Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                        (float *)&localPos, (float *)&localVel);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        sePos3 = self->position;
        SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos3, 0);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((int)self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if ((int)self->hitSource == 1) {
            Vec3_Add_DestFirst(&self->velocity.x, &self->velocity.x, &self->hitImpulse.x);
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->velocity.y = 2.0f;
            sePos4 = self->position;
            SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos4, 0);
            self->state = 2;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 6;
        return;
    }
    if (Item_CheckWallCollision(self, (float *)&wallResult, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        wallVec = wallResult;
        Item_BounceOffWall(self, (float *)&wallVec, 0, 0, 0.2f, 2.0f);
        sePos7 = self->position;
        SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos7, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(self, &sub->u14.groundY, 7.0f, 1.0f) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    ItemTracker_ReleaseLock(self);
    self->hitState = 0;
    self->state = 2;
    self->step = 0;
    self->mode = 5;
}
