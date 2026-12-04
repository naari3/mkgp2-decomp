#include "game/types/Vec3.h"
#include "game/types/CameraView.h"

/* ---- GabyouItemHit.cpp ---- */
/* ASM-derived partial views; no Ghidra type access was available.
 * Matches (0.0f literals in the spray GetSpawnPosition).
 * The sole residual is the first velocity setup's scratch FP scheduling:
 * target multiplies the speed then loads zero in f1/copies f1 to f2;
 * CW loads zero in f2 before the multiply/copies f2 to f1.
 * No inline ASM or manually emitted EH is used. */
struct GabyouHitItem {
    unsigned char pad00[8]; int type;
    unsigned char pad0C[0x1C]; unsigned char active;
    unsigned char pad29[0x77]; Vec3 position;
    unsigned char padAC[0x1C]; unsigned char state, hitFlag;
    unsigned char padCA[0xB6]; unsigned int owner94, owner98;
    unsigned char pad188[0x54]; signed char mode;
    unsigned char pad1DD[3]; unsigned int modeData;
    unsigned char pad1E4[8];
};
struct GabyouHitContext {
    unsigned char pad00[0x94]; unsigned int owner94, owner98;
    void *driver; unsigned char padA0[0x50]; signed char mode;
    unsigned char padF1[3]; unsigned int modeData;
};
struct GabyouHitEffect {
    unsigned char pad00[0x8C]; Vec3 position;
    unsigned char pad98[0xC]; Vec3 velocity;
    unsigned char padB0[0x6C]; void *owner; Vec3 scale;
    unsigned char pad12C[0x64]; unsigned char flags[4];
};
extern "C" {
GabyouHitItem *ItemObject_SpawnWithAlias(int, int);
void * DrawEffect_SpawnDirect(void *);
void Effect_ExplosionPiece_Update(GabyouHitEffect *);
void Vec3_Copy(Vec3 *, const Vec3 *);
void GetSpawnPosition(void *, float, float, float);
void Vec2_RotateX(Vec3 *, const Vec3 *, float);
void Vec2_RotateY(Vec3 *, const Vec3 *, float);
float Rand_RangeFloat(float, float);
void SoundMgr_PlaySE_Positional(int, Vec3, int);
int KartItem_QueryEffectStateFromIse(void *);
void ItemHit_Dispatch(void *, void *, const Vec3 *, void *);
void *memset(void *, int, unsigned long);
extern const float lbl_806D5D20, lbl_806D5D24, lbl_806D5D2C;
extern const float lbl_806D5D34, lbl_806D5D38, lbl_806D5D3C;
extern const float lbl_806D5D40, lbl_806D5D44, lbl_806D5D48, lbl_806D5D4C;

void GabyouItem_OnHitFlush_2Eto31(GabyouHitItem *item, GabyouHitContext *context)
{
    switch (item->type) {
    case 0x2E: {
        GabyouHitItem *spawn = ItemObject_SpawnWithAlias(0x64, 0xFF);
        if (spawn) {
            Vec3_Copy(&spawn->position, &item->position);
            spawn->owner94 = context->owner94;
            spawn->owner98 = context->owner98;
        }
        break;
    }
    case 0x2F: {
        GabyouHitItem *spawn = ItemObject_SpawnWithAlias(0x63, 0xFF);
        if (spawn) {
            spawn->mode = context->mode;
            spawn->modeData = context->modeData;
            Vec3_Copy(&spawn->position, &item->position);
            spawn->owner94 = context->owner94;
            spawn->owner98 = context->owner98;
        }
        break;
    }
    case 0x30: case 0x31:
        if (context->mode == 0) {
            for (int i = 0; i < 3; ++i) {
                GabyouHitEffect *effect = (GabyouHitEffect *)DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (effect) {
                    Vec3_Copy(&effect->position, &item->position);
                    GetSpawnPosition(&effect->velocity, 0.0f, 0.0f, lbl_806D5D2C * Rand_RangeFloat(lbl_806D5D34, lbl_806D5D38));
                    Vec2_RotateX(&effect->velocity, &effect->velocity,
                        lbl_806D5D3C * Rand_RangeFloat(lbl_806D5D40, lbl_806D5D20));
                    Vec2_RotateY(&effect->velocity, &effect->velocity,
                        lbl_806D5D3C * Rand_RangeFloat(lbl_806D5D44, lbl_806D5D48));
                    effect->flags[0] = 1;
                    effect->flags[1] = 1;
                    effect->flags[2] = 1;
                    effect->owner = context->driver;
                    GetSpawnPosition(&effect->scale, lbl_806D5D4C, lbl_806D5D4C, lbl_806D5D24);
                    effect->flags[3] = 1;
                }
            }
            SoundMgr_PlaySE_Positional(0x87, item->position, 0);
        } else {
            GabyouHitItem *spawn = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (spawn) {
                Vec3_Copy(&spawn->position, &item->position);
                spawn->owner94 = context->owner94;
                spawn->owner98 = context->owner98;
            }
            if (context->driver && KartItem_QueryEffectStateFromIse(context->driver) == 1) {
                GabyouHitItem hit;
                memset(&hit, 0, sizeof(hit));
                hit.type = 0x2E;
                hit.owner98 = context->owner98;
                ItemHit_Dispatch(&hit, 0, &item->position, context->driver);
            }
        }
        break;
    }
    item->active = 0;
    item->state = 3;
    item->hitFlag = 0;
}
}

