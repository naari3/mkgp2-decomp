/* 0x800FD784..0x800FEE8C: the scribble pen item (ITEM_RAKUGAKI_PEN,
 * it_j_00_rakugaki_pen.dat). */
#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemTracker.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/speed_curves.h"

#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectFollowFx.h"
#include "game/DrawEffectHitFx.h"
#include "game/Item.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemFinish.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/clGame.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/ItemTicks.h"

/* .rodata 0x8032FF60..0x80330392, after the shared speed table. */
static const Vec sRenderOffset = { 13.0f, 0.2f, 0.0f };
static const Vec sRenderRotation = { 0.0f, 1.570796f, 0.0f };

void RakugakiPenItem_BoundToVictimTick(ItemObject *, ItemWorkCommon *);

void RakugakiPenItem_FallRecoveryTick(ItemObject *, ItemWorkCommon *);

void RakugakiPenItem_FlightAndLockOnTick(ItemObject *, ItemWorkCommon *);

void Item_SpawnHitBurstParticles(ItemObject *item, ItemWorkCommon *work, signed char kind, float yaw);
static void RakugakiPenItem_SpinDownTick(ItemObject *item, ItemWorkCommon *work);
static void RakugakiPenItem_OrbitBack(ItemObject *item, ItemWorkCommon *work);
static void RakugakiPenItem_TetherToKart(ItemObject *item, ItemWorkCommon *work);

/* The scribble pen: held and thrown, then by its reaction it scribbles on
 * the kart it hit, falls away, is absorbed, or spins down off a kart or a
 * wall. */
