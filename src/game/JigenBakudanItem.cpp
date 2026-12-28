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

extern "C" {
#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectPool.h"
#include "game/ItemFinish.h"

extern "C" {
#include "game/ItemAlias.h"
#include "game/DrawEffectCoinFx.h"
struct SpriteSlot;
void Effect_TipSparkPair_FollowItem(DrawEffect *, Vec, float, float);
}

/* Impact state of the four kinds (ITEM_JIGEN_BAKUDAN_SMALL ..
 * ITEM_MEMAI_KIN). The ground and sound positions are passed by value. */
extern "C" {
#include "game/KartItem.h"
}

#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/clGame.h"
extern "C" {
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"

/* The held, launch, homing and attached-effect phases. */
struct DrawEffect;
#include "game/DrawEffectItemFx.h"
}
}

static void JigenBakudanItem_OrbitBack(ItemObject *item, ItemWorkCommon *context);
static void JigenBakudanItem_TetherToKart(ItemObject *item, ItemWorkCommon *context);
extern "C" void JigenBakudanItem_OnHitFlush(ItemObject *item, ItemWorkCommon *context);
extern "C" void JigenBakudanItem_OnImpactTick(ItemObject *item, ItemWorkCommon *context);
extern "C" void JigenBakudanItem_Tick_HeldAndHoming(ItemObject *item, ItemWorkCommon *context);

/* ---- orbit, tether and hit ---- */

