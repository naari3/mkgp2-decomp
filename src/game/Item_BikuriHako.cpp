/* 0x80118858..0x80119234: the surprise box (ITEM_BIKURI_HAKO,
 * it_w_04_bikkuri.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/BobItemWork.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"

#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/types/math_fns.h"
#include <dolphin/mtx.h>
#include "game/DrawEffectSpawn.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"

/* The bikuri hako (ITEM_BIKURI_HAKO, it_w_04_bikkuri.dat): a surprise box
 * held in the hand, then thrown or dropped. It hovers 8 units above the
 * ground, bobbing. A kart that runs into it is hit and gets the surprise:
 * the rising text and screen burst when that kart draws effects, else the
 * box's shards. A blocking kart or an item shatters it; pushed, it circles
 * the kart that pushed it and goes; it also goes when the hit registry
 * drops it. */
static void Item_BikuriHako_Fade(ItemObject *self, BobItemWork *work);
static void Item_BikuriHako_OrbitBack(ItemObject *self, BobItemWork *work);
void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *work);
static void Item_BikuriHako_HitKart(ItemObject *self, BobItemWork *work);
static void Item_BikuriHako_Shatter(ItemObject *self, BobItemWork *work);

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, BobItemWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowFadingIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 8.0f, 0.0f, 0.5f);
        self->ThrowOrDiscard(&work->launch, 1.0f, 0.0f);
        break;
    }
}

/* The surprise box's tick: in the hand, then dropped on the course; its
 * reaction to a kart opens it, to a block or an item shatters it, a push
 * makes it circle back, its time-out fades it. */
void Item_Tick_BikuriHako(ItemObject *self) {
    BobItemWork *work = (BobItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_04_BIKKURI);
        self->sprite.SetAnim(3);
        self->sprite.SetSpeed(-1.0f);
        self->sprite.HideJoint("item_hahen_null_joint");
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            TickHeld(self, work);
            break;
        case ITEM_STEP_LET_GO:
            Item_BikuriHako_Fly(self, work);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_BikuriHako_HitKart(self, work);
            break;
        case ITEM_REACT_BLOCKED:
            Item_BikuriHako_Shatter(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_BikuriHako_Shatter(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_BikuriHako_OrbitBack(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_BikuriHako_Fade(self, work);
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

static void SpawnDebris(ItemObject *self) {
    DrawEffect *debris = DrawEffect_SpawnDirect(Effect_DebrisArray_Update);
    Vec3_Copy(&debris->pos, &self->position);
    Vec3_Copy(&debris->vel, &self->velocity);
}

static void Item_BikuriHako_Shatter(ItemObject *self, BobItemWork *work) {
    SpawnDebris(self);
    SoundMgr_PlaySE_Positional(SE_ITEM_SHATTER, self->position);
    self->Finish();
}

/* Hits the kart, bursts (text and burst, or just debris for a kart with
 * effects off) with SE_BIKURI_HAKO_OPEN, and ends. */
static void Item_BikuriHako_HitKart(ItemObject *self, BobItemWork *work) {
    Mtx44 m;
    Mtx44 inv;

    work->target->GetRootMatrix44(m);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Mtx44_Inverse_GaussJordan(inv, m);
        Mtx44_TransformVec3(&work->anchor, inv, self->position);
        work->phase = 0.0f;
        self->step++;
    case ITEM_STEP_RUN:
        self->DispatchHit(0, &self->position, work->target);
        if (work->target->effectsEnabled != 0) {
            Vec3_Copy(&DrawEffect_SpawnDirect(Effect_RisingTextAndBurst_Spawn)->pos, &self->position);
        } else {
            SpawnDebris(self);
        }
        SoundMgr_PlaySE_Positional(SE_BIKURI_HAKO_OPEN, self->position);
        self->Finish();
        break;
    }
}

/* How high the item bobs at `phase` (0 to 1). */
static inline double Bob(float phase) {
    return 1.8000001f * (double)sinf(DEG_TO_RAD(360.0f * phase)) + 1.8000001f;
}

/* On the course, sliding to a stop after 10 frames and reacting to karts,
 * blocks and items, until the item-hit registry drops it. */
void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *work) {
    float groundY;
    Vec wallN;
    Vec wallPos;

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
    self->EaseScale(1.0f);
    switch (self->CheckCollision()) {
    case ITEMCOLL_HIT:
        self->SayHit(work->driver, self->subStep == ITEM_DROPPED_SETTLED ? 1 : 0);
        self->HitOffKeepTarget(&work->target);
        self->Stop();
        self->React(ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        self->SayBlocked(work->driver);
        self->StopAndReact(ITEM_REACT_BLOCKED);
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
    if (self->CheckWallCollision(&wallN, &wallPos) != 0) {
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
    }
    self->AdvanceFallingDrop(0.0f, 0, &groundY);
    self->position.y -= Bob(work->phase);
    if (self->position.y + self->velocity.y < 8.0f + groundY) {
        self->position.y = 8.0f + groundY;
        self->velocity.y = 0.0f;
    }
    work->phase += 0.01f;
    if (1.0f <= work->phase) {
        work->phase = 0.0f;
    }
    self->position.y += Bob(work->phase);
    if (self->RemoveHitEntry(work->timers[0])) {
        self->HitOffAndStop();
        self->Dispose();
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_BikuriHako_OrbitBack(ItemObject *self, BobItemWork *work) {
    self->OrbitHitter(&work->anchor, &work->timers[0], 1.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

static void Item_BikuriHako_Fade(ItemObject *self, BobItemWork *work) {
    self->EaseScale(1.0f);
    self->FadeOut(0.1f);
}
