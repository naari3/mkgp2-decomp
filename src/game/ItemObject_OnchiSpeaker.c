#include "game/objview/item_state_private.h"
#include "game/OnchiSpeakerFlightPrivate.h"
#include "game/OnchiSpeakerTickPrivate.h"

/* Active (attached to kart) state for the Onchi Speaker item. */

typedef struct OnchiEffect {
    unsigned char pad0[0x8c];
    Vec3 pos;
    unsigned char pad98[0xcc - 0x98];
    Item *item;
    unsigned char padd0[0x11c - 0xd0];
    void *driver;
} OnchiEffect;

typedef struct OnchiDriverInput {
    unsigned char pad0[0x10];
    unsigned long long buttons;
} OnchiDriverInput;

typedef struct OnchiDriver {
    unsigned char pad0[0x304];
    OnchiDriverInput *input;
} OnchiDriver;

typedef struct OnchiActiveState {
    unsigned char pad0[4];
    unsigned int timer;
    unsigned int holdTimer;
    unsigned int smokeTimer;
    unsigned char pad10[4];
    float blend;
    float wobble;
    unsigned char pad1c[0x34 - 0x1c];
    Vec3 offset;
    Vec3 delta;
    OnchiEffect *effect;
    unsigned char pad50[0x9c - 0x50];
    OnchiDriver *driver;
} OnchiActiveState;