/* --- owned .rodata 0x8032EAB0..0x8032EEAC (tools/own_data.py) --- */
extern "C" void JigenBakudanItem_Dispatch(ItemObject *item)
{
    unsigned int ones, tens;
    int childIndex;
    ItemWorkCommon *context = &item->common;
    float jointMatrix[4][4], rotationMatrix[4][4];
    Vec effectPosition, cameraEffectPosition, cameraOffset;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL: item->sprite.InitNonLoop(0x30); break;
        case ITEM_JIGEN_BAKUDAN_BIG: item->sprite.InitNonLoop(0x32); break;
        case ITEM_HANDLE_KIN: item->sprite.InitNonLoop(0x34); break;
        case ITEM_MEMAI_KIN: item->sprite.InitNonLoop(0x36); break;
        }
        item->sprite.flags = 4;
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
        case ITEM_JIGEN_BAKUDAN_BIG:
            for (int i = 0; i < 2; ++i) {
                context->children[i] = ItemObject_AllocFromPool(ItemObject_NullTick);
                if (context->children[i]) {
                    context->children[i]->sprite.InitNonLoop(0x31); /* it_d_00_time_bomb_s_time.dat */
                    context->children[i]->sprite.SetMatrixSourceEnabled_WithReseed(1);
                    context->children[i]->sprite.flags = 4;
                }
            }
            break;
        case ITEM_HANDLE_KIN:
            context->children[0] = ItemObject_AllocFromPool(ItemObject_NullTick);
            if (context->children[0]) {
                context->children[0]->sprite.InitNonLoop(0x35); /* it_d_02_handle_virus_handole.dat */
                context->children[0]->sprite.SetMatrixSourceEnabled_WithReseed(1);
                context->children[0]->sprite.flags = 4;
            }
            break;
        case ITEM_MEMAI_KIN:
            context->effect = DrawEffect_SpawnDirect(Effect_GuruSwirl_Init);
            if (context->effect) Effect_GuruSwirl_Init(context->effect);
            break;
        }
        Item_StartActiveWithPriority(item, 3);
    case ITEM_STATE_ACTIVE:
        JigenBakudanItem_Tick_HeldAndHoming(item, context);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_BLOCKED: JigenBakudanItem_OnHitFlush(item, context); break;
        case ITEM_REACT_TETHER: JigenBakudanItem_TetherToKart(item, context); break;
        case ITEM_REACT_ITEM_HIT: JigenBakudanItem_OnHitFlush(item, context); break;
        case ITEM_REACT_PUSHED: JigenBakudanItem_OrbitBack(item, context); break;
        case ITEM_REACT_WALL: JigenBakudanItem_OnHitFlush(item, context); break;
        case ITEM_REACT_FELL: JigenBakudanItem_OnImpactTick(item, context); break;
        case ITEM_REACT_TIMEOUT: JigenBakudanItem_OnImpactTick(item, context); break;
        case ITEM_REACT_HIT_KART:
            if (!context->u00.impactReady) JigenBakudanItem_OnHitFlush(item, context);
            else if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG)
                JigenBakudanItem_OnImpactTick(item, context);
            else JigenBakudanItem_OnHitFlush(item, context);
            break;
        case 2: break;
        case ITEM_REACT_LANDED: break;
        }
        break;
    case ITEM_STATE_DONE:
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
        case ITEM_JIGEN_BAKUDAN_BIG:
            ItemObject_FreeToPool(context->children[0]);
            ItemObject_FreeToPool(context->children[1]);
            context->children[0] = 0;
            context->children[1] = 0;
            if (context->effect) context->effect->finished = 1;
            context->effect = 0;
            break;
        case ITEM_HANDLE_KIN:
            ItemObject_FreeToPool(context->children[0]);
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
    item->sprite.SetTransform(item->position, item->rotation, item->scale);
    item->sprite.TickAnim();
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
                    if (i == 0) JointByName_GetMatrix4x4Transposed(jointMatrix, &item->sprite, "bom_small2_right_time_joint");
                    else JointByName_GetMatrix4x4Transposed(jointMatrix, &item->sprite, "bom_small2_left_time_joint");
                } else {
                    if (i == 0) JointByName_GetMatrix4x4Transposed(jointMatrix, &item->sprite, "item_right_time_joint");
                    else JointByName_GetMatrix4x4Transposed(jointMatrix, &item->sprite, "item_left_time_joint");
                }
                Matrix4_Identity(rotationMatrix);
                Matrix4_PreMultiplyRotY(3.141592f, rotationMatrix, rotationMatrix);
                Matrix4_Multiply(jointMatrix, rotationMatrix, jointMatrix);
                Mtx_TransposeFromMtx44(context->children[i]->sprite.matrix, jointMatrix);
                unsigned int digit = ones;
                if (i != 0) digit = tens;
                if ((unsigned int)context->children[i]->sprite.anim != digit) {
                    context->children[i]->sprite.SetAnimFrameAndApplyScale(digit, 0.0f);
                    if (i == 0) SoundMgr_PlaySE_Positional(0x97, item->position, 0);
                }
                Vec3_Copy(&context->children[i]->position, &item->position);
                context->children[i]->scale = item->scale;
                context->children[i]->sprite.alpha = item->sprite.alpha;
                context->children[i]->sprite.animated = item->sprite.animated;
                context->children[i]->sprite.TickAnim();
            }
        }
        if (context->effect) {
            if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL) JointByName_GetWorldPosition(&effectPosition, &item->sprite, "bom_small2_effect_joint");
            else JointByName_GetWorldPosition(&effectPosition, &item->sprite, "item_null2_joint");
            if (item->sprite.animated) Effect_TipSparkPair_FollowItem(context->effect, effectPosition, item->scale, item->sprite.alpha);
            else Effect_TipSparkPair_FollowItem(context->effect, effectPosition, item->scale, 0.0f);
        }
        break;
    }
    case ITEM_HANDLE_KIN:
        if (context->children[0]) {
            JointByName_GetLocalMatrix4x3(context->children[0]->sprite.matrix, &item->sprite, "item_handle_joint");
            Vec3_Copy(&context->children[0]->position, &item->position);
            context->children[0]->scale = item->scale;
            context->children[0]->sprite.alpha = item->sprite.alpha;
            context->children[0]->sprite.animated = item->sprite.animated;
            context->children[0]->sprite.TickAnim();
        }
        break;
    case ITEM_MEMAI_KIN:
        if (context->effect) {
            JointByName_GetWorldPosition(&cameraEffectPosition, &item->sprite, "item_center_joint");
            Vec3_Subtract_DestFirst(&cameraOffset, &cameraEffectPosition, &g_drawEffectCamera.eye);
            float magnitude = Vec3_Magnitude(&cameraOffset);
            magnitude = 1.0f / magnitude;
            magnitude = 2.0f * magnitude;
            magnitude = item->scale * magnitude;
            Vec3_Scale(magnitude, &cameraOffset, &cameraOffset);
            Vec3_Add_DestFirst(&cameraEffectPosition, &cameraEffectPosition, &cameraOffset);
            if (item->sprite.animated) Effect_GuruSwirl_FollowItem(context->effect, cameraEffectPosition, 1.2f * item->scale, item->sprite.alpha);
            else Effect_GuruSwirl_FollowItem(context->effect, cameraEffectPosition, 1.2f * item->scale, 0.0f);
        }
        break;
    }
    ItemObject_TickTimers(context->timers);
}

