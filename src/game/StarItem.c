#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/SpriteSlot.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/speed_curves.h"

#include "game/types/BurstEffect.h"
typedef Vec BurstVec3;

extern BurstEffect *DrawEffect_SpawnDirect(void (*update)(BurstEffect *));
extern void Effect_DustScatter_Update(BurstEffect *);
extern void Effect_HitFlash_Update(BurstEffect *);

/* ASSUMED: a compiled-out assertion (the condition cannot be recovered); it
 * keeps the two tick functions from auto-inlining this one, which the unit
 * used to get from `#pragma auto_inline off`. */
#define STARITEM_ASSERT(cond) ((void)0)

/* Dust or a hit flash where the star is; the effects belong to the kart the
 * star holds, and the flash follows whatever hit the star. */
void Item_SpawnHitBurstParticles(ItemObject *item, ItemWorkCommon *work, signed char kind, float yaw) {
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
            effect->owner = work->target;
            if (kind == 2) effect->trackedDriver = item->hitBy;
        }
    }
}

/* === extracted from auto_StarItem_BoundToVict_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
#include "game/Item.h"
#include "game/KartItem.h"
#include "game/Mtx_TransposeToMtx44.h"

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
#include "game/ItemObjectManager.h"

static inline float StarItem_Blend(float a, float b, float t)
{
    return a * (1.0f - t) + b * t;
}

static inline float StarItem_Add(float a, float b)
{
    return a + b;
}

static void StarItem_SpinDownTick(ItemObject *item, ItemWorkCommon *work)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 10;
        work->u18.spin = 0.0f;
        item->step++;
    case ITEM_STEP_RUN:
        if (work->timers[0] == 0) {
            work->timers[0] = 20;
            item->step++;
        }
        break;
    case 2:
        work->u18.spin -= 0.0026179934f;
        if (work->timers[0] == 0) {
            item->sprite.alpha -= 0.1f;
            if (item->sprite.alpha < 0.0f) {
                item->sprite.animated = 0;
                item->state = ITEM_STATE_DONE;
                item->step = ITEM_STEP_SETUP;
                return;
            }
        }
        break;
    }
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, work->u14.angle, 0.008726644f);
    item->rotation.x = BuildOrientationFromYaw(item->rotation.x + work->u18.spin);
    if (item->rotation.x < -1.570796f) {
        item->rotation.x = -1.570796f;
    }
    Item_DecayVelocityScalar(item, 1.0f);
}

static void StarItem_OrbitBack(ItemObject *item, ItemWorkCommon *work)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&work->anchor, &item->position, &item->hitBy->position);
        work->timers[0] = 30;
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(item, 1.0f);
    if (Item_OrbitAnchorKart(item, &work->anchor, work->timers[0], 0.5235987f, 0.26179934f)) {
        item->sprite.animated = 0;
        item->state = ITEM_STATE_DONE;
        item->step = ITEM_STEP_SETUP;
    }
}

static void StarItem_TetherToKart(ItemObject *item, ItemWorkCommon *work)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        item->sprite.castShadow = 0;
        work->u14.tether = 0.0f;
        work->u18.tetherScale = item->scale;
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.087266445f, 0.087266445f, item, &work->u14.tether)) {
        item->sprite.animated = 0;
        item->state = ITEM_STATE_DONE;
        item->step = ITEM_STEP_SETUP;
    }
}

void StarItem_BoundToVictimTick(ItemObject *, ItemWorkCommon *);

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */

/* --- asm function bodies (.text order = fn address order) --- */
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/clGame.h"

