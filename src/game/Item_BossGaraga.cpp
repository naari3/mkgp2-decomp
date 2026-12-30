/* The Boss Galaga item (ITEM_BOSS_GARAGA, it_s_05_boss_gyaraga.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/ItemPlaceInline.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include <dolphin/mtx.h>

#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/DrawEffectFollowFx.h"

#include "game/DrawEffectPool.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"
#include "game/FloatStep.h"
#include "game/ItemKartHoldInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/DrawEffectFreeInline.h"

/* Held until used, then thrown (speed 5) and flying for 300 frames
 * (Item_BossGaraga_HeldThrown). A kart it hits is captured
 * (Item_BossGaraga_CaptureKart): the boss flies to 25 units above it with
 * its tractor beam (Effect_BossGaraga_Update) and holds it while the kart
 * spins and carries ITEMFX_BOSS_GARAGA, then lets go and fades; an item
 * striking the kart knocks it off. A blocking kart, an item, a wall, a fall
 * or the end of its time make it fade; pushed, it circles the pusher. */

/* Defined below. */
static void Item_BossGaraga_OrbitBack(ItemObject *self, ItemWorkCommon *work);
static void Item_BossGaraga_TetherToKart(ItemObject *self, ItemWorkCommon *work);
void Item_BossGaraga_CaptureKart(ItemObject *self, ItemWorkCommon *work);
void Item_BossGaraga_StickAndFade(ItemObject *self, ItemWorkCommon *work);
void Item_BossGaraga_HeldThrown(ItemObject *self, ItemWorkCommon *work);

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, ItemWorkCommon *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        Item_BossGaraga_CaptureKart(self, work);
        break;
    case ITEM_REACT_BLOCKED:
        Item_BossGaraga_StickAndFade(self, work);
        break;
    case ITEM_REACT_TETHER:
        Item_BossGaraga_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_BossGaraga_StickAndFade(self, work);
        break;
    case ITEM_REACT_PUSHED:
        Item_BossGaraga_OrbitBack(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_BossGaraga_StickAndFade(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_BossGaraga_StickAndFade(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_BossGaraga_StickAndFade(self, work);
        break;
    }
}

/* The boss's states, by the reaction its flight ends in. */
void Item_Tick_BossGaraga(ItemObject *self) {
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_S_05_BOSS_GYARAGA);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        Item_BossGaraga_HeldThrown(self, work);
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

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls (SE_ITEM_HIT), and turns into the reaction its collision gives. */
void Item_BossGaraga_HeldThrown(ItemObject *self, ItemWorkCommon *work) {
    Vec wallNormal;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 0.0f;
            self->subStep++;
        case ITEM_STEP_RUN: {
            Vec offset = { 0.0f, 2.0f, 0.0f };
            Vec rotation = { DEG_TO_RAD(45.0f), DEG_TO_RAD(135.0f), 0.0f };
            self->HoldInHand(offset, rotation, ITEMHOLD_GROW, 1.6f);
        }
            self->HideInFirstPerson(work->driver);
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
        break;
    case ITEM_STEP_THROWN:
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
        self->RunOn();
        self->EaseScale(3.0f);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
            self->DispatchHit(0, 0, 0);
            self->HitOffKeepTarget(&work->target);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            self->SayBlockedHitOff(work);
            self->PopUp(0.2f);
            self->FaceVelocity();
            self->React(ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                self->FaceVelocity();
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&wallNormal)) {
            Item_BounceOffWall(0.1f, 1.0f, self, wallNormal, SE_ITEM_HIT, HITFX_MEDIUM);
            self->FaceVelocity();
            self->HitOffAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &work->groundY)) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOut(work->timers[0]);
        break;
    }
}

/* Blocked, hit by an item, against a wall, off the course or out of time:
 * fades after 10 frames (at once on a time-out), riding along with the kart
 * that blocked it, tumbling (forwards on a fall, backwards otherwise). */
void Item_BossGaraga_StickAndFade(ItemObject *self, ItemWorkCommon *work) {
    Vec kpos;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->BeginFallFade(&work->timers[0]);
        if (work->target) {
            self->HoldToKart(work, &kpos);
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    if (work->target == 0) {
        float groundY;
        self->FallUnlessTimeout(-0.1f);
        if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
            self->RideGround(groundY, work->groundY);
        }
    } else {
        Vec root;
        work->vel.y += -0.1f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->vel);
        work->target->GetRootPosition(&root);
        Vec3_Add_DestFirst(&self->position, &root, &work->anchor);
    }
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_WALL:
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 10.0f);
        break;
    }
    self->EaseScale(3.0f);
}

/* The sub steps of the capture (0 is ITEM_STEP_SETUP). */
enum GaragaCaptureSubStep {
    GARAGA_RISE = 1, /* moves 25 above the kart until it spins */
    GARAGA_BEAM = 2, /* beams it while ITEMFX_SPIN lasts */
    GARAGA_LET_GO = 3 /* winds the beam down and fades */
};

