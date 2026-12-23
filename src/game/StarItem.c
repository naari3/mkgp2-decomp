#include "game/voice/RaceVoice.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/StarItemPrivate.h"
#include "game/speed_curves.h"

#include "game/types/BurstEffect.h"
typedef Vec BurstVec3;
typedef struct BurstItem {
    unsigned char pad00[0x9C];
    void *driver;
    BurstVec3 position;
} BurstItem;

extern BurstEffect *DrawEffect_SpawnDirect(void (*update)(BurstEffect *));
extern void Effect_DustScatter_Update(BurstEffect *);
extern void Effect_HitFlash_Update(BurstEffect *);
extern void Vec3_Copy(void *, void *);
extern void GetSpawnPosition(void *, float, float, float);
extern void Vec2_RotateX(BurstVec3 *, const BurstVec3 *, float);
extern void Vec2_RotateY(void *, void *, float);
extern float BuildOrientationFromYaw(float);
extern float Rand_RangeFloat(float, float);

/* ASSUMED: a compiled-out assertion (the condition cannot be recovered); it
 * keeps the two tick functions from auto-inlining this one, which the unit
 * used to get from `#pragma auto_inline off`. */
#define STARITEM_ASSERT(cond) ((void)0)

void Item_SpawnHitBurstParticles(BurstItem *item, BurstItem *other, signed char kind, float yaw) {
    BurstEffect *effect;
    int count = 1;
    int signedKind;
    int i;
    BurstVec3 velocity;

    STARITEM_ASSERT(item != 0);
    if (kind != 3) count = 5;
    signedKind = kind;
    for (i = 0; i < count; i++) {
        if (signedKind != 2) {
            effect = (void *)DrawEffect_SpawnDirect(Effect_DustScatter_Update);
        } else {
            effect = (void *)DrawEffect_SpawnDirect(Effect_HitFlash_Update);
        }
        if (effect != 0) {
            effect->state = 2;
            Vec3_Copy(&effect->position, &item->position);
            GetSpawnPosition(&velocity, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
            switch (signedKind) {
            case 0:
            case 3:
                Vec2_RotateX(&velocity, &velocity, 0.017453289f * Rand_RangeFloat((-90.0f), (-30.0f)));
                Vec2_RotateY(&velocity, &velocity, 0.017453289f * Rand_RangeFloat((-180.0f), 180.0f));
                break;
            case 1:
                Vec2_RotateX(&velocity, &velocity, 0.017453289f * Rand_RangeFloat((-90.0f), (-30.0f)));
                Vec2_RotateY(&velocity, &velocity, BuildOrientationFromYaw(yaw + 0.017453289f * Rand_RangeFloat(90.0f, 270.0f)));
                break;
            case 2:
                GetSpawnPosition(&velocity, 0.0f, 0.0f, 0.0f);
                break;
            }
            Vec3_Copy(&effect->velocity, &velocity);
            effect->owner = other->driver;
            if (kind == 2) effect->trackedDriver = item->driver;
        }
    }
}

/* === extracted from auto_StarItem_BoundToVict_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
float FAbs_FloatAsDouble(float);
extern unsigned char FinalLapCoinJump_CheckActiveForObject();
extern void Item_DecayVelocityScalar(ItemObject *, float);
extern void JointByName_GetMatrix4x4Transposed();
#include "game/KartItem.h"
float KartFxParam_GetConst1p5();
float Mtx44_GetPitchOfPosZ();
extern void Mtx44_GetTranslation_ColMajor();
extern void Mtx44_GetTranslation_RowMajor();
float Mtx44_GetYawOfPosZ();
extern void Mtx44_Inverse_GaussJordan();
extern void Mtx44_TransformVec3();
#include "game/Mtx_TransposeToMtx44.h"
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *, int, float);
extern void SpriteSlot_SetScale(void *, float);
extern void Vec3_Add_DestFirst(Vec *, const Vec *, const Vec *);
extern void Vec3_Lerp(void *, void *, void *, float);
extern void Vec3_Subtract_DestFirst(Vec *, const Vec *, const Vec *);
float Vec3_ToYaw();

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
/* .rodata 0x8032FF60..0x80330392, after the shared speed table. */
static const Vec sRenderOffset = { 13.0f, 0.2f, 0.0f };
static const Vec sRenderRotation = { 0.0f, 1.570796f, 0.0f };
static const Vec sZeroEndpoint = { 0.0f, 0.0f, 0.0f };

/* --- function index (1 fns, .text 0x800FD948..0x800FDF24) ---
 * [  0] 0x800FD948 size:0x5DC   global StarItem_BoundToVictimTick
 */

/* --- forward decls --- */
extern float AngleStepTowards_Shortest(float, float, float);
extern void ItemObject_DecrementCategoryBudget(ItemObject *);
extern int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
extern int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
extern void SpriteSlot_Container_Free(ItemObject *);
extern void SpriteSlot_InitNonLoop(void *, int);
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);

