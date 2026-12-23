#include "game/voice/RaceVoice.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/OnchiSpeakerFlightPrivate.h"
#include "game/OnchiSpeakerTickPrivate.h"

/* Active (attached to kart) state for the Onchi Speaker item. */

typedef struct OnchiEffect {
    unsigned char pad0[0x8c];
    Vec pos;
    unsigned char pad98[0xcc - 0x98];
    ItemObject *item;
    unsigned char padd0[0x11c - 0xd0];
    void *driver;
} OnchiEffect;

#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/KartItem.h"
#include "game/clGame.h"

typedef struct OnchiActiveState {
    unsigned char pad0[4];
    unsigned int timer;
    unsigned int holdTimer;
    unsigned int smokeTimer;
    unsigned char pad10[4];
    float blend;
    float wobble;
    unsigned char pad1c[0x34 - 0x1c];
    Vec offset;
    Vec delta;
    OnchiEffect *effect;
    unsigned char pad50[0x9c - 0x50];
    KartDriver *driver;
} OnchiActiveState;

extern float BuildOrientationFromYaw(float);
extern void DrawEffect_Free(OnchiEffect *);
extern OnchiEffect *DrawEffect_SpawnDirect(void *);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
extern void GetSpawnPosition(Vec *, float, float, float);
extern void Item_DecayVelocityScalar(ItemObject *, float);
extern void JointByName_GetWorldPosition(Vec *, void *, const char *);
extern float KartFxParam_GetConst1p5(void *);
extern void Mtx44_GetTranslation_ColMajor(Vec *, float (*)[4]);
extern void Mtx44_GetTranslation_RowMajor(Vec *, void *);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *, float (*)[4], Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, float (*a1)[4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *a0, float (*a1)[4], Vec a2) { Mtx44_TransformVec3(a0, a1, &a2); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx_TransposeToMtx44(float (*)[4], void *);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *, int, float);
extern void SpriteSlot_SetScale(void *, float);
extern void Vec2_RotateY(Vec *, Vec *, float);
extern void Vec3_Add_DestFirst(Vec *, Vec *, Vec *);
extern float Vec3_HorizontalYawTo(Vec *, Vec *);
#ifdef __MWERKS__
extern void Vec3_Lerp(Vec *, Vec, Vec, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(Vec *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(Vec *a0, Vec a1, Vec a2, float a3) { Vec3_Lerp(a0, &a1, &a2, a3); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern void Vec3_Subtract_DestFirst(Vec *, Vec *, Vec *);
extern double sin(double);

extern void DrawEffect_Cb_KartWheelSmokeOrbital_Tick();
extern void DrawEffect_Cb_UVScroll_Tick();
extern const Vec g_onchiSpeakerKartOffset;
extern const char g_onchiSpeakerJointName[];

#pragma exceptions on
extern int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
extern int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);

static void OnchiSpeaker_OrbitBack(ItemObject *item, OnchiSpeakerTickState *state)
{
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
        SpriteSlot_SetScale(&item->sprite, 1.0f);
        Vec3_Subtract_DestFirst(&state->delta, &item->position, &item->hitBy->position);
        state->timer = 30;
        item->step++;
        break;
    case 1: break;
    }
    Item_DecayVelocityScalar(item, 3.0f);
    if (Item_OrbitAnchorKart(item, &state->delta, state->timer, 0.26179934f, 0.26179934f)) {
        item->sprite.animated = 0;
        item->state = 3;
        item->step = 0;
    }
}

static void OnchiSpeaker_TetherToKart(ItemObject *item, OnchiSpeakerTickState *state)
{
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
        SpriteSlot_SetScale(&item->sprite, 1.0f);
        state->height = 0.0f;
        state->lift = item->scale;
        item->step++;
        break;
    case 1: break;
    }
    if (Item_AdvanceTetherToJoint13(state->lift, 0.087266445f, 0.087266445f, item, &state->height)) {
        item->sprite.animated = 0;
        item->state = 3;
        item->step = 0;
    }
}

static inline float OnchiSpeaker_Blend(float a, float b, float t)
{
    return a * t + b * (1.0f - t);
}

