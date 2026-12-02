#include "game/types/ItemObject.h"
#include "game/types/Vec.h"

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(ItemObject *self, int flag, float a, float b, float c);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(ItemObject *self, void *pos, float a, float b);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(void *dst, void *mtx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern void Item_AccelClampVelocity(ItemObject *self, float speedCap, float range);
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void fn_801B1D5C(void *kart, void *target, int alias, int flag);
extern void fn_801B1660(void *kart, void *target);
extern void fn_801B158C(void *kart, void *target);
extern void fn_801B14B8(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int flag);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(ItemObject *self, Vec *n, int a, int b, float k1, float k2);
extern int Item_AdvanceProjectileSimple(ItemObject *self, void *y, float a, float b);

extern int g_ccClass;

void fn_801094E4(ItemObject *self, unsigned char *sub)
{
    Vec n;
    Vec g;
    Vec apPos;
    Vec apVel;
    Vec se;
    Vec wall;
    float range;
    float speedCap;
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(self, 1, 0.5f, 2.8797927f, 1.6666666f);
            if (FinalLapCoinJump_CheckActiveForObject(*(void **)(sub + 0x98))) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch ((signed char)sub[0xA0]) {
            case 1:
                self->sprite.animated = 1;
                sub[0xA0] = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(self, sub + 0x34, 5.0f, 0.0f);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub[0xA0] = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(sub + 0x34, KartDriver_GetJointByIdx(*(void **)(sub + 0x98), 0xC));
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
            g = self->position;
            ItemObject_GetGroundTypeAt(&g, (float *)(sub + 0x14), 0);
            *(float *)(sub + 0x14) = self->position.y - *(float *)(sub + 0x14);
            *(int *)(sub + 0x8) = 300;
            *(int *)(sub + 0xC) = 0;
            self->subStep++;
        case 1:
            break;
        }
        range = (g_ccClass == 0) ? 1.0f : 2.0f;
        speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
        Item_AccelClampVelocity(self, speedCap, range);
        self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
        Item_DecayVelocityScalar(self, 5.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            fn_801B1D5C(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                fn_801B1660(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            }
            *(void **)(sub + 0x9C) = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                sub[0x1] = 1;
            } else {
                sub[0x1] = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 3:
            fn_801B158C(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            ItemTracker_SetTrackPhase(self, 0);
            *(int *)(sub + 0xC) = 5;
            break;
        case 4:
            fn_801B14B8(*(void **)(sub + 0x98), ItemTracker_GetTargetKart(self));
            *(void **)(sub + 0x9C) = ItemTracker_GetTargetKart(self);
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
        if (*(unsigned int *)(sub + 0xC) == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.1f;
                self->velocity.z *= 0.1f;
                se = self->position;
                SoundMgr_PlaySE_Positional(0xCB, &se, 0);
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
        if (Item_CheckWallCollision(self, &n, 0)) {
            wall = n;
            Item_BounceOffWall(self, &wall, 0xCB, 2, 0.1f, 2.0f);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(self, sub + 0x14, 7.0f, 1.0f)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (*(unsigned int *)(sub + 0x8) == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}