void StarItem_BoundToVictimTick(ItemObject *item, ItemWorkCommon *work)
{
    float joint[4][4], inverse[4][4], orientation[4][4], spriteMtx[4][4];
    Vec endpoint, root, fallingRoot, initialPosition, rotatedEndpoint, rotatedPosition, localPosition;
    float yaw;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        item->sprite.castShadow = 0;
        item->step++;
        item->subStep = 0;
    case ITEM_STEP_RUN:
        Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(work->target, 15));
        endpoint = sZeroEndpoint;
        switch (item->subStep) {
        case 0:
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
            Mtx44_Inverse_GaussJordan(inverse, joint);
            initialPosition = item->position;
            Mtx44_TransformVec3(&work->anchor, inverse, &initialPosition);
            Vec3_Copy(&work->vel, &work->anchor);
            work->u14.t = 0.0f;
            work->u18.step = 1.0f / (FAbs_FloatAsDouble(Vec3_ToYaw(&work->anchor)) / 0.17453289f);
            if (0.03f < work->u18.step) work->u18.step = 0.03f;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 3, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 60.0f / (1.0f / work->u18.step));
            work->timers[1] = 0;
            work->timers[2] = 10;
            item->subStep++;
        case 1:
            yaw = Vec3_ToYaw(&work->anchor);
            Vec2_RotateY(&work->anchor, &work->anchor, -yaw);
            rotatedPosition = work->anchor;
            rotatedEndpoint = endpoint;
            Vec3_Lerp(&work->anchor, &rotatedEndpoint, &rotatedPosition, work->u14.t);
            Vec2_RotateY(&work->anchor, &work->anchor, StarItem_Blend(yaw, 0.0f, work->u14.t));
            work->u14.t += work->u18.step;
            if (1.0f < work->u14.t) {
                Vec3_Copy(&work->anchor, &endpoint);
                Vec2_RotateY(&work->anchor, &work->anchor, 0.0f);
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
                work->timers[0] = 20;
                item->subStep++;
            }
            break;
        case 4:
            if (work->timers[0] == 0) {
                item->sprite.alpha -= 0.05f;
                if (item->sprite.alpha < 0.0f) {
                    item->sprite.animated = 0;
                    item->state = ITEM_STATE_DONE;
                    item->step = ITEM_STEP_SETUP;
                    return;
                }
            }
            break;
        }
        localPosition = work->anchor;
        Mtx44_TransformVec3(&item->position, joint, &localPosition);
        Mtx_TransposeToMtx44(orientation, KartDriver_GetJointByIdx(work->target, 15));
        item->rotation.x = Mtx44_GetPitchOfPosZ(orientation);
        item->rotation.y = BuildOrientationFromYaw(StarItem_Add(0.0f, 3.141592f + Mtx44_GetYawOfPosZ(orientation)));
        Item_DecayVelocityScalar(item, 0.8f * KartFxParam_GetConst1p5(work->target));
        if (item->subStep == 3 && work->timers[1] == 0) {
            Item_SpawnHitBurstParticles(item, work, 3, 0.0f);
            work->timers[1] = 10;
        }
        if (work->timers[2] == 0 && (((KartDriver *)work->target)->itemBus->mask & 0x10000ULL)) {
            if (work->target != 0) Mtx44_GetTranslation_RowMajor(&work->anchor, KartDriver_GetKartRootMtx(work->target));
            JointByName_GetMatrix4x4Transposed(spriteMtx, &item->sprite, "item_center_joint");
            Mtx44_GetTranslation_ColMajor(&item->position, spriteMtx);
            item->rotation.x = Mtx44_GetPitchOfPosZ(spriteMtx);
            item->rotation.y = Mtx44_GetYawOfPosZ(spriteMtx);
            item->rotation.z = 0.0f;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 0.0f);
            Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(work->target));
            Vec3_Subtract_DestFirst(&work->anchor, &item->position, &root);
            GetSpawnPosition(&work->vel, 0.0f, 2.0f, 0.0f);
            item->step = 2;
            item->subStep = 0;
            return;
        }
        break;
    case 2:
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = ITEM_STEP_SETUP;
            return;
        }
        work->vel.y += (-0.1f);
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        Mtx44_GetTranslation_RowMajor(&fallingRoot, KartDriver_GetKartRootMtx(work->target));
        Vec3_Add_DestFirst(&item->position, &fallingRoot, &work->anchor);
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

/* --- extern decls: sda21-referenced data --- */

/* --- function index (1 fns, .text 0x800FDF24..0x800FE1EC) ---
 * [  0] 0x800FDF24 size:0x2C8   global StarItem_FallRecoveryTick
 */

/* --- forward decls --- */
void StarItem_FallRecoveryTick(ItemObject *, ItemWorkCommon *);