static inline float StarItem_Blend(float a, float b, float t)
{
    return a * (1.0f - t) + b * t;
}

static inline float StarItem_Add(float a, float b)
{
    return a + b;
}

static void StarItem_SpinDownTick(ItemObject *item, StarWork *work)
{
    switch (item->step) {
    case 0:
        work->timer = 10;
        work->lift = 0.0f;
        item->step++;
    case 1:
        if (work->timer == 0) {
            work->timer = 20;
            item->step++;
        }
        break;
    case 2:
        work->lift -= 0.0026179934f;
        if (work->timer == 0) {
            item->sprite.alpha -= 0.1f;
            if (item->sprite.alpha < 0.0f) {
                item->sprite.animated = 0;
                item->state = 3;
                item->step = 0;
                return;
            }
        }
        break;
    }
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, work->height, 0.008726644f);
    item->rotation.x = BuildOrientationFromYaw(item->rotation.x + work->lift);
    if (item->rotation.x < -1.570796f) {
        item->rotation.x = -1.570796f;
    }
    Item_DecayVelocityScalar(item, 1.0f);
}

static void StarItem_OrbitBack(ItemObject *item, StarWork *work)
{
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&work->delta, &item->position, &item->hitBy->position);
        work->timer = 30;
        item->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(item, 1.0f);
    if (Item_OrbitAnchorKart(item, &work->delta, work->timer, 0.5235987f, 0.26179934f)) {
        item->sprite.animated = 0;
        item->state = 3;
        item->step = 0;
    }
}

static void StarItem_TetherToKart(ItemObject *item, StarWork *work)
{
    switch (item->step) {
    case 0:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        work->height = 0.0f;
        work->lift = item->scale;
        item->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->lift, 0.087266445f, 0.087266445f, item, &work->height)) {
        item->sprite.animated = 0;
        item->state = 3;
        item->step = 0;
    }
}

void StarItem_BoundToVictimTick(ItemObject *, StarWork *);

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */

/* --- asm function bodies (.text order = fn address order) --- */
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/clGame.h"

