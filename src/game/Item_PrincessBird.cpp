/* 0x80111124..0x80111D8C: the princess bird (ITEM_PRINCESS_BIRD,
 * it_m_01_princess_bird.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/DrawEffectSmokeFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

/* The animations of the princess bird's model. */
enum BirdAnim {
    BIRDANIM_TAKE_OFF = 0,
    BIRDANIM_FLY = 1,
    BIRDANIM_HELD = 2
};

/* The princess bird (ITEM_PRINCESS_BIRD, it_m_01_princess_bird.dat).
 * Held until used, then thrown (speed 5); after its take-off animation it
 * flies on for 300 frames at the height it started at over the ground,
 * slower at 50 cc (Item_PrincessBird_HeldThrown). Whatever stops it ends in
 * Item_PrincessBird_HitRebound: with a kart hit it rides along that kart
 * and delivers the hit at the end of the rebound if it struck directly;
 * then it flies up in a burst of feathers and fades. Pushed, it circles the
 * pusher. */
static void Item_PrincessBird_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Item_PrincessBird_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_PrincessBird_HitRebound(ItemObject *self, ItemWorkCommon *work);
void Item_PrincessBird_HeldThrown(ItemObject *self, ItemWorkCommon *work);

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_PrincessBird_HitRebound(self, work);
        break;
    case ITEM_REACT_TETHER:
        Item_PrincessBird_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_PrincessBird_HitRebound(self, work);
        break;
    case ITEM_REACT_PUSHED:
        Item_PrincessBird_OrbitBack(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_PrincessBird_HitRebound(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_PrincessBird_HitRebound(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_PrincessBird_HitRebound(self, work);
        break;
    }
}

/* The princess bird's tick: held and thrown, then its reaction (circle
 * back when pushed, else the hit rebound); moves and places the sprite. */
void Item_Tick_PrincessBird(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_M_01_PRINCESS_BIRD);
        self->sprite.ShowJoint("item_null47_1_joint");
        self->sprite.HideJoint("item_null47_joint");
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        Item_PrincessBird_HeldThrown(self, work);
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

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(BIRDANIM_HELD);
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 2.0f, DEG_TO_RAD(-35.0f), 1.0f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Finish();
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    }
}

/* In the hand (wings folded) until thrown; then it flies out with sound
 * 0xAE, wings open, at speed 17 (50cc) or 22 for up to 300 frames, at
 * twice its size, and reacts like the other thrown items. */
void Item_PrincessBird_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
    Vec normal;
    int hit;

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
            self->sprite.HideJoint("item_null47_1_joint");
            self->sprite.ShowJoint("item_null47_joint");
            self->StartSpriteAnim(BIRDANIM_TAKE_OFF);
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 300);
            SoundMgr_PlaySE_Positional(SE_PRINCESS_BIRD, self->position);
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            self->StartAnimAfter(BIRDANIM_FLY);
            break;
        case ITEM_CHASE_RUN:
            self->RunOn();
            break;
        }
        self->EaseScale(2.0f);
        hit = self->CheckCollision();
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
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->ApplyHitImpulse();
                self->Bounce(0.0f, 0.2f);
                self->FaceVelocity();
                SoundMgr_PlaySE_Positional(SE_PRINCESS_BIRD, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&normal)) {
            Item_BounceOffWall(0.2f, 0.0f, self, normal, SE_PRINCESS_BIRD, HITFX_MEDIUM);
            self->FaceVelocity();
            self->HitOffAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(15.0f, 1.0f, self, &work->groundY) && self->subStep == ITEM_CHASE_RUN) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Bounces off the kart it struck (the hit lands when the rebound ends) or
 * starts away at once, then sheds six feathers with SE_PRINCESS_BIRD, rises,
 * and fades out after 60 frames. */
void Item_PrincessBird_HitRebound(ItemObject *self, ItemWorkCommon *work) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(BIRDANIM_FLY);
        if (work->target) {
            self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[0]);
            self->SetStep(ITEM_REBOUND_SLIDE);
        } else {
            self->SetStep(ITEM_REBOUND_FADE);
        }
        break;
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
        work->target->GetRootPosition(&t);
        Vec3_Add_DestFirst(&self->position, &t, &work->vel);
        if (work->timers[0] == 0) {
            if (work->directHit) {
                self->DispatchHit(0, 0, work->target);
            }
            Vec3_Copy(&self->velocity, &work->anchor);
            self->SetStep(ITEM_REBOUND_FADE);
        }
        break;
    case ITEM_REBOUND_FADE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            for (int i = 0; i < 6; i++) {
                DrawEffect *feather = DrawEffect_SpawnDirect(Effect_PeachFeather_Update);
                if (feather) {
                    Vec3_Copy(&feather->pos, &self->position);
                    feather->work.driver = work->target;
                }
            }
            SoundMgr_PlaySE_Positional(SE_PRINCESS_BIRD, self->position);
            work->timers[0] = 60;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        if (work->timers[0] == 0) {
            if (self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
        }
        self->velocity.y += 0.1f;
        break;
    }
    self->EaseScale(2.0f);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_PrincessBird_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwnerAnimFirst(&work->tether, &work->tetherScale, 1, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_PrincessBird_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(BIRDANIM_FLY);
        self->BeginOrbitHitterFor(&work->anchor, &work->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(2.0f);
    self->OrbitThenFinish(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