extern float BuildOrientationFromYaw(float);
extern void DrawEffect_Free(OnchiEffect *);
extern OnchiEffect *DrawEffect_SpawnDirect(void *);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *);
extern void GetSpawnPosition(Vec3 *, float, float, float);
extern void Item_DecayVelocityScalar(Item *, float);
extern void JointByName_GetWorldPosition(Vec3 *, void *, const char *);
extern void *KartDriver_GetKartRootMtx(void *);
extern float KartFxParam_GetConst1p5(void *);
extern void Mtx44_GetTranslation_ColMajor(Vec3 *, float (*)[4]);
extern void Mtx44_GetTranslation_RowMajor(Vec3 *, void *);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec3 *, float (*)[4], Vec3);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec3 *, float (*a1)[4], Vec3 *);
static inline void Mtx44_TransformVec3_ByValue(Vec3 *a0, float (*a1)[4], Vec3 a2) { Mtx44_TransformVec3(a0, a1, &a2); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern void Mtx_TransposeToMtx44(float (*)[4], void *);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *, int, float);
extern void SpriteSlot_SetScale(void *, float);
extern void Vec2_RotateY(Vec3 *, Vec3 *, float);
extern void Vec3_Add_DestFirst(Vec3 *, Vec3 *, Vec3 *);
extern float Vec3_HorizontalYawTo(Vec3 *, Vec3 *);
#ifdef __MWERKS__
extern void Vec3_Lerp(Vec3 *, Vec3, Vec3, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(Vec3 *, Vec3 *, Vec3 *, float);
static inline void Vec3_Lerp_ByValue(Vec3 *a0, Vec3 a1, Vec3 a2, float a3) { Vec3_Lerp(a0, &a1, &a2, a3); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern void Vec3_Subtract_DestFirst(Vec3 *, Vec3 *, Vec3 *);
extern double sin(double);

extern void DrawEffect_Cb_KartWheelSmokeOrbital_Tick();
extern void DrawEffect_Cb_UVScroll_Tick();
extern const Vec3 OnchiSpeaker_State2_Active_rodata_8032F4F8;
extern const char lbl_8032F504[];
extern const float lbl_806D5F18, lbl_806D5F2C, lbl_806D5F30;
extern const float lbl_806D5F34, lbl_806D5F38, lbl_806D5F3C, lbl_806D5F40;
extern const float lbl_806D5F44;

#pragma exceptions on
void OnchiSpeaker_State2_Active(Item *item, OnchiActiveState *state)
{
    float m[4][4];
    Vec3 root;
    Vec3 local;
    Vec3 kart;
    OnchiEffect *smoke;
    OnchiDriverInput *input;
    float yaw;

    switch (item->subphase) {
    case 0:
        item->subphase++;
        item->step = 0;
    case 1:
        switch (item->step) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(item->sprite, 2, lbl_806D5F18);
            SpriteSlot_SetScale(item->sprite, 1.0f);
            GetSpawnPosition(&item->velocity, lbl_806D5F18, lbl_806D5F18, lbl_806D5F18);
            item->x3c = 0;
            state->blend = lbl_806D5F18;
            state->wobble = lbl_806D5F18;
            state->timer = 1800;
            state->holdTimer = 10;
            state->smokeTimer = 0;
            state->effect = DrawEffect_SpawnDirect(DrawEffect_Cb_UVScroll_Tick);
            if (state->effect) {
                state->effect->driver = state->driver;
                state->effect->item = item;
            }
            item->step++;
            break;
        case 1:
            break;
        }
        if (FinalLapCoinJump_CheckActiveForObject(state->driver)) {
            item->visible = 0;
        } else {
            item->visible = 1;
        }
        if (state->timer == 0) {
            item->scale -= lbl_806D5F2C;
            if (item->scale < lbl_806D5F18) {
                item->visible = 0;
                DrawEffect_Free(state->effect);
                state->effect = 0;
                item->phase = 3;
                item->subphase = 0;
                break;
            }
        } else if (state->smokeTimer == 0) {
            smoke = DrawEffect_SpawnDirect(DrawEffect_Cb_KartWheelSmokeOrbital_Tick);
            if (smoke) {
                JointByName_GetWorldPosition(&smoke->pos, item->sprite, lbl_8032F504);
                smoke->driver = state->driver;
            }
            state->smokeTimer = 10;
        }
        Item_DecayVelocityScalar(item, lbl_806D5F30 * KartFxParam_GetConst1p5(state->driver));
        state->blend += lbl_806D5F2C;
        if (1.0f < state->blend) {
            state->blend = 1.0f;
        }
        state->wobble = BuildOrientationFromYaw(lbl_806D5F34 + state->wobble);
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(state->driver));
        Mtx44_GetTranslation_ColMajor(&root, m);
        local = OnchiSpeaker_State2_Active_rodata_8032F4F8;
        Vec2_RotateY(&local, &local, lbl_806D5F38 * (float)sin(state->wobble));
        Mtx44_TransformVec3(&local, m, local);
        yaw = Vec3_HorizontalYawTo(&item->pos, &root);
        Vec3_Lerp(&item->pos, local, item->pos, state->blend);
        item->rotation.x = BuildOrientationFromYaw(lbl_806D5F18 * state->blend + item->rotation.x * (1.0f - state->blend));
        item->rotation.y = BuildOrientationFromYaw(yaw * state->blend + item->rotation.y * (1.0f - state->blend));
        if (state->holdTimer == 0) {
            input = state->driver->input;
            if ((input->buttons & 0x02000000ULL) == 0) {
                state->timer = 0;
            }
            if (input->buttons & 0x00010000ULL) {
                DrawEffect_Free(state->effect);
                state->effect = 0;
                item->subphase = 2;
                item->step = 0;
            }
        }
        break;
    case 2:
        Mtx44_GetTranslation_RowMajor(&kart, KartDriver_GetKartRootMtx(state->driver));
        switch (item->step) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(item->sprite, 0, lbl_806D5F18);
            SpriteSlot_SetScale(item->sprite, 1.0f);
            Vec3_Subtract_DestFirst(&state->offset, &item->pos, &kart);
            GetSpawnPosition(&state->delta, lbl_806D5F18, lbl_806D5F3C, lbl_806D5F18);
            item->step++;
            break;
        case 1:
            break;
        }
        item->scale -= lbl_806D5F2C;
        if (item->scale < lbl_806D5F18) {
            item->visible = 0;
            item->phase = 3;
            item->subphase = 0;
            break;
        }
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - lbl_806D5F40);
        Item_DecayVelocityScalar(item, lbl_806D5F30 * KartFxParam_GetConst1p5(state->driver));
        state->delta.y += lbl_806D5F44;
        Vec3_Add_DestFirst(&state->offset, &state->offset, &state->delta);
        Vec3_Add_DestFirst(&item->pos, &kart, &state->offset);
        break;
    }
}

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec3, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec3 *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec3 a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern void Vec3_Copy(Vec3 *, Vec3 *);
extern const float lbl_806D5F18, lbl_806D5F1C, lbl_806D5F20, lbl_806D5F2C;
extern const float lbl_806D5F40, lbl_806D5F44, lbl_806D5F48;
#pragma exceptions on
void OnchiSpeaker_State2_Flight(Item *item, OnchiFlightState *state)
{
    Vec3 initialRoot;
    Vec3 root;
    float height;
    switch (item->subphase) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(item->sprite, 0, lbl_806D5F18);
        SpriteSlot_SetScale(item->sprite, lbl_806D5F1C);
        ItemObject_GetGroundTypeAt(item->pos, &state->height, 0);
        if ((int)(unsigned char)item->reason != 5) state->timer = 10;
        else state->timer = 0;
        if ((int)(unsigned char)item->reason == 5) item->velocity.y = lbl_806D5F18;
        if (state->driver) {
            Mtx44_GetTranslation_RowMajor(&initialRoot, KartDriver_GetKartRootMtx(state->driver));
            Vec3_Subtract_DestFirst(&state->offset, &item->pos, &initialRoot);
            Vec3_Copy(&state->delta, &item->velocity);
            GetSpawnPosition(&item->velocity, lbl_806D5F18, lbl_806D5F18, lbl_806D5F18);
        }
        item->subphase++;
        break;
    case 1:
        break;
    }
    if (state->timer == 0) {
        item->scale -= lbl_806D5F2C;
        if (item->scale < lbl_806D5F18) {
            item->visible = 0;
            item->phase = 3;
            item->subphase = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(item, lbl_806D5F20);
    switch (item->reason) {
    case 1:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - lbl_806D5F40);
        break;
    case 4:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - lbl_806D5F40);
        break;
    case 7:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - lbl_806D5F40);
        break;
    case 9:
        item->rotation.x = BuildOrientationFromYaw(lbl_806D5F48 + item->rotation.x);
        break;
    }
    if (state->driver == 0) {
        if ((int)(unsigned char)item->reason != 5) item->velocity.y += lbl_806D5F44;
        if (ItemObject_GetGroundTypeAt(item->pos, &height, 0)) {
            item->pos.y += height - state->height;
            state->height = height;
        }
    } else {
        state->delta.y += lbl_806D5F44;
        Vec3_Add_DestFirst(&state->offset, &state->offset, &state->delta);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(state->driver));
        Vec3_Add_DestFirst(&item->pos, &root, &state->offset);
    }
}

