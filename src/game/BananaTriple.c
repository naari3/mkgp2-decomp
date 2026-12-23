/* ---- BananaTriple_StuckOnDriverTick.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
#include "game/BananaTripleStuckPrivate.h"
#include "game/GameIds.h"
#include "game/speed_curves.h"
#include "game/types/Vec.h"
/* .rodata 0x8032EFF0..0x8032F544: after the shared speed table, the held
 * banana render offsets, then the joint names and offsets of the item units
 * that follow (TaruItem.c to ItemObject_Enraku.c), which have no .rodata of
 * their own. */
static const Vec sHeldOffset = { -1.5f, 2.0f, 0.0f };
static const Vec sHeldRotation = { 0.0f, -1.7453289f, -1.7453289f };
static const Vec sHeldOffsetKind34 = { -2.0f, 1.0f, 0.0f };
static const Vec sHeldRotationKind34 = { -2.356194f, 0.0f, -1.570796f };
const char g_bananaHitJointName[] = "it_a_01_banana_banana_atari_joint";
const Vec g_taruHeldOffset[1] = {
    { 1.0f, 1.5f, 0.0f }
};
const Vec g_taruHeldRotation[1] = {
    { 0.0f, -0.785398f, 0.0f }
};
const char g_taruJointName[] = "item_taru_joint";
const char g_taruShardJointName[] = "item_hahen_taru_joint";
const char g_goroEggJointName[] = "item_goro_egg_joint";
const char g_goroEggShardJointName[] = "item_goro_egg_hahen_joint";
const Vec g_mukadeBindOffset[1] = {
    { 0.0f, 0.0f, -0.8f }
};
const Vec g_mukadeBindRotation[1] = {
    { 1.9198618f, 0.0f, 0.0f }
};
/* Mukade: how far above the head joint it rides, by character (11 used). */
const float g_mukadeHeadHeights[12] = {
    2.5f, 3.0f, 1.5f, 2.0f, 0.5f, 2.0f, 1.0f, 2.0f, 3.0f, 3.0f, 1.0f, 0.0f
};
const Vec g_onchiSpeakerKartOffset[1] = {
    { 0.0f, 20.0f, 15.0f }
};
const char g_onchiSpeakerJointName[] = "item_speaker2_joint";
const Vec g_enrakuHeldOffset[1] = {
    { 0.0f, 1.0f, 0.0f }
};
const Vec g_enrakuHeldRotation[1] = {
    { 0.0f, 0.0f, -1.570796f }
};
const char g_enrakuEffectJointName[] = "enmaku_effect_joint";
extern void *KartDriver_GetKartRootMtx(void *);
extern void Mtx44_GetTranslation_RowMajor(Vec *, void *);
extern void Item_PrepareHitRebound(ItemObject *, Vec *, Vec *, unsigned int *);
extern void Vec3_Copy(Vec *, Vec *);
void GetSpawnPosition(void *, float, float, float);
extern void Vec3_Subtract_DestFirst(Vec *, Vec *, Vec *);
void Vec3_Add_DestFirst(void *, void *, void *);
#ifdef __MWERKS__
extern void Vec3_AddNormalizedXZ(ItemObject *, Vec *, Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_AddNormalizedXZ(ItemObject *, Vec *, Vec *);
static inline void Vec3_AddNormalizedXZ_ByValue(ItemObject *a0, Vec *a1, Vec a2) { Vec3_AddNormalizedXZ(a0, a1, &a2); }
#define Vec3_AddNormalizedXZ Vec3_AddNormalizedXZ_ByValue
#endif
extern void ItemHit_Dispatch(ItemObject *, int, Vec *, void *);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *, int, float);
extern void SpriteSlot_SetScale(void *, float);
extern float BuildOrientationFromYaw(float);
void Item_DecayVelocityScalar(void *, float);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
#include "game/BananaTripleDispatchPrivate.h"

static void BananaTriple_OrbitBack(ItemObject *item, BananaState *state)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&state->delta, &item->position, &item->hitBy->position);
        state->timer = 30;
        item->step++;
        break;
    case ITEM_STEP_RUN: break;
    }
    if (item->kind != ITEM_JUMBO_BANANA) Item_DecayVelocityScalar(item, 2.5f);
    else Item_DecayVelocityScalar(item, 8.0f);
    if (Item_OrbitAnchorKart(item, &state->delta, state->timer, 0.26179934f, 0.26179934f)) {
        item->sprite.animated = 0; item->state = ITEM_STATE_DONE; item->step = 0;
    }
}

