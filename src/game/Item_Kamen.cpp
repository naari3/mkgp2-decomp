/* The mask (ITEM_KAMEN, it_w_00_mask_*.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include <dolphin/mtx.h>
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/SoundMgr_SE.h"

#include "game/MathInline.h"
#include "game/ItemFinish.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"
#include "game/ItemSmokeInline.h"
#include "game/ItemChaseInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/Lerp.h"

/* The animations of the mask's model that the item uses. */
enum KamenAnim {
    KAMENANIM_STILL = 0,
    KAMENANIM_SHOW = 9
};

/* The kamen (ITEM_KAMEN): a mask, it_w_00_mask_01..03.dat (the first one in
 * versus mode, else a random one). Held until used, then thrown (speed 5) and
 * flying for 300 frames (Item_Kamen_Homing). On a kart it slides to a spot 20
 * up and 10 ahead of it, shows its animation, then drops onto the kart and
 * bursts in smoke as the hit (Item_Kamen_StickToKart). A blocking kart, an item
 * or a wall make it drop; caught by a tornado, it whirls round it; its time up,
 * it fades on the ground. */
static void Item_Kamen_GroundFade(ItemObject *self, ItemWorkCommon *work);
static void Item_Kamen_Whirl(ItemObject *self, ItemWorkCommon *work);
static void Item_Kamen_SpinDown(ItemObject *self, ItemWorkCommon *work);
void Item_Kamen_StickToKart(ItemObject *self, ItemWorkCommon *work);
void Item_Kamen_Homing(ItemObject *self, ItemWorkCommon *work);

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(KAMENANIM_STILL);
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 3.0f, 0.0f, 1.2f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->BeginFadeIn();
            work->launch = 0;
            self->Launch(5.0f, 0.0f, work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    }
}

/* The mask's states: one of three masks (always the first in versus), held and
 * thrown at speed 5, then homing; it sticks to the kart it hits, drops when
 * blocked, hit by an item or against a wall, and whirls round a tornado that
 * catches it. */