void StarItem_FallRecoveryTick(ItemObject *item, ItemWorkCommon *work)
{
    Vec initialRoot, followingRoot, initialPosition, groundPosition;
    float ground;
    switch (item->step) {
    case ITEM_STEP_SETUP: {
        initialPosition = item->position;
        ItemObject_GetGroundTypeAt(&initialPosition, &work->u14.groundY, 0);
        if (item->mode != 5) work->timers[0] = 10;
        else work->timers[0] = 0;
        if (item->mode == 5) item->velocity.y = 0.0f;
        if (work->target != 0) {
            Mtx44_GetTranslation_RowMajor(&initialRoot, KartDriver_GetKartRootMtx(work->target));
            Vec3_Subtract_DestFirst(&work->anchor, &item->position, &initialRoot);
            Vec3_Copy(&work->vel, &item->velocity);
            GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
        }
        item->step++;
        break;
    }
    case ITEM_STEP_RUN: break;
    }
    if (work->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = ITEM_STATE_DONE;
            item->step = ITEM_STEP_SETUP;
            return;
        }
    }
    if (work->target == 0) {
        if (item->mode != 5) item->velocity.y += -0.1f;
        groundPosition = item->position;
        if (ItemObject_GetGroundTypeAt(&groundPosition, &ground, 0)) {
            item->position.y += ground - work->u14.groundY;
            work->u14.groundY = ground;
        }
    } else {
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        Mtx44_GetTranslation_RowMajor(&followingRoot, KartDriver_GetKartRootMtx(work->target));
        Vec3_Add_DestFirst(&item->position, &followingRoot, &work->anchor);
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
#ifdef __MWERKS__
#else /* this unit passes the two vectors as addresses of its own copies (ItemCharacterRender.c) */
#define Item_RenderCharacterScaledFromJoint12 Item_RenderCharacterScaledFromJoint12_ByAddress
#endif
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional();

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern unsigned int EffectVfx82_FieldItemDropPuff_Tick[];

/* --- function index (1 fns, .text 0x800FE1EC..0x800FEA94) ---
 * [  0] 0x800FE1EC size:0x8A8   global StarItem_FlightAndLockOnTick
 */

/* --- forward decls --- */
void StarItem_FlightAndLockOnTick(ItemObject *, ItemWorkCommon *);

/* --- extab (manual emit, .extab_user -> extab via objcopy) --- */

/* --- extabindex (manual emit, .extabindex_user -> extabindex via objcopy) --- */

/* --- asm function bodies (.text order = fn address order) --- */

void StarItem_FlightAndLockOnTick(ItemObject *item, ItemWorkCommon *work)
{
    Vec joint, wallNormal, wallPoint, correction, renderPos, renderRot, groundPos, hitPos, approachPos, approachVelocity, burstPos;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        item->step++;
        item->subStep = 0;
    case ITEM_STEP_RUN:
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
            if (FinalLapCoinJump_CheckActiveForObject(work->driver)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            switch (work->launch) {
            case 1:
                item->sprite.animated = 1;
                work->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, item, &work->anchor);
                item->step++;
                item->subStep = 0;
                return;
            case 2:
                work->launch = 0;
                item->sprite.animated = 0;
                item->state = ITEM_STATE_DONE;
                item->step = ITEM_STEP_SETUP;
                return;
            }
            Mtx44_GetTranslation_RowMajor(&work->anchor, KartDriver_GetJointByIdx(work->driver, 12));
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
            ItemObject_GetGroundTypeAt(&groundPos, &work->u14.groundY, 0);
            work->u14.groundY = item->position.y - work->u14.groundY;
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 2.0f);
            work->timers[0] = 300;
            work->timers[1] = 0;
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
        JointByName_GetWorldPosition(&joint, &item->sprite, "item_center_joint");
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        item->rotation.x = Vec3_ToPitch(&item->velocity);
        Item_DecayVelocityScalar(item, 1.0f);
        switch (ItemCollision_Check(item)) {
        case 1: {
            short alias = ItemAlias_HitRemapLookup(item->kind);
            RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(item), alias, 0);
            work->target = ItemTracker_GetTargetKart(item);
            ItemHit_Dispatch(item, 0, 0, 0);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 0;
            return;
        }
        case 2:
            RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(item));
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
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(work->driver, ItemTracker_GetTargetKart(item));
            work->counter = 0;
            approachVelocity = item->velocity;
            approachPos = item->position;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), &approachPos, &approachVelocity);
            item->rotation.y = Vec3_ToYaw(&item->velocity);
            ItemTracker_SetTrackPhase(item, 0);
            work->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(work->driver, ItemTracker_GetTargetKart(item));
            work->target = ItemTracker_GetTargetKart(item);
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            Vec3_Copy(&item->position, &joint);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 0.0f);
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 3;
            return;
        case 5: ItemTracker_SetTrackPhase(item, 1); break;
        }
        if (work->timers[1] == 0) ItemTracker_SetTrackPhase(item, 1);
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
                Item_SpawnHitBurstParticles(item, work, 0, 0.0f);
                burstPos = item->position;
                SoundMgr_PlaySE_Positional(0x84, &burstPos, 0);
                item->state = ITEM_STATE_REACT;
                item->step = ITEM_STEP_SETUP;
                item->mode = 4;
                return;
            }
            Item_SpawnHitBurstParticles(item, work, 2, 0.0f);
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 6;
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
            work->u14.angle = Vec3_ToYaw(&wallNormal);
            Item_SpawnHitBurstParticles(item, work, 1, work->u14.angle);
            effect = (void *)DrawEffect_SpawnDirect((void *)EffectVfx82_FieldItemDropPuff_Tick);
            if (effect != 0) {
                Vec3_Copy((Vec *)(effect + 0x8C), &item->position);
                GetSpawnPosition((Vec *)(effect + 0x98), 0.0f, 3.141592f + work->u14.angle, 0.0f);
            }
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &work->u14.groundY) && item->subStep == 2) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 9;
            return;
        }
        if (work->timers[0] == 0 && item->subStep == 2) {
            ItemTracker_ReleaseLock(item);
            item->hitState = 0;
            item->state = ITEM_STATE_REACT;
            item->step = ITEM_STEP_SETUP;
            item->mode = 5;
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
    ItemWorkCommon *work = (ItemWorkCommon *)item->work;

    switch (item->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&item->sprite, 0x54);
        item->hitPriority = 2;
        item->hitState = 0;
        item->state = ITEM_STATE_ACTIVE;
        item->step = ITEM_STEP_SETUP;
    case ITEM_STATE_ACTIVE:
        StarItem_FlightAndLockOnTick(item, work);
        break;
    case ITEM_STATE_REACT:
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
    case ITEM_STATE_DONE:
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
    if (work->timers[0] != 0) {
        work->timers[0]--;
    }
    if (work->timers[1] != 0) {
        work->timers[1]--;
    }
    if (work->timers[2] != 0) {
        work->timers[2]--;
    }
    if (work->timers[3] != 0) {
        work->timers[3]--;
    }
}