static void BananaTriple_TetherToKart(ItemObject *item, BananaState *state)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        state->height = 0.0f;
        state->lift = item->scale;
        item->step++;
        break;
    case ITEM_STEP_RUN: break;
    }
    if (Item_AdvanceTetherToJoint13(state->lift, 0.087266445f, 0.087266445f, item, &state->height)) {
        item->sprite.animated = 0; item->state = ITEM_STATE_DONE; item->step = 0;
    }
}

#pragma exceptions on
void BananaTriple_StuckOnDriverTick_32to36(ItemObject *item, BananaDriverState *state)
{
    Vec root;
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->driver));
    switch (item->step) {
    case 0:
        if (state->rebound) {
            Item_PrepareHitRebound(item, &state->offset, &state->delta, &state->timer);
            item->step = 1;
            item->subStep = 0;
        } else {
            Vec3_Copy(&state->delta, &item->velocity);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            Vec3_Subtract_DestFirst(&state->offset, &item->position, &root);
            item->step = 2;
            item->subStep = 0;
        }
        break;
    case 1:
        Vec3_AddNormalizedXZ(item, &state->offset, state->delta);
        if (state->timer == 0) {
            item->step = 2;
            item->subStep = 0;
        }
        break;
    case 2:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            if (state->dispatchHit) ItemHit_Dispatch(item, 0, &item->position, state->driver);
            state->delta.y = 2.0f;
            state->delta.x *= 0.5f;
            state->delta.z *= 0.5f;
            state->timer = 10;
            if (item->mode == 0 || item->mode == 4) {
                SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 6, 0.0f);
                SpriteSlot_SetScale(&item->sprite, 1.0f);
            }
            item->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        if (state->timer == 0) {
            item->sprite.alpha -= 0.05f;
            if (item->sprite.alpha < 0.0f) {
                item->sprite.animated = 0;
                item->state = ITEM_STATE_DONE;
                item->step = 0;
                return;
            }
        }
        state->delta.y += (-0.1f);
        Vec3_Add_DestFirst(&state->offset, &state->offset, &state->delta);
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.087266445f);
        break;
    }
    Vec3_Add_DestFirst(&item->position, &root, &state->offset);
    if (item->kind != ITEM_JUMBO_BANANA) Item_DecayVelocityScalar(item, 2.5f);
    else Item_DecayVelocityScalar(item, 8.0f);
    if (FinalLapCoinJump_CheckActiveForObject(state->driver)) item->sprite.animated = 0;
    else item->sprite.animated = 1;
}

/* ---- BananaTriple_OnImpactTick.c ---- */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif

void BananaTriple_OnImpactTick_32to36(ItemObject *item, ItemWorkCommon *state)
{
    float height;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(item->position, &state->u14.groundY, 0);
        if ((int)(unsigned char)item->mode != 5) state->timers[0] = 10;
        else state->timers[0] = 0;
        if ((int)(unsigned char)item->mode == 4) {
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 6, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
        }
        item->step++;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (state->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = 0;
            return;
        }
    }
    if (item->kind != ITEM_JUMBO_BANANA) Item_DecayVelocityScalar(item, 2.5f);
    else Item_DecayVelocityScalar(item, 8.0f);
    if ((int)(unsigned char)item->mode != 5) {
        if (ItemObject_GetGroundTypeAt(item->position, &height, 0)) {
            item->position.y += height - state->u14.groundY;
            state->u14.groundY = height;
        }
        item->velocity.y += (-0.1f);
        if ((int)(unsigned char)item->mode == 4)
            item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.087266445f);
        else
            item->rotation.x = BuildOrientationFromYaw(0.087266445f + item->rotation.x);
    }
}

/* ---- BananaTriple_Tick_HeldAndHoming.c ---- */
#include "game/types/c_region.h"
/* BananaTriple_Tick_HeldAndHoming_32to36 (0x800E8CAC): banana variants
 * 0x32..0x36 while held on the kart (state 1) and while thrown/homing or
 * lying on the ground (state 2). w is the item's work area (BananaWork).
 * Compiled as C++: the hit call's last parameter is a bool, and the int
 * ternary argument is normalised (neg/or/srwi) at the call. */
C_REGION_END
#pragma cplusplus on
#include "game/voice/RaceVoice.h"

