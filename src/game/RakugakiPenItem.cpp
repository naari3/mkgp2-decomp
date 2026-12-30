/* 0x800FD784..0x800FEE8C: the scribble pen item (ITEM_RAKUGAKI_PEN,
 * it_j_00_rakugaki_pen.dat). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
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
#include "game/RandAngleInline.h"
#include "game/Lerp.h"
#include "game/KeepWithin.h"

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

void Item_SpawnHitBurstParticles(ItemObject *self, ItemWorkCommon *work, signed char kind, float yaw);
static void RakugakiPenItem_SpinDownTick(ItemObject *self, ItemWorkCommon *work);
static void RakugakiPenItem_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void RakugakiPenItem_TetherToKart(ItemObject *self, ItemWorkCommon *work);

/* The scribble pen: held and thrown, then by its reaction it scribbles on
 * the kart it hit, falls away, is absorbed, or spins down off a kart or a
 * wall. */
void Item_Tick_RakugakiPen(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_J_00_RAKUGAKI_PEN);
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
    case ITEM_STATE_ACTIVE:
        Item_RakugakiPen_FlightAndLockOn(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_RakugakiPen_BoundToVictim(self, work);
            break;
        case ITEM_REACT_BLOCKED:
            Item_RakugakiPen_FallRecovery(self, work);
            break;
        case ITEM_REACT_TETHER:
            RakugakiPenItem_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_RakugakiPen_FallRecovery(self, work);
            break;
        case ITEM_REACT_PUSHED:
            RakugakiPenItem_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            RakugakiPenItem_SpinDownTick(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_RakugakiPen_FallRecovery(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_RakugakiPen_FallRecovery(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }

    self->Move();
    Vec pos, rot;
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

static inline void Freeze(ItemObject *self) {
    self->sprite.SetAnim(PENANIM_HELD);
    self->sprite.SetSpeed(0.0f);
}

/* The flight ends: the pen stands still at `at`, its own middle. */
static inline void StopAt(ItemObject *self, const Vec &at) {
    Vec3_Copy(&self->position, &at);
    Freeze(self);
}

/* A blot of ink on the wall that was hit. */
static inline void SpillInk(ItemObject *self, ItemWorkCommon *work) {
    DrawEffect *effect = DrawEffect_SpawnDirect(Effect_RakugakiInk_Update);
    if (effect != 0) {
        Vec3_Copy(&effect->pos, &self->position);
        Vec3_Set(&effect->rot, 0.0f, DEG_TO_RAD(180.0f) + work->angle, 0.0f);
    }
}

/* In the hand until thrown (ITEM_LAUNCH_RELEASE) or taken away
 * (ITEM_LAUNCH_DISCARD), then flies at its target for 300 frames, with dust
 * and SE_PIE_HIT when it is blocked or hit by an item. */
void Item_RakugakiPen_FlightAndLockOn(ItemObject *self, ItemWorkCommon *work) {
    Vec joint, wallNormal, wallPoint, correction, hitPos, approachPos, approachVelocity, burstPos;
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            self->sprite.SetAnim(PENANIM_HELD);
            self->sprite.SetSpeed(2.0f);
            self->BeginFadeIn();
            self->scale = 0.6f;
            self->subStep++;
        case ITEM_STEP_RUN: {
            Vec renderPos = { 13.0f, 0.2f, 0.0f };
            Vec renderRot = { 0.0f, DEG_TO_RAD(90.0f), 0.0f };
            self->HoldInHandEuler(renderPos, renderRot, ITEMHOLD_FADE_IN, 1.0f);
            self->HideInFirstPerson(work->driver);
            switch (work->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
                return;
            case ITEM_LAUNCH_DISCARD:
                self->Discard(&work->launch);
                return;
            }
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP: {
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            self->sprite.SetAnim(PENANIM_WIND_UP);
            self->sprite.SetSpeed(2.0f);
            Timers_Start(work->timers, 300);
            self->subStep++;
        }
        case ITEM_CHASE_WIND_UP:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                self->sprite.SetAnim(PENANIM_FLY);
                self->sprite.SetSpeed(2.0f);
                self->subStep++;
            }
            break;
        case ITEM_CHASE_RUN:
            self->RunOn();
            break;
        }
        JointByName_GetWorldPosition(&joint, &self->sprite, "item_center_joint");
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->rotation.x = Vec3_ToPitch(&self->velocity);
        self->EaseScale(1.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            self->HitKart(work);
            return;
        case ITEMCOLL_BLOCKED:
            self->SayBlockedHitOff(work);
            self->PopUp(0.1f);
            StopAt(self, joint);
            SoundMgr_PlaySE_Positional(SE_PIE_HIT, self->position);
            self->React(ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->counter = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&work->driver, &work->target);
            StopAt(self, joint);
            self->React(ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            StopAt(self, joint);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                Item_SpawnHitBurstParticles(self, work, PENBURST_UP, 0.0f);
                SoundMgr_PlaySE_Positional(SE_PIE_HIT, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_SpawnHitBurstParticles(self, work, PENBURST_STILL, 0.0f);
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&wallNormal, &wallPoint)) {
            self->HitOff();
            Vec3_Subtract_DestFirst(&correction, &wallPoint, &self->position);
            Vec3_Scale((1.0f / Vec3_HorizontalMagnitude(&self->velocity)) *
                           (Vec3_HorizontalMagnitude(&correction) - 0.3f),
                       &correction, &self->velocity);
            Vec3_Add_DestFirst(&self->position, &joint, &correction);
            self->Stop();
            Freeze(self);
            work->angle = Vec3_ToYaw(&wallNormal);
            Item_SpawnHitBurstParticles(self, work, PENBURST_BACK, work->angle);
            SpillInk(self, work);
            self->React(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->groundY) && self->subStep == ITEM_CHASE_RUN) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Blocked, hit by an item, off the course or out of time: falls (tumbling
 * by the reaction) and fades. */
void Item_RakugakiPen_FallRecovery(ItemObject *self, ItemWorkCommon *work) {
    Vec initialRoot;
    switch (self->step) {
    case ITEM_STEP_SETUP: {
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->BeginFallFade(&work->timers[0]);
        if (work->target != 0) {
            self->HoldToKart(work, &initialRoot);
        }
        self->step++;
        break;
    }
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    if (work->target == 0) {
        float ground;
        self->FallUnlessTimeout(-0.1f);
        if (ItemObject_GetGroundTypeAt(self->position, &ground)) {
            self->RideGround(ground, work->groundY);
        }
    } else {
        Vec followingRoot;
        work->vel.y += -0.1f;
        self->MoveWithKart(work, &followingRoot);
    }
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_TIMEOUT:
        self->rotation.x = Vec3_ToPitch(&self->velocity);
        break;
    }
    self->EaseScale(1.0f);
    self->HideInFirstPerson(work->target);
}

static float RakugakiPenItem_Add(float a, float b) {
    return a + b;
}

/* The sub steps of the pen on the kart it hit (0 is ITEM_STEP_SETUP). */
enum RakugakiBoundSubStep {
    RAKUGAKI_MOVE_ON = 1,  /* slides onto the kart's head */
    RAKUGAKI_BEGIN = 2,    /* animation 4 */
    RAKUGAKI_SCRIBBLE = 3, /* animation 5, with hit flashes */
    RAKUGAKI_FINISH = 4    /* animation 6, then fades after 20 frames */
};

/* On the kart it hit: rides at the kart's KARTJOINT_HEAD playing its scribble
 * animations, with hit flashes, then fades; it is knocked off when the kart
 * is struck by another item. */
void Item_RakugakiPen_BoundToVictim(ItemObject *self, ItemWorkCommon *work) {
    float joint[4][4], inverse[4][4], orientation[4][4], spriteMtx[4][4];
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->sprite.castShadow = 0;
        self->NextStep();
    case ITEM_STEP_RUN: {
        work->target->GetJointMatrix44(KARTJOINT_HEAD, joint);
        Vec endpoint = { 0.0f, 0.0f, 0.0f };
        switch (self->subStep) {
        case ITEM_STEP_SETUP: {
            self->Stop();
            Mtx44_Inverse_GaussJordan(inverse, joint);
            Mtx44_TransformVec3(&work->anchor, inverse, self->position);
            Vec3_Copy(&work->vel, &work->anchor);
            work->t = 0.0f;
            work->step = 1.0f / (Math_FAbs(Vec3_ToYaw(&work->anchor)) / DEG_TO_RAD(10.0f));
            KeepAtMost(work->step, 0.03f);
            self->sprite.SetAnim(PENANIM_MOVE_ON);
            self->sprite.SetSpeed(60.0f / (1.0f / work->step));
            work->timers[1] = 0;
            work->timers[2] = 10;
            self->subStep++;
        }
        case RAKUGAKI_MOVE_ON: {
            float yaw = Vec3_ToYaw(&work->anchor);
            Vec2_RotateY(&work->anchor, &work->anchor, -yaw);
            Vec3_Lerp(&work->anchor, endpoint, work->anchor, work->t);
            Vec2_RotateY(&work->anchor, &work->anchor, Blend(yaw, 0.0f, work->t));
            work->t += work->step;
            if (1.0f < work->t) {
                Vec3_Copy(&work->anchor, &endpoint);
                Vec2_RotateY(&work->anchor, &work->anchor, 0.0f);
                self->StartSpriteAnim(PENANIM_BEGIN);
                self->subStep++;
            }
            break;
        }
        case RAKUGAKI_BEGIN:
            self->StartAnimAfter(PENANIM_SCRIBBLE);
            break;
        case RAKUGAKI_SCRIBBLE:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                self->StartSpriteAnim(PENANIM_FINISH);
                work->timers[0] = 20;
                self->subStep++;
            }
            break;
        case RAKUGAKI_FINISH:
            if (work->timers[0] == 0) {
                if (self->FadeStep(0.05f)) {
                    self->Finish();
                    return;
                }
            }
            break;
        }
        Mtx44_TransformVec3(&self->position, joint, work->anchor);
        work->target->GetJointMatrix44(KARTJOINT_HEAD, orientation);
        self->rotation.x = Mtx44_GetPitchOfPosZ(orientation);
        self->rotation.y =
            Angle_Wrap(RakugakiPenItem_Add(0.0f, DEG_TO_RAD(180.0f) + Mtx44_GetYawOfPosZ(orientation)));
        self->EaseScale(0.8f * work->target->GetItemSizeFactor());
        if (self->subStep == RAKUGAKI_SCRIBBLE && work->timers[1] == 0) {
            Item_SpawnHitBurstParticles(self, work, PENBURST_ONE, 0.0f);
            work->timers[1] = 10;
        }
        if (work->timers[2] == 0 && (work->target->itemBus->mask & ITEMFX_ITEM_STRUCK)) {
            if (work->target != 0) {
                work->target->GetRootPosition(&work->anchor);
            }
            JointByName_GetMatrix4x4Transposed(spriteMtx, &self->sprite, "item_center_joint");
            Mtx44_GetTranslation_ColMajor(&self->position, spriteMtx);
            self->rotation.x = Mtx44_GetPitchOfPosZ(spriteMtx);
            self->rotation.y = Mtx44_GetYawOfPosZ(spriteMtx);
            self->rotation.z = 0.0f;
            self->sprite.SetAnim(PENANIM_HELD);
            self->sprite.SetSpeed(0.0f);
            Vec root;
            work->target->GetRootPosition(&root);
            Vec3_Subtract_DestFirst(&work->anchor, &self->position, &root);
            Vec3_Set(&work->vel, 0.0f, 2.0f, 0.0f);
            self->step = ITEM_CLING_KNOCKED_OFF;
            self->subStep = ITEM_STEP_SETUP;
            return;
        }
        break;
    }
    case ITEM_CLING_KNOCKED_OFF: {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        Vec fallingRoot;
        work->target->GetRootPosition(&fallingRoot);
        Vec3_Add_DestFirst(&self->position, &fallingRoot, &work->anchor);
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    }
    }
    self->HideInFirstPerson(work->target);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void RakugakiPenItem_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void RakugakiPenItem_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 1.0f, DEG_TO_RAD(30.0f), DEG_TO_RAD(15.0f));
}

/* The steps of the pen's spin-down (0 is ITEM_STEP_SETUP). */
enum RakugakiSpinStep {
    RAKUGAKI_TURN = 1,    /* 10 frames turning toward its bounce angle */
    RAKUGAKI_TIP_OVER = 2 /* tips over, fading after 20 frames */
};

/* Pushed by a kart or against a wall: turns toward its bounce angle, tips
 * over and fades. */
static void RakugakiPenItem_SpinDownTick(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 10;
        work->turnRate = 0.0f;
        self->step++;
    case RAKUGAKI_TURN:
        if (work->timers[0] == 0) {
            work->timers[0] = 20;
            self->step++;
        }
        break;
    case RAKUGAKI_TIP_OVER:
        work->turnRate -= DEG_TO_RAD(0.15f);
        if (work->timers[0] == 0) {
            if (self->FadeStep(0.1f)) {
                self->Finish();
                return;
            }
        }
        break;
    }
    self->rotation.y = AngleStepTowards_Shortest(self->rotation.y, work->angle, DEG_TO_RAD(0.5f));
    Angle_Turn(self->rotation.x, work->turnRate);
    if (self->rotation.x < -DEG_TO_RAD(90.0f)) {
        self->rotation.x = DEG_TO_RAD(-90.0f);
    }
    self->EaseScale(1.0f);
}

/* Dust or a hit flash where the pen is; the effects belong to the kart the
 * pen holds, and the flash follows whatever hit the pen. */
void Item_SpawnHitBurstParticles(ItemObject *self, ItemWorkCommon *work, signed char kind, float yaw) {
    int count = 1;

    if (kind != PENBURST_ONE) {
        count = 5;
    }
    int signedKind = kind;
    for (int i = 0; i < count; i++) {
        DrawEffect *effect;
        if (signedKind != PENBURST_STILL) {
            effect = DrawEffect_SpawnDirect(Effect_InkSplat_Update);
        } else {
            effect = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        }
        if (effect != 0) {
            Vec velocity;
            effect->variant = HITSPLASH_INK;
            Vec3_Copy(&effect->pos, &self->position);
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
                effect->work.item = self->hitBy;
            }
        }
    }
}
