/* The fake Mario coin (ITEM_NISE_MARIO_COIN, it_u_03_coin.dat). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/types/ItemObject.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/ItemTimer.h"
#include "game/types/BobItemWork.h"
#include "game/types/Vec.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"

#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"

#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemLeaveInline.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

void Item_NiseMarioCoin_FloatSine(ItemObject *self, BobItemWork *work);

static void Item_NiseMarioCoin_BobFade(ItemObject *self, BobItemWork *work);
static void Item_NiseMarioCoin_Whirl(ItemObject *self, BobItemWork *work);
void Item_NiseMarioCoin_Held(ItemObject *self, BobItemWork *work);

/* The fake coin's tick: held, then dropped and bobbing in place; a kart or an
 * item that touches it sets off a bomb explosion there (owned by the dropper);
 * caught by a tornado it whirls round it, at its time-out it fades. */
void Item_Tick_NiseMarioCoin(ItemObject *self) {
    BobItemWork *work = (BobItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_03_COIN);
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_NiseMarioCoin_Held(self, work);
            break;
        case ITEM_STEP_RUN:
            Item_NiseMarioCoin_FloatSine(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            self->LeaveItem(ITEM_BOMB_EXPLOSION, *work);
            self->Finish();
            break;
        case ITEM_REACT_ITEM_HIT:
            self->LeaveItem(ITEM_BOMB_EXPLOSION, *work);
            self->Finish();
            break;
        case ITEM_REACT_TORNADO:
            Item_NiseMarioCoin_Whirl(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_NiseMarioCoin_BobFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

inline void BobItemWork::StepPhase() {
    phase += 1.0f / 240.0f;
    if (1.0f <= phase) {
        phase = 0.0f;
    }
}

/* Turns the coin at `phase` of the cycle: about two and a half turns one way in
 * its first half, and back in the second. */
static inline void Sway(ItemObject *self, float phase) {
    self->rotation.y += 0.2f * sinf(DEG_TO_RAD(360.0f * phase));
    if (self->rotation.y < DEG_TO_RAD(360.0f)) {
        self->rotation.y += DEG_TO_RAD(360.0f);
    }
    if (DEG_TO_RAD(360.0f) <= self->rotation.y) {
        self->rotation.y -= DEG_TO_RAD(360.0f);
    }
}

/* In the hand, turning to and fro, until thrown or discarded. */
void Item_NiseMarioCoin_Held(ItemObject *self, BobItemWork *work) {
    float spriteMtx[4][4];
    float rotMtx[4][4];

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowFadingIn();
        work->phase = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(7.0f, DEG_TO_RAD(150.0f), 0.3f, self, ITEMHOLD_FADE_IN);
        work->phase += 1.0f / 240.0f;
        if (1.0f <= work->phase) {
            work->phase = 0.0f;
        }
        self->rotation.y += 0.2f * sinf(DEG_TO_RAD(360.0f * work->phase));
        if (self->rotation.y < DEG_TO_RAD(360.0f)) {
            self->rotation.y += DEG_TO_RAD(360.0f);
        }
        if (DEG_TO_RAD(360.0f) <= self->rotation.y) {
            self->rotation.y -= DEG_TO_RAD(360.0f);
        }
        self->GetMatrix44(spriteMtx);
        Matrix4_Identity(rotMtx);
        Matrix4_PreMultiplyRotY(self->rotation.y, rotMtx, rotMtx);
        Matrix4_Multiply(spriteMtx, rotMtx, spriteMtx);
        self->sprite.SetMatrix(spriteMtx);
        self->HideInFirstPerson(work->driver);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            work->launch = 0;
            self->sprite.SetMatrixSourceEnabled(0);
            Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            self->Finish();
            break;
        }
        break;
    }
}

inline float BobItemWork::Bob() {
    return 5.0f + 5.0f * sinf(DEG_TO_RAD(720.0f * phase));
}

/* The fake coin let go: slides on for 10 frames and stops, then hovers 8 over
 * the ground, bobbing up to 10 higher every 120 frames and turning to and fro
 * every 240, until the item-hit registry drops it. A kart that touches it is
 * hit (or blocked). The hit call's last parameter is a bool, so the int ternary
 * argument is normalised (neg/or/srwi) at the call. */
void Item_NiseMarioCoin_FloatSine(ItemObject *self, BobItemWork *work)
{
    float groundY;
    Vec normal;
    Vec pos;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->BeginSlide(work);
    case ITEM_DROPPED_SLIDE:
        if (work->timers[2] == 0) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            self->subStep++;
        }
        break;
    case ITEM_DROPPED_SETTLED:
        break;
    }
    self->velocity.y = -1.0f;
    self->EaseScale(0.8f);
    int hit = self->CheckCollision();
    switch (hit) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver, self->subStep == ITEM_DROPPED_SETTLED ? 1 : 0);
    case ITEMCOLL_BLOCKED:
        self->HitOrBlockedHere(work->driver, hit);
        self->StopAndReact(ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        self->SayDeflected(work->driver);
        ItemTracker_SetTrackPhase(self, 0);
        work->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    self->BackOnTrackAfter(work->timers[1]);
    if (self->hitState == ITEMHIT_HIT) {
        self->HitOffAndStop();
        self->ReactToHit();
        return;
    }
    if (self->CheckWallCollision(&normal, &pos)) {
        self->position.x = pos.x;
        self->position.z = pos.z;
    }
    self->AdvanceFallingDrop(0.0f, 0, &groundY);
    self->position.y -= work->Bob();
    if (self->position.y + self->velocity.y < 8.0f + groundY) {
        self->position.y = 8.0f + groundY;
        self->velocity.y = 0.0f;
    }
    work->StepPhase();
    self->position.y += work->Bob();
    Sway(self, work->phase);
    if (self->RemoveHitEntry(work->timers[0])) {
        self->HitOffAndStop();
        self->Dispose();
    }
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void Item_NiseMarioCoin_Whirl(ItemObject *self, BobItemWork *work) {
    self->WhirlReaction(&work->anchor, &work->timers[0], 0.8f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Keeps bobbing and turning at 0.8 of its size while it fades out. */
static void Item_NiseMarioCoin_BobFade(ItemObject *self, BobItemWork *work) {
    self->EaseScale(0.8f);
    self->position.y -= work->Bob();
    work->StepPhase();
    self->position.y += work->Bob();
    Sway(self, work->phase);
    self->FadeOut(0.1f);
}