/* Held/launch/homing state for the Onchi Speaker item. */

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float, float, float, Item *, int);
extern void Item_InitLaunchFromKart(float, float, Item *, Vec3 *);
extern void *KartDriver_GetJointByIdx(void *, int);
extern void ItemTracker_AcquireLock(Item *);
extern void ItemTracker_SetTrackPhase(Item *, int);
extern void Item_HomingScanAndSteer(Item *, float *, int);
extern void Item_AccelClampVelocity(Item *, float, float);
extern int ItemCollision_Check(Item *);
extern int ItemAlias_HitRemapLookup(int);
extern void *ItemTracker_GetTargetKart(Item *);
extern void RaceVoice_OnItemHitKart(void *, void *, short, int);
extern void RaceVoice_OnItemBlocked(void *, void *);
extern void RaceVoice_OnItemResult3(void *, void *);
extern void RaceVoice_OnItemResult4(void *, void *);
extern void ItemHit_Dispatch(Item *, int, int, int);
extern void ItemTracker_ReleaseLock(Item *);
extern void Item_ComputeYawRelativeApproach(Vec3 *, void *, Vec3 *, Vec3 *);
extern float Vec3_ToYaw(Vec3 *);
extern void SoundMgr_PlaySE_Positional(int, Vec3, int);
extern int Item_CheckWallCollision(Item *, Vec3 *, int);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float, float, Item *, Vec3, int, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, Item *, Vec3 *, int, int);
static inline void Item_BounceOffWall_ByValue(float a4, float a5, Item *a0, Vec3 a1, int a2, int a3) { Item_BounceOffWall(a4, a5, a0, &a1, a2, a3); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceProjectileSimple(float, float, Item *, float *);
extern int g_ccClass;

static inline void SetLaunchGround(Item *item, State *state)
{
    ItemObject_GetGroundTypeAt(item->pos, &state->height, 0);
}

static inline void DeflectSpeaker(Item *item, State *state)
{
    Vec3 vel, pos;
    RaceVoice_OnItemResult3(state->owner, ItemTracker_GetTargetKart(item));
    state->counter = 0;
    vel = item->velocity;
    pos = item->pos;
    Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), &pos, &vel);
    item->rotation.y = Vec3_ToYaw(&item->velocity);
    ItemTracker_SetTrackPhase(item, 0);
    state->x8 = 5;
}

static inline void PlayImpactSound(Item *item)
{
    SoundMgr_PlaySE_Positional(203, item->pos, 0);
}