void StarItem_BoundToVictimTick(ItemObject *item, StarWork *work)
{
    float joint[4][4], inverse[4][4], orientation[4][4], spriteMtx[4][4];
    Vec endpoint, root, fallingRoot, initialPosition, rotatedEndpoint, rotatedPosition, localPosition;
    float yaw;
    switch (item->step) {
    case 0:
        item->sprite.castShadow = 0;
        item->step++;
        item->subStep = 0;
    case 1:
        Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(work->target, 15));
        endpoint = sZeroEndpoint;
        switch (item->subStep) {
        case 0:
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            Mtx44_Inverse_GaussJordan(inverse, joint);
            initialPosition = item->position;
            Mtx44_TransformVec3(&work->delta, inverse, &initialPosition);
            Vec3_Copy(&work->velocity, &work->delta);
            work->height = 0.0f;
            work->lift = 1.0f / (FAbs_FloatAsDouble(Vec3_ToYaw(&work->delta)) / 0.17453289f);
            if (0.03f < work->lift) work->lift = 0.03f;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 3, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 60.0f / (1.0f / work->lift));
            work->timer2 = 0;
            work->timer3 = 10;
            item->subStep++;
        case 1:
            yaw = Vec3_ToYaw(&work->delta);
            Vec2_RotateY(&work->delta, &work->delta, -yaw);
            rotatedPosition = work->delta;
            rotatedEndpoint = endpoint;
            Vec3_Lerp(&work->delta, &rotatedEndpoint, &rotatedPosition, work->height);
            Vec2_RotateY(&work->delta, &work->delta, StarItem_Blend(yaw, 0.0f, work->height));
            work->height += work->lift;
            if (1.0f < work->height) {
                Vec3_Copy(&work->delta, &endpoint);
                Vec2_RotateY(&work->delta, &work->delta, 0.0f);
                SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 4, 0.0f);
                SpriteSlot_SetScale(&item->sprite, 1.0f);
                item->subStep++;
            }
            break;
        case 2:
            if (item->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 5, 0.0f);
                SpriteSlot_SetScale(&item->sprite, 1.0f);
                item->subStep++;
            }
            break;
        case 3:
            if (item->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 6, 0.0f);
                SpriteSlot_SetScale(&item->sprite, 1.0f);
                work->timer = 20;
                item->subStep++;
            }
            break;
        case 4:
            if (work->timer == 0) {
                item->sprite.alpha -= 0.05f;
                if (item->sprite.alpha < 0.0f) {
                    item->sprite.animated = 0; item->state = 3; item->step = 0;
                    return;
                }
            }
            break;
        }
        localPosition = work->delta;
        Mtx44_TransformVec3(&item->position, joint, &localPosition);
        Mtx_TransposeToMtx44(orientation, KartDriver_GetJointByIdx(work->target, 15));
        item->rotation.x = Mtx44_GetPitchOfPosZ(orientation);
        item->rotation.y = BuildOrientationFromYaw(StarItem_Add(0.0f, 3.141592f + Mtx44_GetYawOfPosZ(orientation)));
        Item_DecayVelocityScalar(item, 0.8f * KartFxParam_GetConst1p5(work->target));
        if (item->subStep == 3 && work->timer2 == 0) {
            Item_SpawnHitBurstParticles((void *)item, (void *)work, 3, 0.0f);
            work->timer2 = 10;
        }
        if (work->timer3 == 0 && (((KartDriver *)work->target)->itemBus->mask & 0x10000ULL)) {
            if (work->target != 0) Mtx44_GetTranslation_RowMajor(&work->delta, KartDriver_GetKartRootMtx(work->target));
            JointByName_GetMatrix4x4Transposed(spriteMtx, &item->sprite, (char *)"item_center_joint");
            Mtx44_GetTranslation_ColMajor(&item->position, spriteMtx);
            item->rotation.x = Mtx44_GetPitchOfPosZ(spriteMtx);
            item->rotation.y = Mtx44_GetYawOfPosZ(spriteMtx);
            item->rotation.z = 0.0f;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 0.0f);
            Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(work->target));
            Vec3_Subtract_DestFirst(&work->delta, &item->position, &root);
            GetSpawnPosition(&work->velocity, 0.0f, 2.0f, 0.0f);
            item->step = 2; item->subStep = 0;
            return;
        }
        break;
    case 2:
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0; item->state = 3; item->step = 0;
            return;
        }
        work->velocity.y += (-0.1f);
        Vec3_Add_DestFirst(&work->delta, &work->delta, &work->velocity);
        Mtx44_GetTranslation_RowMajor(&fallingRoot, KartDriver_GetKartRootMtx(work->target));
        Vec3_Add_DestFirst(&item->position, &fallingRoot, &work->delta);
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(work->target)) item->sprite.animated = 0;
    else item->sprite.animated = 1;
}