void RakugakiPenItem_Tick(ItemObject *item) {
    ItemWorkCommon *work = &item->common;

    switch (item->state) {
    case ITEM_STATE_SPAWN:
        item->sprite.Init(ITEMMODEL_IT_J_00_RAKUGAKI_PEN);
        Item_StartActiveWithPriority(item, 2);
    case ITEM_STATE_ACTIVE:
        RakugakiPenItem_FlightAndLockOnTick(item, work);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            RakugakiPenItem_BoundToVictimTick(item, work);
            break;
        case ITEM_REACT_BLOCKED:
            RakugakiPenItem_FallRecoveryTick(item, work);
            break;
        case ITEM_REACT_TETHER:
            RakugakiPenItem_TetherToKart(item, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            RakugakiPenItem_FallRecoveryTick(item, work);
            break;
        case ITEM_REACT_PUSHED:
            RakugakiPenItem_OrbitBack(item, work);
            break;
        case ITEM_REACT_WALL:
            RakugakiPenItem_SpinDownTick(item, work);
            break;
        case ITEM_REACT_FELL:
            RakugakiPenItem_FallRecoveryTick(item, work);
            break;
        case ITEM_REACT_TIMEOUT:
            RakugakiPenItem_FallRecoveryTick(item, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(item);
        return;
    }

    Item_Move(item);
    {
        Vec pos, rot;
        item->sprite.SetTransform(item->position, item->rotation, item->scale);
    }
    ItemObject_TickTimers(work->timers);
}

/* In the hand until thrown (launch 1) or dropped (launch 2), then flies at
 * its target for 300 frames, with dust and sound 0x84 when it is blocked or
 * hit by an item. */
void RakugakiPenItem_FlightAndLockOnTick(ItemObject *item, ItemWorkCommon *work) {
    Vec joint, wallNormal, wallPoint, correction, hitPos, approachPos, approachVelocity, burstPos;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(item);
    case ITEM_STEP_RUN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            item->sprite.SetMatrixSourceEnabled(1);
            item->sprite.SetAnim(0, 0.0f);
            item->sprite.SetSpeed(2.0f);
            Item_BeginFadeIn(item);
            item->scale = 0.6f;
            item->subStep++;
        case ITEM_STEP_RUN: {
            Vec renderRot = sRenderRotation;
            Vec renderPos = sRenderOffset;
            Item_RenderCharacterScaledFromJoint12(item, renderPos, renderRot, 1, 1.0f);
            if (Kart_IsFirstPersonViewer(work->driver)) {
                item->sprite.animated = 0;
            } else {
                item->sprite.animated = 1;
            }
            switch (work->launch) {
            case 1:
                Item_Throw(item, &work->launch, 5.0f, 0.0f, &work->anchor);
                return;
            case 2:
                Item_Discard(item, &work->launch);
                return;
            }
            Mtx44_GetTranslation_RowMajor(&work->anchor, KartDriver_GetJointByIdx(work->driver, 12));
            break;
        }
        }
        break;
    case 2:
        switch (item->subStep) {
        case ITEM_STEP_SETUP: {
            Item_HitOnWithShadow(item);
            Vec groundPos = item->position;
            ItemObject_GetGroundTypeAt(groundPos, &work->u14.groundY, 0);
            work->u14.groundY = item->position.y - work->u14.groundY;
            item->sprite.SetAnim(1, 0.0f);
            item->sprite.SetSpeed(2.0f);
            work->timers[0] = 300;
            work->timers[1] = 0;
            item->subStep++;
        }
        case ITEM_STEP_RUN:
            if (item->sprite.state == SPRITE_ANIM_DONE) {
                item->sprite.SetAnim(2, 0.0f);
                item->sprite.SetSpeed(2.0f);
                item->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(item, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&item->position);
            break;
        }
        JointByName_GetWorldPosition(&joint, &item->sprite, "item_center_joint");
        Item_HomingScanAndSteer(item, &item->rotation.y, 0);
        item->rotation.x = Vec3_ToPitch(&item->velocity);
        Item_EaseScale(item, 1.0f);
        switch (ItemCollision_Check(item)) {
        case ITEMCOLL_HIT: {
            short alias = ItemAlias_HitRemapLookup(item->kind);
            RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(item), alias, 0);
            work->target = ItemTracker_GetTargetKart(item);
            ItemHit_Dispatch(item, 0, 0, 0);
            Item_HitOffAndReact(item, ITEM_REACT_HIT_KART);
            return;
        }
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(item));
            Item_HitOffKeepTarget(item, &work->target);
            Item_PopUp(item, 0.1f);
            Vec3_Copy(&item->position, &joint);
            item->sprite.SetAnim(0, 0.0f);
            item->sprite.SetSpeed(0.0f);
            SoundMgr_PlaySE_Positional(0x84, item->position, 0);
            Item_React(item, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(work->driver, ItemTracker_GetTargetKart(item));
            work->counter = 0;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), item->position,
                                            item->velocity);
            Item_FlyFreeFor(item, &work->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(item, &work->driver, &work->target);
            Vec3_Copy(&item->position, &joint);
            item->sprite.SetAnim(0, 0.0f);
            item->sprite.SetSpeed(0.0f);
            Item_React(item, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        if (work->timers[1] == 0) {
            ItemTracker_SetTrackPhase(item, 1);
        }
        if (item->hitState == ITEMHIT_HIT) {
            Item_HitOff(item);
            Vec3_Copy(&item->position, &joint);
            item->sprite.SetAnim(0, 0.0f);
            item->sprite.SetSpeed(0.0f);
            if (item->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(item, 0.2f);
                Item_SpawnHitBurstParticles(item, work, 0, 0.0f);
                SoundMgr_PlaySE_Positional(0x84, item->position, 0);
                Item_React(item, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_SpawnHitBurstParticles(item, work, 2, 0.0f);
            Item_React(item, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(item, &wallNormal, &wallPoint)) {
            DrawEffect *effect;
            Item_HitOff(item);
            Vec3_Subtract_DestFirst(&correction, &wallPoint, &item->position);
            Vec3_Scale((1.0f / Vec3_HorizontalMagnitude(&item->velocity)) *
                           (Vec3_HorizontalMagnitude(&correction) - 0.3f),
                       &correction, &item->velocity);
            Vec3_Add_DestFirst(&item->position, &joint, &correction);
            Item_Stop(item);
            item->sprite.SetAnim(0, 0.0f);
            item->sprite.SetSpeed(0.0f);
            work->u14.angle = Vec3_ToYaw(&wallNormal);
            Item_SpawnHitBurstParticles(item, work, 1, work->u14.angle);
            effect = DrawEffect_SpawnDirect(Effect_RakugakiInk_Tick);
            if (effect != 0) {
                Vec3_Copy(&effect->pos, &item->position);
                Vec3_Set(&effect->rot, 0.0f, 3.141592f + work->u14.angle, 0.0f);
            }
            Item_React(item, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &work->u14.groundY) && item->subStep == 2) {
            Item_HitOffAndReact(item, ITEM_REACT_FELL);
            return;
        }
        if (work->timers[0] == 0 && item->subStep == 2) {
            Item_HitOffAndReact(item, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Blocked, hit by an item, off the course or out of time: falls (tumbling
 * by the reaction) and fades. */
void RakugakiPenItem_FallRecoveryTick(ItemObject *item, ItemWorkCommon *work) {
    Vec initialRoot, followingRoot;
    float ground;
    switch (item->step) {
    case ITEM_STEP_SETUP: {
        Vec initialPosition = item->position;
        ItemObject_GetGroundTypeAt(initialPosition, &work->u14.groundY, 0);
        if (item->mode != ITEM_REACT_TIMEOUT) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        if (item->mode == ITEM_REACT_TIMEOUT) {
            item->velocity.y = 0.0f;
        }
        if (work->target != 0) {
            Mtx44_GetTranslation_RowMajor(&initialRoot, work->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&work->anchor, &item->position, &initialRoot);
            Vec3_Copy(&work->vel, &item->velocity);
            Item_Stop(item);
        }
        item->step++;
        break;
    }
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
    }
    if (work->target == 0) {
        if (item->mode != ITEM_REACT_TIMEOUT) {
            item->velocity.y += -0.1f;
        }
        Vec groundPosition = item->position;
        if (ItemObject_GetGroundTypeAt(groundPosition, &ground, 0)) {
            item->position.y += ground - work->u14.groundY;
            work->u14.groundY = ground;
        }
    } else {
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        Mtx44_GetTranslation_RowMajor(&followingRoot, work->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&item->position, &followingRoot, &work->anchor);
    }
    switch (item->mode) {
    case ITEM_REACT_BLOCKED:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case ITEM_REACT_ITEM_HIT:
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    case ITEM_REACT_FELL:
        item->rotation.x = BuildOrientationFromYaw(0.17453289f + item->rotation.x);
        break;
    case ITEM_REACT_TIMEOUT:
        item->rotation.x = Vec3_ToPitch(&item->velocity);
        break;
    }
    Item_EaseScale(item, 1.0f);
    if (Kart_IsFirstPersonViewer(work->target)) {
        item->sprite.animated = 0;
    } else {
        item->sprite.animated = 1;
    }
}

static inline float RakugakiPenItem_Blend(float a, float b, float t) {
    return a * (1.0f - t) + b * t;
}

static inline float RakugakiPenItem_Add(float a, float b) {
    return a + b;
}

/* On the kart it hit: rides at the kart's joint 15 playing its scribble
 * animations, with hit flashes, then fades; it is knocked off when the
 * kart is struck by another item. */
void RakugakiPenItem_BoundToVictimTick(ItemObject *item, ItemWorkCommon *work) {
    float joint[4][4], inverse[4][4], orientation[4][4], spriteMtx[4][4];
    float yaw;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        item->sprite.castShadow = 0;
        Item_NextStep(item);
    case ITEM_STEP_RUN: {
        Mtx_TransposeToMtx44(joint, KartDriver_GetJointByIdx(work->target, 15));
        Vec endpoint = { 0.0f, 0.0f, 0.0f };
        switch (item->subStep) {
        case ITEM_STEP_SETUP: {
            Item_Stop(item);
            Mtx44_Inverse_GaussJordan(inverse, joint);
            Vec initialPosition = item->position;
            Mtx44_TransformVec3(&work->anchor, inverse, initialPosition);
            Vec3_Copy(&work->vel, &work->anchor);
            work->u14.t = 0.0f;
            work->u18.step = 1.0f / (FAbs_FloatAsDouble(Vec3_ToYaw(&work->anchor)) / 0.17453289f);
            if (0.03f < work->u18.step) {
                work->u18.step = 0.03f;
            }
            item->sprite.SetAnim(3, 0.0f);
            item->sprite.SetSpeed(60.0f / (1.0f / work->u18.step));
            work->timers[1] = 0;
            work->timers[2] = 10;
            item->subStep++;
        }
        case ITEM_STEP_RUN: {
            yaw = Vec3_ToYaw(&work->anchor);
            Vec2_RotateY(&work->anchor, &work->anchor, -yaw);
            Vec rotatedPosition = work->anchor;
            Vec rotatedEndpoint = endpoint;
            Vec3_Lerp(&work->anchor, rotatedEndpoint, rotatedPosition, work->u14.t);
            Vec2_RotateY(&work->anchor, &work->anchor, RakugakiPenItem_Blend(yaw, 0.0f, work->u14.t));
            work->u14.t += work->u18.step;
            if (1.0f < work->u14.t) {
                Vec3_Copy(&work->anchor, &endpoint);
                Vec2_RotateY(&work->anchor, &work->anchor, 0.0f);
                Item_StartSpriteAnim(item, 4);
                item->subStep++;
            }
            break;
        }
        case 2:
            if (item->sprite.state == SPRITE_ANIM_DONE) {
                Item_StartSpriteAnim(item, 5);
                item->subStep++;
            }
            break;
        case 3:
            if (item->sprite.state == SPRITE_ANIM_DONE) {
                Item_StartSpriteAnim(item, 6);
                work->timers[0] = 20;
                item->subStep++;
            }
            break;
        case 4:
            if (work->timers[0] == 0) {
                if (Item_FadeStep(item, 0.05f)) {
                    Item_Finish(item);
                    return;
                }
            }
            break;
        }
        Vec localPosition = work->anchor;
        Mtx44_TransformVec3(&item->position, joint, localPosition);
        Mtx_TransposeToMtx44(orientation, KartDriver_GetJointByIdx(work->target, 15));
        item->rotation.x = Mtx44_GetPitchOfPosZ(orientation);
        item->rotation.y =
            BuildOrientationFromYaw(RakugakiPenItem_Add(0.0f, 3.141592f + Mtx44_GetYawOfPosZ(orientation)));
        Item_EaseScale(item, 0.8f * work->target->GetItemSizeFactor());
        if (item->subStep == 3 && work->timers[1] == 0) {
            Item_SpawnHitBurstParticles(item, work, 3, 0.0f);
            work->timers[1] = 10;
        }
        if (work->timers[2] == 0 && (work->target->itemBus->mask & ITEMFX_ITEM_STRUCK)) {
            if (work->target != 0) {
                Mtx44_GetTranslation_RowMajor(&work->anchor, work->target->GetKartRootMtx());
            }
            JointByName_GetMatrix4x4Transposed(spriteMtx, &item->sprite, "item_center_joint");
            Mtx44_GetTranslation_ColMajor(&item->position, spriteMtx);
            item->rotation.x = Mtx44_GetPitchOfPosZ(spriteMtx);
            item->rotation.y = Mtx44_GetYawOfPosZ(spriteMtx);
            item->rotation.z = 0.0f;
            item->sprite.SetAnim(0, 0.0f);
            item->sprite.SetSpeed(0.0f);
            Vec root;
            Mtx44_GetTranslation_RowMajor(&root, work->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&work->anchor, &item->position, &root);
            Vec3_Set(&work->vel, 0.0f, 2.0f, 0.0f);
            item->step = 2;
            item->subStep = 0;
            return;
        }
        break;
    }
    case 2: {
        if (Item_FadeStep(item, 0.05f)) {
            Item_Finish(item);
            return;
        }
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        Vec fallingRoot;
        Mtx44_GetTranslation_RowMajor(&fallingRoot, work->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&item->position, &fallingRoot, &work->anchor);
        item->rotation.x = BuildOrientationFromYaw(item->rotation.x - 0.17453289f);
        break;
    }
    }
    if (Kart_IsFirstPersonViewer(work->target)) {
        item->sprite.animated = 0;
    } else {
        item->sprite.animated = 1;
    }
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void RakugakiPenItem_TetherToKart(ItemObject *item, ItemWorkCommon *work) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(item, &work->u14.tether, &work->u18.tetherScale);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.087266445f, 0.087266445f, item,
                                    &work->u14.tether)) {
        Item_Finish(item);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void RakugakiPenItem_OrbitBack(ItemObject *item, ItemWorkCommon *work) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(item, &work->anchor, &work->timers[0], 30);
        item->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(item, 1.0f);
    if (Item_OrbitAnchorKart(item, &work->anchor, work->timers[0], 0.5235987f, 0.26179934f)) {
        Item_Finish(item);
    }
}

/* Pushed by a kart or against a wall: turns toward its bounce angle, tips
 * over and fades. */
static void RakugakiPenItem_SpinDownTick(ItemObject *item, ItemWorkCommon *work) {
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
            if (Item_FadeStep(item, 0.1f)) {
                Item_Finish(item);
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
    Item_EaseScale(item, 1.0f);
}

/* Dust or a hit flash where the pen is; the effects belong to the kart the
 * pen holds, and the flash follows whatever hit the pen. */
void Item_SpawnHitBurstParticles(ItemObject *item, ItemWorkCommon *work, signed char kind, float yaw) {
    DrawEffect *effect;
    int count = 1;
    int signedKind;
    int i;
    Vec velocity;

    if (kind != 3) {
        count = 5;
    }
    signedKind = kind;
    for (i = 0; i < count; i++) {
        if (signedKind != 2) {
            effect = DrawEffect_SpawnDirect(Effect_InkSplat_Update);
        } else {
            effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        }
        if (effect != 0) {
            effect->variant = 2;
            Vec3_Copy(&effect->pos, &item->position);
            Vec3_Set(&velocity, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
            switch (signedKind) {
            case 0:
            case 3:
                Vec2_RotateX(&velocity, &velocity, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                Vec2_RotateY(&velocity, &velocity, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                break;
            case 1:
                Vec2_RotateX(&velocity, &velocity, 0.017453289f * Rand_RangeFloat(-90.0f, -30.0f));
                Vec2_RotateY(&velocity, &velocity,
                             BuildOrientationFromYaw(yaw + 0.017453289f * Rand_RangeFloat(90.0f, 270.0f)));
                break;
            case 2:
                Vec3_Set(&velocity, 0.0f, 0.0f, 0.0f);
                break;
            default:
                break;
            }
            Vec3_Copy(&effect->vel, &velocity);
            effect->work.driver = work->target;
            if (kind == 2) {
                effect->work.item = item->hitBy;
            }
        }
    }
}
