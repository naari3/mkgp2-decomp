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
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern float Vec3_ToYaw(float *v);
extern void GetSpawnPosition(float *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, float *anchor);
extern void RaceVoice_OnItemMove(float *pos);
extern void Vec3_Add_DestFirst(float *dst, float *a, float *b);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, float *pos, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, float *normal, int se, int flag);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int a, float f);
extern int g_ccClass;



void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec posCopy;
    Vec sePos2;
    Vec localPos;
    Vec localVel;
    Vec sePos;
    Vec wallVec;
    float range;
    float speedCap;
    int collision;

    switch (self->subStep) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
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
    RaceVoice_OnItemMove(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (collision == 1) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 2:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->velocity.x *= 0.6f;
        self->velocity.z *= 0.6f;
        self->velocity.y = 2.0f;
        sePos2 = self->position;
        SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos2, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 1;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        localVel = self->velocity;
        localPos = self->position;
        Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                        (float *)&localPos, (float *)&localVel);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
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
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.1f;
            self->velocity.z *= 0.1f;
            sePos = self->position;
            SoundMgr_PlaySE_Positional(0xcb, (float *)&sePos, 0);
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
        Item_BounceOffWall(0.1f, 2.0f, self, (float *)&wallVec, 0xcb, 2);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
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
    self->velocity.y = 2.0f;
    self->velocity.x *= 0.1f;
    self->velocity.z *= 0.1f;
    self->state = 2;
    self->step = 0;
    self->mode = 5;
}
