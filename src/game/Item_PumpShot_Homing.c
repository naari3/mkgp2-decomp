#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_BendVelocityByGroundProbe(void *vel, float *pos, float yaw, float k1, float k2);
extern signed char ItemObject_GetGroundTypeAt(float *pos, float *outGroundY, int flag);
extern void Item_HomingScanAndSteer(ItemObject *self, float *heading, int flag);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern char *DrawEffect_SpawnDirect(void *fn);
extern void TwinSpriteOverlay_Update(void);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, float *pos, int flag);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern float Vec3_ToYaw(float *v);
extern void GetSpawnPosition(float *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, void *out, void *out2);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, float *anchor);
extern int g_ccClass;

void Item_PumpShot_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallN;
    Vec wallPos;
    Vec bendPos;
    Vec posCopy;
    Vec sePos;
    Vec localPos;
    Vec localVel;
    Vec sePos4;
    Vec sePos7;
    float range;
    float speedCap;
    int collision;
    char *e;

    switch (self->step) {
    case 0:
        speedCap = (g_ccClass == 0) ? 12.0f : 17.0f;
        bendPos = self->position;
        Item_BendVelocityByGroundProbe(&self->velocity, (float *)&bendPos, self->rotation.y, speedCap, 0.0f);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->step++;
    case 1:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == 0) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == 0) ? 12.0f : 17.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    Item_DecayVelocityScalar(self, 3.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (collision == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
        sub->target = ItemTracker_GetTargetKart(self);
        if (collision == 1) {
            ItemHit_Dispatch(self, 0, 0, 0);
            if (sub->target->visible_238 != 0) {
                e = DrawEffect_SpawnDirect(TwinSpriteOverlay_Update);
                *(void **)(e + 0x11c) = sub->target;
            }
        }
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        sePos = self->position;
        SoundMgr_PlaySE_Positional(0xd1, (float *)&sePos, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 0;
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
            GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
            sePos4 = self->position;
            SoundMgr_PlaySE_Positional(0xd1, (float *)&sePos4, 0);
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
    if (Item_CheckWallCollision(self, &wallN, &wallPos) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->rotation.y = Vec3_ToYaw((float *)&wallN);
        sePos7 = self->position;
        SoundMgr_PlaySE_Positional(0xd1, (float *)&sePos7, 0);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = 3;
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
