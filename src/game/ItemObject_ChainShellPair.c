#include "game/DrawEffectAccess.h"
#include "game/types/ItemObject.h"
#include "game/types/ChainShellWork.h"
#include "game/types/Vec.h"
#include "game/types/ChainScaleKey.h"

/* ItemObject_ChainShell_BoundOrbit_Sub (0x800E5380): per-frame motion of a
 * chain shell bound to a kart. State 0 picks a hit rebound or captures the
 * launch offset, state 1 slides along the bound direction, state 2 bounces
 * up once and then fades out. The world position is always the kart
 * position plus the stored offset. */

extern void Item_PrepareHitRebound(ItemObject *self, Vec *offset, Vec *vel, unsigned int *timer);
extern void Vec3_AddNormalizedXZ(ItemObject *self, Vec *dst, Vec *dir);
extern void ItemHit_Dispatch(ItemObject *self, int kind, Vec *pos, void *kart);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

extern void GetSpawnPosition(Vec *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float f);
extern void SpriteSlot_SetScale(void *slot, float s);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);

static void ChainShell_OrbitBack(ItemObject *self, ChainShellWork *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        Vec3_Subtract_DestFirst(&sub->u34.anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->u34.anchor, sub->timers[0], 0.52359867f, 0.26179934f) != 0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void ChainShell_TetherToKart(ItemObject *self, ChainShellWork *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->groundY = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->groundY) != 0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

void ItemObject_ChainShell_BoundOrbit_Sub(ItemObject *self, ChainShellWork *w)
{
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
    switch (self->step) {
    case 0:
        if (w->rebound) {
            Item_PrepareHitRebound(self, &w->offset, &w->u34.vel, &w->timers[0]);
            self->step = 1;
            self->subStep = 0;
        } else {
            Vec3_Copy(&w->u34.vel, &self->velocity);
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &kartPos);
            self->step = 2;
            self->subStep = 0;
        }
        break;
    case 1: {
        Vec dir = w->u34.vel;
        Vec3_AddNormalizedXZ(self, &w->offset, &dir);
        if (w->timers[0] == 0) {
            self->step = 2;
            self->subStep = 0;
        }
        break;
    }
    case 2:
        switch (self->subStep) {
        case 0:
            if (w->phase) {
                ItemHit_Dispatch(self, 0, &self->position, w->target);
            }
            w->u34.vel.y = 2.0f;
            w->u34.vel.x *= 0.02f;
            w->u34.vel.z *= 0.02f;
            w->timers[0] = 10;
            self->subStep++;
        case 1:
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        w->u34.vel.y += (-0.1f);
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->u34.vel);
        self->rotation.x = BuildOrientationFromYaw(0.052359864f + self->rotation.x);
        break;
    }
    Vec3_Add_DestFirst(&self->position, &kartPos, &w->offset);
    Item_DecayVelocityScalar(self, 1.0f);
    if (FinalLapCoinJump_CheckActiveForObject(w->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

/* ItemObject_ChainShell_GrabAndArc_Sub (0x800E55E4): chain shell (Wanwan)
 * held in the character's hand, then thrown. Thrown it homes in and lunges;
 * sub->phase is its phase (0 thrown, 1 lunging, 2 falling, 3 planted with a
 * smoke ring). Hits steal or knock the target per the ItemCollision result,
 * walls bounce it, and a planted shell ends when its hit entry expires. */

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
extern void ItemHitRegistry_AddEntry(ItemObject *self);
extern unsigned char ItemHitRegistry_RemoveEntry(ItemObject *self, int entryId, int mode);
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
                sub->smoke = (void *)DrawEffect_SpawnDirect(Effect_SmokeRing3_Update);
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

/* ItemObject_Tick_Kind2d_ChainShellPair (0x800E5FC0): chain shell (Wanwan)
 * with its two chain children. State 1 runs the hold/throw logic
 * (ItemObject_ChainShell_GrabAndArc_Sub); state 2 plays the ending picked
 * by the end code in 0xCB (orbit the bound kart, tether back, fall and fade
 * out). Every frame the children follow the parent's null joint, scaled by
 * a keyframe curve of the parent's animation. */

static const char sChainJointName[] = "item_null_joint_joint"; /* .rodata */
/* Scale curves of the two chain children (.data). */
ChainScaleKey ItemObject_Tick_Kind2d_ChainShellPair_data_80421120[2] = {
    { { 0.0f, 10.0f, 14.0f, 24.0f }, { 0.85f, 0.43f, 1.3f, 1.0f } },
    { { 0.0f, 12.0f, 18.0f, 28.0f }, { 0.85f, 0.4f, 1.25f, 1.0f } },
};
extern void ItemObject_NullTick(ItemObject *self);
extern ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(void *slot);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void ItemObject_ChainShell_GrabAndArc_Sub(ItemObject *self, ChainShellWork *sub);
extern void ItemObject_ChainShell_BoundOrbit_Sub(ItemObject *self, ChainShellWork *sub);
extern float BuildOrientationFromYaw(float yaw);
extern void Vec3_Subtract_DestFirst(Vec *out, const Vec *a, const Vec *b);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void JointByName_GetMatrix4x4Transposed(float dst[4][4], void *slot, const char *name);
extern void Matrix4_Identity(float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline void ChainShell_FallAndFade(ItemObject *self, ChainShellWork *sub)
{
    Vec ground;
    Vec probe;
    float groundY;

    switch (self->step) {
    case 0:
        ground = self->position;
        ItemObject_GetGroundTypeAt(&ground, &sub->groundY, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (self->mode == 5) {
        return;
    }
    probe = self->position;
    if (ItemObject_GetGroundTypeAt(&probe, &groundY, 0)) {
        self->position.y = self->position.y + (groundY - sub->groundY);
        sub->groundY = groundY;
    }
    self->velocity.y += -0.1f;
    switch (self->mode) {
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.052359864f);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(0.052359864f + self->rotation.x);
        break;
    }
}

void ItemObject_Tick_Kind2d_ChainShellPair(ItemObject *self)
{
    float m[4][4];
    float s44[4][4];
    ChainShellWork *sub = (ChainShellWork *)(self->work);
    ChainScaleKey *k;
    float s;
    int i;
    int j;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x2D);
        self->sprite.flags = 4;
        for (i = 0; i < 2; i++) {
            sub->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (sub->children[i] != 0) {
                if (i == 0) {
                    SpriteSlot_InitNonLoop(&sub->children[i]->sprite, 0x2E);
                } else {
                    SpriteSlot_InitNonLoop(&sub->children[i]->sprite, 0x2F);
                }
                sub->children[i]->sprite.flags = 4;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->children[i]->sprite, 1);
                sub->children[i]->sprite.animated = 0;
            }
        }
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        ItemObject_ChainShell_GrabAndArc_Sub(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            ItemObject_ChainShell_BoundOrbit_Sub(self, sub);
            break;
        case 3:
            ChainShell_TetherToKart(self, sub);
            break;
        case 4:
            ChainShell_FallAndFade(self, sub);
            break;
        case 6:
            ChainShell_OrbitBack(self, sub);
            break;
        case 9:
            ChainShell_FallAndFade(self, sub);
            break;
        case 5:
            ChainShell_FallAndFade(self, sub);
            break;
        }
        break;
    case 3:
        for (i = 0; i < 2; i++) {
            SpriteSlot_Container_Free(sub->children[i]);
            sub->children[i] = 0;
        }
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    JointByName_GetMatrix4x4Transposed(m, &self->sprite, sChainJointName);
    for (i = 0; i < 2; i++) {
        if (sub->children[i] != 0) {
            sub->children[i]->sprite.animated = self->sprite.animated;
            if (sub->children[i]->sprite.animated) {
                k = &ItemObject_Tick_Kind2d_ChainShellPair_data_80421120[i];
                s = 1.0f;
                switch (self->sprite.anim) {
                case 0:
                case 1:
                    s = k->v[0];
                    break;
                case 2:
                    if (self->sprite.frame <= k->t[0]) {
                        s = k->v[0];
                    } else if (k->t[3] <= self->sprite.frame) {
                        s = k->v[3];
                    } else {
                        for (j = 0; j < 3; j++) {
                            if (k->t[j] <= self->sprite.frame && self->sprite.frame <= k->t[j + 1]) {
                                s = (self->sprite.frame - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) + k->v[j];
                            }
                        }
                    }
                    break;
                default:
                    s = k->v[3];
                    break;
                }
                s *= 1.2f;
                Matrix4_Identity(s44);
                Mtx44_Scale_Uniform(s, s44, s44);
                Matrix4_Multiply(s44, s44, m);
                DbgScene_CopyMatrix3x4Transpose(sub->children[i]->sprite.matrix, s44);
                Vec3_Copy(&sub->children[i]->position, &self->position);
                sub->children[i]->scale = self->scale;
                sub->children[i]->sprite.alpha = self->sprite.alpha;
                SpriteSlot_TickAnim(&sub->children[i]->sprite);
            }
        }
    }
    Timer_Tick(&sub->timers[0]);
    Timer_Tick(&sub->timers[1]);
    Timer_Tick(&sub->timers[2]);
    Timer_Tick(&sub->timers[3]);
}