static inline void Recover(ItemObject *item, int reaction)
{
    Item_React(item, reaction);
}

void JigenBakudanItem_Tick_HeldAndHoming(ItemObject *item, ItemWorkCommon *context)
{
    int collision;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        ++item->step;
        item->subStep = 0;
    case ITEM_STEP_RUN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            item->sprite.SetMatrixSourceEnabled_WithReseed(1);
            item->sprite.SetAnimFrameAndApplyScale(0, 0.0f);
            item->sprite.SetScale(1.0f);
            Item_BeginFadeIn(item);
            if (item->kind == ITEM_MEMAI_KIN && context->effect) context->effect->work.flags[0] = 1;
            context->timers[0] = 0;
            ++item->subStep;
        case ITEM_STEP_RUN:
            switch (item->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL:
                Item_BuildLocalTransformFromHandJoint(0.0f, -0.26179934f, 1.0f, item, 1);
                break;
            case ITEM_JIGEN_BAKUDAN_BIG:
                Item_BuildLocalTransformFromHandJoint(0.0f, -0.26179934f, 1.0f, item, 1);
                break;
            case ITEM_HANDLE_KIN:
                Item_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 0.6f, item, 1);
                break;
            case ITEM_MEMAI_KIN:
                Item_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 0.6f, item, 1);
                break;
            }
            if (Kart_IsFirstPersonViewer(context->driver)) item->sprite.animated = 0;
            else item->sprite.animated = 1;
            switch (context->launch) {
            case 1:
                item->sprite.animated = 1;
                context->launch = 0;
                item->sprite.SetMatrixSourceEnabled_WithReseed(0);
                item->sprite.alpha = 1.0f;
                if (item->kind == ITEM_MEMAI_KIN && context->effect) context->effect->work.flags[0] = 0;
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
            item->sprite.SetAnimFrameAndApplyScale(5, 0.0f);
            item->sprite.SetScale(1.0f);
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
        Item_EaseScale(item, 1.0f);
        switch (item->kind) {
        case ITEM_JIGEN_BAKUDAN_SMALL: Item_EaseScale(item, 1.0f); break;
        case ITEM_JIGEN_BAKUDAN_BIG: Item_EaseScale(item, 1.0f); break;
        case ITEM_HANDLE_KIN: Item_EaseScale(item, 0.6f); break;
        case ITEM_MEMAI_KIN: Item_EaseScale(item, 0.6f); break;
        }
        collision = ItemCollision_Check(item);
        switch (collision) {
        case ITEMCOLL_HIT: {
            RaceVoice_OnItemHitKart(context->driver, ItemTracker_GetTargetKart(item),
                ItemAlias_HitRemapLookup(item->kind), 0);
        }
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) RaceVoice_OnItemBlocked(context->driver, ItemTracker_GetTargetKart(item));
        case ITEMCOLL_HELD:
            if (collision == ITEMCOLL_HELD) RaceVoice_OnItemHeld(context->driver, ItemTracker_GetTargetKart(item));
            Item_HitOffKeepTarget(item, &context->target);
            if (collision == ITEMCOLL_HIT) { Item_SetStep(item, 3); return; }
            if (collision == ITEMCOLL_BLOCKED) { Recover(item, ITEM_REACT_BLOCKED); return; }
            Recover(item, ITEM_REACT_TETHER);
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
                Recover(item, ITEM_REACT_ITEM_HIT);
                return;
            }
            Recover(item, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(item, 0, 0)) {
            Item_HitOffAndStop(item);
            Recover(item, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &context->u14.t)) {
            Item_HitOff(item);
            Recover(item, ITEM_REACT_FELL);
            return;
        }
        if (context->timers[1] == 0) {
            Item_HitOff(item);
            Recover(item, ITEM_REACT_TIMEOUT);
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
            item->sprite.SetAnimFrameAndApplyScale(1, 0.0f);
            item->sprite.SetScale(1.0f);
            context->u14.t = 0.0f;
            context->u00.attached = 0;
            Vec initialPosition;
            Mtx44_GetTranslation_RowMajor(&initialPosition, KartDriver_GetJointByIdx(context->target, 15));
            float radius = radii[context->target->GetCharaIndex()].y;
            float ownerScale = context->driver->GetItemSizeFactor();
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
                context->effect = DrawEffect_SpawnDirect(Effect_TipSparkPair_Update);
            SoundMgr_PlaySE_Positional(0x98, item->position, 0);
            ++item->subStep;
            item->mode = 0;
        }
        case 1: {
            switch (item->kind) {
            case ITEM_JIGEN_BAKUDAN_SMALL: Item_EaseScale(item, 0.7f * context->target->GetItemSizeFactor()); break;
            case ITEM_JIGEN_BAKUDAN_BIG: Item_EaseScale(item, 0.7f * context->target->GetItemSizeFactor()); break;
            case ITEM_HANDLE_KIN: Item_EaseScale(item, 0.5f * context->target->GetItemSizeFactor()); break;
            case ITEM_MEMAI_KIN: Item_EaseScale(item, 0.5f * context->target->GetItemSizeFactor()); break;
            }
            if ((int)item->sprite.anim == 1) context->u14.t += 0.016666668f;
            else context->u14.t += 0.033333335f;
            if (1.0f < context->u14.t) context->u14.t = 1.0f;
            Vec targetPosition;
            Mtx44_GetTranslation_RowMajor(&targetPosition, KartDriver_GetJointByIdx(context->target, 15));
            float radius = radii[context->target->GetCharaIndex()].y;
            float ownerScale = context->driver->GetItemSizeFactor();
            targetPosition.y = ownerScale * radius + targetPosition.y;
            Vec scaledOffset;
            Vec3_Scale(1.0f - context->u14.t, &scaledOffset, &context->anchor);
            Vec3_Add_DestFirst(&item->position, &targetPosition, &scaledOffset);
            float targetValue;
            float progress;
            if (0.9f < (progress = context->u14.t)) {
                switch (item->kind) {
                case ITEM_JIGEN_BAKUDAN_SMALL: targetValue = Mtx44_GetYawOfPosZ_Padded(context->target->GetKartRootMtx()); break;
                case ITEM_JIGEN_BAKUDAN_BIG: targetValue = Mtx44_GetYawOfPosZ_Padded(context->target->GetKartRootMtx()); break;
                case ITEM_HANDLE_KIN: targetValue = BuildOrientationFromYaw(3.141592f + Mtx44_GetYawOfPosZ_Padded(context->target->GetKartRootMtx())); break;
                case ITEM_MEMAI_KIN: targetValue = BuildOrientationFromYaw(3.141592f + Mtx44_GetYawOfPosZ_Padded(context->target->GetKartRootMtx())); break;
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
                if (Kart_IsFirstPersonViewer(context->target)) item->sprite.animated = 0;
                else item->sprite.animated = 1;
            } else item->sprite.animated = 1;
            if (1.0f == context->u14.t) {
                if (context->u00.attached == 0) {
                    context->u00.attached = 1;
                    ItemObject_KnockOffStuckOnTarget(item, context->target);
                }
                if (context->launch != 0) {
                    context->launch = 0;
                    ItemEffectBus *bus = context->target->itemBus;
                    if (item->kind == ITEM_MEMAI_KIN) bus->ClearMask(ITEMFX_MEMAI_KIN);
                    if (item->kind == ITEM_HANDLE_KIN) bus->ClearMask(ITEMFX_HANDLE_KIN);
                    bus->ClearMask(ITEMFX_KIN_STUCK);
                    Recover(item, ITEM_REACT_HIT_KART);
                    context->u00.attached = 1;
                    return;
                }
                ItemEffectBus *bus = context->target->itemBus;
                if (item->kind == ITEM_MEMAI_KIN) bus->OrMask(ITEMFX_MEMAI_KIN);
                if (item->kind == ITEM_HANDLE_KIN) bus->OrMask(ITEMFX_HANDLE_KIN);
                bus->OrMask(ITEMFX_KIN_STUCK);
                bus->heldItemType = item->kind;
                KartDriver *effectTarget = context->target;
                if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG) {
                    if (effectTarget->QueryEffectStateFromIse() == 2)
                        RaceVoice_SetSpeaker(context->target, context->timers[0], 1);
                    else if (context->target->QueryEffectStateFromIse() == 4)
                        RaceVoice_SetSpeaker(context->target, context->timers[0], 1);
                    else if (context->target->QueryEffectStateFromIse() == 3)
                        RaceVoice_SetSpeaker(context->target, context->timers[0], 1);
                    else RaceVoice_SetSpeaker(context->target, context->timers[0], 0);
                }
                if (context->timers[0] == 0) {
                    if (item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG) {
                        int state = context->target->QueryEffectStateFromIse();
                        if (state == 1 || state == 2) ItemHit_Dispatch(item, 0, &item->position, context->target);
                    }
                    bus = context->target->itemBus;
                    if (item->kind == ITEM_MEMAI_KIN) bus->ClearMask(ITEMFX_MEMAI_KIN);
                    if (item->kind == ITEM_HANDLE_KIN) bus->ClearMask(ITEMFX_HANDLE_KIN);
                    bus->ClearMask(ITEMFX_KIN_STUCK);
                    Recover(item, ITEM_REACT_HIT_KART);
                    context->u00.attached = 0;
                    return;
                }
                KartDriver *nextTarget;
                nextTarget = context->target->itemBus->nextTarget;
                if (nextTarget) {
                    /* regalloc_patterns 76: the cast keeps this from being a plain copy of
                     * the CSE temp, so the named local survives (`mr r27,r3` in this block). */
                    ItemEffectBus *previousBus = (ItemEffectBus *)context->target->itemBus;
                    if (item->kind == ITEM_MEMAI_KIN) previousBus->ClearMask(ITEMFX_MEMAI_KIN);
                    if (item->kind == ITEM_HANDLE_KIN) previousBus->ClearMask(ITEMFX_HANDLE_KIN);
                    previousBus->ClearMask(ITEMFX_KIN_STUCK);
                    context->target = nextTarget;
                    context->u14.t = 0.0f;
                    context->u00.attached = 0;
                    Vec newPosition;
                    Mtx44_GetTranslation_RowMajor(&newPosition, KartDriver_GetJointByIdx(context->target, 15));
                    targetValue = radii[context->target->GetCharaIndex()].y;
                    float nextScale = context->driver->GetItemSizeFactor();
                    newPosition.y = nextScale * targetValue + newPosition.y;
                    Vec3_Subtract_DestFirst(&context->anchor, &item->position, &newPosition);
                    Mtx44_GetTranslation_RowMajor(&newPosition, context->target->GetKartRootMtx());
                    float difference = BuildOrientationFromYaw(Vec3_HorizontalYawTo(&item->position, &newPosition) - item->rotation.y);
                    if (0.0f < difference) {
                        item->sprite.SetAnimFrameAndApplyScale(3, 0.0f);
                        item->sprite.SetScale(1.0f);
                    } else {
                        item->sprite.SetAnimFrameAndApplyScale(4, 0.0f);
                        item->sprite.SetScale(1.0f);
                    }
                    SoundMgr_PlaySE_Positional(0x98, item->position, 0);
                }
                if ((int)item->sprite.state == SPRITE_ANIM_DONE) {
                    item->sprite.SetAnimFrameAndApplyScale(2, 0.0f);
                    item->sprite.SetScale(1.0f);
                }
            }
            if ((item->kind == ITEM_JIGEN_BAKUDAN_SMALL || item->kind == ITEM_JIGEN_BAKUDAN_BIG) && context->timers[0] < 300) {
                unsigned int interval = (context->timers[0] / 60) * 3 + 3;
                if (context->timers[0] % interval < 2)
                    Vec3_Set((Vec *)&item->sprite.r, 2.0f, 1.0f, 1.0f);
                else Vec3_Set((Vec *)&item->sprite.r, 1.0f, 1.0f, 1.0f);
            }
            break;
        }
        }
        break;
    }
    }
}

