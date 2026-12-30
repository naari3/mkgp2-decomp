/* The nuisance frame (ITEM_OJAMA_FRAME, it_w_01_ojama.dat): held in the hand,
 * thrown, then homes on a kart and circles it. It carries a board
 * (Effect_OjamaFrameBoard_Update) that shows the thrower's name sprites; the
 * item always faces the camera and copies its matrix and alpha to the board. */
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
static void Item_OjamaFrame_GroundFade(ItemObject *self, ItemWorkCommon *sub);
static void Item_OjamaFrame_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub);
void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub);
void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *sub);

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(sub->driver, 0.0f, 0.0f, 1.5f);
        switch (sub->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->BeginFadeIn();
            sub->launch = 0;
            self->Launch(5.0f, 0.0f, sub->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&sub->launch);
            break;
        default:
            sub->driver->GetJointTranslation(KARTJOINT_HAND, &sub->anchor);
            break;
        }
        break;
    }
}

/* The picture in the frame moves and fades with it. */
static inline void PlaceBoard(ItemObject *self, ItemWorkCommon *sub) {
    if (sub->fx != 0) {
        Vec3_Copy(&sub->fx->pos, &self->position);
        Mtx_Copy(sub->fx->slot.mtx, self->sprite.matrix);
        if (self->sprite.animated != 0) {
            sub->fx->slot.alpha = self->sprite.alpha;
        } else {
            sub->fx->slot.alpha = 0.0f;
        }
    }
}

/* The frame's states: in the hand until thrown (speed 5) or dropped, then
 * homing; on a kart it circles it, else it spins down or sinks and fades. */
void Item_Tick_OjamaFrame(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;
    Mtx44 m;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_01_OJAMA);
        sub->fx = DrawEffect_SpawnDirect(Effect_OjamaFrameBoard_Update);
        if (sub->fx != 0) {
            sub->fx->work.driver = sub->driver;
        }
        self->sprite.SetMatrixSourceEnabled(1);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            TickHeld(self, sub);
            break;
        case ITEM_STEP_LET_GO:
            Item_OjamaFrame_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_OjamaFrame_OrbitKart(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_OjamaFrame_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_OjamaFrame_GroundFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (sub->fx != 0) {
            sub->fx->finished = 1;
        }
        self->Dispose();
        return;
    }
    self->Move();
    Vec *cam = &g_drawEffectCamera.eye;
    float pitch = Vec3_PitchTo(&self->position, cam);
    float yaw = Vec3_HorizontalYawTo(&self->position, cam);
    self->PlaceTurned(m, pitch, yaw);
    PlaceBoard(self, sub);
    Timers_Tick(sub->timers);
}

/* Flies at its target, bouncing off walls, and turns into the reaction its
 * collision gives (SE_ITEM_HIT on a hit). */
void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallResult;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->HitOnWithShadow();
        ItemObject_GetGroundTypeAt(self->position, &sub->groundY);
        sub->groundY = self->position.y - sub->groundY;
        Timers_Start(sub->timers, 300);
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    self->ChaseKart(17.0f, 22.0f);
    self->EaseScale(2.0f);
    switch (self->CheckCollision()) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ITEM_OJAMA_FRAME);
        self->HitOffKeepTarget(&sub->target);
        self->DispatchHit(0, &self->position, sub->target);
        if (sub->target->effectsEnabled != 0) {
            ItemObject *screen = ItemObject_AllocFromPool(Item_OjamaScreen_Update);
            Item_OjamaScreen_BindKarts(screen, sub->driver, sub->target);
        }
        if (sub->target->effectsEnabled == 0) {
            self->React(ITEM_REACT_HIT_KART);
            return;
        }
        self->Finish();
        return;
    case ITEMCOLL_BLOCKED:
        self->SayBlocked(sub->driver);
        self->HitOff();
        self->SlowAndThrowUp(0.2f, 2.0f);
        self->React(ITEM_REACT_BLOCKED);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(sub->driver);
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->FaceVelocity();
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(sub->timers[1]);
    if (self->hitState == ITEMHIT_HIT) {
        self->HitOff();
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            self->ApplyHitImpulse();
            self->SlowAndThrowUp(0.2f, 2.0f);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        self->React(ITEM_REACT_PUSHED);
        return;
    }
    if (self->CheckWallCollision(&wallResult) != 0) {
        self->HitOff();
        Item_BounceOffWall(0.2f, 2.0f, self, wallResult, 0, HITFX_NONE);
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
        self->React(ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->groundY) == 0) {
        self->HitOff();
        self->Finish();
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    self->HitOffAndReact(ITEM_REACT_TIMEOUT);
}

/* On the kart it hit: circles it for up to 600 frames, until
 * ITEMFX_OJAMA_FRAME ends or the kart is struck by another item. */
void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub) {
    float m[4][4];
    Vec around;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->Stop();
        sub->angle = 0.0f;
        sub->timers[0] = 600;
        sub->timers[1] = 3;
        sub->timers[2] = 60;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    default:
        break;
    }
    if (sub->timers[1] == 0) {
        if (sub->target->itemBus->HasFlag(ITEMFX_ITEM_STRUCK)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[2] == 0) {
        if (!sub->target->itemBus->HasFlag(ITEMFX_OJAMA_FRAME)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
    }
    Angle_TurnBy(sub->angle, 5.0f);
    around.x = 10.0f * cosf(sub->angle);
    float t = sinf(2.0f * sub->angle);
    around.y = 5.0f * t + 5.0f;
    around.z = 10.0f * sinf(sub->angle);
    sub->target->GetRootMatrix44(m);
    Mtx44_TransformVec3(&self->position, m, around);
    self->EaseScale(2.0f);
}

/* Blocked, hit by an item or pushed: spins and fades after 10 frames. */
static void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->rotation.z = DEG_TO_RAD(45.0f);
        sub->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        self->velocity.y += -0.1f;
        self->EaseScale(2.0f);
        if (sub->timers[0] == 0) {
            self->FadeOut(0.1f);
        }
        break;
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_OjamaFrame_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    self->OrbitHitter(&sub->anchor, &sub->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: settles on the ground and fades. */
static void Item_OjamaFrame_GroundFade(ItemObject *self, ItemWorkCommon *sub) {
    self->DropAndFade(&sub->groundY, 2.0f, 7.0f);
}