void OnchiSpeaker_State2_Active(ItemObject *item, OnchiActiveState *state)
{
    float m[4][4];
    Vec root;
    Vec local;
    Vec kart;
    OnchiEffect *smoke;
    ItemEffectBus *input;
    float yaw;

    switch (item->step) {
    case 0:
        item->step++;
        item->subStep = 0;
    case 1:
        switch (item->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 2, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            item->sprite.castShadow = 0;
            state->blend = 0.0f;
            state->wobble = 0.0f;
            state->timer = 1800;
            state->holdTimer = 10;
            state->smokeTimer = 0;
            state->effect = DrawEffect_SpawnDirect(DrawEffect_Cb_UVScroll_Tick);
            if (state->effect) {
                state->effect->driver = state->driver;
                state->effect->item = item;
            }
            item->subStep++;
            break;
        case 1:
            break;
        }
        if (FinalLapCoinJump_CheckActiveForObject(state->driver)) {
            item->sprite.animated = 0;
        } else {
            item->sprite.animated = 1;
        }
        if (state->timer == 0) {
            item->sprite.alpha -= 0.05f;
            if (item->sprite.alpha < 0.0f) {
                item->sprite.animated = 0;
                DrawEffect_Free(state->effect);
                state->effect = 0;
                item->state = 3;
                item->step = 0;
                break;
            }
        } else if (state->smokeTimer == 0) {
            smoke = DrawEffect_SpawnDirect(DrawEffect_Cb_KartWheelSmokeOrbital_Tick);
            if (smoke) {
                JointByName_GetWorldPosition(&smoke->pos, &item->sprite, g_onchiSpeakerJointName);
                smoke->driver = state->driver;
            }
            state->smokeTimer = 10;
        }
        Item_DecayVelocityScalar(item, 1.5f * KartFxParam_GetConst1p5(state->driver));
        state->blend += 0.05f;
        if (1.0f < state->blend) {
            state->blend = 1.0f;
        }
        state->wobble = BuildOrientationFromYaw(0.034906577f + state->wobble);
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(state->driver));
        Mtx44_GetTranslation_ColMajor(&root, m);
        local = g_onchiSpeakerKartOffset;
        Vec2_RotateY(&local, &local, 1.0471973f * (float)sin(state->wobble));
        Mtx44_TransformVec3(&local, m, local);
        yaw = Vec3_HorizontalYawTo(&item->position, &root);
        Vec3_Lerp(&item->position, local, item->position, state->blend);
        item->rotation.x = BuildOrientationFromYaw(OnchiSpeaker_Blend(0.0f, item->rotation.x, state->blend));
        item->rotation.y = BuildOrientationFromYaw(yaw * state->blend + item->rotation.y * (1.0f - state->blend));
        if (state->holdTimer == 0) {
            input = state->driver->itemBus;
            if ((input->mask & 0x02000000ULL) == 0) {
                state->timer = 0;
            }
            if (input->mask & 0x00010000ULL) {
                DrawEffect_Free(state->effect);
                state->effect = 0;
                item->step = 2;
                item->subStep = 0;
            }
        }
        break;
    case 2:
        Mtx44_GetTranslation_RowMajor(&kart, KartDriver_GetKartRootMtx(state->driver));
        switch (item->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            Vec3_Subtract_DestFirst(&state->offset, &item->position, &kart);
            GetSpawnPosition(&state->delta, 0.0f, 2.0f, 0.0f);
            item->subStep++;
            break;
        case 1:
            break;
        }
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            break;
        }
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        Item_DecayVelocityScalar(item, 1.5f * KartFxParam_GetConst1p5(state->driver));
        state->delta.y += (-0.1f);
        Vec3_Add_DestFirst(&state->offset, &state->offset, &state->delta);
        Vec3_Add_DestFirst(&item->position, &kart, &state->offset);
        break;
    }
}

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void Vec3_Copy(Vec *, Vec *);
void OnchiSpeaker_State2_Flight(ItemObject *item, OnchiFlightState *state)
{
    Vec initialRoot;
    Vec root;
    float height;
    switch (item->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
        SpriteSlot_SetScale(&item->sprite, 1.0f);
        ItemObject_GetGroundTypeAt(item->position, &state->height, 0);
        if ((int)(unsigned char)item->mode != 5) state->timer = 10;
        else state->timer = 0;
        if ((int)(unsigned char)item->mode == 5) item->velocity.y = 0.0f;
        if (state->driver) {
            Mtx44_GetTranslation_RowMajor(&initialRoot, KartDriver_GetKartRootMtx(state->driver));
            Vec3_Subtract_DestFirst(&state->offset, &item->position, &initialRoot);
            Vec3_Copy(&state->delta, &item->velocity);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        }
        item->step++;
        break;
    case 1:
        break;
    }
    if (state->timer == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(item, 3.0f);
    switch (item->mode) {
    case 1:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case 4:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case 7:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case 9:
        item->rotation.x = BuildOrientationFromYaw(0.052359864f + item->rotation.x);
        break;
    }
    if (state->driver == 0) {
        if ((int)(unsigned char)item->mode != 5) item->velocity.y += (-0.1f);
        if (ItemObject_GetGroundTypeAt(item->position, &height, 0)) {
            item->position.y += height - state->height;
            state->height = height;
        }
    } else {
        state->delta.y += (-0.1f);
        Vec3_Add_DestFirst(&state->offset, &state->offset, &state->delta);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->driver));
        Vec3_Add_DestFirst(&item->position, &root, &state->offset);
    }
}

