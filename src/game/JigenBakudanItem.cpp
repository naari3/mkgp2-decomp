#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemTimer.h"
#include "game/ItemOrbitInline.h"
#include "game/JointByName.h"
#include "game/GameIds.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTracker.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/speed_curves.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/types/Vec.h"
#include "game/types/CameraView.h"

/* ---- GabyouItemHit.cpp ---- */
/* ASM-derived partial views; no Ghidra type access was available.
 * Matches (0.0f literals in the spray GetSpawnPosition).
 * The sole residual is the first velocity setup's scratch FP scheduling:
 * target multiplies the speed then loads zero in f1/copies f1 to f2;
 * CW loads zero in f2 before the multiply/copies f2 to f1.
 * No inline ASM or manually emitted EH is used. */
extern "C" {
#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectPool.h"
#include "game/ItemFinish.h"

extern "C" /* Local ABI views, recovered from the complete dispatch disassembly. */
struct Matrix4 { float m[4][4]; };
extern "C" {
#include "game/ItemAlias.h"
#include "game/DrawEffectCoinFx.h"
void SpriteSlot_InitNonLoop(struct SpriteSlot *self, unsigned char modelIndex); /* with SpriteSlot.h in place of these copies the unit's code changes */
#ifdef __MWERKS__
struct SpriteSlot;
void SpriteSlot_SetTransform(struct SpriteSlot *, Vec, Vec, float); /* with SpriteSlot.h in place of these copies the unit's code changes */
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(struct SpriteSlot *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(struct SpriteSlot *slot, Vec position, Vec rotation, float scale) { SpriteSlot_SetTransform(slot, &position, &rotation, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif
void SpriteSlot_TickAnim(struct SpriteSlot *slot); /* with SpriteSlot.h in place of these copies the unit's code changes */
#include "game/DbgScene_CopyMatrix3x4Transpose.h"
#ifdef __MWERKS__
void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *, Vec, float, float); /* the MWCC callers' by-value view; the definition takes the address (docs/notes/port_abi.md) */
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *, Vec *, float, float);
static inline void VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue(DrawEffect *self, Vec position, float scale, float alpha) { VfxEffect_UpdateTwoChildSpinAndSound_Helper(self, &position, scale, alpha); }
#define VfxEffect_UpdateTwoChildSpinAndSound_Helper VfxEffect_UpdateTwoChildSpinAndSound_Helper_ByValue
#endif
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void Effect_TwoChildRotate_FromPhase150_ByValue(DrawEffect *effect, Vec position, float scale, float alpha) { Effect_TwoChildRotate_FromPhase150(effect, &position, scale, alpha); }
#define Effect_TwoChildRotate_FromPhase150 Effect_TwoChildRotate_FromPhase150_ByValue
#endif



static void JigenBakudanItem_OrbitBack(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(item, &context->anchor, &context->timers[0], 30);
        ++item->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    Item_DecayVelocityScalar(item, 1.0f);
    if (Item_OrbitAnchorKart(item, &context->anchor, context->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(item);
        return;
    }
    switch (item->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: Item_DecayVelocityScalar(item, 1.0f); break;
    case ITEM_JIGEN_BAKUDAN_BIG: Item_DecayVelocityScalar(item, 1.0f); break;
    case ITEM_HANDLE_KIN: Item_DecayVelocityScalar(item, 0.6f); break;
    case ITEM_MEMAI_KIN: Item_DecayVelocityScalar(item, 0.6f); break;
    }
}

static void JigenBakudanItem_TetherToKart(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(item);
        context->u14.angle = 0.0f;
        context->u18.tetherScale = item->scale;
        ++item->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    if (Item_AdvanceTetherToJoint13(context->u18.tetherScale, 0.087266445f, 0.087266445f, item, &context->u14.angle))
        Item_Finish(item);
}

void JigenBakudanItem_OnHitFlush_2Eto31(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: {
        ItemObject *spawn = ItemObject_SpawnWithAlias(0x64, 0xFF);
        if (spawn) {
            Vec3_Copy(&spawn->position, &item->position);
            spawn->common.owner = context->owner;
            spawn->common.driver = context->driver;
        }
        break;
    }
    case ITEM_JIGEN_BAKUDAN_BIG: {
        ItemObject *spawn = ItemObject_SpawnWithAlias(0x63, 0xFF);
        if (spawn) {
            spawn->common.aliased = context->aliased;
            spawn->common.aliasKind = context->aliasKind;
            Vec3_Copy(&spawn->position, &item->position);
            spawn->common.owner = context->owner;
            spawn->common.driver = context->driver;
        }
        break;
    }
    case ITEM_HANDLE_KIN: case ITEM_MEMAI_KIN:
        if (context->aliased == 0) {
            for (int i = 0; i < 3; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (effect) {
                    Vec3_Copy(&effect->pos, &item->position);
                    GetSpawnPosition(&effect->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&effect->vel, &effect->vel,
                        0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
                    Vec2_RotateY(&effect->vel, &effect->vel,
                        0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    effect->flags[0] = 1;
                    effect->flags[1] = 1;
                    effect->flags[2] = 1;
                    effect->driver = context->target;
                    GetSpawnPosition(&effect->offset, 0.5f, 0.5f, 1.0f);
                    effect->flags[3] = 1;
                }
            }
            SoundMgr_PlaySE_Positional(0x87, item->position, 0);
        } else {
            ItemObject *spawn = ItemObject_SpawnWithAlias(0x64, 0xFF);
            if (spawn) {
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = context->owner;
                spawn->common.driver = context->driver;
            }
            if (context->target && KartItem_QueryEffectStateFromIse(context->target) == 1) {
                ItemObject hit;
                memset(&hit, 0, sizeof(hit));
                hit.kind = 0x2E;
                hit.common.driver = context->driver;
                ItemHit_Dispatch(&hit, 0, &item->position, context->target);
            }
        }
        break;
    }
    Item_Finish(item);
}
}

/* ---- GabyouItemImpact.cpp ---- */
/* Impact state for item types 0x2e..0x31. Views contain only observed fields.
 * Target and callees audited from disassembly; Ghidra was unavailable.
 * Ground/audio positions are copied by-value in the observed ABI. Literal
 * zero in the expiry calculation is required for the native FP web; the
 * existing shared-pool postprocessor maps it to 0.0f.
 * The 1.0f scale literal (1.0f) fixes the counter store schedule.
 * Native text is 816 bytes; automatic extab/extabindex are exact. */
extern "C" {
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
#include "game/byvalue/ItemObject_GetGroundTypeAt.h"
#include "game/KartItem.h"

static inline void InitializeImpactScale(ItemObject *item, ItemWorkCommon *context, float scale)
{
    context->timers[0] = 0;
    GetSpawnPosition((Vec *)&item->sprite.r, scale, scale, scale);
}

void JigenBakudanItem_OnImpactTick_2Eto31(ItemObject *item, ItemWorkCommon *context)
{
    Vec initialTranslation;
    Vec currentTranslation;
    float groundY;
    float decrement, lifetime;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(item->position, &context->u14.groundY, 0);
        if ((int)item->mode != ITEM_REACT_TIMEOUT) context->timers[1] = 10;
        else context->timers[1] = 0;
        if ((int)item->mode == ITEM_REACT_TIMEOUT) item->velocity.y = 0.0f;
        if (context->target) {
            Item_Stop(item);
            Mtx44_GetTranslation_RowMajor(&initialTranslation, KartDriver_GetKartRootMtx(context->target));
            Vec3_Subtract_DestFirst(&context->anchor, &item->position, &initialTranslation);
            GetSpawnPosition(&context->vel, 0.0f, 2.0f, 0.0f);
            SoundMgr_PlaySE_Positional(0xcb, item->position, 0);
        }
        InitializeImpactScale(item, context, 1.0f);
        ++item->step;
        break;
    case ITEM_STEP_RUN:
    default:
        break;
    }
    if (context->timers[1] == 0) {
        lifetime = item->sprite.alpha;
        decrement = 0.05f;
        item->sprite.alpha = lifetime - decrement;
        if (item->sprite.alpha < 0.0f) {
            Item_Finish(item);
            return;
        }
    }
    if (!context->target) {
        if ((int)item->mode != ITEM_REACT_TIMEOUT) item->velocity.y += -0.1f;
        if (ItemObject_GetGroundTypeAt(item->position, &groundY, 0)) {
            item->position.y += groundY - context->u14.groundY;
            context->u14.groundY = groundY;
        }
    } else {
        context->vel.y += -0.1f;
        Vec3_Add_DestFirst(&context->anchor, &context->anchor, &context->vel);
        Mtx44_GetTranslation_RowMajor(&currentTranslation, KartDriver_GetKartRootMtx(context->target));
        Vec3_Add_DestFirst(&item->position, &currentTranslation, &context->anchor);
    }
    item->rotation.x = BuildOrientationFromYaw(-0.052359864f + item->rotation.x);
    switch ((signed char)item->mode) {
    case ITEM_REACT_FELL: item->rotation.x = BuildOrientationFromYaw(0.052359864f + item->rotation.x); break;
    case ITEM_REACT_HIT_KART: item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.052359864f); break;
    case ITEM_REACT_TIMEOUT: default: break;
    }
    switch (item->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: Item_DecayVelocityScalar(item, 1.0f); break;
    case ITEM_JIGEN_BAKUDAN_BIG: Item_DecayVelocityScalar(item, 1.0f); break;
    case ITEM_HANDLE_KIN: Item_DecayVelocityScalar(item, 0.6f); break;
    case ITEM_MEMAI_KIN: Item_DecayVelocityScalar(item, 0.6f); break;
    }
}
}

/* ---- GabyouItemHeld.cpp ---- */
/* Held/launch/homing/attached-effect phases, reconstructed from the target
 * 800E6F78..800E7EC4. These local views describe only observed fields. */
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/ItemEffectBus.h"
#include "game/clGame.h"
extern "C" {
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(struct SpriteSlot *slot, signed char enabled); /* with SpriteSlot.h in place of these copies the unit's code changes */
void SpriteSlot_SetAnimFrameAndApplyScale(struct SpriteSlot *slot, signed char anim, float frame); /* with SpriteSlot.h in place of these copies the unit's code changes */
void SpriteSlot_SetScale(struct SpriteSlot *slot, float s); /* with SpriteSlot.h in place of these copies the unit's code changes */
#ifdef __MWERKS__
#else
#endif
#include "game/byvalue/Item_ComputeYawRelativeApproach.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
struct DrawEffect;
void Effect_TwoChild_Res8F_Update(struct DrawEffect *); /* with DrawEffectItemFx.h in place of this copy the unit does not build the same */

static inline void Recover(ItemObject *item, int kind)
{
    Item_React(item, kind);
}

void JigenBakudanItem_Tick_HeldAndHoming_2Eto31(ItemObject *item, ItemWorkCommon *context)
{
    int collision;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        ++item->step;
        item->subStep = 0;
    case ITEM_STEP_RUN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            Item_BeginFadeIn(item);
            if (item->kind == ITEM_MEMAI_KIN && context->effect) context->effect->flags[0] = 1;
            context->timers[0] = 0;
            ++item->subStep;
        case ITEM_STEP_RUN:
            switch (item->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, -0.26179934f, 1.0f, item, 1);
                break;
            case ITEM_JIGEN_BAKUDAN_BIG:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, -0.26179934f, 1.0f, item, 1);
                break;
            case ITEM_HANDLE_KIN:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 0.6f, item, 1);
                break;
            case ITEM_MEMAI_KIN:
                GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 0.6f, item, 1);
                break;
            }
            if (FinalLapCoinJump_CheckActiveForObject(context->driver)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            switch (context->launch) {
            case 1:
                item->sprite.animated = 1;
                context->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&item->sprite, 0);
                item->sprite.alpha = 1.0f;
                if (item->kind == ITEM_MEMAI_KIN && context->effect) context->effect->flags[0] = 0;
                Item_InitLaunchFromKart(5.0f, 0.0f, item, &context->anchor);
                ++item->step;
                item->subStep = 0;
                break;
            case 2:
                context->launch = 0;
                item->sprite.animated = 0;
                item->state = ITEM_STATE_DONE;
                return;
            }
            Mtx44_GetTranslation_RowMajor(&context->anchor, KartDriver_GetJointByIdx(context->driver, 12));
            break;
        }
        break;
    case 2: {
        switch (item->subStep) {
        case 0:
            Item_HitOnWithShadow(item);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 5, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            ItemObject_GetGroundTypeAt(item->position, &context->u14.t, 0);
            context->u14.t = item->position.y - context->u14.t;
            context->timers[0] = 0;
            context->timers[1] = 300;
            context->timers[2] = 0;
            ++item->subStep;
            break;
        case 1: break;
        }
        Item_AccelClampVelocity(item, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
            g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&item->position);
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        Item_DecayVelocityScalar(item, 1.0f);
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL: Item_DecayVelocityScalar(item, 1.0f); break;
        case ITEM_JIGEN_BAKUDAN_BIG: Item_DecayVelocityScalar(item, 1.0f); break;
        case ITEM_HANDLE_KIN: Item_DecayVelocityScalar(item, 0.6f); break;
        case ITEM_MEMAI_KIN: Item_DecayVelocityScalar(item, 0.6f); break;
        }
        collision = ItemCollision_Check(item);
        switch (collision) {
        case ITEMCOLL_HIT: {
            RaceVoice_OnItemHitKart(context->driver, ItemTracker_GetTargetKart(item),
                (short)ItemAlias_HitRemapLookup(item->kind), 0);
        }
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) RaceVoice_OnItemBlocked(context->driver, ItemTracker_GetTargetKart(item));
        case ITEMCOLL_HELD:
            if (collision == ITEMCOLL_HELD) RaceVoice_OnItemHeld(context->driver, ItemTracker_GetTargetKart(item));
            Item_HitOffKeepTarget(item, &context->target);
            if (collision == ITEMCOLL_HIT) { Item_SetStep(item, 3); return; }
            if (collision == ITEMCOLL_BLOCKED) { Recover(item, 1); return; }
            Recover(item, 3);
            return;
        case ITEMCOLL_DEFLECTED: {
            RaceVoice_OnItemDeflected(context->driver, ItemTracker_GetTargetKart(item));
            context->homing = 0;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), item->position, item->velocity);
            Item_FlyFreeFor(item, &context->timers[2], 5);
            break;
        }
        case ITEMCOLL_NO_HIT: ItemTracker_SetTrackPhase(item, 1); break;
        }
        if (context->timers[2] == 0) ItemTracker_SetTrackPhase(item, 1);
        if ((int)item->hitState == ITEMHIT_HIT) {
            Item_HitOff(item);
            if ((int)item->hitSource == ITEMHIT_SRC_ITEM) {
                Item_Stop(item);
                Recover(item, 4);
                return;
            }
            Recover(item, 6);
            return;
        }
        if (Item_CheckWallCollision(item, 0, 0)) {
            Item_HitOffAndStop(item);
            Recover(item, 7);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &context->u14.t)) {
            Item_HitOff(item);
            Recover(item, 9);
            return;
        }
        if (context->timers[1] == 0) {
            Item_HitOff(item);
            Recover(item, 5);
        }
        break;
    }
    case 3: {
        /* Copied whole (132 bytes) before the subphase dispatch. */
        Vec radii[11] = {
            { 0.0f, 2.5f, 0.0f },
            { 0.0f, 3.0f, 0.0f },
            { 0.0f, 1.5f, 0.0f },
            { 0.0f, 2.0f, 0.0f },
            { 0.0f, 0.5f, 0.0f },
            { 0.0f, 2.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
            { 0.0f, 2.0f, 0.0f },
            { 0.0f, 3.0f, 0.0f },
            { 0.0f, 3.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f },
        };
        switch (item->subStep) {
        case 0: {
            Item_Stop(item);
            SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&item->sprite, 1.0f);
            context->u14.t = 0.0f;
            context->u00.attached = 0;
            Vec initialPosition;
            Mtx44_GetTranslation_RowMajor(&initialPosition, KartDriver_GetJointByIdx(context->target, 15));
            float radius = radii[KartCharacterParam_GetIdentityIndex(context->target)].y;
            float ownerScale = KartFxParam_GetConst1p5(context->driver);
            initialPosition.y = ownerScale * radius + initialPosition.y;
            Vec3_Subtract_DestFirst(&context->anchor, &item->position, &initialPosition);
            switch (item->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL: context->timers[0] = 900; break;
            case ITEM_JIGEN_BAKUDAN_BIG: context->timers[0] = 900; break;
            case ITEM_HANDLE_KIN: context->timers[0] = 900; break;
            case ITEM_MEMAI_KIN: context->timers[0] = 900; break;
            }
            context->timers[1] = 10;
            if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG)
                context->effect = DrawEffect_SpawnDirect(Effect_TwoChild_Res8F_Update);
            SoundMgr_PlaySE_Positional(0x98, item->position, 0);
            ++item->subStep;
            item->mode = 0;
        }
        case 1: {
            switch (item->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL: Item_DecayVelocityScalar(item, 0.7f * KartFxParam_GetConst1p5(context->target)); break;
            case ITEM_JIGEN_BAKUDAN_BIG: Item_DecayVelocityScalar(item, 0.7f * KartFxParam_GetConst1p5(context->target)); break;
            case ITEM_HANDLE_KIN: Item_DecayVelocityScalar(item, 0.5f * KartFxParam_GetConst1p5(context->target)); break;
            case ITEM_MEMAI_KIN: Item_DecayVelocityScalar(item, 0.5f * KartFxParam_GetConst1p5(context->target)); break;
            }
            if ((int)item->sprite.anim == 1) context->u14.t += 0.016666668f;
            else context->u14.t += 0.033333335f;
            if (1.0f < context->u14.t) context->u14.t = 1.0f;
            Vec targetPosition;
            Mtx44_GetTranslation_RowMajor(&targetPosition, KartDriver_GetJointByIdx(context->target, 15));
            float radius = radii[KartCharacterParam_GetIdentityIndex(context->target)].y;
            float ownerScale = KartFxParam_GetConst1p5(context->driver);
            targetPosition.y = ownerScale * radius + targetPosition.y;
            Vec scaledOffset;
            Vec3_Scale(1.0f - context->u14.t, &scaledOffset, &context->anchor);
            Vec3_Add_DestFirst(&item->position, &targetPosition, &scaledOffset);
            float targetValue;
            float progress;
            if (0.9f < (progress = context->u14.t)) {
                switch (item->kind) {
                case ITEM_JIGEN_BAKUDAN_SMALL: targetValue = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target)); break;
                case ITEM_JIGEN_BAKUDAN_BIG: targetValue = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target)); break;
                case ITEM_HANDLE_KIN: targetValue = BuildOrientationFromYaw(3.141592f + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target))); break;
                case ITEM_MEMAI_KIN: targetValue = BuildOrientationFromYaw(3.141592f + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(context->target))); break;
                }
                item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, targetValue, 0.087266445f);
            } else {
                float yaw = Vec3_HorizontalYawTo(&item->position, &targetPosition);
                yaw = progress * yaw;
                progress = 1.0f - progress;
                progress = progress * item->rotation.y + yaw;
                item->rotation.y = BuildOrientationFromYaw(progress);
            }
            if (1.0f == context->u14.t) {
                if (FinalLapCoinJump_CheckActiveForObject(context->target)) item->sprite.animated = 0;
                else item->sprite.animated = 1;
            } else item->sprite.animated = 1;
            if (1.0f == context->u14.t) {
                if (context->u00.attached == 0) {
                    context->u00.attached = 1;
                    ItemObject_TargetFirstHomingMatch(item, context->target);
                }
                if (context->launch != 0) {
                    context->launch = 0;
                    ItemEffectBus *bus = context->target->itemBus;
                    if (item->kind == ITEM_MEMAI_KIN) ItemEffectBus_ClearMask(bus, 0x1000000000000000ULL);
                    if (item->kind == ITEM_HANDLE_KIN) ItemEffectBus_ClearMask(bus, 0x2000000000000000ULL);
                    ItemEffectBus_ClearMask(bus, 0x0800000000000000ULL);
                    Recover(item, 0);
                    context->u00.attached = 1;
                    return;
                }
                ItemEffectBus *bus = context->target->itemBus;
                if (item->kind == ITEM_MEMAI_KIN) ItemEffectBus_OrMask(bus, 0x1000000000000000ULL);
                if (item->kind == ITEM_HANDLE_KIN) ItemEffectBus_OrMask(bus, 0x2000000000000000ULL);
                ItemEffectBus_OrMask(bus, 0x0800000000000000ULL);
                bus->heldItemType = item->kind;
                KartDriver *effectTarget = context->target;
                if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG) {
                    if (KartItem_QueryEffectStateFromIse(effectTarget) == 2)
                        RaceVoice_SetSpeaker(context->target, context->timers[0], 1);
                    else if (KartItem_QueryEffectStateFromIse(context->target) == 4)
                        RaceVoice_SetSpeaker(context->target, context->timers[0], 1);
                    else if (KartItem_QueryEffectStateFromIse(context->target) == 3)
                        RaceVoice_SetSpeaker(context->target, context->timers[0], 1);
                    else RaceVoice_SetSpeaker(context->target, context->timers[0], 0);
                }
                if (context->timers[0] == 0) {
                    if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG) {
                        int state = KartItem_QueryEffectStateFromIse(context->target);
                        if (state == 1 || state == 2) ItemHit_Dispatch(item, 0, &item->position, context->target);
                    }
                    bus = context->target->itemBus;
                    if (item->kind == ITEM_MEMAI_KIN) ItemEffectBus_ClearMask(bus, 0x1000000000000000ULL);
                    if (item->kind == ITEM_HANDLE_KIN) ItemEffectBus_ClearMask(bus, 0x2000000000000000ULL);
                    ItemEffectBus_ClearMask(bus, 0x0800000000000000ULL);
                    Recover(item, 0);
                    context->u00.attached = 0;
                    return;
                }
                KartDriver *nextTarget;
                nextTarget = context->target->itemBus->nextTarget;
                if (nextTarget) {
                    /* regalloc_patterns 76: the cast keeps this from being a plain copy of
                     * the CSE temp, so the named local survives (`mr r27,r3` in this block). */
                    ItemEffectBus *previousBus = (ItemEffectBus *)(void *)context->target->itemBus;
                    if (item->kind == ITEM_MEMAI_KIN) ItemEffectBus_ClearMask(previousBus, 0x1000000000000000ULL);
                    if (item->kind == ITEM_HANDLE_KIN) ItemEffectBus_ClearMask(previousBus, 0x2000000000000000ULL);
                    ItemEffectBus_ClearMask(previousBus, 0x0800000000000000ULL);
                    context->target = nextTarget;
                    context->u14.t = 0.0f;
                    context->u00.attached = 0;
                    Vec newPosition;
                    Mtx44_GetTranslation_RowMajor(&newPosition, KartDriver_GetJointByIdx(context->target, 15));
                    targetValue = radii[KartCharacterParam_GetIdentityIndex(context->target)].y;
                    float nextScale = KartFxParam_GetConst1p5(context->driver);
                    newPosition.y = nextScale * targetValue + newPosition.y;
                    Vec3_Subtract_DestFirst(&context->anchor, &item->position, &newPosition);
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
                if ((int)item->sprite.state == SPRITE_ANIM_DONE) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, 2, 0.0f);
                    SpriteSlot_SetScale(&item->sprite, 1.0f);
                }
            }
            if ((item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG) && context->timers[0] < 300) {
                unsigned int interval = (context->timers[0] / 60) * 3 + 3;
                if (context->timers[0] % interval < 2)
                    GetSpawnPosition((Vec *)&item->sprite.r, 2.0f, 1.0f, 1.0f);
                else GetSpawnPosition((Vec *)&item->sprite.r, 1.0f, 1.0f, 1.0f);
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
void JigenBakudanItem_Dispatch_2Eto31(ItemObject *item)
{
    unsigned int ones, tens;
    int childIndex;
    ItemWorkCommon *context = (ItemWorkCommon *)item->work;
    Matrix4 jointMatrix, rotationMatrix;
    Vec effectPosition, cameraEffectPosition, cameraOffset;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL: SpriteSlot_InitNonLoop(&item->sprite, 0x30); break;
        case ITEM_JIGEN_BAKUDAN_BIG: SpriteSlot_InitNonLoop(&item->sprite, 0x32); break;
        case ITEM_HANDLE_KIN: SpriteSlot_InitNonLoop(&item->sprite, 0x34); break;
        case ITEM_MEMAI_KIN: SpriteSlot_InitNonLoop(&item->sprite, 0x36); break;
        }
        item->sprite.flags = 4;
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
        case ITEM_JIGEN_BAKUDAN_BIG:
            for (int i = 0; i < 2; ++i) {
                context->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
                if (context->children[i]) {
                    SpriteSlot_InitNonLoop(&context->children[i]->sprite, 0x31);
                    SpriteSlot_SetMatrixSourceEnabled_WithReseed(&context->children[i]->sprite, 1);
                    context->children[i]->sprite.flags = 4;
                }
            }
            break;
        case ITEM_HANDLE_KIN:
            context->children[0] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (context->children[0]) {
                SpriteSlot_InitNonLoop(&context->children[0]->sprite, 0x35);
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&context->children[0]->sprite, 1);
                context->children[0]->sprite.flags = 4;
            }
            break;
        case ITEM_MEMAI_KIN:
            context->effect = DrawEffect_SpawnDirect(Effect_TwoChild_Res3C_3D_Init);
            if (context->effect) Effect_TwoChild_Res3C_3D_Init(context->effect);
            break;
        }
        Item_StartActiveWithPriority(item, 3);
    case ITEM_STATE_ACTIVE:
        JigenBakudanItem_Tick_HeldAndHoming_2Eto31(item, context);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_BLOCKED: JigenBakudanItem_OnHitFlush_2Eto31(item, context); break;
        case ITEM_REACT_TETHER: JigenBakudanItem_TetherToKart(item, context); break;
        case ITEM_REACT_ITEM_HIT: JigenBakudanItem_OnHitFlush_2Eto31(item, context); break;
        case ITEM_REACT_PUSHED: JigenBakudanItem_OrbitBack(item, context); break;
        case ITEM_REACT_WALL: JigenBakudanItem_OnHitFlush_2Eto31(item, context); break;
        case ITEM_REACT_FELL: JigenBakudanItem_OnImpactTick_2Eto31(item, context); break;
        case ITEM_REACT_TIMEOUT: JigenBakudanItem_OnImpactTick_2Eto31(item, context); break;
        case ITEM_REACT_HIT_KART:
            if (!context->u00.impactReady) JigenBakudanItem_OnHitFlush_2Eto31(item, context);
            else if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG)
                JigenBakudanItem_OnImpactTick_2Eto31(item, context);
            else JigenBakudanItem_OnHitFlush_2Eto31(item, context);
            break;
        case 2: break;
        case ITEM_REACT_LANDED: break;
        }
        break;
    case ITEM_STATE_DONE:
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
        case ITEM_JIGEN_BAKUDAN_BIG:
            SpriteSlot_Container_Free(context->children[0]);
            SpriteSlot_Container_Free(context->children[1]);
            context->children[0] = 0;
            context->children[1] = 0;
            if (context->effect) context->effect->finished = 1;
            context->effect = 0;
            break;
        case ITEM_HANDLE_KIN:
            SpriteSlot_Container_Free(context->children[0]);
            context->children[0] = 0;
            break;
        case ITEM_MEMAI_KIN:
            if (context->effect) context->effect->finished = 1;
            context->effect = 0;
            break;
        }
        Item_Dispose(item);
        return;
    }
    Item_Move(item);
    SpriteSlot_SetTransform(&item->sprite, item->position, item->rotation, item->scale);
    SpriteSlot_TickAnim(&item->sprite);
    switch (item->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL:
    case ITEM_JIGEN_BAKUDAN_BIG: {
        unsigned int seconds = context->timers[0] / 60;
        if (context->timers[0] != 0) ++seconds;
        ones = seconds % 10;
        tens = seconds / 10;
        for (childIndex = 0; childIndex < 2; ++childIndex) {
            int i = childIndex;
            if (context->children[i]) {
                if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL) {
                    if (i == 0) JointByName_GetMatrix4x4Transposed(jointMatrix.m, &item->sprite, "bom_small2_right_time_joint");
                    else JointByName_GetMatrix4x4Transposed(jointMatrix.m, &item->sprite, "bom_small2_left_time_joint");
                } else {
                    if (i == 0) JointByName_GetMatrix4x4Transposed(jointMatrix.m, &item->sprite, "item_right_time_joint");
                    else JointByName_GetMatrix4x4Transposed(jointMatrix.m, &item->sprite, "item_left_time_joint");
                }
                Matrix4_Identity(rotationMatrix.m);
                Matrix4_PreMultiplyRotY(3.141592f, rotationMatrix.m, rotationMatrix.m);
                Matrix4_Multiply(jointMatrix.m, rotationMatrix.m, jointMatrix.m);
                DbgScene_CopyMatrix3x4Transpose(context->children[i]->sprite.matrix, jointMatrix.m);
                unsigned int digit = ones;
                if (i != 0) digit = tens;
                if ((unsigned int)context->children[i]->sprite.anim != digit) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&context->children[i]->sprite, (signed char)digit, 0.0f);
                    if (i == 0) SoundMgr_PlaySE_Positional(0x97, item->position, 0);
                }
                Vec3_Copy(&context->children[i]->position, &item->position);
                context->children[i]->scale = item->scale;
                context->children[i]->sprite.alpha = item->sprite.alpha;
                context->children[i]->sprite.animated = item->sprite.animated;
                SpriteSlot_TickAnim(&context->children[i]->sprite);
            }
        }
        if (context->effect) {
            if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL) JointByName_GetWorldPosition(&effectPosition, &item->sprite, "bom_small2_effect_joint");
            else JointByName_GetWorldPosition(&effectPosition, &item->sprite, "item_null2_joint");
            if (item->sprite.animated) VfxEffect_UpdateTwoChildSpinAndSound_Helper(context->effect, effectPosition, item->scale, item->sprite.alpha);
            else VfxEffect_UpdateTwoChildSpinAndSound_Helper(context->effect, effectPosition, item->scale, 0.0f);
        }
        break;
    }
    case ITEM_HANDLE_KIN:
        if (context->children[0]) {
            JointByName_GetLocalMatrix4x3((float (*)[4])context->children[0]->sprite.matrix, &item->sprite, "item_handle_joint");
            Vec3_Copy(&context->children[0]->position, &item->position);
            context->children[0]->scale = item->scale;
            context->children[0]->sprite.alpha = item->sprite.alpha;
            context->children[0]->sprite.animated = item->sprite.animated;
            SpriteSlot_TickAnim(&context->children[0]->sprite);
        }
        break;
    case ITEM_MEMAI_KIN:
        if (context->effect) {
            JointByName_GetWorldPosition(&cameraEffectPosition, &item->sprite, "item_center_joint");
            Vec3_Subtract_DestFirst(&cameraOffset, &cameraEffectPosition, &g_drawEffectCamera.eye);
            float magnitude = Vec3_Magnitude_Wrapper(&cameraOffset);
            magnitude = 1.0f / magnitude;
            magnitude = 2.0f * magnitude;
            magnitude = item->scale * magnitude;
            Vec3_Scale(magnitude, &cameraOffset, &cameraOffset);
            Vec3_Add_DestFirst(&cameraEffectPosition, &cameraEffectPosition, &cameraOffset);
            if (item->sprite.animated) Effect_TwoChildRotate_FromPhase150(context->effect, cameraEffectPosition, 1.2f * item->scale, item->sprite.alpha);
            else Effect_TwoChildRotate_FromPhase150(context->effect, cameraEffectPosition, 1.2f * item->scale, 0.0f);
        }
        break;
    }
    ItemObject_TickTimers(context->timers);
}
}

