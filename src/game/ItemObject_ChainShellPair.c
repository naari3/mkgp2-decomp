#include "game/voice/RaceVoice.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/DrawEffectAccess.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ChainShellWork.h"
#include "game/types/Vec.h"
#include "game/types/ChainScaleKey.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

/* ItemObject_ChainShell_BoundOrbit_Sub (0x800E5380): per-frame motion of a
 * chain shell bound to a kart. State 0 picks a hit rebound or captures the
 * launch offset, state 1 slides along the bound direction, state 2 bounces
 * up once and then fades out. The world position is always the kart
 * position plus the stored offset. */


struct SpriteSlot;
extern void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int frame, float f);
extern void SpriteSlot_SetScale(struct SpriteSlot *slot, float s);

static void ChainShell_OrbitBack(ItemObject *self, ChainShellWork *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        Vec3_Subtract_DestFirst(&sub->u34.anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->u34.anchor, sub->timers[0], 0.5235987f, 0.26179934f) != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void ChainShell_TetherToKart(ItemObject *self, ChainShellWork *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->groundY = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self, &sub->groundY) != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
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
        case ITEM_STEP_SETUP:
            if (w->phase) {
                ItemHit_Dispatch(self, 0, &self->position, w->target);
            }
            w->u34.vel.y = 2.0f;
            w->u34.vel.x *= 0.02f;
            w->u34.vel.z *= 0.02f;
            w->timers[0] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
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

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, int en);
extern void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, int frame, float f);
extern void SpriteSlot_SetScale(struct SpriteSlot *slot, float s);
#include "game/ItemHitRegistry.h"
extern void Effect_SmokeRing3_Update(struct DrawEffect *);
#include "game/ItemAlias.h"
#include "game/types/DrawEffect.h"
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, Vec *pos, int ch);
static inline void SoundMgr_PlaySE_Positional_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_Positional(se, &pos, ch); }
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByValue
extern void DrawEffect_ItemHitBurst_Spawn(Vec *pos, Vec *vel, int kind);
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue

void ItemObject_ChainShell_GrabAndArc_Sub(ItemObject *self, ChainShellWork *sub)
{
    Vec normal;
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
            GabyouItem_BuildLocalTransformFromHandJoint(0.0f, -0.5235987f, 0.7f, self, 1);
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
                self->state = ITEM_STATE_DONE;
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
            ItemObject_GetGroundTypeAt(self->position, &sub->u18.height, 0);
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
                Item_AccelClampVelocity(self, (g_ccClass == CCCLASS_50) ? 17.0f : 22.0f, (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f);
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
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position, self->velocity);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                sub->timers[1] = 5;
                break;
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
            if (sub->smoke != 0) {
                ((DrawEffect *)sub->smoke)->finished = 1;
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
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 0;
            return;
        case 4:
            RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (sub->smoke != 0) {
                ((DrawEffect *)sub->smoke)->finished = 1;
            }
            sub->smoke = 0;
            self->state = ITEM_STATE_REACT;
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
                ((DrawEffect *)sub->smoke)->finished = 1;
            }
            sub->smoke = 0;
            if ((int)self->hitSource == 1) {
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 4;
            } else {
                self->state = ITEM_STATE_REACT;
                self->step = 0;
                self->mode = 6;
            }
            return;
        }
        if (sub->phase != 3 && Item_CheckWallCollision(self, &normal, 0) != 0) {
            Item_BounceOffWall(0.2f, 0.0f, self, normal, 0xCB, 2);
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
                    DrawEffect_ItemHitBurst_Spawn(self->position, vel, 2);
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
                self->state = ITEM_STATE_REACT;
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
                    ((DrawEffect *)sub->smoke)->finished = 1;
                }
                sub->smoke = 0;
                self->state = ITEM_STATE_DONE;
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
ChainScaleKey g_chainShellScaleKeys[2] = {
    { { 0.0f, 10.0f, 14.0f, 24.0f }, { 0.85f, 0.43f, 1.3f, 1.0f } },
    { { 0.0f, 12.0f, 18.0f, 28.0f }, { 0.85f, 0.4f, 1.25f, 1.0f } },
};
extern void SpriteSlot_InitNonLoop(struct SpriteSlot *slot, int animId);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(struct SpriteSlot *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(struct SpriteSlot *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(struct SpriteSlot *slot);
extern void ItemObject_ChainShell_GrabAndArc_Sub(ItemObject *self, ChainShellWork *sub);
extern void ItemObject_ChainShell_BoundOrbit_Sub(ItemObject *self, ChainShellWork *sub);

static inline void ChainShell_FallAndFade(ItemObject *self, ChainShellWork *sub)
{
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->groundY, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(self, 1.0f);
    if (self->mode == 5) {
        return;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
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
    case ITEM_STATE_SPAWN:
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
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
    case ITEM_STATE_ACTIVE:
        ItemObject_ChainShell_GrabAndArc_Sub(self, sub);
        break;
    case ITEM_STATE_REACT:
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
    case ITEM_STATE_DONE:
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
                k = &g_chainShellScaleKeys[i];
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
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