/* Keeps the effect in front of the body; it only runs while the model does. */
static inline void PlaceMouth(ItemObject *self, ItemWorkCommon *work) {
    if (work->fx) {
        Mtx44 m;
        Matrix4_Identity(m);
        Matrix4_PreMultiplyRotX(DEG_TO_RAD(-90.0f), m, m);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 1.0f, m, m);
        Mtx44_Scale_Uniform(1.8f * self->scale, m, m);
        Matrix4_RotateZXY(m, self->rotation);
        Mtx44_Translate(m, m, self->position);
        if (self->sprite.animated != 0) {
            work->fx->BossGaraga_FollowItem(m, work->animSpeed);
        } else {
            work->fx->BossGaraga_FollowItem(m, 0.0f);
        }
    }
}

/* On the kart it hit: rises above it, beams it up and holds it while it
 * spins under ITEMFX_BOSS_GARAGA; lets go and fades when that ends or an
 * item strikes the kart (ITEMFX_ITEM_STRUCK). */
void Item_BossGaraga_CaptureKart(ItemObject *self, ItemWorkCommon *work) {
    Vec riseTarget;
    Vec hoverTarget;
    Vec kartPos;
    Vec carriedKartPos;
    float faceWeight;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->timers[1] = 10;
        self->StopNoShadow();
        self->NextStep();
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            work->t = 0.0f;
            work->fx = DrawEffect_SpawnDirect(Effect_BossGaraga_Update);
            work->animSpeed = 0.0f;
            Vec3_Copy(&work->anchor, &self->position);
            work->target->GetRootPosition(&riseTarget);
            riseTarget.y += 25.0f;
            Vec3_Copy(&work->anchor, &riseTarget);
            self->subStep++;
        case GARAGA_RISE:
            Float_StepUp(&work->t, 0.05f, 1.0f);
            if (work->t == 1.0f && work->target->itemBus->HasFlag(ITEMFX_SPIN) == 1) {
                self->subStep++;
            }
            if (!work->target->itemBus->HasFlag(ITEMFX_BOSS_GARAGA)) {
                self->subStep = GARAGA_LET_GO;
            }
            break;
        case GARAGA_BEAM:
            Float_StepUp(&work->animSpeed, 1.0f / 60.0f, 1.0f);
            if (!work->target->itemBus->HasFlag(ITEMFX_SPIN)) {
                work->t = 0.0f;
                self->subStep++;
            }
            break;
        case GARAGA_LET_GO:
            Float_StepUp(&work->t, 0.05f, 1.0f);
            work->animSpeed -= 1.0f / 60.0f;
            if (work->animSpeed < 0.0f) {
                work->animSpeed = 0.0f;
                if (self->FadeStep(0.05f)) {
                    DrawEffect_FinishAndClear(&work->fx);
                    self->Finish();
                    return;
                }
            }
            break;
        }
        if (!work->target->itemBus->HasFlag(ITEMFX_SPIN)) {
            work->target->GetRootPosition(&hoverTarget);
            hoverTarget.y += 25.0f;
            Vec3_Copy(&work->anchor, &hoverTarget);
        }
        if (work->t != 1.0f || !work->target->itemBus->HasFlag(ITEMFX_SPIN)) {
            Vec3_Lerp(&self->position, work->anchor, self->position, work->t);
        }
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, DEG_TO_RAD(90.0f), DEG_TO_RAD(10.0f));
        faceWeight = work->t;
        self->rotation.y = self->rotation.y * (1.0f - faceWeight) +
                           faceWeight * Vec3_HorizontalYawTo(&self->position, &g_drawEffectCamera.eye);
        self->EaseScale(work->target->GetItemSizeFactor());
        if (work->target && work->timers[1] == 0) {
            ItemEffectBus *items = work->target->itemBus;
            if (!items->HasFlag(ITEMFX_BOSS_GARAGA)) {
                work->timers[0] = 0;
            }
            if (items->HasFlag(ITEMFX_ITEM_STRUCK)) {
                DrawEffect_FinishAndClear(&work->fx);
                work->target->GetRootPosition(&kartPos);
                Vec3_Subtract_DestFirst(&work->anchor, &self->position, &kartPos);
                Vec3_Set(&work->vel, 0.0f, 1.0f, 1.0f);
                Vec2_RotateY(&work->vel, &work->vel, Angle_Wrap(DEG_TO_RAD(180.0f) + self->rotation.y));
                self->SetStep(ITEM_CLING_KNOCKED_OFF);
                return;
            }
        }
        self->HideInFirstPerson(work->target);
        PlaceMouth(self, work);
        break;
    case ITEM_CLING_KNOCKED_OFF:
        self->sprite.animated = 1;
        if (self->FadeStep(0.05f)) {
            self->Finish();
            break;
        }
        work->vel.y += -0.1f;
        self->MoveWithKart(work, &carriedKartPos);
        Angle_TurnBackBy(self->rotation.x, 10.0f);
        break;
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_BossGaraga_TetherToKart(ItemObject *self, ItemWorkCommon *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_BossGaraga_OrbitBack(ItemObject *self, ItemWorkCommon *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 3.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