static inline void InitializeImpactScale(ItemObject *item, ItemWorkCommon *context, float scale)
{
    context->timers[0] = 0;
    Vec3_Set((Vec *)&item->sprite.r, scale, scale, scale);
}

void JigenBakudanItem_OnImpactTick(ItemObject *item, ItemWorkCommon *context)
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
            Mtx44_GetTranslation_RowMajor(&initialTranslation, context->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&context->anchor, &item->position, &initialTranslation);
            Vec3_Set(&context->vel, 0.0f, 2.0f, 0.0f);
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
        Mtx44_GetTranslation_RowMajor(&currentTranslation, context->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&item->position, &currentTranslation, &context->anchor);
    }
    item->rotation.x = BuildOrientationFromYaw(-0.052359864f + item->rotation.x);
    switch ((signed char)item->mode) {
    case ITEM_REACT_FELL: item->rotation.x = BuildOrientationFromYaw(0.052359864f + item->rotation.x); break;
    case ITEM_REACT_HIT_KART: item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.052359864f); break;
    case ITEM_REACT_TIMEOUT: default: break;
    }
    switch (item->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: Item_EaseScale(item, 1.0f); break;
    case ITEM_JIGEN_BAKUDAN_BIG: Item_EaseScale(item, 1.0f); break;
    case ITEM_HANDLE_KIN: Item_EaseScale(item, 0.6f); break;
    case ITEM_MEMAI_KIN: Item_EaseScale(item, 0.6f); break;
    }
}