/* Held/launch/homing state for the Onchi Speaker item. */

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float, float, float, ItemObject *, int);
extern void Item_InitLaunchFromKart(float, float, ItemObject *, Vec *);
extern void ItemTracker_AcquireLock(ItemObject *);
extern void ItemTracker_SetTrackPhase(ItemObject *, int);
extern void Item_HomingScanAndSteer(ItemObject *, float *, int);
extern void Item_AccelClampVelocity(ItemObject *, float, float);
extern int ItemCollision_Check(ItemObject *);
extern int ItemAlias_HitRemapLookup(int);
extern void *ItemTracker_GetTargetKart(ItemObject *);
extern void ItemHit_Dispatch(ItemObject *, int, int, int);
extern void ItemTracker_ReleaseLock(ItemObject *);
extern void Item_ComputeYawRelativeApproach(Vec *, void *, Vec *, Vec *);
extern float Vec3_ToYaw(Vec *);
extern void SoundMgr_PlaySE_Positional(int, Vec, int);
extern int Item_CheckWallCollision(ItemObject *, Vec *, int);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float, float, ItemObject *, Vec, int, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float a4, float a5, ItemObject *a0, Vec a1, int a2, int a3) { Item_BounceOffWall(a4, a5, a0, &a1, a2, a3); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceProjectileSimple(float, float, ItemObject *, float *);

static inline void SetLaunchGround(ItemObject *item, ItemWorkCommon *state)
{
    ItemObject_GetGroundTypeAt(item->position, &state->u14.groundY, 0);
}

static inline void DeflectSpeaker(ItemObject *item, ItemWorkCommon *state)
{
    Vec vel, pos;
    RaceVoice_OnItemResult3(state->driver, ItemTracker_GetTargetKart(item));
    state->counter = 0;
    vel = item->velocity;
    pos = item->position;
    Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), &pos, &vel);
    item->rotation.y = Vec3_ToYaw(&item->velocity);
    ItemTracker_SetTrackPhase(item, 0);
    state->timers[1] = 5;
}

static inline void PlayImpactSound(ItemObject *item)
{
    SoundMgr_PlaySE_Positional(203, item->position, 0);
}

static inline void BounceSpeaker(ItemObject *item, Vec *wall)
{
    Item_BounceOffWall(0.2f, 2.0f, item, *wall, 203, 2);
}

void OnchiSpeaker_State1_Held(ItemObject *item, ItemWorkCommon *state)
{
    Vec wall;
    switch (item->step) {
    case 0:
        item->step++;
        item->subStep = 0;
    case 1:
        switch (item->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            item->sprite.animated = 1;
            item->sprite.alpha = 0.0f;
            item->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 2.8797926902770996f, 1.2f, item, 1);
            if (FinalLapCoinJump_CheckActiveForObject(state->driver)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            switch (state->launch) {
            case 1:
                item->sprite.animated = 1;
                state->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, item, &state->anchor);
                item->step++;
                item->subStep = 0;
                break;
            case 2:
                state->launch = 0;
                item->sprite.animated = 0;
                item->state = 3;
                item->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&state->anchor, KartDriver_GetJointByIdx(state->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (item->subStep) {
        case 0:
            ItemTracker_AcquireLock(item);
            ItemTracker_SetTrackPhase(item, 1);
            item->hitState = 1;
            item->sprite.castShadow = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            SetLaunchGround(item, state);
            state->u14.groundY = item->position.y - state->u14.groundY;
            state->timers[0] = 300;
            state->timers[1] = 0;
            item->subStep++;
            break;
        case 1:
            break;
        }
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        Item_AccelClampVelocity(item, g_ccClass == 0 ? 17.0f : 22.0f, g_ccClass == 0 ? 1.0f : 2.0f);
        Item_DecayVelocityScalar(item, 3.0f);
        switch (ItemCollision_Check(item)) {
        case 1: {
            short hit = ItemAlias_HitRemapLookup(item->kind);
            RaceVoice_OnItemHitKart(state->driver, ItemTracker_GetTargetKart(item), hit, 0);
            state->target = ItemTracker_GetTargetKart(item);
            ItemHit_Dispatch(item, 0, 0, 0);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = 2;
            item->step = 0;
            item->mode = 0;
            return;
        }
        case 2:
            RaceVoice_OnItemBlocked(state->driver, ItemTracker_GetTargetKart(item));
            state->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->velocity.y = 2.0f;
            item->velocity.x *= 0.1f;
            item->velocity.z *= 0.1f;
            item->state = 2;
            item->step = 0;
            item->mode = 1;
            return;
        case 3:
            DeflectSpeaker(item, state);
            break;
        case 4:
            RaceVoice_OnItemResult4(state->driver, ItemTracker_GetTargetKart(item));
            state->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = 2;
            item->step = 0;
            item->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        if (state->timers[1] == 0) ItemTracker_SetTrackPhase(item, 1);
        if (item->hitState == 2) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            if (item->hitSource == 1) {
                PlayImpactSound(item);
                Vec3_Add_DestFirst(&item->velocity, &item->velocity, &item->hitImpulse);
                item->velocity.y = 2.0f;
                item->velocity.x *= 0.2f;
                item->velocity.z *= 0.2f;
                item->state = 2;
                item->step = 0;
                item->mode = 4;
            } else {
                item->state = 2;
                item->step = 0;
                item->mode = 6;
            }
            return;
        }
        if (Item_CheckWallCollision(item, &wall, 0)) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            BounceSpeaker(item, &wall);
            item->state = 2;
            item->step = 0;
            item->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &state->u14.groundY)) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = 2;
            item->step = 0;
            item->mode = 9;
            return;
        }
        if (state->timers[0] == 0) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = 2;
            item->step = 0;
            item->mode = 5;
        }
        break;
    }
}