void Item_Tick_Kamen(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    Mtx44 m;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        if (g_gameMode == GAMEMODE_VS) {
            self->variant = 0;
        } else {
            self->variant = Rand_RangeIntMax(2);
        }
        switch (self->variant) {
        case 0:
            self->sprite.Init(ITEMMODEL_IT_W_00_MASK_01);
            break;
        case 1:
            self->sprite.Init(ITEMMODEL_IT_W_00_MASK_02);
            break;
        case 2:
            self->sprite.Init(ITEMMODEL_IT_W_00_MASK_03);
            break;
        }
        self->sprite.SetMatrixSourceEnabled(1);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            TickHeld(self, work);
            break;
        case ITEM_STEP_LET_GO:
            Item_Kamen_Homing(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Kamen_StickToKart(self, work);
            break;
        case ITEM_REACT_BLOCKED:
            Item_Kamen_SpinDown(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Kamen_SpinDown(self, work);
            break;
        case ITEM_REACT_TORNADO:
            Item_Kamen_Whirl(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_Kamen_SpinDown(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_Kamen_GroundFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    Vec *camera = &g_drawEffectCamera.eye;
    float pitch = Vec3_PitchTo(&self->position, camera);
    float yaw = Vec3_HorizontalYawTo(&self->position, camera);
    self->PlaceTurned(m, pitch, yaw);
    Timers_Tick(work->timers);
}

/* Flies at its target for 300 frames, bobbing up and down, until a kart, an
 * item or a wall ends the flight; with no ground below it, it is just gone. */
void Item_Kamen_Homing(ItemObject *self, ItemWorkCommon *work) {
    Vec wallResult;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        work->groundY = self->position.y - work->groundY;
        Timers_Start(work->timers, 300);
        work->phase = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->ChaseKart(17.0f, 22.0f);
    self->EaseScale(2.0f);
    switch (self->CheckCollision()) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver);
        self->HitOffKeepTarget(&work->target);
        self->React(ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        self->SayBlocked(work->driver);
        self->HitOff();
        self->SlowAndThrowUp(0.2f, 2.0f);
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
        self->React(ITEM_REACT_BLOCKED);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        work->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FlyFreeFor(&work->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(work->timers[1]);
    if (self->hitState == ITEMHIT_HIT) {
        self->HitOff();
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            self->ApplyHitImpulse();
            self->SlowAndThrowUp(0.2f, 2.0f);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        self->React(ITEM_REACT_TORNADO);
        return;
    }
    if (self->CheckWallCollision(&wallResult) != 0) {
        self->HitOff();
        Item_BounceOffWall(0.2f, 2.0f, self, wallResult, 0, HITFX_NONE);
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
        self->React(ITEM_REACT_WALL);
        return;
    }
    self->position.y -= 1.5f * sinf(work->phase);
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY) == 0) {
        self->HitOff();
        self->Finish();
        return;
    }
    Angle_TurnBy(work->phase, 15.0f);
    self->position.y += 1.5f * sinf(work->phase);
    if (work->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

static void PlaySE(ItemObject *self) {
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
}

static void ApplyKartTransform(ItemObject *self, ItemWorkCommon *work) {
    float kartMtx[4][4];
    work->target->GetRootMatrix44(kartMtx);
    Mtx44_TransformVec3(&self->position, kartMtx, work->anchor);
}

/* The steps of the mask on the kart it hit (0 is ITEM_STEP_SETUP). */
enum KamenStep {
    KAMEN_MOVE_IN = 1, /* moves to (0, 20, 10) in kart space */
    KAMEN_SHOW = 2,    /* plays its animation for 20 frames */
    KAMEN_HIT = 3      /* pushes in for 5 frames, then hits the kart in a puff */
};

/* On the kart it hit: slides over 10 frames to (0, 20, 10) in kart space,
 * in front of the driver, plays its animation for 20 frames, then after 5
 * more hits the kart in a puff of smoke and is gone. */
void Item_Kamen_StickToKart(ItemObject *self, ItemWorkCommon *work) {
    Vec target = { 0.0f, 20.0f, 10.0f };
    float kartMtx[4][4];
    float startDist;
    float targetDist;
    float dist;
    float startYaw;
    float targetYaw;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->Stop();
        work->t = 0.0f;
        work->target->GetRootMatrix44(kartMtx, kartMtx);
        Mtx44_TransformVec3(&work->anchor, kartMtx, self->position);
        self->step++;
    case KAMEN_MOVE_IN:
        work->t += 0.1f;
        startDist = sqrtf(work->anchor.x * work->anchor.x + work->anchor.z * work->anchor.z);
        targetDist = sqrtf(target.x * target.x + target.z * target.z);
        dist = BlendTo(targetDist, startDist, work->t);
        work->anchor.x = dist * (work->anchor.x / startDist);
        work->anchor.z = dist * (work->anchor.z / startDist);
        startYaw = Vec3_ToYaw(&work->anchor);
        targetYaw = Vec3_ToYaw(&target);
        Vec2_RotateY(&work->anchor, &work->anchor, BlendTo(targetYaw, startYaw, work->t) - startYaw);
        work->anchor.y = BlendTo(target.y, work->anchor.y, work->t);
        if (1.0f < work->t) {
            work->t = 1.0f;
            Vec3_Copy(&work->anchor, &target);
            work->timers[0] = 20;
            self->sprite.SetAnim(KAMENANIM_SHOW);
            self->sprite.SetSpeed(5.0f);
            self->step++;
        }
        break;
    case KAMEN_SHOW:
        if (work->timers[0] == 0) {
            work->timers[0] = 5;
            self->sprite.SetAnim(KAMENANIM_STILL);
            self->step++;
        }
        break;
    case KAMEN_HIT:
        work->anchor.z -= 2.0f;
        work->anchor.y -= 1.0f;
        if (work->timers[0] == 0) {
            self->DispatchHit(0, &self->position, work->target);
            Item_SmokeBurst(6, self, -180.0f, 180.0f, SMOKE_NORMAL, SMOKE_SIRATAMA, work, 1.0f, 1.0f, 1.0f);
            PlaySE(self);
            self->Finish();
            return;
        }
        break;
    }
    self->HideInFirstPerson(work->target);
    ApplyKartTransform(self, work);
    self->EaseScale(1.5f);
}

/* Blocked, hit by an item or against a wall: falls, tilted 45 degrees, and
 * fades after 10 frames. */
static void Item_Kamen_SpinDown(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->rotation.z = DEG_TO_RAD(45.0f);
        work->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        self->velocity.y += -0.1f;
        self->EaseScale(2.0f);
        if (work->timers[0] == 0) {
            self->FadeOut(0.1f);
        }
        break;
    }
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void Item_Kamen_Whirl(ItemObject *self, ItemWorkCommon *work) {
    self->WhirlReaction(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: drops to the ground and fades. */
static void Item_Kamen_GroundFade(ItemObject *self, ItemWorkCommon *work) {
    self->DropAndFade(&work->groundY, 2.0f, 7.0f);
}