void JigenBakudanItem_OnHitFlush(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: {
        ItemObject *spawn = ItemObject_SpawnWithAlias(ITEM_SMALL_EXPLOSION, 0xFF);
        if (spawn) {
            Vec3_Copy(&spawn->position, &item->position);
            spawn->common.owner = context->owner;
            spawn->common.driver = context->driver;
        }
        break;
    }
    case ITEM_JIGEN_BAKUDAN_BIG: {
        ItemObject *spawn = ItemObject_SpawnWithAlias(ITEM_BOMB_EXPLOSION, 0xFF);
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
                DrawEffect *effect = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (effect) {
                    Vec3_Copy(&effect->pos, &item->position);
                    Vec3_Set(&effect->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&effect->vel, &effect->vel,
                        0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
                    Vec2_RotateY(&effect->vel, &effect->vel,
                        0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    effect->work.flags[0] = 1;
                    effect->work.flags[1] = 1;
                    effect->work.flags[2] = 1;
                    effect->work.driver = context->target;
                    Vec3_Set(&effect->work.offset, 0.5f, 0.5f, 1.0f);
                    effect->work.flags[3] = 1;
                }
            }
            SoundMgr_PlaySE_Positional(0x87, item->position, 0);
        } else {
            ItemObject *spawn = ItemObject_SpawnWithAlias(ITEM_SMALL_EXPLOSION, 0xFF);
            if (spawn) {
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = context->owner;
                spawn->common.driver = context->driver;
            }
            if (context->target && context->target->QueryEffectStateFromIse() == 1) {
                ItemObject hit;
                memset(&hit, 0, sizeof(hit));
                hit.kind = ITEM_JIGEN_BAKUDAN_SMALL;
                hit.common.driver = context->driver;
                ItemHit_Dispatch(&hit, 0, &item->position, context->target);
            }
        }
        break;
    }
    Item_Finish(item);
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

static void JigenBakudanItem_OrbitBack(ItemObject *item, ItemWorkCommon *context)
{
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(item, &context->anchor, &context->timers[0], 30);
        ++item->step;
        break;
    case ITEM_STEP_RUN: break;
    }
    Item_EaseScale(item, 1.0f);
    if (Item_OrbitAnchorKart(item, &context->anchor, context->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(item);
        return;
    }
    switch (item->kind) {
    case ITEM_JIGEN_BAKUDAN_SMALL: Item_EaseScale(item, 1.0f); break;
    case ITEM_JIGEN_BAKUDAN_BIG: Item_EaseScale(item, 1.0f); break;
    case ITEM_HANDLE_KIN: Item_EaseScale(item, 0.6f); break;
    case ITEM_MEMAI_KIN: Item_EaseScale(item, 0.6f); break;
    }
}