extern "C" {

#include "game/types/ItemObject.h"
#include "game/types/BananaWork.h"
#include "game/types/Vec.h"

extern float AngleStepTowards_Shortest(float cur, float target, float step);
extern float BuildOrientationFromYaw(float yaw);
#include "game/DrawEffectCallbacks.h"
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void DrawEffect_ItemHitBurst_Spawn_ByValue(Vec pos, Vec vel, int kind) { DrawEffect_ItemHitBurst_Spawn(&pos, &vel, kind); }
#define DrawEffect_ItemHitBurst_Spawn DrawEffect_ItemHitBurst_Spawn_ByValue
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#include "game/ItemAlias.h"
extern int ItemCollision_Check(ItemObject *self);
#include "game/ItemHitRegistry.h"
extern void ItemObject_DecrementCategoryBudget(void *self);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern KartDriver *ItemTracker_GetTargetKart(ItemObject *self);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern int Item_AdvanceFallingDrop(ItemObject *self, float gravity, int *landed, float *groundY);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *groundY);
#ifdef __MWERKS__
extern void Item_BendVelocityByGroundProbe(void *vel, Vec pos, float yaw, float speed, float pitch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BendVelocityByGroundProbe(void *, Vec *, float, float, float);
static inline void Item_BendVelocityByGroundProbe_ByValue(void *vel, Vec pos, float yaw, float speed, float pitch) { Item_BendVelocityByGroundProbe(vel, &pos, yaw, speed, pitch); }
#define Item_BendVelocityByGroundProbe Item_BendVelocityByGroundProbe_ByValue
#endif
#ifdef __MWERKS__
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec n, int se, int flag);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeForwardGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern void Item_RenderCharacterScaledFromJoint12(ItemObject *self, Vec a, Vec b, int flag, float s);
extern void Item_SpawnGroundExplosionAndFX(ItemObject *self);
#ifdef __MWERKS__
extern void KartDriver_TransformWorldToLocalY0(void *dst, Vec src, void *kart);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void KartDriver_TransformWorldToLocalY0(void *, Vec *, void *);
static inline void KartDriver_TransformWorldToLocalY0_ByValue(void *dst, Vec src, void *kart) { KartDriver_TransformWorldToLocalY0(dst, &src, kart); }
#define KartDriver_TransformWorldToLocalY0 KartDriver_TransformWorldToLocalY0_ByValue
#endif
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int visible);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern float Vec3_ToPitch(void *v);
extern float Vec3_ToYaw(void *v);

#include "game/clGame.h"
/* The joints each variant shows and hides: the two banana bodies and the
 * hit joint (.data). */
char g_bananaTripleJointNames[5][3][0x40] = {
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" },
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" },
    { "it_r_03_jbanana_jbanana_01_obj_joint", "it_r_03_jbanana_jbanana_02_obj_joint", "it_r_03_jbanana_jbanana_center_joint" },
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" },
    { "it_a_01_banana_banana_01_obj_joint", "it_a_01_banana_banana_02_obj_joint", "it_a_01_banana_banana_atari_joint" }
};

static inline void BananaTriple_Fall(ItemObject *self, float g)
{
    self->velocity.y = self->velocity.y + g;
}

static inline void BananaTriple_SetIdleAnim(ItemObject *self)
{
    if (self->sprite.anim != 4) {
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
    }
}

