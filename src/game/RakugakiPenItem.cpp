/* 0x800FD784..0x800FEE8C: the scribble pen item (ITEM_RAKUGAKI_PEN,
 * it_j_00_rakugaki_pen.dat). */
#include "game/DegToRad.h"
#include "game/ItemTimer.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemReactInline.h"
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
#include "game/ItemKartHoldInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/KartJointPosition.h"
#include "game/RandAngleInline.h"
#include "game/Lerp.h"

/* The animations of the scribbling pen's model. */
enum RakugakiAnim {
    PENANIM_HELD = 0,
    PENANIM_WIND_UP = 1,
    PENANIM_FLY = 2,
    PENANIM_MOVE_ON = 3,
    PENANIM_BEGIN = 4,
    PENANIM_SCRIBBLE = 5,
    PENANIM_FINISH = 6
};

/* .rodata 0x8032FF60..0x80330392, after the shared speed table. */

/* Defined below. */
void Item_RakugakiPen_BoundToVictim(ItemObject *, ItemWorkCommon *);

void Item_RakugakiPen_FallRecovery(ItemObject *, ItemWorkCommon *);

void Item_RakugakiPen_FlightAndLockOn(ItemObject *, ItemWorkCommon *);

/* What Item_SpawnHitBurstParticles lets fly: five particles, or one. */
enum PenBurst {
    PENBURST_UP,    /* ink, up to any side */
    PENBURST_BACK,  /* ink, up and away from an angle */
    PENBURST_STILL, /* a splash that follows what hit the pen */
    PENBURST_ONE    /* one drop of ink */
};

void Item_SpawnHitBurstParticles(ItemObject *item, ItemWorkCommon *work, signed char kind, float yaw);
static void RakugakiPenItem_SpinDownTick(ItemObject *item, ItemWorkCommon *work);
static void RakugakiPenItem_OrbitBack(ItemObject *item, ItemWorkCommon *work);
static void RakugakiPenItem_TetherToKart(ItemObject *item, ItemWorkCommon *work);

/* The scribble pen: held and thrown, then by its reaction it scribbles on
 * the kart it hit, falls away, is absorbed, or spins down off a kart or a
 * wall. */
