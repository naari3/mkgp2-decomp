#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern float Vec3_ToYaw(void *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *n, int a, int b);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern int g_ccClass;

void Item_Pooka_HeldThrown(ItemObject *self, ItemWorkCommon *sub)
{
    Vec g;
    Vec apPos;
    Vec apVel;
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(2.0f, 2.8797927f, 1.2f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 2.0f);
            g = self->position;
            ItemObject_GetGroundTypeAt(&g, &sub->u18.f, 0);
            sub->u18.f = self->position.y - sub->u18.f;
            sub->u1C.scaleRatio = self->scale / sub->u14.f;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, g_ccClass == 0 ? 12.0f : 17.0f,
                                    g_ccClass == 0 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            sub->u14.f += 0.3f;
            if (5.0f < sub->u14.f) {
                sub->u14.f = 5.0f;
            }
            break;
        }
        sub->u1C.scaleRatio = 0.9f * sub->u1C.scaleRatio + 0.1f;
        self->scale = sub->u1C.scaleRatio * sub->u14.f;
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (hit == 4) {
                RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
            }
            if (hit != 4) {
                self->state = 2;
                self->step = 0;
                self->mode = 0;
            } else {
                self->state = 2;
                self->step = 0;
                self->mode = 3;
            }
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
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
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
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
        if (Item_CheckWallCollision(self, 0, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(2.0f * self->scale + 7.0f, 1.0f, self, &sub->u18.f) &&
            self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}