/* === extracted from auto_StarItem_FallRecover_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
extern signed char ItemObject_GetGroundTypeAt();
extern float Vec3_ToPitch();

/* --- extern decls: sda21-referenced data --- */

/* --- function index (1 fns, .text 0x800FDF24..0x800FE1EC) ---
 * [  0] 0x800FDF24 size:0x2C8   global StarItem_FallRecoveryTick
 */

/* --- forward decls --- */
void StarItem_FallRecoveryTick(ItemObject *, StarWork *);

void StarItem_FallRecoveryTick(ItemObject *item, StarWork *work)
{
    Vec initialRoot, followingRoot, initialPosition, groundPosition;
    float ground;
    switch (item->step) {
    case 0: {
        initialPosition = item->position;
        ItemObject_GetGroundTypeAt(&initialPosition, &work->height, 0);
        if (item->mode != 5) work->timer = 10;
        else work->timer = 0;
        if (item->mode == 5) item->velocity.y = 0.0f;
        if (work->target != 0) {
            Mtx44_GetTranslation_RowMajor(&initialRoot, KartDriver_GetKartRootMtx(work->target));
            Vec3_Subtract_DestFirst(&work->delta, &item->position, &initialRoot);
            Vec3_Copy(&work->velocity, &item->velocity);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        }
        item->step++;
        break;
    }
    case 1: break;
    }
    if (work->timer == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            return;
        }
    }
    if (work->target == 0) {
        if (item->mode != 5) item->velocity.y += -0.1f;
        groundPosition = item->position;
        if (ItemObject_GetGroundTypeAt(&groundPosition, &ground, 0)) {
            item->position.y += ground - work->height;
            work->height = ground;
        }
    } else {
        work->velocity.y += -0.1f;
        Vec3_Add_DestFirst(&work->delta, &work->delta, &work->velocity);
        Mtx44_GetTranslation_RowMajor(&followingRoot, KartDriver_GetKartRootMtx(work->target));
        Vec3_Add_DestFirst(&item->position, &followingRoot, &work->delta);
    }
    switch (item->mode) {
    case 1: item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f); break;
    case 4: item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f); break;
    case 9: item->rotation.x = BuildOrientationFromYaw(0.17453289f + item->rotation.x); break;
    case 5: item->rotation.x = Vec3_ToPitch(&item->velocity); break;
    }
    Item_DecayVelocityScalar(item, 1.0f);
    if (FinalLapCoinJump_CheckActiveForObject(work->target)) item->sprite.animated = 0;
    else item->sprite.animated = 1;
}

/* === extracted from auto_StarItem_FlightAndLo_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
int ItemAlias_HitRemapLookup();
int ItemCollision_Check();
extern void ItemHit_Dispatch();
extern void ItemTracker_AcquireLock();
void *ItemTracker_GetTargetKart();
extern void ItemTracker_ReleaseLock();
extern void ItemTracker_SetTrackPhase();
extern void Item_AccelClampVelocity(void *, float, float);
int Item_AdvanceProjectileSimple(float, float, void *, void *);
int Item_CheckWallCollision();
extern void Item_ComputeYawRelativeApproach();
extern void Item_HomingScanAndSteer();
extern void Item_InitLaunchFromKart(float, float, void *, void *);
#ifdef __MWERKS__
extern void Item_RenderCharacterScaledFromJoint12(void *item, const void *offset, const void *euler, int mode, float scale);
#else /* this unit passes the two vectors as addresses of its own copies (ItemCharacterRender.c) */
#define Item_RenderCharacterScaledFromJoint12 Item_RenderCharacterScaledFromJoint12_ByAddress
extern void Item_RenderCharacterScaledFromJoint12(void *item, const void *offset, const void *euler, int mode, float scale);
#endif
extern void JointByName_GetWorldPosition();
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional();
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed();
float Vec3_HorizontalMagnitude();
extern void Vec3_Scale(float, void *, void *);
float Vec3_ToYaw();

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern unsigned int EffectVfx82_FieldItemDropPuff_Tick[];

