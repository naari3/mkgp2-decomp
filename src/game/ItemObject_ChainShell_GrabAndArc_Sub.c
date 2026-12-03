/* ItemObject_ChainShell_GrabAndArc_Sub (0x800E55E4): chain shell (Wanwan)
 * held in the character's hand, then thrown. Thrown it homes in and lunges;
 * sub->phase is its phase (0 thrown, 1 lunging, 2 falling, 3 planted with a
 * smoke ring). Hits steal or knock the target per the ItemCollision result,
 * walls bounce it, and a planted shell ends when its hit entry expires. */
#include "game/types/ItemObject.h"
#include "game/types/ChainShellWork.h"
#include "game/types/Vec.h"

extern int g_ccClass;
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(Vec *out, void *mtx);
extern float Vec3_ToYaw(const Vec *v);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void Vec3_Add_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float x, float y, float z, ItemObject *self, int a);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outGroundY, int mode);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(Vec *pos);
extern void Item_HomingScanAndSteer(ItemObject *self, float *yaw, int mode);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int entryId, int mode);
extern unsigned char *DrawEffect_SpawnDirect(void (*callback)(unsigned char *));
extern void Effect_SmokeRing3_Update(unsigned char *self);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(unsigned int itemId);
extern void RaceVoice_OnItemHitKart(void *a, void *kart, int remapId, int flag);
extern void RaceVoice_OnItemBlocked(void *driver, void *target);
extern void RaceVoice_OnItemResult3(void *driver, void *target);
extern void RaceVoice_OnItemResult4(void *driver, void *target);
extern void Item_ComputeYawRelativeApproach(Vec *vel, void *kart, Vec *pos, Vec *prevVel);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern int Item_CheckWallCollision(ItemObject *self, Vec *outNormal, int mode);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *normal, int se, int flag);
extern int Item_AdvanceProjectileSimple(float k1, float k2, ItemObject *self, float *anchor);
extern int Item_AdvanceFallingDrop(ItemObject *self, float f, int *out, int a);
extern void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, int kind);


void ItemObject_ChainShell_GrabAndArc_Sub(ItemObject *self, ChainShellWork *sub)
{
    Vec normal;
    Vec ground;
    Vec pos3;
    Vec prevVel;
    Vec se1;
    Vec se2;
    Vec nc;
    Vec hitPos;
    Vec vel;
    int landed;
    int res;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(0.0f, -0.52359867f, 0.7f, self, 1);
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
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->u34.anchor);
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
                Mtx44_GetTranslation_RowMajor(&sub->u34.anchor, KartDriver_GetJointByIdx(sub->driver, 12));
            }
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
            ground = self->position;
            ItemObject_GetGroundTypeAt(&ground, &sub->u18.height, 0);
            sub->u18.height = self->position.y - sub->u18.height;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            sub->phase = 0;
            self->subStep++;
            self->mode = 0;
        case 1:
            switch (self->sprite.anim) {
            case 1:
                if (self->sprite.state == 1) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                    SpriteSlot_SetScale(&self->sprite, 1.0f);
                }
                break;
            case 2:
                if (self->sprite.state == 1) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
                    SpriteSlot_SetScale(&self->sprite, 1.0f);
                    sub->phase = 1;
                }
                break;
            }
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            if (sub->phase == 1) {
                Item_AccelClampVelocity(self, (g_ccClass == 0) ? 17.0f : 22.0f, (g_ccClass == 0) ? 1.0f : 2.0f);
                RaceVoice_OnItemMove(&self->position);
            }
            if (sub->timers[0] == 0) {
                self->subStep = 2;
                self->mode = 0;
            }
            break;
        case 2:
            switch (self->mode) {
            case 0:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 2.0f);
                sub->phase = 2;
                self->mode++;
            case 1:
                self->velocity.y += -0.1f;
                break;
            }
            break;
        case 3:
            switch (self->mode) {
            case 0:
                sub->timers[0] = 900;
                sub->phase = 3;
                ItemHitRegistry_AddEntry(self);
                sub->smoke = DrawEffect_SpawnDirect(Effect_SmokeRing3_Update);
                if (sub->smoke != 0) {
                    Vec3_Copy((Vec *)(sub->smoke + 0x8C), &self->position);
                }
                self->mode++;
            case 1:
                if (self->sprite.state == 1) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 5, 0.0f);
                    SpriteSlot_SetScale(&self->sprite, 1.0f);
                }
                break;
            }
            break;
        }

        Item_DecayVelocityScalar(self, 1.0f);
        res = ItemCollision_Check(self);
        switch (res) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (res == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 3:
            if (res == 3) {
                RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if ((sub->phase == 0 || sub->phase == 1) && res == 3) {
                sub->approach = 0;
                prevVel = self->velocity;
                pos3 = self->position;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &pos3, &prevVel);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                sub->timers[1] = 5;
                break;
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            se1 = self->position;
            SoundMgr_PlaySE_Positional(0xCB, &se1, 0);
            if (sub->smoke != 0) {
                *(signed char *)(sub->smoke + 0xC9) = 1;
            }
            sub->smoke = 0;
            if (sub->phase == 0 || sub->phase == 1) {
                sub->rebound = 1;
            } else {
                sub->rebound = 0;
            }
            if (res == 1) {
                sub->phase = 1;
            } else {
                sub->phase = 0;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 4:
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (sub->smoke != 0) {
                *(signed char *)(sub->smoke + 0xC9) = 1;
            }
            sub->smoke = 0;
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
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (sub->smoke != 0) {
                *(signed char *)(sub->smoke + 0xC9) = 1;
            }
            sub->smoke = 0;
            if ((int)self->hitSource == 1) {
                se2 = self->position;
                SoundMgr_PlaySE_Positional(0xCB, &se2, 0);
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
                self->state = 2;
                self->step = 0;
                self->mode = 4;
            } else {
                self->state = 2;
                self->step = 0;
                self->mode = 6;
            }
            return;
        }
        if (sub->phase != 3 && Item_CheckWallCollision(self, &normal, 0) != 0) {
            nc = normal;
            Item_BounceOffWall(0.2f, 0.0f, self, &nc, 0xCB, 2);
            if (sub->phase == 0 || sub->phase == 1) {
                self->subStep = 2;
                self->mode = 0;
                return;
            }
        }
        if (sub->phase != 3) {
            if (sub->phase == 0 || sub->phase == 1) {
                res = Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &sub->u18.height);
            } else {
                res = Item_AdvanceFallingDrop(self, 0.0f, &landed, 0);
                if (landed != 0) {
                    vel = self->velocity;
                    hitPos = self->position;
                    DrawEffect_ItemHitBurst_Spawn(&hitPos, &vel, 2);
                    self->velocity.x *= 0.8f;
                    self->velocity.y *= -0.3f;
                    self->velocity.z *= 0.8f;
                    if (Vec3_Magnitude_Wrapper(&self->velocity) < 1.0f) {
                        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                        self->subStep = 3;
                        self->mode = 0;
                        return;
                    }
                }
            }
            if (res == 0 && sub->phase != 0) {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                self->state = 2;
                self->step = 0;
                self->mode = 9;
                return;
            }
        }
        if (sub->phase == 3) {
            if (ItemHitRegistry_RemoveEntry(self, sub->timers[0], 0)) {
                ItemTracker_ReleaseLock(self);
                self->hitState = 0;
                if (sub->smoke != 0) {
                    *(signed char *)(sub->smoke + 0xC9) = 1;
                }
                sub->smoke = 0;
                self->state = 3;
                self->step = 0;
                self->mode = 5;
            }
        }
        break;
    }
}
