/* The nuisance frame (ITEM_OJAMA_FRAME, it_w_01_ojama.dat): held in the hand,
 * thrown, then homes on a kart; it covers the driver's screen with its pictures
 * or circles the kart. It carries a board (Effect_OjamaFrameBoard_Update) that
 * shows the thrower's pictures; the item always faces the camera and copies its
 * matrix and alpha to the board. */
#include "game/DrawEffectCallbacks.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include <dolphin/mtx.h>
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/types/math_fns.h"

#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemHitInline.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"
#include "game/ItemChaseInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* Defined below. */
static void Item_OjamaFrame_GroundFade(ItemObject *self, ItemWorkCommon *work);
static void Item_OjamaFrame_Whirl(ItemObject *self, ItemWorkCommon *work);
static void Item_OjamaFrame_SpinDown(ItemObject *self, ItemWorkCommon *work);
void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *work);
void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *work);

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.0f, 0.0f, 1.5f);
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

/* The picture in the frame moves and fades with it. */
static inline void PlaceBoard(ItemObject *self, ItemWorkCommon *work) {
    if (work->fx != 0) {
        Vec3_Copy(&work->fx->pos, &self->position);
        Mtx_Copy(work->fx->slot.mtx, self->sprite.matrix);
        if (self->sprite.animated != 0) {
            work->fx->slot.alpha = self->sprite.alpha;
        } else {
            work->fx->slot.alpha = 0.0f;
        }
    }
}

/* The frame's states: in the hand until thrown (speed 5) or dropped, then
 * homing; on a kart it circles it, else it falls tilted or sinks and fades. */
void Item_Tick_OjamaFrame(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    Mtx44 m;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_01_OJAMA);
        work->fx = DrawEffect_SpawnDirect(Effect_OjamaFrameBoard_Update);
        if (work->fx != 0) {
            work->fx->work.driver = work->driver;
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
            Item_OjamaFrame_Homing(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_OjamaFrame_OrbitKart(self, work);
            break;
        case ITEM_REACT_BLOCKED:
            Item_OjamaFrame_SpinDown(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_OjamaFrame_SpinDown(self, work);
            break;
        case ITEM_REACT_TORNADO:
            Item_OjamaFrame_Whirl(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_OjamaFrame_SpinDown(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_OjamaFrame_GroundFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (work->fx != 0) {
            work->fx->finished = 1;
        }
        self->Dispose();
        return;
    }
    self->Move();
    Vec *camera = &g_drawEffectCamera.eye;
    float pitch = Vec3_PitchTo(&self->position, camera);
    float yaw = Vec3_HorizontalYawTo(&self->position, camera);
    self->PlaceTurned(m, pitch, yaw);
    PlaceBoard(self, work);
    Timers_Tick(work->timers);
}

/* Flies at its target. A hit kart that draws effects gets the thrower's
 * pictures over its screen (Item_OjamaScreen_Update) and the frame is gone; any
 * other is circled by the frame (Item_OjamaFrame_OrbitKart). A block, an item,
 * a wall (it bounces off once, SE_ITEM_HIT) or its time end the flight too. */
void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *work) {
    Vec wallResult;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        work->groundY = self->position.y - work->groundY;
        Timers_Start(work->timers, 300);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->ChaseKart(17.0f, 22.0f);
    self->EaseScale(2.0f);
    switch (self->CheckCollision()) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(self), ITEM_OJAMA_FRAME);
        self->HitOffKeepTarget(&work->target);
        self->DispatchHit(0, &self->position, work->target);
        if (work->target->effectsEnabled != 0) {
            ItemObject *screen = ItemObject_AllocFromPool(Item_OjamaScreen_Update);
            Item_OjamaScreen_BindKarts(screen, work->driver, work->target);
        }
        if (work->target->effectsEnabled == 0) {
            self->React(ITEM_REACT_HIT_KART);
            return;
        }
        self->Finish();
        return;
    case ITEMCOLL_BLOCKED:
        self->SayBlocked(work->driver);
        self->HitOff();
        self->SlowAndThrowUp(0.2f, 2.0f);
        self->React(ITEM_REACT_BLOCKED);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        work->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FaceVelocity();
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
        ItemTracker_SetTrackPhase(self, 0);
        work->timers[1] = 5;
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
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY) == 0) {
        self->HitOff();
        self->Finish();
        return;
    }
    if (work->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

/* On the kart it hit: circles it for up to 600 frames, until
 * ITEMFX_OJAMA_FRAME ends or the kart is struck by another item. */
void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *work) {
    float m[4][4];
    Vec around;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->Stop();
        work->angle = 0.0f;
        work->timers[0] = 600;
        work->timers[1] = 3;
        work->timers[2] = 60;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    default:
        break;
    }
    if (work->timers[1] == 0 && work->target->itemBus->HasFlag(ITEMFX_ITEM_STRUCK)) {
        work->timers[0] = 0;
    }
    if (work->timers[2] == 0 && !work->target->itemBus->HasFlag(ITEMFX_OJAMA_FRAME)) {
        work->timers[0] = 0;
    }
    if (work->timers[0] == 0) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
    }
    Angle_TurnBy(work->angle, 5.0f);
    around.x = 10.0f * cosf(work->angle);
    float t = sinf(2.0f * work->angle);
    around.y = 5.0f * t + 5.0f;
    around.z = 10.0f * sinf(work->angle);
    work->target->GetRootMatrix44(m);
    Mtx44_TransformVec3(&self->position, m, around);
    self->EaseScale(2.0f);
}

/* Blocked, hit by an item or against a wall: falls, tilted 45 degrees, and
 * fades after 10 frames. */
static void Item_OjamaFrame_SpinDown(ItemObject *self, ItemWorkCommon *work) {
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
static void Item_OjamaFrame_Whirl(ItemObject *self, ItemWorkCommon *work) {
    self->WhirlReaction(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: settles on the ground and fades. */
static void Item_OjamaFrame_GroundFade(ItemObject *self, ItemWorkCommon *work) {
    self->DropAndFade(&work->groundY, 2.0f, 7.0f);
}
