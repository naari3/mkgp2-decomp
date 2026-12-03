#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int enable);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void Item_SpawnGroundExplosionAndFX(ItemObject *self);
extern float Vec3_Magnitude_Wrapper(void *v);
extern void Vec3_Scale(float s, void *dst, void *src);
extern signed char ItemObject_GetGroundTypeAt(float *pos, float *outGroundY, int flag);
extern void *DrawEffect_SpawnDirect(void *fn);
extern void Effect_Res76_MatrixSource_Init(void);
extern float Vec3_ToPitch(void *v);
extern int ItemCollision_Check(ItemObject *self);
extern int ItemAlias_HitRemapLookup(int itemId);
extern void RaceVoice_OnItemHitKart(void *driver, void *target, int remap, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void Item_ComputeYawRelativeApproach(float *vel, void *target, float *pos, float *outVel);
extern float Vec3_ToYaw(float *v);
extern void GetSpawnPosition(float *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, float *out, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, float *anchor);
extern int g_ccClass;

void fn_8010B664(ItemObject *self, ItemWorkCommon *sub)
{
    Vec posCopy;
    Vec localPos;
    Vec localVel;
    float speed;
    float mag;
    int collision;

    switch (self->step) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 0;
        self->sprite.castShadow = 1;
        Item_SpawnGroundExplosionAndFX(self);
        speed = (g_ccClass == 0) ? 3e+01f : 4e+01f;
        mag = 1.0f / Vec3_Magnitude_Wrapper(&self->velocity);
        Vec3_Scale(mag * speed, &self->velocity, &self->velocity);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 1.5f;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt((float *)&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 0;
        sub->timers[1] = 3;
        sub->fx = DrawEffect_SpawnDirect(Effect_Res76_MatrixSource_Init);
        self->step++;
    case 1:
        break;
    }
    self->rotation.x = Vec3_ToPitch(&self->velocity);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                    (short)ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (collision == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
    case 4:
        if (collision == 4) {
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
        }
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (collision == 1) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
        if (collision != 4) {
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        }
        self->state = 2;
        self->step = 0;
        self->mode = 3;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        localVel = self->velocity;
        localPos = self->position;
        Item_ComputeYawRelativeApproach(&self->velocity.x, ItemTracker_GetTargetKart(self),
                                        (float *)&localPos, (float *)&localVel);
        self->rotation.y = Vec3_ToYaw(&self->velocity.x);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[0] = 5;
        break;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[0] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (sub->timers[1] == 0 && (signed char)self->hitState == 0) {
        self->hitState = 1;
    }
    if ((int)self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 4;
        return;
    }
    if (Item_CheckWallCollision(self, 0, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        GetSpawnPosition(&self->velocity.x, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 9;
    }
}