void BananaTriple_Tick_HeldAndHoming_32to36(ItemObject *self, BananaWork *w)
{
    Vec n;
    int landed;
    float groundY;
    float pitch;
    float roll;
    int result;
    ItemObject *chained;

    switch (self->step) {
    case 0:
        if (self->kind == 0x35 || self->kind == 0x36 || self->variant != 0) {
            if (self->kind == 0x35 || self->kind == 0x36) {
                Item_SpawnGroundExplosionAndFX(self);
            } else {
                Item_BendVelocityByGroundProbe(&self->velocity, self->position, self->rotation.y, 1.0f,
                                               0.0f);
                KartDriver_TransformWorldToLocalY0(&self->position, self->position, w->driver);
            }
            self->scale = 2.5f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 0;
            self->step = 2;
            self->subStep = 0;
            break;
        }
        self->step++;
        self->subStep = 0;
        /* fallthrough */
    case 1:
        switch (self->subStep) {
        case 0:
            w->applyTransform = 0;
            if (self->kind != ITEM_JUMBO_BANANA) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 5, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 0.0f);
            } else {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 0.0f);
            }
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
            /* fallthrough */
        case 1:
            if (self->kind != ITEM_JUMBO_BANANA) {
                Item_RenderCharacterScaledFromJoint12(self, sHeldOffset, sHeldRotation, 1,
                                                      1.7f);
            } else {
                Item_RenderCharacterScaledFromJoint12(self, sHeldOffsetKind34, sHeldRotationKind34, 1,
                                                      3.5f);
            }
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                w->applyTransform = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            self->sprite.animated = 1;
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetJointVisibilityByName(&self->sprite, g_bananaTripleJointNames[w->variant][0], 0x10, 0);
            SpriteSlot_SetJointVisibilityByName(&self->sprite, g_bananaTripleJointNames[w->variant][1], 0x10,
                                                1);
            ItemObject_GetGroundTypeAt(*(Vec *)&self->position, &w->u18.groundY, 0);
            w->u18.groundY = self->position.y - w->u18.groundY;
            w->timers[2] = 0;
            if (self->kind == 0x35 || self->kind == 0x36) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                w->timers[0] = 300;
                w->timers[1] = 60;
                self->subStep = 1;
            } else {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                w->timers[0] = 0;
                w->timers[1] = 0;
                self->subStep = 2;
            }
            break;
        case 1:
            Item_HomingScanAndSteer(self, &self->rotation.y, 0);
            Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            if (w->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case 2:
            BananaTriple_Fall(self, -0.1f);
            if (self->kind == ITEM_BANANA || self->kind == ITEM_GOLD_BANANA || self->kind == ITEM_JUMBO_BANANA) {
                Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            }
            break;
        case 3:
            BananaTriple_Fall(self, -0.1f);
            break;
        }
        if (w->timers[1] == 0) {
            BananaTriple_SetIdleAnim(self);
        }
        if (self->kind != ITEM_JUMBO_BANANA) {
            Item_DecayVelocityScalar(self, 2.5f);
        } else {
            Item_DecayVelocityScalar(self, 8.0f);
        }
        result = ItemCollision_Check(self);
        switch (result) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind),
                        self->subStep == 3 ? 1 : 0);
            /* fallthrough */
        case 2:
            if (result == 2) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            /* fallthrough */
        case 3:
            if (result == 3) {
                RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            }
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            if (self->subStep != 3 && result == 3) {
                w->approach = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
                ItemTracker_SetTrackPhase(self, 0);
                w->timers[2] = 5;
                break;
            }
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            if (self->subStep == 1) {
                w->landed = 1;
            } else {
                w->landed = 0;
            }
            if (result == 1) {
                w->directHit = 1;
            } else {
                w->directHit = 0;
            }
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 0;
            return;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((int)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            if ((int)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.1f;
                self->velocity.z *= 0.1f;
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
        if (self->subStep != 3 && Item_CheckWallCollision(self, &n, 0)) {
            if (self->kind != ITEM_JUMBO_BANANA) {
                Item_BounceOffWall(0.1f, 0.0f, self, n, 0, 2);
            } else {
                Item_BounceOffWall(0.1f, 0.0f, self, n, 0, 3);
            }
            BananaTriple_SetIdleAnim(self);
            if (self->subStep == 1) {
                w->timers[0] = 0;
            }
        }
        if (self->subStep == 0 || self->subStep == 1) {
            result = Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &w->u18.groundY);
            if (self->kind == 0x35 || self->kind == 0x36) {
                self->rotation.x = BuildOrientationFromYaw(1.570796f + Vec3_ToPitch(&self->velocity));
            } else {
                self->rotation.x = Vec3_ToPitch(&self->velocity);
            }
        } else {
            if (self->kind != ITEM_JUMBO_BANANA) {
                result = Item_AdvanceFallingDrop(self, (-2.0f), &landed, &groundY);
            } else {
                result = Item_AdvanceFallingDrop(self, (-2.0f), &landed, &groundY);
            }
            if (landed != 0) {
                if (self->subStep == 2) {
                    if (self->kind != ITEM_JUMBO_BANANA) {
                        DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 2);
                    } else {
                        DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 3);
                    }
                    w->timers[0] = 900;
                    self->subStep = 3;
                    ItemHitRegistry_AddEntry(self);
                }
                BananaTriple_SetIdleAnim(self);
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            }
            pitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - groundY);
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, pitch, 0.087266445f);
            roll = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - groundY);
            self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, roll, 0.087266445f);
        }
        if (result == 0) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            BananaTriple_SetIdleAnim(self);
            self->state = ITEM_STATE_REACT;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (self->subStep == 3 && ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            chained = w->chained;
            if (chained != 0) {
                chained->step = 1;
            }
            w->chained = 0;
            if (self->kind != 0x35 && self->kind != 0x36) {
                ItemObject_DecrementCategoryBudget(self);
            }
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}

}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* ---- BananaTriple_Dispatch.c ---- */
/* Banana variants 0x32..0x36: initialize, dispatch their state, and update rendering. */
#include "game/BananaTripleDispatchPrivate.h"