/* --- function index (1 fns, .text 0x800FE1EC..0x800FEA94) ---
 * [  0] 0x800FE1EC size:0x8A8   global StarItem_FlightAndLockOnTick
 */

/* --- forward decls --- */
void StarItem_FlightAndLockOnTick(ItemObject *, StarWork *);

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */

/* --- asm function bodies (.text order = fn address order) --- */

void StarItem_FlightAndLockOnTick(ItemObject *item, StarWork *work)
{
    Vec joint, wallNormal, wallPoint, correction, renderPos, renderRot, groundPos, hitPos, approachPos, approachVelocity, burstPos;
    switch (item->step) {
    case 0:
        item->step++;
        item->subStep = 0;
    case 1:
        switch (item->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 2.0f);
            item->sprite.animated = 1;
            item->sprite.alpha = 0.0f;
            item->scale = 0.6f;
            item->subStep++;
        case 1:
            renderRot = sRenderRotation;
            renderPos = sRenderOffset;
            Item_RenderCharacterScaledFromJoint12(item, &renderPos, &renderRot, 1, 1.0f);
            if (FinalLapCoinJump_CheckActiveForObject(work->owner)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            switch (work->action) {
            case 1:
                item->sprite.animated = 1;
                work->action = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, item, &work->delta);
                item->step++;
                item->subStep = 0;
                return;
            case 2:
                work->action = 0;
                item->sprite.animated = 0; item->state = 3; item->step = 0;
                return;
            }
            Mtx44_GetTranslation_RowMajor(&work->delta, KartDriver_GetJointByIdx(work->owner, 12));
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
            groundPos = item->position;
            ItemObject_GetGroundTypeAt(&groundPos, &work->height, 0);
            work->height = item->position.y - work->height;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 2.0f);
            work->timer = 300;
            work->timer2 = 0;
            item->subStep++;
        case 1:
            if (item->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&item->sprite, 2.0f);
                item->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(item, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f, g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&item->position);
            break;
        }
        JointByName_GetWorldPosition(&joint, &item->sprite, (char *)"item_center_joint");
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        item->rotation.x = Vec3_ToPitch(&item->velocity);
        Item_DecayVelocityScalar(item, 1.0f);
        switch (ItemCollision_Check(item)) {
        case 1: {
            short alias = ItemAlias_HitRemapLookup(item->kind);
            RaceVoice_OnItemHitKart(work->owner, ItemTracker_GetTargetKart(item), alias, 0);
            work->target = ItemTracker_GetTargetKart(item);
            ItemHit_Dispatch(item, 0, 0, 0);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0; item->state = 2; item->step = 0; item->mode = 0;
            return;
        }
        case 2:
            RaceVoice_OnItemBlocked(work->owner, ItemTracker_GetTargetKart(item));
            work->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->velocity.y = 2.0f;
            item->velocity.x *= 0.1f;
            item->velocity.z *= 0.1f;
            Vec3_Copy(&item->position, &joint);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 0.0f);
            hitPos = item->position;
            SoundMgr_PlaySE_Positional(0x84, &hitPos, 0);
            item->state = 2; item->step = 0; item->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(work->owner, ItemTracker_GetTargetKart(item));
            work->contact = 0;
            approachVelocity = item->velocity;
            approachPos = item->position;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), &approachPos, &approachVelocity);
            item->rotation.y = Vec3_ToYaw(&item->velocity);
            ItemTracker_SetTrackPhase(item, 0);
            work->timer2 = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(work->owner, ItemTracker_GetTargetKart(item));
            work->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            Vec3_Copy(&item->position, &joint);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 0.0f);
            item->state = 2; item->step = 0; item->mode = 3;
            return;
        case 5: ItemTracker_SetTrackPhase(item, 1); break;
        }
        if (work->timer2 == 0) ItemTracker_SetTrackPhase(item, 1);
        if (item->hitState == 2) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            Vec3_Copy(&item->position, &joint);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 0.0f);
            if (item->hitSource == 1) {
                Vec3_Add_DestFirst(&item->velocity, &item->velocity, &item->hitImpulse);
                item->velocity.y = 2.0f;
                item->velocity.x *= 0.2f;
                item->velocity.z *= 0.2f;
                Item_SpawnHitBurstParticles((void *)item, (void *)work, 0, 0.0f);
                burstPos = item->position;
                SoundMgr_PlaySE_Positional(0x84, &burstPos, 0);
                item->state = 2; item->step = 0; item->mode = 4;
                return;
            }
            Item_SpawnHitBurstParticles((void *)item, (void *)work, 2, 0.0f);
            item->state = 2; item->step = 0; item->mode = 6;
            return;
        }
        if (Item_CheckWallCollision(item, &wallNormal, &wallPoint)) {
            unsigned char *effect;
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            Vec3_Subtract_DestFirst(&correction, &wallPoint, &item->position);
            Vec3_Scale((1.0f / Vec3_HorizontalMagnitude(&item->velocity)) * (Vec3_HorizontalMagnitude(&correction) - 0.3f), &correction, &item->velocity);
            Vec3_Add_DestFirst(&item->position, &joint, &correction);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 0.0f);
            work->height = Vec3_ToYaw(&wallNormal);
            Item_SpawnHitBurstParticles((void *)item, (void *)work, 1, work->height);
            effect = (void *)DrawEffect_SpawnDirect((void *)EffectVfx82_FieldItemDropPuff_Tick);
            if (effect != 0) {
                Vec3_Copy((Vec *)(effect + 0x8C), &item->position);
                GetSpawnPosition((Vec *)(effect + 0x98), 0.0f, 3.141592f + work->height, 0.0f);
            }
            item->state = 2; item->step = 0; item->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &work->height) && item->subStep == 2) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0; item->state = 2; item->step = 0; item->mode = 9;
            return;
        }
        if (work->timer == 0 && item->subStep == 2) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0; item->state = 2; item->step = 0; item->mode = 5;
        }
        break;
    }
}

