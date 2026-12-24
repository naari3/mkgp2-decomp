#include "game/voice/RaceVoice.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/Mtx_TransposeToMtx44.h"
#include "game/DbgScene_CopyMatrix3x4Transpose.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/types/Mtx44.h"
#include "game/types/CameraView.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

extern double cos(double);
extern double sin(double);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3((Vec *)out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue

/* ASSUMED: a compiled-out assertion (the condition cannot be recovered); it
 * keeps Item_Tick_OjamaFrame from auto-inlining this function, which the
 * unit used to get from `#pragma auto_inline off`. */
#define OJAMAFRAME_ASSERT(cond) ((void)0)

extern signed char ItemObject_GetGroundTypeAt(struct Vec *, float *outGroundY, int flag);

static void Item_OjamaFrame_GroundFade(ItemObject *self, ItemWorkCommon *sub)
{
    Vec g;

    switch (self->step) {
    case 0:
        g = self->position;
        ItemObject_GetGroundTypeAt(&g, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        self->step++;
    case 1:
        Item_DecayVelocityScalar(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY);
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
        }
        break;
    }
}

static void Item_OjamaFrame_OrbitBack(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->anchor, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub)
{
    switch (self->step) {
    case 0:
        self->rotation.z = 0.785398f;
        sub->timers[0] = 10;
        self->step++;
    case 1:
        self->velocity.y += -0.1f;
        Item_DecayVelocityScalar(self, 2.0f);
        if (sub->timers[0] == 0) {
            self->sprite.alpha = self->sprite.alpha - 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
            }
        }
        break;
    }
}

void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub)
{
    float m[4][4];
    Vec v;
    float t;

    OJAMAFRAME_ASSERT(self != 0);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        sub->u14.angle = 0.0f;
        sub->timers[0] = 600;
        sub->timers[1] = 3;
        sub->timers[2] = 60;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[1] == 0) {
        if (sub->target->itemBus->mask & 0x10000ULL) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[2] == 0) {
        if (!(sub->target->itemBus->mask & 0x20000000000000ULL)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            return;
        }
    }
    sub->u14.angle = BuildOrientationFromYaw(0.087266445f + sub->u14.angle);
    v.x = 10.0f * (float)cos(sub->u14.angle);
    t = sin(2.0f * sub->u14.angle);
    v.y = 5.0f * t + 5.0f;
    v.z = 10.0f * (float)sin(sub->u14.angle);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(sub->target));
    Mtx44_TransformVec3(&self->position, m, v);
    Item_DecayVelocityScalar(self, 2.0f);
}

extern signed char ItemObject_GetGroundTypeAt(struct Vec *, float *outGroundY, int flag);
extern struct ItemObject *ItemObject_AllocFromPool(void (*fn)(void));
#include "game/DrawEffectSpriteFx.h"
static inline void Item_ComputeYawRelativeApproach_ByValue(struct Vec *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int se, float *pos, int flag);
static inline void SoundMgr_PlaySE_Positional_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_Positional(se, (float *)&pos, ch); }
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByValue

void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *sub)
{
    Vec wallResult;
    Vec posCopy;
    float range;
    void *o;
    float speedCap;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        posCopy = self->position;
        ItemObject_GetGroundTypeAt(&posCopy, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    range = (g_ccClass == CCCLASS_50) ? 1.0f : 2.0f;
    speedCap = (g_ccClass == CCCLASS_50) ? 17.0f : 22.0f;
    Item_AccelClampVelocity(self, speedCap, range);
    RaceVoice_OnItemMove(&self->position.x);
    Item_DecayVelocityScalar(self, 2.0f);
    switch (ItemCollision_Check(self)) {
    case 1:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), 0x94, 0);
        sub->target = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        if (sub->target->effectsEnabled != 0) {
            o = ItemObject_AllocFromPool(KartPair3ArmUpdate);
            EffectActor_BindKartTargetPair(o, sub->driver, sub->target);
        }
        if (sub->target->effectsEnabled == 0) {
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 0;
            return;
        }
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
        return;
    case 2:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->velocity.x *= 0.2f;
        self->velocity.z *= 0.2f;
        self->velocity.y = 2.0f;
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = 1;
        return;
    case 3:
        RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),self->position, self->velocity);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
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
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->velocity.y = 2.0f;
            SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 4;
            return;
        }
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = 6;
        return;
    }
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        Item_BounceOffWall(0.2f, 2.0f, self, wallResult, 0, 0);
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
        self->state = ITEM_STATE_REACT;
        self->step = 0;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    ItemTracker_ReleaseLock(self);
    self->hitState = 0;
    self->state = ITEM_STATE_REACT;
    self->step = 0;
    self->mode = 5;
}

extern void KartShellRibbon_Update(struct DrawEffect *);
#include "game/DrawEffectSpawn.h"
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
extern void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *sub);
extern void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub);
extern void SpriteSlot_Container_Free(ItemObject *self);

extern CameraView g_drawEffectCamera;

void Item_Tick_OjamaFrame(ItemObject *self)
{
    ItemWorkCommon *sub = (ItemWorkCommon *)self->work;
    Mtx44 m;
    Vec *cam;
    float pitch;
    float yaw;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x8D);
        sub->fx = DrawEffect_SpawnDirect(KartShellRibbon_Update);
        if (sub->fx != 0) {
            sub->fx->driver = sub->driver;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case 0:
            switch (self->subStep) {
            case 0:
                self->sprite.animated = 1;
                self->sprite.alpha = 0.0f;
                self->subStep++;
            case 1:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 0.0f, 1.5f, self, 1);
                if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                    self->sprite.animated = 0;
                } else {
                    self->sprite.animated = 1;
                }
                switch (sub->launch) {
                case 1:
                    self->sprite.animated = 1;
                    self->sprite.alpha = 0.0f;
                    sub->launch = 0;
                    Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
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
                    Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                    break;
                }
                break;
            }
            break;
        case 1:
            Item_OjamaFrame_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 0:
            Item_OjamaFrame_OrbitKart(self, sub);
            break;
        case 1:
            Item_TickSpinFall(self, sub);
            break;
        case 4:
            Item_TickSpinFall(self, sub);
            break;
        case 6:
            Item_OjamaFrame_OrbitBack(self, sub);
            break;
        case 7:
            Item_TickSpinFall(self, sub);
            break;
        case 5:
            Item_OjamaFrame_GroundFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (sub->fx != 0) {
            sub->fx->finished = 1;
        }
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    cam = &g_drawEffectCamera.eye;
    pitch = Vec3_PitchTo(&self->position, cam);
    yaw = Vec3_HorizontalYawTo(&self->position, cam);
    Matrix4_Identity(m.m);
    Mtx44_Scale_Uniform(self->scale, m.m, m.m);
    Matrix4_PreMultiplyRotZ(self->rotation.z, m.m, m.m);
    Matrix4_PreMultiplyRotX(pitch, m.m, m.m);
    Matrix4_PreMultiplyRotY(yaw, m.m, m.m);
    Mtx44_Translate(m.m, m.m, self->position);
    DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m.m);
    if (sub->fx != 0) {
        Vec3_Copy(&sub->fx->pos, &self->position);
        Mtx_Copy(sub->fx->slot.mtx, self->sprite.matrix);
        if (self->sprite.animated != 0) {
            sub->fx->slot.alpha = self->sprite.alpha;
        } else {
            sub->fx->slot.alpha = 0.0f;
        }
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

