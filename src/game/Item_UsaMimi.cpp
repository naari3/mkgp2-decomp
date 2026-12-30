/* The rabbit ears (ITEM_USA_MIMI, it_w_02_rabbit_jump.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemChaseInline.h"
#include "game/DrawEffectScatter.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* The animations of the rabbit ears' model that the item uses. */
enum UsaMimiAnim {
    USAMIMIANIM_HELD = 0,
    USAMIMIANIM_HOP = 1
};

/* The usa mimi (ITEM_USA_MIMI, it_w_02_rabbit_jump.dat), the rabbit ears. Held
 * in the hand until used, then thrown (speed 10) and flying for 300 frames,
 * steering by ItemObject::HomingScanAndSteer (Item_UsaMimi_Homing). On a kart
 * it rides along it; when the rebound ends it gives the hit and puts the rabbit
 * ears on the driver's head (Item_UsaMimiEars_Update) if it struck directly,
 * puffs smoke at the head and fades (Item_UsaMimi_HitRebound). A blocking kart,
 * an item, a wall or its time running out make it drop and fade; caught by a
 * tornado, it whirls round it. */
static void Item_UsaMimi_Whirl(ItemObject *self, ItemWorkCommon *work);
void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *work);
void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *work);
void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *work);

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(USAMIMIANIM_HELD);
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 3.0f, DEG_TO_RAD(160.0f), 1.5f);
        self->ThrowOrDiscard(&work->launch, 10.0f, 0.0f);
        break;
    }
}

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_UsaMimi_HitRebound(self, work);
        break;
    case ITEM_REACT_BLOCKED:
        Item_UsaMimi_DropAndFade(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_UsaMimi_DropAndFade(self, work);
        break;
    case ITEM_REACT_TORNADO:
        Item_UsaMimi_Whirl(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_UsaMimi_DropAndFade(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_UsaMimi_DropAndFade(self, work);
        break;
    }
}

/* The rabbit ears' states: held, then thrown (speed 10) and homing; by the
 * reaction its flight ends in. */
void Item_Tick_UsaMimi(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_02_RABBIT_JUMP);
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            TickHeld(self, work);
            break;
        case ITEM_STEP_LET_GO:
            Item_UsaMimi_Homing(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* Hops at its target until a kart, an item, a wall (it bounces off once,
 * SE_ITEM_HIT) or its time ends the flight; with no ground below it, it is just
 * gone. */
void Item_UsaMimi_Homing(ItemObject *self, ItemWorkCommon *work) {
    Vec wallResult;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(USAMIMIANIM_HOP);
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
    int collision = self->CheckCollision();
    switch (collision) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver);
        self->EndHit(&work->target, &work->directHit, collision);
        self->React(ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        self->SayBlocked(work->driver);
        self->HitOff();
        self->SlowAndThrowUp(0.6f, 2.0f);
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
            self->KnockUp(0.1f);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        self->React(ITEM_REACT_TORNADO);
        return;
    }
    if (self->CheckWallCollision(&wallResult) != 0) {
        self->HitOff();
        Item_BounceOffWall(0.1f, 2.0f, self, wallResult, SE_ITEM_HIT, HITFX_MEDIUM);
        self->FaceVelocity();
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
    self->HitOff();
    self->PopUp(0.1f);
    self->React(ITEM_REACT_TIMEOUT);
}

static void SetForward(Vec *p, float z) {
    Vec3_Set(p, 0.0f, 0.0f, z);
}

/* After a kart hit: rides along with that kart for the rebound, then hits
 * it (SE_ITEM_BURST, a puff of smoke) and fades. */
void Item_UsaMimi_HitRebound(ItemObject *self, ItemWorkCommon *work) {
    Vec root;
    Vec head;

    work->target->GetRootPosition(&root);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        if (work->timers[0] == 0) {
            if (work->directHit) {
                self->DispatchHit(0, &self->position, work->target);
                ItemObject *ears = ItemObject_AllocFromPool(Item_UsaMimiEars_Update);
                ears->common.target = work->target;
            }
            work->target->GetJointTranslation(KARTJOINT_HEAD, &head);
            for (int i = 0; i < 5; i++) {
                DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (smoke) {
                    Vec3_Copy(&smoke->pos, &head);
                    SetForward(&smoke->vel, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    smoke->Scatter(-60.0f, 0.0f);
                    smoke->work.smoke.grows = 0;
                    smoke->work.smoke.size = SMOKE_SMALL;
                    smoke->work.driver = work->target;
                    smoke->work.smoke.kind = SMOKE_SIRATAMA;
                    Vec3_Set(&smoke->work.offset, 1.0f, 1.0f, 1.0f);
                    smoke->work.smoke.shade = SMOKE_FULL;
                }
            }
            SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
            self->step++;
        }
        break;
    case ITEM_REBOUND_FADE:
        if (self->FadeStep(0.1f)) {
            self->Finish();
            return;
        }
        break;
    }
    Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
    Vec3_Add_DestFirst(&self->position, &root, &work->vel);
    self->EaseScale(2.0f);
}

/* The steps of the rabbit ears' drop (0 is ITEM_STEP_SETUP). */
enum UsaMimiDropStep {
    USAMIMI_DROP_FALL = 1,
    USAMIMI_DROP_SPIN = 2,     /* on the ground: spins, fading after 10 frames */
    USAMIMI_DROP_FALL_OFF = 3  /* no ground: fades as it falls */
};

/* Blocked, hit by an item, against a wall or out of time: drops to the
 * ground, spins there and fades after 10 frames; with no ground under it it
 * fades as it falls. */
void Item_UsaMimi_DropAndFade(ItemObject *self, ItemWorkCommon *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->step++;
    case USAMIMI_DROP_FALL:
        self->velocity.y += -0.1f;
        if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
            if (self->position.y - 3.0f * self->scale < groundY) {
                self->position.y = groundY + 3.0f * self->scale;
                self->Stop();
                work->timers[0] = 10;
                self->step++;
            }
        } else {
            self->step = USAMIMI_DROP_FALL_OFF;
        }
        break;
    case USAMIMI_DROP_SPIN:
        Angle_TurnBy(self->rotation.y, 20.0f);
        if (work->timers[0] == 0) {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = ITEM_STATE_DONE;
                self->step = ITEM_STEP_SETUP;
                return;
            }
        }
        break;
    case USAMIMI_DROP_FALL_OFF:
        self->velocity.y += -0.1f;
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
        break;
    }
    self->EaseScale(2.0f);
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void Item_UsaMimi_Whirl(ItemObject *self, ItemWorkCommon *work) {
    self->WhirlReaction(&work->anchor, &work->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
