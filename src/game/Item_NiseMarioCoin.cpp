/* 0x80117E08..0x80118858: the fake Mario coin (ITEM_NISE_MARIO_COIN,
 * it_u_03_coin.dat). */
#include "game/types/ItemObject.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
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

#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/ItemTicks.h"
#ifdef __MWERKS__
#endif

/* Item_NiseMarioCoin_FloatSine: state tick of a floating item that bobs up
 * and down on a sine wave, spins slowly, and leaves the tracking state on a
 * kart hit, a kart-held drop or when its hit-registry lifetime expires. The
 * hit call's last parameter is a bool, so the int ternary argument is
 * normalised (neg/or/srwi) at the call. */
extern "C" void Item_NiseMarioCoin_FloatSine(ItemObject *self, BobItemWork *sub);

static void Item_NiseMarioCoin_BobFade(ItemObject *self, BobItemWork *sub);
static void Item_NiseMarioCoin_OrbitBack(ItemObject *self, BobItemWork *sub);
void Item_NiseMarioCoin_Held(ItemObject *self, BobItemWork *sub);

/* The fake coin's tick: held, then dropped and bobbing in place; a kart or
 * an item that touches it sets off a bomb explosion there (owned by the
 * dropper); pushed it circles back, at its time-out it fades. */
void Item_Tick_NiseMarioCoin(ItemObject *self) {
    BobItemWork *sub = (BobItemWork *)self->work;
    ItemObject *o;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_U_03_COIN);
        Item_StartActiveWithPriority(self, 3);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            Item_NiseMarioCoin_Held(self, sub);
            break;
        case ITEM_STEP_RUN:
            Item_NiseMarioCoin_FloatSine(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            o = ItemObject_SpawnWithAlias(ITEM_BOMB_EXPLOSION, 0xFF);
            if (o) {
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            Item_Finish(self);
            break;
        case ITEM_REACT_ITEM_HIT:
            o = ItemObject_SpawnWithAlias(ITEM_BOMB_EXPLOSION, 0xFF);
            if (o) {
                Vec3_Copy(&o->position, &self->position);
                o->common.owner = sub->owner;
                o->common.driver = sub->driver;
            }
            Item_Finish(self);
            break;
        case ITEM_REACT_PUSHED:
            Item_NiseMarioCoin_OrbitBack(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_NiseMarioCoin_BobFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* In the hand, swaying, until dropped behind the kart or discarded. */
void Item_NiseMarioCoin_Held(ItemObject *self, BobItemWork *sub) {
    float spriteMtx[4][4];
    float rotMtx[4][4];

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_ShowFadingIn(self);
        sub->phase = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(7.0f, 2.6179934f, 0.3f, self, 1);
        sub->phase += 0.004166667f;
        if (1.0f <= sub->phase) {
            sub->phase = 0.0f;
        }
        self->rotation.y = 0.2f * sinf(0.017453289f * (360.0f * sub->phase)) + self->rotation.y;
        if (self->rotation.y < 6.283184f) {
            self->rotation.y += 6.283184f;
        }
        if (6.283184f <= self->rotation.y) {
            self->rotation.y -= 6.283184f;
        }
        Mtx_TransposeToMtx44(spriteMtx, self->sprite.matrix);
        Matrix4_Identity(rotMtx);
        Matrix4_PreMultiplyRotY(self->rotation.y, rotMtx, rotMtx);
        Matrix4_Multiply(spriteMtx, rotMtx, spriteMtx);
        Mtx_TransposeFromMtx44(self->sprite.matrix, spriteMtx);
        Item_HideInFirstPerson(self, sub->driver);
        switch (sub->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            sub->launch = 0;
            self->sprite.SetMatrixSourceEnabled(0);
            Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
            Item_NextStep(self);
            break;
        case ITEM_LAUNCH_DISCARD:
            sub->launch = 0;
            Item_Finish(self);
            break;
        }
        break;
    }
}

inline float BobItemWork::Bob() {
    float s = sinf(0.017453289f * (720.0f * phase));
    return 5.0f + 5.0f * s;
}

/* The fake coin let go: slides on for 10 frames and stops, then hovers 8
 * over the ground, bobbing up to 10 higher every 120 frames and swaying
 * side to side every 240, for up to 900 frames. A kart that touches it is
 * hit (or blocked). */
extern "C" void Item_NiseMarioCoin_FloatSine(ItemObject *self, BobItemWork *w)
{
    float groundY;
    Vec normal;
    Vec pos;
    int hit;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_HitOnWithShadow(self);
        w->timers[0] = 900;
        w->timers[1] = 0;
        w->timers[2] = 10;
        w->phase = 0.0f;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case ITEM_DROPPED_SLIDE:
        if (w->timers[2] == 0) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            self->subStep++;
        }
        break;
    case ITEM_DROPPED_SETTLED:
        break;
    }
    self->velocity.y = -1.0f;
    Item_EaseScale(self, 0.8f);
    hit = ItemCollision_Check(self);
    switch (hit) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), self->subStep == ITEM_DROPPED_SETTLED ? 1 : 0);
    case ITEMCOLL_BLOCKED:
        if (hit == ITEMCOLL_BLOCKED) {
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
        }
        if (hit == ITEMCOLL_HIT) {
            ItemHit_Dispatch(self, 0, &self->position, 0);
        }
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_SetTrackPhase(self, 0);
        w->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (w->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (self->hitState == ITEMHIT_HIT) {
        Item_HitOffAndStop(self);
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &normal, &pos)) {
        self->position.x = pos.x;
        self->position.z = pos.z;
    }
    Item_AdvanceFallingDrop(self, 0.0f, 0, &groundY);
    self->position.y -= w->Bob();
    if (self->position.y + self->velocity.y < 8.0f + groundY) {
        self->position.y = 8.0f + groundY;
        self->velocity.y = 0.0f;
    }
    w->phase += 0.004166667f;
    if (1.0f <= w->phase) {
        w->phase = 0.0f;
    }
    self->position.y += w->Bob();
    self->rotation.y += 0.2f * sinf(0.017453289f * (360.0f * w->phase));
    if (self->rotation.y < 6.283184f) {
        self->rotation.y += 6.283184f;
    }
    if (6.283184f <= self->rotation.y) {
        self->rotation.y -= 6.283184f;
    }
    if (ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
        Item_HitOffAndStop(self);
        Item_Dispose(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_NiseMarioCoin_OrbitBack(ItemObject *self, BobItemWork *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 0.8f, 0.26179934f, 0.26179934f);
}

/* Keeps bobbing and swaying at 0.8 of its size while it fades out. */
static void Item_NiseMarioCoin_BobFade(ItemObject *self, BobItemWork *sub) {
    float s;

    Item_EaseScale(self, 0.8f);
    s = sinf(0.017453289f * (720.0f * sub->phase));
    self->position.y -= (5.0f * s + 5.0f);
    sub->phase += 0.004166667f;
    if (1.0f <= sub->phase) {
        sub->phase = 0.0f;
    }
    s = sinf(0.017453289f * (720.0f * sub->phase));
    self->position.y += (5.0f * s + 5.0f);
    s = sinf(0.017453289f * (360.0f * sub->phase));
    self->rotation.y = 0.2f * s + self->rotation.y;
    if (self->rotation.y < 6.283184f) {
        self->rotation.y += 6.283184f;
    }
    if (6.283184f <= self->rotation.y) {
        self->rotation.y -= 6.283184f;
    }
    Item_FadeOut(self, 0.1f);
}