/* ---- GabyouItemImpact.cpp ---- */
/* Impact state for item types 0x2e..0x31. Views contain only observed fields.
 * Target and callees audited from disassembly; Ghidra was unavailable.
 * Ground/audio positions are copied by-value in the observed ABI. Literal
 * zero in the expiry calculation is required for the native FP web; the
 * existing shared-pool postprocessor maps it to lbl_806D5D20.
 * The 1.0f scale literal (lbl_806D5D24) fixes the counter store schedule.
 * Native text is 816 bytes; automatic extab/extabindex are exact. */
struct ImpactItem {
    unsigned char opaque00[8];
    int kind;
    unsigned char opaque0c[0x1c];
    unsigned char enabled;
    unsigned char opaque29[3];
    float lifetime;
    Vec3 scale;
    unsigned char opaque3c[0x64];
    Vec3 position;
    float yaw;
    unsigned char opaqueb0[8];
    Vec3 velocity;
    unsigned char opaquec4[4];
    signed char state, phase;
    unsigned char opaqueca;
    unsigned char groundType;
};
struct ImpactContext {
    unsigned char opaque00[4];
    unsigned int counter, delay;
    unsigned char opaque0c[8];
    float groundY;
    unsigned char opaque18[0x1c];
    Vec3 relativePosition, velocity;
    unsigned char opaque4c[0x50];
    void *driver;
};
extern "C" {
#ifdef __MWERKS__
signed char ItemObject_GetGroundTypeAt(Vec3, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec3 *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec3 a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
void * KartDriver_GetKartRootMtx(void *);
void Mtx44_GetTranslation_RowMajor(Vec3 *, const void *);
void Vec3_Subtract_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Vec3_Add_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
float BuildOrientationFromYaw(float);
void Item_DecayVelocityScalar(void *, float);
extern const float lbl_806D5D20, lbl_806D5D24, lbl_806D5D2C;
extern const float lbl_806D5D50, lbl_806D5D54, lbl_806D5D58;
extern const float lbl_806D5D5C, lbl_806D5D60;

static inline void InitializeImpactScale(ImpactItem *item, ImpactContext *context, float scale)
{
    context->counter = 0;
    GetSpawnPosition(&item->scale, scale, scale, scale);
}

void GabyouItem_OnImpactTick_2Eto31(ImpactItem *item, ImpactContext *context)
{
    Vec3 initialTranslation;
    Vec3 currentTranslation;
    float groundY;
    float zero, decrement, lifetime;
    switch (item->phase) {
    case 0:
        ItemObject_GetGroundTypeAt(item->position, &context->groundY, 0);
        if ((int)item->groundType != 5) context->delay = 10;
        else context->delay = 0;
        if ((int)item->groundType == 5) item->velocity.y = lbl_806D5D20;
        if (context->driver) {
            GetSpawnPosition(&item->velocity, lbl_806D5D20, lbl_806D5D20, lbl_806D5D20);
            Mtx44_GetTranslation_RowMajor(&initialTranslation, KartDriver_GetKartRootMtx(context->driver));
            Vec3_Subtract_DestFirst(&context->relativePosition, &item->position, &initialTranslation);
            GetSpawnPosition(&context->velocity, lbl_806D5D20, lbl_806D5D50, lbl_806D5D20);
            SoundMgr_PlaySE_Positional(0xcb, item->position, 0);
        }
        InitializeImpactScale(item, context, 1.0f);
        ++item->phase;
        break;
    case 1:
    default:
        break;
    }
    if (context->delay == 0) {
        lifetime = item->lifetime;
        decrement = lbl_806D5D54;
        zero = 0.0f;
        item->lifetime = lifetime - decrement;
        if (item->lifetime < zero) {
            item->enabled = 0;
            item->state = 3;
            item->phase = 0;
            return;
        }
    }
    if (!context->driver) {
        if ((int)item->groundType != 5) item->velocity.y += lbl_806D5D58;
        if (ItemObject_GetGroundTypeAt(item->position, &groundY, 0)) {
            item->position.y += groundY - context->groundY;
            context->groundY = groundY;
        }
    } else {
        context->velocity.y += lbl_806D5D58;
        Vec3_Add_DestFirst(&context->relativePosition, &context->relativePosition, &context->velocity);
        Mtx44_GetTranslation_RowMajor(&currentTranslation, KartDriver_GetKartRootMtx(context->driver));
        Vec3_Add_DestFirst(&item->position, &currentTranslation, &context->relativePosition);
    }
    item->yaw = BuildOrientationFromYaw(lbl_806D5D5C + item->yaw);
    switch ((signed char)item->groundType) {
    case 9: item->yaw = BuildOrientationFromYaw(lbl_806D5D60 + item->yaw); break;
    case 0: item->yaw = BuildOrientationFromYaw(item->yaw - lbl_806D5D60); break;
    case 5: default: break;
    }
    switch (item->kind) {
    case 0x2e: Item_DecayVelocityScalar(item, lbl_806D5D24); break;
    case 0x2f: Item_DecayVelocityScalar(item, lbl_806D5D24); break;
    case 0x30: Item_DecayVelocityScalar(item, lbl_806D5D2C); break;
    case 0x31: Item_DecayVelocityScalar(item, lbl_806D5D2C); break;
    }
}
}

/* ---- GabyouItemHeld.cpp ---- */
/* Held/launch/homing/attached-effect phases, reconstructed from the target
 * 800E6F78..800E7EC4. These local views describe only observed fields. */
struct HeldKart;
struct HeldEffectBus {
    unsigned char pad00[8];
    HeldKart *nextTarget;
    unsigned char pad0C[0x40];
    int itemType;
};
struct HeldKart {
    unsigned char pad00[0x304];
    HeldEffectBus *effects;
};
struct HeldEffect {
    unsigned char pad00[0x190];
    unsigned char held;
};
struct HeldSprite {
    unsigned char pad00[9];
    unsigned char advancing, completed;
    unsigned char pad0B[9];
};
struct HeldItem {
    unsigned char pad00[8];
    int type;
    unsigned char pad0C[8];
    HeldSprite sprite;
    unsigned char active;
    unsigned char pad29[3];
    float lifetime;
    Vec3 displayScale;
    unsigned char collisionEnabled;
    unsigned char pad3D[0x50];
    unsigned char trackPhase, surface;
    unsigned char pad8F[0x11];
    Vec3 position, rotation, velocity;
    float scale;
    signed char state, phase, subphase, kind;
};
struct HeldContext {
    unsigned char attached;
    unsigned char pad01[3];
    unsigned int timer, timer8, timerC;
    unsigned char pad10[4];
    float progress;
    unsigned char pad18[0x1C];
    Vec3 offset;
    unsigned char pad40[0xC];
    HeldEffect *effect;
    unsigned char pad50[0x2C];
    unsigned int homing;
    unsigned char pad80[0x18];
    HeldKart *owner, *target;
    signed char command;
};
struct HeldRadii { Vec3 entry[11]; };
extern "C" {
extern const HeldRadii GabyouItem_Tick_HeldAndHoming_2Eto31_rodata_8032EEAC;
extern int g_ccClass;
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
void SpriteSlot_SetAnimFrameAndApplyScale(void *, signed char, float);
void SpriteSlot_SetScale(HeldSprite *, float);
void GabyouItem_BuildLocalTransformFromHandJoint(float, float, float, HeldItem *, int);
unsigned char FinalLapCoinJump_CheckActiveForObject(HeldKart *);
void Item_InitLaunchFromKart(float, float, HeldItem *, const Vec3 *);
void *KartDriver_GetJointByIdx(HeldKart *, int);
void Mtx44_GetTranslation_RowMajor(Vec3 *, const void *);
float Mtx44_GetYawOfPosZ_Padded(const void *);
void ItemTracker_AcquireLock(HeldItem *);
void ItemTracker_SetTrackPhase(HeldItem *, int);
void ItemTracker_ReleaseLock(HeldItem *);
HeldKart *ItemTracker_GetTargetKart(HeldItem *);
#ifdef __MWERKS__
signed char ItemObject_GetGroundTypeAt(Vec3, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec3 *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec3 a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
void Item_AccelClampVelocity(HeldItem *, float, float);
void RaceVoice_OnItemMove(const Vec3 *);
void Item_HomingScanAndSteer(HeldItem *, float *, int);
int ItemCollision_Check(HeldItem *);
int ItemAlias_HitRemapLookup(int);
int RaceVoice_OnItemHitKart(HeldKart *, HeldKart *, short, int);
void RaceVoice_OnItemBlocked(HeldKart *, HeldKart *);
void RaceVoice_OnItemResult4(HeldKart *, HeldKart *);
void RaceVoice_OnItemResult3(HeldKart *, HeldKart *);
#ifdef __MWERKS__
void Item_ComputeYawRelativeApproach(Vec3 *, HeldKart *, Vec3, Vec3);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(Vec3 *, HeldKart *, Vec3 *, Vec3 *);
static inline void Item_ComputeYawRelativeApproach_ByValue(Vec3 *a0, HeldKart *a1, Vec3 a2, Vec3 a3) { Item_ComputeYawRelativeApproach(a0, a1, &a2, &a3); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
float Vec3_ToYaw(const Vec3 *);
int Item_CheckWallCollision(HeldItem *, void *, void *);
int Item_AdvanceProjectileSimple(float, float, HeldItem *, float *);
int KartCharacterParam_GetIdentityIndex(HeldKart *);
float KartFxParam_GetConst1p5(HeldKart *);
void Vec3_Subtract_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Vec3_Add_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Vec3_Scale(float, Vec3 *, const Vec3 *);
float Vec3_HorizontalYawTo(const Vec3 *, const Vec3 *);
float BuildOrientationFromYaw(float);
float AngleStepTowards_Shortest(float, float, float);
void Effect_TwoChild_Res8F_Update(void *);
void ItemObject_TargetFirstHomingMatch(HeldItem *, HeldKart *);
void ItemEffectBus_ClearMask(HeldEffectBus *, unsigned long long);
void ItemEffectBus_OrMask(HeldEffectBus *, unsigned long long);
int RaceVoice_SetSpeaker(HeldKart *, unsigned int, unsigned char);

static inline void Recover(HeldItem *item, int kind)
{
    item->state = 2;
    item->phase = 0;
    item->kind = kind;
}

void GabyouItem_Tick_HeldAndHoming_2Eto31(HeldItem *item, HeldContext *context)
{
    int collision;
    switch (item->phase) {
    case 0:
        ++item->phase;
        item->subphase = 0;
    case 1:
        switch (item->subphase) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            item->active = 1;
            item->lifetime = 0.0f;
            if (item->type == 0x31 && context->effect) context->effect->held = 1;
            context->timer = 0;
            ++item->subphase;
        case 1:
            switch (item->type) {
            case 0x2E:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, -0.26179934f, 1.0f, item, 1); break;
            case 0x2F:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, -0.26179934f, 1.0f, item, 1); break;
            case 0x30:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 0.6f, item, 1); break;
            case 0x31:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 0.6f, item, 1); break;
            }
            if (FinalLapCoinJump_CheckActiveForObject(context->owner)) item->active = 0;
            else item->active = 1;
            switch (context->command) {
            case 1:
                item->active = 1;
                context->command = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 0);
                item->lifetime = 1.0f;
                if (item->type == 0x31 && context->effect) context->effect->held = 0;
                Item_InitLaunchFromKart(5.0f, 0.0f, item, &context->offset);
                ++item->phase;
                item->subphase = 0;
                break;
            case 2:
                context->command = 0;
                item->active = 0;
                item->state = 3;
                return;
            }
            Mtx44_GetTranslation_RowMajor(&context->offset, KartDriver_GetJointByIdx(context->owner, 12));
            break;
        }
        break;
    case 2: {
        switch (item->subphase) {
        case 0:
            ItemTracker_AcquireLock(item);
            ItemTracker_SetTrackPhase(item, 1);
            item->trackPhase = 1;
            item->collisionEnabled = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 5, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            ItemObject_GetGroundTypeAt(item->position, &context->progress, 0);
            context->progress = item->position.y - context->progress;
            context->timer = 0;
            context->timer8 = 300;
            context->timerC = 0;
            ++item->subphase;
            break;
        case 1: break;
        }
        Item_AccelClampVelocity(item, g_ccClass == 0 ? 17.0f : 22.0f,
            g_ccClass == 0 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&item->position);
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        Item_DecayVelocityScalar(item, 1.0f);
        switch (item->type) {
        case 0x2E: Item_DecayVelocityScalar(item, 1.0f); break;
        case 0x2F: Item_DecayVelocityScalar(item, 1.0f); break;
        case 0x30: Item_DecayVelocityScalar(item, 0.6f); break;
        case 0x31: Item_DecayVelocityScalar(item, 0.6f); break;
        }
        collision = ItemCollision_Check(item);
        switch (collision) {
        case 1: {
            RaceVoice_OnItemHitKart(context->owner, ItemTracker_GetTargetKart(item),
                (short)ItemAlias_HitRemapLookup(item->type), 0);
        }
        case 2:
            if (collision == 2) RaceVoice_OnItemBlocked(context->owner, ItemTracker_GetTargetKart(item));
        case 4:
            if (collision == 4) RaceVoice_OnItemResult4(context->owner, ItemTracker_GetTargetKart(item));
            context->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->trackPhase = 0;
            if (collision == 1) { item->phase = 3; item->subphase = 0; return; }
            if (collision == 2) { Recover(item, 1); return; }
            Recover(item, 3);
            return;
        case 3: {
            RaceVoice_OnItemResult3(context->owner, ItemTracker_GetTargetKart(item));
            context->homing = 0;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), item->position, item->velocity);
            item->rotation.y = Vec3_ToYaw(&item->velocity);
            ItemTracker_SetTrackPhase(item, 0);
            context->timerC = 5;
            break;
        }
        case 5: ItemTracker_SetTrackPhase(item, 1); break;
        }
        if (context->timerC == 0) ItemTracker_SetTrackPhase(item, 1);
        if ((int)item->trackPhase == 2) {
            ItemTracker_ReleaseLock(item);
            item->trackPhase = 0;
            if ((int)item->surface == 1) {
                GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
                Recover(item, 4);
                return;
            }
            Recover(item, 6);
            return;
        }
        if (Item_CheckWallCollision(item, 0, 0)) {
            ItemTracker_ReleaseLock(item);
            item->trackPhase = 0;
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            Recover(item, 7);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &context->progress)) {
            ItemTracker_ReleaseLock(item);
            item->trackPhase = 0;
            Recover(item, 9);
            return;
        }
        if (context->timer8 == 0) {
            ItemTracker_ReleaseLock(item);
            item->trackPhase = 0;
            Recover(item, 5);
        }
        break;
    }
    case 3: {
        /* The target performs a 132-byte aggregate copy before subphase dispatch.
         * Its table remains externally owned; no surrounding rodata is claimed. */
        HeldRadii radii = GabyouItem_Tick_HeldAndHoming_2Eto31_rodata_8032EEAC;
        switch (item->subphase) {
        case 0: {
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            context->progress = 0.0f;
            context->attached = 0;
            Vec3 initialPosition;
            Mtx44_GetTranslation_RowMajor(&initialPosition, KartDriver_GetJointByIdx(context->target, 15));
            float radius = radii.entry[KartCharacterParam_GetIdentityIndex(context->target)].y;
            float ownerScale = KartFxParam_GetConst1p5(context->owner);
            initialPosition.y = ownerScale * radius + initialPosition.y;
            Vec3_Subtract_DestFirst(&context->offset, &item->position, &initialPosition);
            switch (item->type) {
            case 0x2E: context->timer = 900; break;
            case 0x2F: context->timer = 900; break;
            case 0x30: context->timer = 900; break;
            case 0x31: context->timer = 900; break;
            }
            context->timer8 = 10;
            if (item->type == 0x2E || item->type == 0x2F)
                context->effect = (HeldEffect *)DrawEffect_SpawnDirect(Effect_TwoChild_Res8F_Update);
            SoundMgr_PlaySE_Positional(0x98, item->position, 0);
            ++item->subphase;
            item->kind = 0;
        }
        case 1: {
            switch (item->type) {
            case 0x2E: Item_DecayVelocityScalar(item, 0.7f * KartFxParam_GetConst1p5(context->target)); break;
            case 0x2F: Item_DecayVelocityScalar(item, 0.7f * KartFxParam_GetConst1p5(context->target)); break;
            case 0x30: Item_DecayVelocityScalar(item, 0.5f * KartFxParam_GetConst1p5(context->target)); break;
            case 0x31: Item_DecayVelocityScalar(item, 0.5f * KartFxParam_GetConst1p5(context->target)); break;
            }
            if ((int)item->sprite.advancing == 1) context->progress += 0.016666668f;
            else context->progress += 0.033333335f;
            if (1.0f < context->progress) context->progress = 1.0f;
            Vec3 targetPosition;
            Mtx44_GetTranslation_RowMajor(&targetPosition, KartDriver_GetJointByIdx(context->target, 15));
            float radius = radii.entry[KartCharacterParam_GetIdentityIndex(context->target)].y;
            float ownerScale = KartFxParam_GetConst1p5(context->owner);
            targetPosition.y = ownerScale * radius + targetPosition.y;
            Vec3 scaledOffset;
            Vec3_Scale(1.0f - context->progress, &scaledOffset, &context->offset);
            Vec3_Add_DestFirst(&item->position, &targetPosition, &scaledOffset);
            float targetValue;
            float progress;
            if (0.9f < (progress = context->progress)) {
                switch (item->type) {
                case 0x2E: targetValue = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target)); break;
                case 0x2F: targetValue = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target)); break;
                case 0x30: targetValue = BuildOrientationFromYaw(3.141592f + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target))); break;
                case 0x31: targetValue = BuildOrientationFromYaw(3.141592f + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target))); break;
                }
                item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, targetValue, 0.087266445f);
            } else {
                float yaw = Vec3_HorizontalYawTo(&item->position, &targetPosition);
                yaw = progress * yaw;
                progress = 1.0f - progress;
                progress = progress * item->rotation.y + yaw;
                item->rotation.y = BuildOrientationFromYaw(progress);
            }
            if (1.0f == context->progress) {
                if (FinalLapCoinJump_CheckActiveForObject(context->target)) item->active = 0;
                else item->active = 1;
            } else item->active = 1;
            if (1.0f == context->progress) {
                if (context->attached == 0) {
                    context->attached = 1;
                    ItemObject_TargetFirstHomingMatch(item, context->target);
                }
                if (context->command != 0) {
                    context->command = 0;
                    HeldEffectBus *bus = context->target->effects;
                    if (item->type == 0x31) ItemEffectBus_ClearMask(bus, 0x1000000000000000ULL);
                    if (item->type == 0x30) ItemEffectBus_ClearMask(bus, 0x2000000000000000ULL);
                    ItemEffectBus_ClearMask(bus, 0x0800000000000000ULL);
                    Recover(item, 0);
                    context->attached = 1;
                    return;
                }
                HeldEffectBus *bus = context->target->effects;
                if (item->type == 0x31) ItemEffectBus_OrMask(bus, 0x1000000000000000ULL);
                if (item->type == 0x30) ItemEffectBus_OrMask(bus, 0x2000000000000000ULL);
                ItemEffectBus_OrMask(bus, 0x0800000000000000ULL);
                bus->itemType = item->type;
                HeldKart *effectTarget = context->target;
                if (item->type == 0x2E || item->type == 0x2F) {
                    if (KartItem_QueryEffectStateFromIse(effectTarget) == 2)
                        RaceVoice_SetSpeaker(context->target, context->timer, 1);
                    else if (KartItem_QueryEffectStateFromIse(context->target) == 4)
                        RaceVoice_SetSpeaker(context->target, context->timer, 1);
                    else if (KartItem_QueryEffectStateFromIse(context->target) == 3)
                        RaceVoice_SetSpeaker(context->target, context->timer, 1);
                    else RaceVoice_SetSpeaker(context->target, context->timer, 0);
                }
                if (context->timer == 0) {
                    if (item->type == 0x2E || item->type == 0x2F) {
                        int state = KartItem_QueryEffectStateFromIse(context->target);
                        if (state == 1 || state == 2) ItemHit_Dispatch(item, 0, &item->position, context->target);
                    }
                    bus = context->target->effects;
                    if (item->type == 0x31) ItemEffectBus_ClearMask(bus, 0x1000000000000000ULL);
                    if (item->type == 0x30) ItemEffectBus_ClearMask(bus, 0x2000000000000000ULL);
                    ItemEffectBus_ClearMask(bus, 0x0800000000000000ULL);
                    Recover(item, 0);
                    context->attached = 0;
                    return;
                }
                HeldKart *nextTarget;
                nextTarget = context->target->effects->nextTarget;
                if (nextTarget) {
                    /* regalloc_patterns 76: the cast keeps this from being a plain copy of
                     * the CSE temp, so the named local survives (`mr r27,r3` in this block). */
                    HeldEffectBus *previousBus = (HeldEffectBus *)(void *)context->target->effects;
                    if (item->type == 0x31) ItemEffectBus_ClearMask(previousBus, 0x1000000000000000ULL);
                    if (item->type == 0x30) ItemEffectBus_ClearMask(previousBus, 0x2000000000000000ULL);
                    ItemEffectBus_ClearMask(previousBus, 0x0800000000000000ULL);
                    context->target = nextTarget;
                    context->progress = 0.0f;
                    context->attached = 0;
                    Vec3 newPosition;
                    Mtx44_GetTranslation_RowMajor(&newPosition, KartDriver_GetJointByIdx(context->target, 15));
                    targetValue = radii.entry[KartCharacterParam_GetIdentityIndex(context->target)].y;
                    float nextScale = KartFxParam_GetConst1p5(context->owner);
                    newPosition.y = nextScale * targetValue + newPosition.y;
                    Vec3_Subtract_DestFirst(&context->offset, &item->position, &newPosition);
                    Mtx44_GetTranslation_RowMajor(&newPosition, KartDriver_GetKartRootMtx(context->target));
                    float difference = BuildOrientationFromYaw(Vec3_HorizontalYawTo(&item->position, &newPosition) - item->rotation.y);
                    if (0.0f < difference) {
                        SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 3, 0.0f);
                        SpriteSlot_SetScale(&item->sprite, 1.0f);
                    } else {
                        SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 4, 0.0f);
                        SpriteSlot_SetScale(&item->sprite, 1.0f);
                    }
                    SoundMgr_PlaySE_Positional(0x98, item->position, 0);
                }
                if ((int)item->sprite.completed == 1) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 2, 0.0f);
                    SpriteSlot_SetScale(&item->sprite, 1.0f);
                }
            }
            if ((item->type == 0x2E || item->type == 0x2F) && context->timer < 300) {
                unsigned int interval = (context->timer / 60) * 3 + 3;
                if (context->timer % interval < 2)
                    GetSpawnPosition(&item->displayScale, 2.0f, 1.0f, 1.0f);
                else GetSpawnPosition(&item->displayScale, 1.0f, 1.0f, 1.0f);
            }
            break;
        }
        }
        break;
    }
    }
}
}

