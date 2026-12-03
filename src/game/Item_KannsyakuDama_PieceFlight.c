#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/ItemBendParam.h"

extern float KartFxParam_GetConst1p5(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void KartDriver_TransformWorldToLocalY0(void *dst, Vec *src, void *kart);
extern float Vec3_ToYaw(void *v);
extern void Item_BendVelocityByGroundProbe(void *vel, Vec *pos, float yaw, float speed, float pitch);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern void ItemHit_Dispatch(ItemObject *self, int a, int b, int c);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void Item_ComputeBiasedTargetPos(void *dst, Vec *pos, void *target);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *n, int a, int b);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, Vec *n);
extern float Item_ProbeForwardGroundPitch(Vec *pos, float yaw, float a, float b);
extern void Vec3_OrthoProjectThenScaleByLen(void *dst, Vec *v, Vec *n);
extern void Vec3_Scale(float k, void *dst, void *src);
extern float Vec3_Magnitude_Wrapper(void *v);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int id, int flag);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(ItemObject *self);

extern ItemBendParam g_kannsyakuDamaPieceBends[7];

void Item_KannsyakuDama_PieceFlight(ItemObject *self, ItemWorkCommon *sub)
{
    Vec n;
    Vec local;
    Vec bend;
    Vec apPos;
    Vec apVel;
    Vec bias;
    Vec wall;
    Vec gpos;
    Vec ppos;
    Vec vel;
    Vec nrm2;
    float gy;
    int hit;
    float pitch;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:

    switch (self->subStep) {
    case 0:
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 0.8f * KartFxParam_GetConst1p5(sub->driver);
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 0xC));
        local = self->position;
        KartDriver_TransformWorldToLocalY0(&self->position, &local, sub->driver);
        bend = self->position;
        Item_BendVelocityByGroundProbe(&self->velocity, &bend, Vec3_ToYaw(&sub->dir), 5.0f,
                                       g_kannsyakuDamaPieceBends[self->variant].a);
        Vec2_RotateY(&self->velocity, &self->velocity, g_kannsyakuDamaPieceBends[self->variant].b);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        sub->timers[0] = 900;
        ItemHitRegistry_AddEntry(self);
        sub->timers[1] = 0;
        self->subStep++;
    case 1:
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        break;
    case 2:
        break;
    }

    Item_DecayVelocityScalar(self, 2.0f);
    hit = ItemCollision_Check(self);
    switch (hit) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
    case 2:
        if (hit == 2) {
            RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        }
    case 3:
        if (hit == 3) {
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        }
        if (self->subStep == 1 && hit == 3) {
            sub->homing = 0;
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        }
        if (hit == 1) {
            ItemHit_Dispatch(self, 0, 0, 0);
        }
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        bias = self->position;
        Item_ComputeBiasedTargetPos(&self->position, &bias, sub->target);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 4:
        RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 3;
        return;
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
    if (self->subStep == 1) {
        if (Item_CheckWallCollision(self, &n, 0)) {
            wall = n;
            Item_BounceOffWall(0.2f, 0.0f, self, &wall, 0, 0);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
        }
        gpos = self->position;
        if (ItemObject_GetGroundTypeAt(&gpos, &gy, &n)) {
            if (self->position.y < 1.5f * self->scale + gy) {
                self->position.y = 1.5f * self->scale + gy;
                ppos = self->position;
                pitch = Item_ProbeForwardGroundPitch(&ppos, self->rotation.y, 1.0f,
                                                     1.5f * self->scale);
                GetSpawnPosition(&n, 0.0f, 1.0f, 0.0f);
                Vec2_RotateX(&n, &n, pitch);
                Vec2_RotateY(&n, &n, self->rotation.y);
                nrm2 = n;
                vel = self->velocity;
                Vec3_OrthoProjectThenScaleByLen(&self->velocity, &vel, &nrm2);
                Vec3_Scale(0.5f, &self->velocity, &self->velocity);
                if (Vec3_Magnitude_Wrapper(&self->velocity) < 1.0f) {
                    GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                    self->subStep = 2;
                }
            }
        } else {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
    }
    if (ItemHitRegistry_RemoveEntry(self, (int)sub->timers[0], 0)) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
        SpriteSlot_Container_Free(self);
    }
    }
}