/* === extracted from auto_StarItem_Tick_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */

/* --- function index (1 fns, .text 0x800FEA94..0x800FEE8C) ---
 * [  0] 0x800FEA94 size:0x3F8   global StarItem_Tick
 */

/* --- forward decls --- */
void StarItem_Tick(ItemObject *item);

void StarItem_Tick(ItemObject *item)
{
    StarWork *work = (StarWork *)item->work;

    switch (item->state) {
    case 0:
        SpriteSlot_InitNonLoop(&item->sprite, 0x54);
        item->hitPriority = 2;
        item->hitState = 0;
        item->state = 1;
        item->step = 0;
    case 1:
        StarItem_FlightAndLockOnTick(item, work);
        break;
    case 2:
        switch (item->mode) {
        case 0:
            StarItem_BoundToVictimTick(item, work);
            break;
        case 1:
            StarItem_FallRecoveryTick(item, work);
            break;
        case 3:
            StarItem_TetherToKart(item, work);
            break;
        case 4:
            StarItem_FallRecoveryTick(item, work);
            break;
        case 6:
            StarItem_OrbitBack(item, work);
            break;
        case 7:
            StarItem_SpinDownTick(item, work);
            break;
        case 9:
            StarItem_FallRecoveryTick(item, work);
            break;
        case 5:
            StarItem_FallRecoveryTick(item, work);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }

    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    {
        Vec pos, rot;
        rot = item->rotation;
        pos = item->position;
        SpriteSlot_SetTransform(&item->sprite, &pos, &rot, item->scale);
    }
    if (work->timer != 0) {
        work->timer--;
    }
    if (work->timer2 != 0) {
        work->timer2--;
    }
    if (work->timer3 != 0) {
        work->timer3--;
    }
    if (work->timer4 != 0) {
        work->timer4--;
    }
}