#ifdef __MWERKS__
extern void DrawEffect_KartImpactRing_AdvanceByVfxDelta(void *, Vec, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_KartImpactRing_AdvanceByVfxDelta(void *, Vec *, float, float);
static inline void DrawEffect_KartImpactRing_AdvanceByVfxDelta_ByValue(void *a0, Vec a1, float a2, float a3) { DrawEffect_KartImpactRing_AdvanceByVfxDelta(a0, &a1, a2, a3); }
#define DrawEffect_KartImpactRing_AdvanceByVfxDelta DrawEffect_KartImpactRing_AdvanceByVfxDelta_ByValue
#endif
extern void ItemObject_DecrementCategoryBudget(ItemObject *);
extern void SpriteSlot_Container_Free(ItemObject *);
extern void SpriteSlot_InitNonLoop(void *, int);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *, Vec, Vec, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *a0, Vec a1, Vec a2, float a3) { SpriteSlot_SetTransform(a0, &a1, &a2, a3); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(void *);
void ItemObject_Tick_Kind3c_OnchiSpeaker(ItemObject *item)
{
    OnchiSpeakerTickState *state = (OnchiSpeakerTickState *)((char *)item + 0xec);
    switch (item->state) {
    case 0:
        SpriteSlot_InitNonLoop(&item->sprite, 0x40);
        item->sprite.flags = 4;
        item->hitPriority = 3;
        item->hitState = 0;
        item->state = 1;
        item->step = 0;
    case 1:
        OnchiSpeaker_State1_Held(item, (void *)state);
        break;
    case 2:
        switch (item->mode) {
        case 0: OnchiSpeaker_State2_Active(item, (void *)state); break;
        case 1: OnchiSpeaker_State2_Flight(item, (void *)state); break;
        case 3:
            OnchiSpeaker_TetherToKart(item, state);
            break;
        case 4: OnchiSpeaker_State2_Flight(item, (void *)state); break;
        case 6:
            OnchiSpeaker_OrbitBack(item, state);
            break;
        case 7: OnchiSpeaker_State2_Flight(item, (void *)state); break;
        case 9: OnchiSpeaker_State2_Flight(item, (void *)state); break;
        case 5: OnchiSpeaker_State2_Flight(item, (void *)state); break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    SpriteSlot_SetTransform(&item->sprite, item->position, item->rotation, item->scale);
    SpriteSlot_TickAnim(&item->sprite);
    if (*(signed char *)&item->sprite.animated) {
        DrawEffect_KartImpactRing_AdvanceByVfxDelta(state->effect, item->position, item->scale, item->sprite.alpha);
    } else {
        DrawEffect_KartImpactRing_AdvanceByVfxDelta(state->effect, item->position, item->scale, 0.0f);
    }
    if (state->timer) state->timer--;
    if (state->timer8) state->timer8--;
    if (state->timerc) state->timerc--;
    if (state->timer10) state->timer10--;
}