static inline void BounceSpeaker(Item *item, Vec3 *wall)
{
    Item_BounceOffWall(0.2f, 2.0f, item, *wall, 203, 2);
}

#pragma exceptions on
void OnchiSpeaker_State1_Held(Item *item, State *state)
{
    Vec3 wall;
    switch (item->subphase) {
    case 0:
        item->subphase++;
        item->step = 0;
    case 1:
        switch (item->step) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(item->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(item->sprite, 1.0f);
            item->visible = 1;
            item->scale = 0.0f;
            item->step++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(3.0f, 2.8797926902770996f, 1.2f, item, 1);
            if (FinalLapCoinJump_CheckActiveForObject(state->owner)) item->visible = 0;
            else item->visible = 1;
            switch (state->action) {
            case 1:
                item->visible = 1;
                state->action = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(item->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, item, &state->delta);
                item->subphase++;
                item->step = 0;
                break;
            case 2:
                state->action = 0;
                item->visible = 0;
                item->phase = 3;
                item->subphase = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&state->delta, KartDriver_GetJointByIdx(state->owner, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (item->step) {
        case 0:
            ItemTracker_AcquireLock(item);
            ItemTracker_SetTrackPhase(item, 1);
            item->tracking = 1;
            item->x3c = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(item->sprite, 1, 0.0f);
            SpriteSlot_SetScale(item->sprite, 1.0f);
            SetLaunchGround(item, state);
            state->height = item->pos.y - state->height;
            state->timer = 300;
            state->x8 = 0;
            item->step++;
            break;
        case 1:
            break;
        }
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        Item_AccelClampVelocity(item, g_ccClass == 0 ? 17.0f : 22.0f, g_ccClass == 0 ? 1.0f : 2.0f);
        Item_DecayVelocityScalar(item, 3.0f);
        switch (ItemCollision_Check(item)) {
        case 1: {
            short hit = ItemAlias_HitRemapLookup(item->id);
            RaceVoice_OnItemHitKart(state->owner, ItemTracker_GetTargetKart(item), hit, 0);
            state->target = ItemTracker_GetTargetKart(item);
            ItemHit_Dispatch(item, 0, 0, 0);
            ItemTracker_ReleaseLock(item);
            item->tracking = 0;
            item->phase = 2;
            item->subphase = 0;
            item->reason = 0;
            return;
        }
        case 2:
            RaceVoice_OnItemBlocked(state->owner, ItemTracker_GetTargetKart(item));
            state->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->tracking = 0;
            item->velocity.y = 2.0f;
            item->velocity.x *= 0.1f;
            item->velocity.z *= 0.1f;
            item->phase = 2;
            item->subphase = 0;
            item->reason = 1;
            return;
        case 3:
            DeflectSpeaker(item, state);
            break;
        case 4:
            RaceVoice_OnItemResult4(state->owner, ItemTracker_GetTargetKart(item));
            state->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->tracking = 0;
            item->phase = 2;
            item->subphase = 0;
            item->reason = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        if (state->x8 == 0) ItemTracker_SetTrackPhase(item, 1);
        if (item->tracking == 2) {
            ItemTracker_ReleaseLock(item);
            item->tracking = 0;
            if (item->hit == 1) {
                PlayImpactSound(item);
                Vec3_Add_DestFirst(&item->velocity, &item->velocity, &item->impulse);
                item->velocity.y = 2.0f;
                item->velocity.x *= 0.2f;
                item->velocity.z *= 0.2f;
                item->phase = 2;
                item->subphase = 0;
                item->reason = 4;
            } else {
                item->phase = 2;
                item->subphase = 0;
                item->reason = 6;
            }
            return;
        }
        if (Item_CheckWallCollision(item, &wall, 0)) {
            ItemTracker_ReleaseLock(item);
            item->tracking = 0;
            BounceSpeaker(item, &wall);
            item->phase = 2;
            item->subphase = 0;
            item->reason = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &state->height)) {
            ItemTracker_ReleaseLock(item);
            item->tracking = 0;
            item->phase = 2;
            item->subphase = 0;
            item->reason = 9;
            return;
        }
        if (state->timer == 0) {
            ItemTracker_ReleaseLock(item);
            item->tracking = 0;
            item->phase = 2;
            item->subphase = 0;
            item->reason = 5;
        }
        break;
    }
}

#ifdef __MWERKS__
extern void DrawEffect_KartImpactRing_AdvanceByVfxDelta(void *, Vec3, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_KartImpactRing_AdvanceByVfxDelta(void *, Vec3 *, float, float);
static inline void DrawEffect_KartImpactRing_AdvanceByVfxDelta_ByValue(void *a0, Vec3 a1, float a2, float a3) { DrawEffect_KartImpactRing_AdvanceByVfxDelta(a0, &a1, a2, a3); }
#define DrawEffect_KartImpactRing_AdvanceByVfxDelta DrawEffect_KartImpactRing_AdvanceByVfxDelta_ByValue
#endif
extern void ItemObject_DecrementCategoryBudget(Item *);
extern int Item_AdvanceTetherToJoint13(float, float, float, Item *, float *);
extern int Item_OrbitAnchorKart(Item *, Vec3 *, unsigned int, float, float);
extern void SpriteSlot_Container_Free(Item *);
extern void SpriteSlot_InitNonLoop(void *, int);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *, Vec3, Vec3, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec3 *, Vec3 *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *a0, Vec3 a1, Vec3 a2, float a3) { SpriteSlot_SetTransform(a0, &a1, &a2, a3); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
extern void SpriteSlot_TickAnim(void *);
extern const float lbl_806D5F18, lbl_806D5F1C, lbl_806D5F20, lbl_806D5F24, lbl_806D5F28;
#pragma exceptions on
void ItemObject_Tick_Kind3c_OnchiSpeaker(Item *item)
{
    OnchiSpeakerTickState *state = (OnchiSpeakerTickState *)((char *)item + 0xec);
    switch (item->phase) {
    case 0:
        SpriteSlot_InitNonLoop(item->sprite, 0x40);
        item->sprite[0] = 4;
        item->flags8c = 3;
        item->tracking = 0;
        item->phase = 1;
        item->subphase = 0;
    case 1:
        OnchiSpeaker_State1_Held(item, (void *)state);
        break;
    case 2:
        switch (item->reason) {
        case 0: OnchiSpeaker_State2_Active(item, (void *)state); break;
        case 1: OnchiSpeaker_State2_Flight(item, (void *)state); break;
        case 3:
            switch (item->subphase) {
            case 0:
                GetSpawnPosition(&item->velocity, lbl_806D5F18, lbl_806D5F18, lbl_806D5F18);
                item->x3c = 0;
                SpriteSlot_SetAnimFrameAndApplyScale(item->sprite, 0, lbl_806D5F18);
                SpriteSlot_SetScale(item->sprite, lbl_806D5F1C);
                state->height = lbl_806D5F18;
                state->lift = item->param;
                item->subphase++;
                break;
            case 1: break;
            }
            if (Item_AdvanceTetherToJoint13(state->lift, lbl_806D5F28, lbl_806D5F28, item, &state->height)) {
                item->visible = 0;
                item->phase = 3;
                item->subphase = 0;
            }
            break;
        case 4: OnchiSpeaker_State2_Flight(item, (void *)state); break;
        case 6:
            switch (item->subphase) {
            case 0:
                GetSpawnPosition(&item->velocity, lbl_806D5F18, lbl_806D5F18, lbl_806D5F18);
                item->x3c = 0;
                SpriteSlot_SetAnimFrameAndApplyScale(item->sprite, 0, lbl_806D5F18);
                SpriteSlot_SetScale(item->sprite, lbl_806D5F1C);
                Vec3_Subtract_DestFirst(&state->delta, &item->pos, &item->anchor->pos);
                state->timer = 30;
                item->subphase++;
                break;
            case 1: break;
            }
            Item_DecayVelocityScalar(item, lbl_806D5F20);
            if (Item_OrbitAnchorKart(item, &state->delta, state->timer, lbl_806D5F24, lbl_806D5F24)) {
                item->visible = 0;
                item->phase = 3;
                item->subphase = 0;
            }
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
    Vec3_Add_DestFirst(&item->pos, &item->pos, &item->velocity);
    SpriteSlot_SetTransform(item->sprite, item->pos, item->rotation, item->param);
    SpriteSlot_TickAnim(item->sprite);
    if (*(signed char *)&item->visible) {
        DrawEffect_KartImpactRing_AdvanceByVfxDelta(state->effect, item->pos, item->param, item->scale);
    } else {
        DrawEffect_KartImpactRing_AdvanceByVfxDelta(state->effect, item->pos, item->param, lbl_806D5F18);
    }
    if (state->timer) state->timer--;
    if (state->timer8) state->timer8--;
    if (state->timerc) state->timerc--;
    if (state->timer10) state->timer10--;
}

