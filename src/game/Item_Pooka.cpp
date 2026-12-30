/* The Pooka item (ITEM_POOKA, it_s_01_pooka.dat). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/MathLib.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectFollowFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/ItemHitVoice.h"

/* The animations of the Pooka's model. */
enum PookaAnim {
    POOKAANIM_HELD = 0,
    POOKAANIM_OPEN = 1,
    POOKAANIM_ROLL = 2
};

/* The pooka (ITEM_POOKA, it_s_01_pooka.dat). Held until used, then thrown
 * (speed 5); once its opening animation is done it rolls along for 300 frames,
 * swelling up to five times its size (size), slower at 50 cc
 * (Item_Pooka_HeldThrown). On a kart it rides along it and, when the rebound
 * ends, delivers the hit if it struck directly and bursts
 * (Effect_PookaBalloon_Update); an item or a wall burst it too. Caught by a
 * tornado, it whirls round it; a fall or its time running out make it fall and
 * fade. */

/* Defined below. */
static void Item_Pooka_Whirl(ItemObject *self, ItemWorkCommon *work);
static void Item_Pooka_TetherToKart(ItemObject *self, ItemWorkCommon *work);
static void Item_Pooka_TickFallFade(ItemObject *self, ItemWorkCommon *work);
void Item_Pooka_HeldThrown(ItemObject *self, ItemWorkCommon *work);
static void Item_Pooka_Burst(ItemObject *self, ItemWorkCommon *work);
static void Item_Pooka_Rebound(ItemObject *self, ItemWorkCommon *work);
static void Item_Pooka_HitByItem(ItemObject *self, ItemWorkCommon *work);
static void Item_Pooka_HitWall(ItemObject *self, ItemWorkCommon *work);

/* The pooka's states and reactions (see above). */
void Item_Tick_Pooka(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    Vec timeoutGroundProbe;
    Vec timeoutStartProbe;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_S_01_POOKA);
        self->hitPriority = ITEMPRI_LIGHT;
        self->hitState = ITEMHIT_OFF;
        work->size = 1.0f;
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_Pooka_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Pooka_Rebound(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_Pooka_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Pooka_HitByItem(self, work);
            break;
        case ITEM_REACT_TORNADO:
            Item_Pooka_Whirl(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_Pooka_HitWall(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_Pooka_TickFallFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_Pooka_TickFallFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    /* The feet and the tail keep their size while the body swells. */
    float unswollen = 1.0f / work->size;
    self->sprite.SetJointScaleByName("item_left_reg_chn2_joint", unswollen, unswollen, unswollen);
    self->sprite.SetJointScaleByName("item_light_reg_chn3_joint", unswollen, unswollen, unswollen);
    self->sprite.SetJointScaleByName("item_tail_chn1_joint", unswollen, unswollen, unswollen);
    Timers_Tick(work->timers);
}

static void Item_Pooka_HitWall(ItemObject *self, ItemWorkCommon *work) {
    Item_Pooka_Burst(self, work);
}

static void Item_Pooka_HitByItem(ItemObject *self, ItemWorkCommon *work) {
    Item_Pooka_Burst(self, work);
}

static void Item_GrowScale(ItemObject *self, ItemWorkCommon *work, float *k) {
    Float_StepUp(&work->size, 0.3f, 5.0f);
    *k = 0.9f * *k + 0.1f;
    self->scale = *k * work->size;
}

static void Item_CheckOpenAnim(ItemObject *self) {
    if (self->sprite.state == SPRITE_ANIM_DONE) {
        self->StartSpriteAnim(POOKAANIM_ROLL);
    }
}

/* After a kart hit: rides along that kart, still swelling, then hits it
 * (on a direct hit) and bursts. */
static void Item_Pooka_Rebound(ItemObject *self, ItemWorkCommon *work) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
        work->growRatio = self->scale / work->size;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        self->HitIfDirect(work);
        Item_Pooka_Burst(self, work);
        return;
    }
    Item_CheckOpenAnim(self);
    Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
    Item_StayBesideKart(self, work->target, work->vel, t);
    Item_GrowScale(self, work, &work->growRatio);
}

/* Leaves the burst balloon effect in the item's place and ends the item. */
static void Item_Pooka_Burst(ItemObject *self, ItemWorkCommon *work) {
    DrawEffect *balloon = DrawEffect_SpawnDirect(Effect_PookaBalloon_Update);
    if (balloon != 0) {
        JointByName_GetWorldPosition(&balloon->pos, &self->sprite, "item_center_joint");
        balloon->scale = self->scale;
        balloon->work.driver = work->target;
    }
    SoundMgr_PlaySE_Positional(SE_ITEM_SHATTER, self->position);
    self->Finish();
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(POOKAANIM_HELD);
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 2.0f, DEG_TO_RAD(165.0f), 1.2f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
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

/* In the hand until thrown (ITEM_LAUNCH_RELEASE) or taken away
 * (ITEM_LAUNCH_DISCARD), then rolls straight on for 300 frames, swelling,
 * and turns into the reaction its collision gives. */
void Item_Pooka_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            self->sprite.SetAnim(POOKAANIM_OPEN);
            self->sprite.SetSpeed(2.0f);
            ItemObject_GetGroundTypeAt(self->position, &work->floorY);
            work->floorY = self->position.y - work->floorY;
            work->scaleRatio = self->scale / work->size;
            Timers_Start(work->timers, 300);
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            self->StartAnimAfter(POOKAANIM_ROLL);
            break;
        case ITEM_CHASE_RUN:
            self->AccelForClass(12.0f, 17.0f);
            RaceVoice_OnItemMove(&self->position);
            Float_StepUp(&work->size, 0.3f, 5.0f);
            break;
        }
        work->scaleRatio = 0.9f * work->scaleRatio + 0.1f;
        self->scale = work->scaleRatio * work->size;
        int hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                self->SayHeld(work->driver);
            }
            self->EndHit(&work->target, &work->directHit, hit);
            self->ReactToKart(hit);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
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
            self->ReactToHitStopping();
            return;
        }
        if (self->CheckWallCollision()) {
            self->StopAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(2.0f * self->scale + 7.0f, 1.0f, self, &work->flown) &&
            self->subStep == ITEM_CHASE_RUN) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_Pooka_TickFallFade(ItemObject *self, ItemWorkCommon *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->floorY);
        self->BeginFallFade(&work->timers[0]);
        work->scaleRatio = self->scale / work->size;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->FallUnlessTimeout(-0.1f);
    /* Never set here: only a kart hit sets it (docs/notes/original_bugs.md). */
    if (work->directHit != 0) {
        float groundY;
        if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
            self->RideGround(groundY, work->floorY);
        }
    }
    Item_GrowScale(self, work, &work->scaleRatio);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_Pooka_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        work->pull = 0.0f;
        work->scaleRatio = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->scaleRatio, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f), self,
                                    &work->pull)) {
        self->Finish();
        return;
    }
    Item_CheckOpenAnim(self);
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void Item_Pooka_Whirl(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->BeginWhirlFor(&work->anchor, &work->timers[0], 30);
        work->growRatio = self->scale / work->size;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (self->WhirlInTornado(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f))) {
        self->Finish();
        return;
    }
    Item_GrowScale(self, work, &work->growRatio);
    Item_CheckOpenAnim(self);
}