void BananaTriple_Dispatch_32to36(ItemObject *item)
{
    float matrix[4][4];
    Vec position;
    BananaState *state = (BananaState *)item->work;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        state->active = 1;
        switch (item->kind) {
        case ITEM_BANANA: state->variant = 0; break;
        case ITEM_GOLD_BANANA: state->variant = 1; break;
        case ITEM_JUMBO_BANANA: state->variant = 2; break;
        case 0x35: state->variant = 3; break;
        case 0x36: state->variant = 4; break;
        }
        SpriteSlot_InitNonLoop(&item->sprite, g_bananaTripleSpriteAnims[state->variant]);
        item->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 1);
        state->matrixEnabled = 1;
        SpriteSlot_SetJointVisibilityByName(&item->sprite, g_bananaTripleJointNames[state->variant][0], 16, 1);
        SpriteSlot_SetJointVisibilityByName(&item->sprite, g_bananaTripleJointNames[state->variant][1], 16, 0);
        switch (item->kind) {
        case ITEM_BANANA: case ITEM_GOLD_BANANA: case 0x35:
            item->hitPriority = 2; item->hitState = 0; break;
        case ITEM_JUMBO_BANANA: case 0x36:
            item->hitPriority = 3; item->hitState = 0; break;
        }
        if (item->kind == ITEM_GOLD_BANANA) state->effect = (ItemObject *)DrawEffect_SpawnDirect(Effect_SparkSprayCompound_Update);
        item->state = ITEM_STATE_ACTIVE; item->step = 0;
    case ITEM_STATE_ACTIVE:
        BananaTriple_Tick_HeldAndHoming_32to36((ItemObject *)item, (BananaWork *)state);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case 0: BananaTriple_StuckOnDriverTick_32to36(item, (BananaDriverState *)state); break;
        case 3: BananaTriple_TetherToKart(item, state); break;
        case 4: BananaTriple_OnImpactTick_32to36(item, (ItemWorkCommon *)state); break;
        case 6: BananaTriple_OrbitBack(item, state); break;
        case 9: BananaTriple_OnImpactTick_32to36(item, (ItemWorkCommon *)state); break;
        case 5: BananaTriple_OnImpactTick_32to36(item, (ItemWorkCommon *)state); break;
        }
        break;
    case ITEM_STATE_DONE:
        if (item->kind == ITEM_GOLD_BANANA) {
            if (state->effect) state->effect->step = 1;
            state->effect = 0;
        }
        if (item->kind != 0x35 && item->kind != 0x36) ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    if (state->matrixEnabled) {
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(item->scale, matrix, matrix);
        Matrix4_PreMultiplyRotZ(item->rotation.z, matrix, matrix);
        Matrix4_PreMultiplyRotX(item->rotation.x, matrix, matrix);
        Matrix4_PreMultiplyRotY(item->rotation.y, matrix, matrix);
        Mtx44_Translate(matrix, matrix, item->position);
        DbgScene_CopyMatrix3x4Transpose(item->sprite.matrix, matrix);
    }
    SpriteSlot_TickAnim(&item->sprite);
    if (item->kind == ITEM_GOLD_BANANA) {
        JointByName_GetWorldPosition(&position, &item->sprite, (char *)g_bananaHitJointName);
        /* This dispatcher consumes the visibility flag as a signed byte. */
        if (*(signed char *)&item->sprite.animated) Effect_SparkSpray_PlaceChildren(state->effect, position, 1.5f * item->scale, item->sprite.alpha);
        else Effect_SparkSpray_PlaceChildren(state->effect, position, 1.5f * item->scale, 0.0f);
    }
    if (state->timer) state->timer--;
    if (state->timer8) state->timer8--;
    if (state->timerC) state->timerC--;
    if (state->timer10) state->timer10--;
}