void Item_Tick_RakugakiPen(ItemObject *item) {
    ItemWorkCommon *work = &item->common;

    switch (item->state) {
    case ITEM_STATE_SPAWN:
        item->sprite.Init(ITEMMODEL_IT_J_00_RAKUGAKI_PEN);
        item->StartActiveWithPriority(2);
    case ITEM_STATE_ACTIVE:
        Item_RakugakiPen_FlightAndLockOn(item, work);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            Item_RakugakiPen_BoundToVictim(item, work);
            break;
        case ITEM_REACT_BLOCKED:
            Item_RakugakiPen_FallRecovery(item, work);
            break;
        case ITEM_REACT_TETHER:
            RakugakiPenItem_TetherToKart(item, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_RakugakiPen_FallRecovery(item, work);
            break;
        case ITEM_REACT_PUSHED:
            RakugakiPenItem_OrbitBack(item, work);
            break;
        case ITEM_REACT_WALL:
            RakugakiPenItem_SpinDownTick(item, work);
            break;
        case ITEM_REACT_FELL:
            Item_RakugakiPen_FallRecovery(item, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_RakugakiPen_FallRecovery(item, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        item->Dispose();
        return;
    }

    item->Move();
    Vec pos, rot;
    item->sprite.SetTransform(item->position, item->rotation, item->scale);
    ItemObject_TickTimers(work->timers);
}

/* In the hand until thrown (ITEM_LAUNCH_RELEASE) or taken away
 * (ITEM_LAUNCH_DISCARD), then flies at its target for 300 frames, with dust
 * and SE_PIE_HIT when it is blocked or hit by an item. */
void Item_RakugakiPen_FlightAndLockOn(ItemObject *item, ItemWorkCommon *work) {
    Vec joint, wallNormal, wallPoint, correction, hitPos, approachPos, approachVelocity, burstPos;
    switch (item->step) {
    case ITEM_STEP_SETUP:
        item->NextStep();
    case ITEM_STEP_HELD:
        switch (item->subStep) {
        case ITEM_STEP_SETUP:
            item->sprite.SetMatrixSourceEnabled(1);
            item->sprite.SetAnim(PENANIM_HELD);
            item->sprite.SetSpeed(2.0f);
            item->BeginFadeIn();
            item->scale = 0.6f;
            item->subStep++;
        case ITEM_STEP_RUN: {
            Vec renderPos = { 13.0f, 0.2f, 0.0f };
            Vec renderRot = { 0.0f, DEG_TO_RAD(90.0f), 0.0f };
            item->HoldInHandEuler(renderPos, renderRot, ITEMHOLD_FADE_IN, 1.0f);
            item->HideInFirstPerson(work->driver);
            switch (work->launch) {
            case ITEM_LAUNCH_RELEASE:
                item->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
                return;
            case ITEM_LAUNCH_DISCARD:
                item->Discard(&work->launch);
                return;
            }
            KartDriver_GetJointPosition(&work->anchor, work->driver, KARTJOINT_HAND);
            break;
        }
        }
        break;
    case ITEM_STEP_THROWN:
        switch (item->subStep) {
        case ITEM_STEP_SETUP: {
            item->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(item->position, &work->groundY);
            work->groundY = item->position.y - work->groundY;
            item->sprite.SetAnim(PENANIM_WIND_UP);
            item->sprite.SetSpeed(2.0f);
            work->timers[0] = 300;
            work->timers[1] = 0;
            item->subStep++;
        }
        case ITEM_CHASE_WIND_UP:
            if (item->sprite.state == SPRITE_ANIM_DONE) {
                item->sprite.SetAnim(PENANIM_FLY);
                item->sprite.SetSpeed(2.0f);
                item->subStep++;
            }
            break;
        case ITEM_CHASE_RUN:
            item->AccelForClass(17.0f, 22.0f);
            RaceVoice_OnItemMove(&item->position);
            break;
        }
        JointByName_GetWorldPosition(&joint, &item->sprite, "item_center_joint");
        item->HomingScanAndSteer(&item->rotation.y, 0);
        item->rotation.x = Vec3_ToPitch(&item->velocity);
        item->EaseScale(1.0f);
        switch (item->CheckCollision()) {
        case ITEMCOLL_HIT:
            item->HitKart(work);
            return;
        case ITEMCOLL_BLOCKED:
            Item_SayBlocked(item, work->driver);
            item->HitOffKeepTarget(&work->target);
            item->PopUp(0.1f);
            Vec3_Copy(&item->position, &joint);
            item->sprite.SetAnim(PENANIM_HELD);
            item->sprite.SetSpeed(0.0f);
            SoundMgr_PlaySE_Positional(SE_PIE_HIT, item->position);
            item->React(ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            Item_SayDeflected(item, work->driver);
            work->counter = 0;
            Item_ComputeYawRelativeApproach(&item->velocity, ItemTracker_GetTargetKart(item), item->position,
                                            item->velocity);
            item->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            item->ReportHitKeepTarget(&work->driver, &work->target);
            Vec3_Copy(&item->position, &joint);
            item->sprite.SetAnim(PENANIM_HELD);
            item->sprite.SetSpeed(0.0f);
            item->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(item, 1);
            break;
        }
        item->BackOnTrackAfter(work->timers[1]);
        if (item->hitState == ITEMHIT_HIT) {
            item->HitOff();
            Vec3_Copy(&item->position, &joint);
            item->sprite.SetAnim(PENANIM_HELD);
            item->sprite.SetSpeed(0.0f);
            if (item->hitSource == ITEMHIT_SRC_ITEM) {
                item->KnockUp(0.2f);
                Item_SpawnHitBurstParticles(item, work, PENBURST_UP, 0.0f);
                SoundMgr_PlaySE_Positional(SE_PIE_HIT, item->position);
                item->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_SpawnHitBurstParticles(item, work, PENBURST_STILL, 0.0f);
            item->React(ITEM_REACT_PUSHED);
            return;
        }
        if (item->CheckWallCollision(&wallNormal, &wallPoint)) {
            item->HitOff();
            Vec3_Subtract_DestFirst(&correction, &wallPoint, &item->position);
            Vec3_Scale((1.0f / Vec3_HorizontalMagnitude(&item->velocity)) *
                           (Vec3_HorizontalMagnitude(&correction) - 0.3f),
                       &correction, &item->velocity);
            Vec3_Add_DestFirst(&item->position, &joint, &correction);
            item->Stop();
            item->sprite.SetAnim(PENANIM_HELD);
            item->sprite.SetSpeed(0.0f);
            work->angle = Vec3_ToYaw(&wallNormal);
            Item_SpawnHitBurstParticles(item, work, PENBURST_BACK, work->angle);
            DrawEffect *effect = DrawEffect_SpawnDirect(Effect_RakugakiInk_Update);
            if (effect != 0) {
                Vec3_Copy(&effect->pos, &item->position);
                Vec3_Set(&effect->rot, 0.0f, DEG_TO_RAD(180.0f) + work->angle, 0.0f);
            }
            item->React(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, item, &work->groundY) && item->subStep == ITEM_CHASE_RUN) {
            item->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        item->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Blocked, hit by an item, off the course or out of time: falls (tumbling
 * by the reaction) and fades. */
void Item_RakugakiPen_FallRecovery(ItemObject *item, ItemWorkCommon *work) {
    Vec initialRoot, followingRoot;
    float ground;
    switch (item->step) {
    case ITEM_STEP_SETUP: {
        ItemObject_GetGroundTypeAt(item->position, &work->groundY);
        item->BeginFallFade(&work->timers[0]);
        if (work->target != 0) {
            item->HoldToKart(work, &initialRoot);
        }
        item->step++;
        break;
    }
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (item->FadeStep(0.05f)) {
            item->Finish();
            return;
        }
    }
    if (work->target == 0) {
        item->FallUnlessTimeout(-0.1f);
        if (ItemObject_GetGroundTypeAt(item->position, &ground)) {
            item->position.y += ground - work->groundY;
            work->groundY = ground;
        }
    } else {
        work->vel.y += -0.1f;
        item->MoveWithKart(work, &followingRoot);
    }
    switch (item->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(item->rotation.x, 10.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(item->rotation.x, 10.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(item->rotation.x, 10.0f);
        break;
    case ITEM_REACT_TIMEOUT:
        item->rotation.x = Vec3_ToPitch(&item->velocity);
        break;
    }
    item->EaseScale(1.0f);
    item->HideInFirstPerson(work->target);
}

static float RakugakiPenItem_Add(float a, float b) {
    return a + b;
}

/* The sub steps of the pen on the kart it hit (0 is ITEM_STEP_SETUP). */
enum RakugakiBoundSubStep {
    RAKUGAKI_MOVE_ON = 1,  /* slides onto the kart's joint 15 */
    RAKUGAKI_BEGIN = 2,    /* animation 4 */
    RAKUGAKI_SCRIBBLE = 3, /* animation 5, with hit flashes */
    RAKUGAKI_FINISH = 4    /* animation 6, then fades after 20 frames */
};

/* On the kart it hit: rides at the kart's KARTJOINT_HEAD playing its scribble
 * animations, with hit flashes, then fades; it is knocked off when the kart
 * is struck by another item. */
void Item_RakugakiPen_BoundToVictim(ItemObject *item, ItemWorkCommon *work) {
    float joint[4][4], inverse[4][4], orientation[4][4], spriteMtx[4][4];
    switch (item->step) {
    case ITEM_STEP_SETUP:
        item->sprite.castShadow = 0;
        item->NextStep();
    case ITEM_STEP_RUN: {
        Mtx_TransposeToMtx44(joint, work->target->GetJointByIdx(KARTJOINT_HEAD));
        Vec endpoint = { 0.0f, 0.0f, 0.0f };
        switch (item->subStep) {
        case ITEM_STEP_SETUP: {
            item->Stop();
            Mtx44_Inverse_GaussJordan(inverse, joint);
            Mtx44_TransformVec3(&work->anchor, inverse, item->position);
            Vec3_Copy(&work->vel, &work->anchor);
            work->t = 0.0f;
            work->step = 1.0f / (Math_FAbs(Vec3_ToYaw(&work->anchor)) / DEG_TO_RAD(10.0f));
            if (0.03f < work->step) {
                work->step = 0.03f;
            }
            item->sprite.SetAnim(PENANIM_MOVE_ON);
            item->sprite.SetSpeed(60.0f / (1.0f / work->step));
            work->timers[1] = 0;
            work->timers[2] = 10;
            item->subStep++;
        }
        case RAKUGAKI_MOVE_ON: {
            float yaw = Vec3_ToYaw(&work->anchor);
            Vec2_RotateY(&work->anchor, &work->anchor, -yaw);
            Vec rotatedPosition = work->anchor;
            Vec3_Lerp(&work->anchor, endpoint, rotatedPosition, work->t);
            Vec2_RotateY(&work->anchor, &work->anchor, Blend(yaw, 0.0f, work->t));
            work->t += work->step;
            if (1.0f < work->t) {
                Vec3_Copy(&work->anchor, &endpoint);
                Vec2_RotateY(&work->anchor, &work->anchor, 0.0f);
                item->StartSpriteAnim(PENANIM_BEGIN);
                item->subStep++;
            }
            break;
        }
        case RAKUGAKI_BEGIN:
            item->StartAnimAfter(PENANIM_SCRIBBLE);
            break;
        case RAKUGAKI_SCRIBBLE:
            if (item->sprite.state == SPRITE_ANIM_DONE) {
                item->StartSpriteAnim(PENANIM_FINISH);
                work->timers[0] = 20;
                item->subStep++;
            }
            break;
        case RAKUGAKI_FINISH:
            if (work->timers[0] == 0) {
                if (item->FadeStep(0.05f)) {
                    item->Finish();
                    return;
                }
            }
            break;
        }
        Mtx44_TransformVec3(&item->position, joint, work->anchor);
        Mtx_TransposeToMtx44(orientation, work->target->GetJointByIdx(KARTJOINT_HEAD));
        item->rotation.x = Mtx44_GetPitchOfPosZ(orientation);
        item->rotation.y =
            Angle_Wrap(RakugakiPenItem_Add(0.0f, DEG_TO_RAD(180.0f) + Mtx44_GetYawOfPosZ(orientation)));
        item->EaseScale(0.8f * work->target->GetItemSizeFactor());
        if (item->subStep == RAKUGAKI_SCRIBBLE && work->timers[1] == 0) {
            Item_SpawnHitBurstParticles(item, work, PENBURST_ONE, 0.0f);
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
            item->sprite.SetAnim(PENANIM_HELD);
            item->sprite.SetSpeed(0.0f);
            Vec root;
            Mtx44_GetTranslation_RowMajor(&root, work->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&work->anchor, &item->position, &root);
            Vec3_Set(&work->vel, 0.0f, 2.0f, 0.0f);
            item->step = ITEM_CLING_KNOCKED_OFF;
            item->subStep = ITEM_STEP_SETUP;
            return;
        }
        break;
    }
    case ITEM_CLING_KNOCKED_OFF: {
        if (item->FadeStep(0.05f)) {
            item->Finish();
            return;
        }
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        Vec fallingRoot;
        Mtx44_GetTranslation_RowMajor(&fallingRoot, work->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&item->position, &fallingRoot, &work->anchor);
        Angle_TurnBackBy(item->rotation.x, 10.0f);
        break;
    }
    }
    item->HideInFirstPerson(work->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void RakugakiPenItem_TetherToKart(ItemObject *item, ItemWorkCommon *work) {
    item->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void RakugakiPenItem_OrbitBack(ItemObject *item, ItemWorkCommon *work) {
    item->OrbitHitter(&work->anchor, &work->timers[0], 1.0f, DEG_TO_RAD(30.0f), DEG_TO_RAD(15.0f));
}

/* The steps of the pen's spin-down (0 is ITEM_STEP_SETUP). */
enum RakugakiSpinStep {
    RAKUGAKI_TURN = 1,    /* 10 frames turning toward its bounce angle */
    RAKUGAKI_TIP_OVER = 2 /* tips over, fading after 20 frames */
};

/* Pushed by a kart or against a wall: turns toward its bounce angle, tips
 * over and fades. */
static void RakugakiPenItem_SpinDownTick(ItemObject *item, ItemWorkCommon *work) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 10;
        work->turnRate = 0.0f;
        item->step++;
    case RAKUGAKI_TURN:
        if (work->timers[0] == 0) {
            work->timers[0] = 20;
            item->step++;
        }
        break;
    case RAKUGAKI_TIP_OVER:
        work->turnRate -= DEG_TO_RAD(0.15f);
        if (work->timers[0] == 0) {
            if (item->FadeStep(0.1f)) {
                item->Finish();
                return;
            }
        }
        break;
    }
    item->rotation.y = AngleStepTowards_Shortest(item->rotation.y, work->angle, DEG_TO_RAD(0.5f));
    item->rotation.x = Angle_Wrap(item->rotation.x + work->turnRate);
    if (item->rotation.x < -DEG_TO_RAD(90.0f)) {
        item->rotation.x = DEG_TO_RAD(-90.0f);
    }
    item->EaseScale(1.0f);
}

/* Dust or a hit flash where the pen is; the effects belong to the kart the
 * pen holds, and the flash follows whatever hit the pen. */
void Item_SpawnHitBurstParticles(ItemObject *item, ItemWorkCommon *work, signed char kind, float yaw) {
    DrawEffect *effect;
    int count = 1;
    Vec velocity;

    if (kind != PENBURST_ONE) {
        count = 5;
    }
    int signedKind = kind;
    for (int i = 0; i < count; i++) {
        if (signedKind != PENBURST_STILL) {
            effect = DrawEffect_SpawnDirect(Effect_InkSplat_Update);
        } else {
            effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        }
        if (effect != 0) {
            effect->variant = HITSPLASH_INK;
            Vec3_Copy(&effect->pos, &item->position);
            Vec3_Set(&velocity, 0.0f, 0.0f, Rand_RangeFloat(0.8f, 1.2f));
            switch (signedKind) {
            case PENBURST_UP:
            case PENBURST_ONE:
                Vec2_RotateX(&velocity, &velocity, Rand_Angle(-90.0f, -30.0f));
                Vec2_RotateY(&velocity, &velocity, Rand_Angle(-180.0f, 180.0f));
                break;
            case PENBURST_BACK:
                Vec2_RotateX(&velocity, &velocity, Rand_Angle(-90.0f, -30.0f));
                Vec2_RotateY(&velocity, &velocity,
                             Angle_Wrap(yaw + DEG_TO_RAD(Rand_RangeFloat(90.0f, 270.0f))));
                break;
            case PENBURST_STILL:
                Vec3_Set(&velocity, 0.0f, 0.0f, 0.0f);
                break;
            default:
                break;
            }
            Vec3_Copy(&effect->vel, &velocity);
            effect->work.driver = work->target;
            if (kind == PENBURST_STILL) {
                effect->work.item = item->hitBy;
            }
        }
    }
}
