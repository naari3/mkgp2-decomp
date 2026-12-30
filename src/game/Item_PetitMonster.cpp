/* 0x801092B0..0x8010A384: the petit monster item (ITEM_PETIT_MONSTER,
 * it_t_01_petit_monster.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/HSD_JObj.h"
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

#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* The petit monster (ITEM_PETIT_MONSTER, it_t_01_petit_monster.dat): a small
 * ghost that blinks (two eye joints, every 30 frames). Held until used, then
 * thrown (speed 5); it spins along for 300 frames at the height it started
 * at over the ground (Item_PetitMonster_HeldThrown). On a kart it rides
 * along it and, when the rebound ends, delivers the hit if it struck
 * directly, then pops up and fades (Item_PetitMonster_HitRebound). Pushed,
 * it circles the pusher; an item, a wall, a fall or its time running out
 * make it drop and fade. */
static void PetitMonster_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void PetitMonster_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *work);
void Item_PetitMonster_HeldThrown(ItemObject *self, ItemWorkCommon *work);

/* Hit by an item, against a wall, off the course or out of time: falls
 * (not on a time-out) and fades after 10 frames. */
static void Item_TickFallFade(ItemObject *self, ItemWorkCommon *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->BeginFallFade(&work->timers[1]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[1] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    self->FallUnlessTimeout(-0.1f);
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        self->RideGround(groundY, work->groundY);
    }
    Angle_TurnBy(self->rotation.y, 20.0f);
    self->EaseScale(5.0f);
}

/* Opens and shuts the eyes every 30 frames. */
static inline void Blink(ItemObject *self, ItemWorkCommon *work) {
    if (work->timers[0] == 0) {
        work->blinking ^= 1;
        if (work->blinking) {
            self->sprite.ShowJoint("item_eye1_joint");
            self->sprite.HideJoint("item_eye2_joint");
        } else {
            self->sprite.HideJoint("item_eye1_joint");
            self->sprite.ShowJoint("item_eye2_joint");
        }
        work->timers[0] = 30;
    }
}

/* The ghost's states, by the reaction its flight ends in. */
void Item_Tick_PetitMonster(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_T_01_PETIT_MONSTER);
        self->hitPriority = ITEMPRI_MEDIUM;
        self->hitState = ITEMHIT_OFF;
        self->rotation.y = 0.0f;
        work->timers[0] = 0;
        work->blinking = 0;
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_PetitMonster_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_PetitMonster_HitRebound(self, work);
            break;
        case ITEM_REACT_TETHER:
            PetitMonster_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_TickFallFade(self, work);
            break;
        case ITEM_REACT_PUSHED:
            PetitMonster_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_TickFallFade(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_TickFallFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFallFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    Blink(self, work);
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ItemWorkCommon *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.5f, DEG_TO_RAD(165.0f), 5.0f / 3.0f);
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

/* In the hand until thrown or dropped, then spins along at its target,
 * bouncing off walls (SE_ITEM_HIT), and turns into the reaction its
 * collision gives. */
void Item_PetitMonster_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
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
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            work->timers[1] = 300;
            work->timers[2] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->AccelForClass(17.0f, 22.0f);
        Angle_TurnBy(self->rotation.y, 20.0f);
        self->EaseScale(5.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
            self->EndHit(&work->target, &work->reboundHit, hit);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[2]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.1f);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&normal)) {
            Item_BounceOffWall(0.1f, 2.0f, self, normal, SE_ITEM_HIT, HITFX_MEDIUM);
            self->HitOffAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY)) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOut(work->timers[1]);
        break;
    }
}

/* After a kart hit: rides along with that kart for the rebound, hits it if
 * it struck directly (SE_ITEM_HIT), then pops up and fades. */
void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *work) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->vel, &work->anchor, &work->timers[1]);
        self->step++;
    case ITEM_REBOUND_SLIDE:
        Vec3_AddNormalizedXZ(self, &work->vel, work->anchor);
        if (work->timers[1] == 0) {
            if (work->reboundHit) {
                self->DispatchHit(0, 0, work->target);
            }
            Vec pos = self->position;
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, pos);
            self->NextStep();
        }
        break;
    case ITEM_REBOUND_FADE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            work->anchor.y = 2.0f;
            work->anchor.x *= 0.2f;
            work->anchor.z *= 0.2f;
            work->timers[1] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        work->anchor.y += -0.1f;
        Vec3_Add_DestFirst(&work->vel, &work->vel, &work->anchor);
        if (work->timers[1] == 0) {
            if (self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
        }
        break;
    }
    work->target->GetRootPosition(&t);
    Vec3_Add_DestFirst(&self->position, &t, &work->vel);
    Angle_TurnBy(self->rotation.y, 20.0f);
    self->EaseScale(5.0f);
    self->HideInFirstPerson(work->target);
}

static void PetitMonster_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, 0.0f, DEG_TO_RAD(20.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void PetitMonster_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->BeginOrbitHitterFor(&work->anchor, &work->timers[1], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(5.0f);
    self->OrbitThenFinish(&work->anchor, work->timers[1], 0.0f, DEG_TO_RAD(20.0f));
}