/* ---- GabyouItemDispatch.cpp ---- */
/* --- owned .rodata 0x8032EAB0..0x8032EEAC (tools/own_data.py) --- */
extern "C" const char GabyouItem_Dispatch_2Eto31_rodata_8032EAB0[1020] = { 63, -128, 0, 0, 63, 51, 51, 51, 63, 102, 102, 102, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85 };
extern "C" /* Local ABI views, recovered from the complete dispatch disassembly. */
struct Matrix4 { float m[4][4]; };
struct GabyouDispatchView;
struct GabyouDispatchContext {
    unsigned char impactReady;
    unsigned char pad01[3];
    unsigned int timer, timer8, timerC, timer10;
    float tetherAngle, tetherStep;
    unsigned char pad1C[0x18];
    Vec3 anchorOffset;
    unsigned char pad40[0xC];
    GabyouDispatchView *effect;
    unsigned char pad50[0xC];
    GabyouDispatchView *children[2];
};
struct GabyouDispatchView {
    unsigned char pad00[8];
    int type;
    unsigned char pad0C[8];
    unsigned char sprite[0x14];
    signed char active;
    unsigned char pad29[3];
    float lifetime;
    unsigned char pad30[0xC];
    unsigned char collisionEnabled;
    unsigned char pad3D[0xB];
    float matrix[12];
    unsigned char pad78[0x14];
    unsigned char renderMode, renderFlags;
    unsigned char pad8E[0xE];
    GabyouDispatchView *anchor;
    Vec3 position, rotation, velocity;
    float scale;
    signed char state, phase;
    unsigned char padCA;
    signed char kind;
    unsigned char padCC[0x20];
    GabyouDispatchContext context;
};
extern "C" {
extern CameraView lbl_805DF3D0;
extern const float lbl_806D5D20, lbl_806D5D24, lbl_806D5D28, lbl_806D5D2C;
extern const float lbl_806D5D30, lbl_806D5D50, lbl_806D5D88, lbl_806D5D8C;
void ItemObject_NullTick(GabyouDispatchView *);
GabyouDispatchView *ItemObject_AllocFromPool(void (*)(GabyouDispatchView *));
void Effect_TwoChild_Res3C_3D_Init(GabyouDispatchView *);
void SpriteSlot_InitNonLoop(void *, int);
void SpriteSlot_Container_Free(GabyouDispatchView *);
#ifdef __MWERKS__
void SpriteSlot_SetTransform(void *, Vec3, Vec3, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec3 *, Vec3 *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *a0, Vec3 a1, Vec3 a2, float a3) { SpriteSlot_SetTransform(a0, &a1, &a2, a3); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
void SpriteSlot_TickAnim(void *);
void Vec3_Add_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Vec3_Subtract_DestFirst(Vec3 *, const Vec3 *, const Vec3 *);
void Vec3_Copy(Vec3 *, const Vec3 *);
float Vec3_Magnitude_Wrapper(Vec3 *);
void Vec3_Scale(float, Vec3 *, const Vec3 *);
int Item_AdvanceTetherToJoint13(float, float, float, GabyouDispatchView *, float *);
int Item_OrbitAnchorKart(GabyouDispatchView *, Vec3 *, unsigned int, float, float);
void ItemObject_DecrementCategoryBudget(GabyouDispatchView *);
void JointByName_GetMatrix4x4Transposed(Matrix4 *, void *, const char *);
void JointByName_GetLocalMatrix4x3(float *, void *, const char *);
void JointByName_GetWorldPosition(Vec3 *, void *, const char *);
void Matrix4_Identity(Matrix4 *);
void Matrix4_PreMultiplyRotY(float, Matrix4 *, const Matrix4 *);
void Matrix4_Multiply(Matrix4 *, const Matrix4 *, const Matrix4 *);
void DbgScene_CopyMatrix3x4Transpose(float *, const Matrix4 *);
#ifdef __MWERKS__
void VfxEffect_UpdateTwoChildSpinAndSound_Helper(GabyouDispatchView *, Vec3, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxEffect_UpdateTwoChildSpinAndSound_Helper(GabyouDispatchView *, Vec3 *, float, float);
static inline void VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue(GabyouDispatchView *a0, Vec3 a1, float a2, float a3) { VfxEffect_UpdateTwoChildSpinAndSound_Helper(a0, &a1, a2, a3); }
#define VfxEffect_UpdateTwoChildSpinAndSound_Helper VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue
#endif
#ifdef __MWERKS__
void Effect_TwoChildRotate_FromPhase150(GabyouDispatchView *, Vec3, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_TwoChildRotate_FromPhase150(GabyouDispatchView *, Vec3 *, float, float);
static inline void Effect_TwoChildRotate_FromPhase150_ByValue(GabyouDispatchView *a0, Vec3 a1, float a2, float a3) { Effect_TwoChildRotate_FromPhase150(a0, &a1, a2, a3); }
#define Effect_TwoChildRotate_FromPhase150 Effect_TwoChildRotate_FromPhase150_ByValue
#endif

static inline void Finish(GabyouDispatchView *item) {
    item->active = 0;
    item->state = 3;
    item->phase = 0;
}

void GabyouItem_Dispatch_2Eto31(GabyouDispatchView *item)
{
    const char *strings = GabyouItem_Dispatch_2Eto31_rodata_8032EAB0;
    unsigned int ones, tens;
    int childIndex;
    GabyouDispatchContext *context = &item->context;
    Matrix4 jointMatrix, rotationMatrix;
    Vec3 effectPosition, cameraEffectPosition, cameraOffset;
    switch (item->state) {
    case 0:
        switch (item->type) {
        case 0x2E: SpriteSlot_InitNonLoop(item->sprite, 0x30); break;
        case 0x2F: SpriteSlot_InitNonLoop(item->sprite, 0x32); break;
        case 0x30: SpriteSlot_InitNonLoop(item->sprite, 0x34); break;
        case 0x31: SpriteSlot_InitNonLoop(item->sprite, 0x36); break;
        }
        item->sprite[0] = 4;
        switch (item->type) {
        case 0x2E:
        case 0x2F:
            for (int i = 0; i < 2; ++i) {
                context->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
                if (context->children[i]) {
                    SpriteSlot_InitNonLoop(context->children[i]->sprite, 0x31);
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(context->children[i]->sprite, 1);
                    context->children[i]->sprite[0] = 4;
                }
            }
            break;
        case 0x30:
            context->children[0] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (context->children[0]) {
                SpriteSlot_InitNonLoop(context->children[0]->sprite, 0x35);
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(context->children[0]->sprite, 1);
                context->children[0]->sprite[0] = 4;
            }
            break;
        case 0x31:
            context->effect = (GabyouDispatchView *)DrawEffect_SpawnDirect(Effect_TwoChild_Res3C_3D_Init);
            if (context->effect) Effect_TwoChild_Res3C_3D_Init(context->effect);
            break;
        }
        item->renderMode = 3;
        item->renderFlags = 0;
        item->state = 1;
        item->phase = 0;
    case 1:
        GabyouItem_Tick_HeldAndHoming_2Eto31((HeldItem *)item, (HeldContext *)context);
        break;
    case 2:
        switch (item->kind) {
        case 1: GabyouItem_OnHitFlush_2Eto31((GabyouHitItem *)item, (GabyouHitContext *)context); break;
        case 3:
            switch (item->phase) {
            case 0:
                GetSpawnPosition(&item->velocity, lbl_806D5D20, lbl_806D5D20, lbl_806D5D20);
                item->collisionEnabled = 0;
                context->tetherAngle = 0.0f;
                context->tetherStep = item->scale;
                ++item->phase;
                break;
            case 1: break;
            }
            if (Item_AdvanceTetherToJoint13(context->tetherStep, lbl_806D5D30, lbl_806D5D30, item, &context->tetherAngle))
                Finish(item);
            break;
        case 4: GabyouItem_OnHitFlush_2Eto31((GabyouHitItem *)item, (GabyouHitContext *)context); break;
        case 6:
            switch (item->phase) {
            case 0:
                GetSpawnPosition(&item->velocity, lbl_806D5D20, lbl_806D5D20, lbl_806D5D20);
                item->collisionEnabled = 0;
                Vec3_Subtract_DestFirst(&context->anchorOffset, &item->position, &item->anchor->position);
                context->timer = 30;
                ++item->phase;
                break;
            case 1: break;
            }
            Item_DecayVelocityScalar(item, lbl_806D5D24);
            if (Item_OrbitAnchorKart(item, &context->anchorOffset, context->timer, lbl_806D5D28, lbl_806D5D28)) {
                Finish(item);
                break;
            }
            switch (item->type) {
            case 0x2E: Item_DecayVelocityScalar(item, lbl_806D5D24); break;
            case 0x2F: Item_DecayVelocityScalar(item, lbl_806D5D24); break;
            case 0x30: Item_DecayVelocityScalar(item, lbl_806D5D2C); break;
            case 0x31: Item_DecayVelocityScalar(item, lbl_806D5D2C); break;
            }
            break;
        case 7: GabyouItem_OnHitFlush_2Eto31((GabyouHitItem *)item, (GabyouHitContext *)context); break;
        case 9: GabyouItem_OnImpactTick_2Eto31((ImpactItem *)item, (ImpactContext *)context); break;
        case 5: GabyouItem_OnImpactTick_2Eto31((ImpactItem *)item, (ImpactContext *)context); break;
        case 0:
            if (!context->impactReady) GabyouItem_OnHitFlush_2Eto31((GabyouHitItem *)item, (GabyouHitContext *)context);
            else if (item->type == 0x2E || item->type == 0x2F)
                GabyouItem_OnImpactTick_2Eto31((ImpactItem *)item, (ImpactContext *)context);
            else GabyouItem_OnHitFlush_2Eto31((GabyouHitItem *)item, (GabyouHitContext *)context);
            break;
        case 2: break;
        case 8: break;
        }
        break;
    case 3:
        switch (item->type) {
        case 0x2E:
        case 0x2F:
            SpriteSlot_Container_Free(context->children[0]);
            SpriteSlot_Container_Free(context->children[1]);
            context->children[0] = 0;
            context->children[1] = 0;
            if (context->effect) context->effect->phase = 1;
            context->effect = 0;
            break;
        case 0x30:
            SpriteSlot_Container_Free(context->children[0]);
            context->children[0] = 0;
            break;
        case 0x31:
            if (context->effect) context->effect->phase = 1;
            context->effect = 0;
            break;
        }
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    SpriteSlot_SetTransform(item->sprite, item->position, item->rotation, item->scale);
    SpriteSlot_TickAnim(item->sprite);
    switch (item->type) {
    case 0x2E:
    case 0x2F: {
        unsigned int seconds = context->timer / 60;
        if (context->timer != 0) ++seconds;
        ones = seconds % 10;
        tens = seconds / 10;
        for (childIndex = 0; childIndex < 2; ++childIndex) {
            int i = childIndex;
            if (context->children[i]) {
                if (item->type == 0x2E) {
                    if (i == 0) JointByName_GetMatrix4x4Transposed(&jointMatrix, item->sprite, strings + 0x480);
                    else JointByName_GetMatrix4x4Transposed(&jointMatrix, item->sprite, strings + 0x49C);
                } else {
                    if (i == 0) JointByName_GetMatrix4x4Transposed(&jointMatrix, item->sprite, strings + 0x4B8);
                    else JointByName_GetMatrix4x4Transposed(&jointMatrix, item->sprite, strings + 0x4D0);
                }
                Matrix4_Identity(&rotationMatrix);
                Matrix4_PreMultiplyRotY(lbl_806D5D88, &rotationMatrix, &rotationMatrix);
                Matrix4_Multiply(&jointMatrix, &rotationMatrix, &jointMatrix);
                DbgScene_CopyMatrix3x4Transpose(context->children[i]->matrix, &jointMatrix);
                unsigned int digit = ones;
                if (i != 0) digit = tens;
                if ((unsigned int)(signed char)context->children[i]->sprite[9] != digit) {
                    SpriteSlot_SetAnimFrameAndApplyScale(context->children[i]->sprite, (signed char)digit, lbl_806D5D20);
                    if (i == 0) SoundMgr_PlaySE_Positional(0x97, item->position, 0);
                }
                Vec3_Copy(&context->children[i]->position, &item->position);
                context->children[i]->scale = item->scale;
                context->children[i]->lifetime = item->lifetime;
                context->children[i]->active = item->active;
                SpriteSlot_TickAnim(context->children[i]->sprite);
            }
        }
        if (context->effect) {
            if (item->type == 0x2E) JointByName_GetWorldPosition(&effectPosition, item->sprite, strings + 0x4E8);
            else JointByName_GetWorldPosition(&effectPosition, item->sprite, strings + 0x500);
            if (item->active) VfxEffect_UpdateTwoChildSpinAndSound_Helper(context->effect, effectPosition, item->scale, item->lifetime);
            else VfxEffect_UpdateTwoChildSpinAndSound_Helper(context->effect, effectPosition, item->scale, lbl_806D5D20);
        }
        break;
    }
    case 0x30:
        if (context->children[0]) {
            JointByName_GetLocalMatrix4x3(context->children[0]->matrix, item->sprite, strings + 0x514);
            Vec3_Copy(&context->children[0]->position, &item->position);
            context->children[0]->scale = item->scale;
            context->children[0]->lifetime = item->lifetime;
            context->children[0]->active = item->active;
            SpriteSlot_TickAnim(context->children[0]->sprite);
        }
        break;
    case 0x31:
        if (context->effect) {
            JointByName_GetWorldPosition(&cameraEffectPosition, item->sprite, strings + 0x528);
            Vec3_Subtract_DestFirst(&cameraOffset, &cameraEffectPosition, (Vec3 *)(&lbl_805DF3D0.eye));
            float magnitude = Vec3_Magnitude_Wrapper(&cameraOffset);
            magnitude = lbl_806D5D24 / magnitude;
            magnitude = lbl_806D5D50 * magnitude;
            magnitude = item->scale * magnitude;
            Vec3_Scale(magnitude, &cameraOffset, &cameraOffset);
            Vec3_Add_DestFirst(&cameraEffectPosition, &cameraEffectPosition, &cameraOffset);
            if (item->active) Effect_TwoChildRotate_FromPhase150(context->effect, cameraEffectPosition, lbl_806D5D8C * item->scale, item->lifetime);
            else Effect_TwoChildRotate_FromPhase150(context->effect, cameraEffectPosition, lbl_806D5D8C * item->scale, lbl_806D5D20);
        }
        break;
    }
    if (context->timer) --context->timer;
    if (context->timer8) --context->timer8;
    if (context->timerC) --context->timerC;
    if (context->timer10) --context->timer10;
}
}

