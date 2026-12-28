/* 0x80118858..0x80119234: the surprise box (ITEM_BIKURI_HAKO,
 * it_w_04_bikkuri.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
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

#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/types/math_fns.h"
#include "game/types/MtxTypes.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemTicks.h"

/* The bikuri hako (ITEM_BIKURI_HAKO, it_w_04_bikkuri.dat): a surprise box
 * held in the hand, then thrown or dropped. It hovers 8 units above the
 * ground, bobbing. A kart that runs into it is hit and gets the surprise:
 * the rising text and screen burst when that kart draws effects, else the
 * box's shards. A blocking kart or an item shatters it; pushed, it circles
 * the kart that pushed it and goes; it also goes when the hit registry
 * drops it. */
static void Item_BikuriHako_Fade(ItemObject *self, BobItemWork *sub);
static void Item_BikuriHako_OrbitBack(ItemObject *self, BobItemWork *sub);
void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *sub);
static void Item_BikuriHako_HitKart(ItemObject *self, BobItemWork *sub);
static void Item_BikuriHako_Shatter(ItemObject *self, BobItemWork *sub);

/* The surprise box's tick: in the hand, then dropped on the course; its
 * reaction to a kart opens it, to a block or an item shatters it, a push
 * makes it circle back, its time-out fades it. */
void Item_Tick_BikuriHako(ItemObject *self) {
    BobItemWork *sub = (BobItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_04_BIKKURI);
        self->sprite.SetAnim(3, 0.0f);
        self->sprite.SetSpeed(-1.0f);
        self->sprite.SetJointVisibilityByName("item_hahen_null_joint", JOBJ_HIDDEN, 1);
        Item_StartActiveWithPriority(self, 2);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_IN_HAND:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                Item_ShowFadingIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                Item_BuildLocalTransformFromHandJoint(8.0f, 0.0f, 0.5f, self, 1);
                Item_HideInFirstPerson(self, sub->driver);
                switch (sub->launch) {
                case 1:
                    Item_Throw(self, &sub->launch, 1.0f, 0.0f, 0);
                    break;
                case 2:
                    Item_Discard(self, &sub->launch);
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_LET_GO:
            Item_BikuriHako_Fly(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_BikuriHako_HitKart(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_BikuriHako_Shatter(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_BikuriHako_Shatter(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_BikuriHako_OrbitBack(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_BikuriHako_Fade(self, sub);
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

static void Item_BikuriHako_Shatter(ItemObject *self, BobItemWork *sub) {
    DrawEffect *e;

    e = DrawEffect_SpawnDirect(DebrisArray_Update);
    Vec3_Copy(&e->pos, &self->position);
    Vec3_Copy(&e->vel, &self->velocity);
    SoundMgr_PlaySE_Positional(0xBB, self->position, 0);
    Item_Finish(self);
}

/* Hits the kart, bursts (text and burst, or just debris for a kart with
 * effects off) with sound 0xCE, and ends. */
static void Item_BikuriHako_HitKart(ItemObject *self, BobItemWork *sub) {
    Mtx44 m;
    Mtx44 inv;
    DrawEffect *e;

    Mtx_TransposeToMtx44(m, sub->target->GetKartRootMtx());
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Mtx44_Inverse_GaussJordan(inv, m);
        Mtx44_TransformVec3(&sub->anchor, inv, self->position);
        sub->phase = 0.0f;
        self->step++;
    case ITEM_STEP_RUN:
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        if (sub->target->effectsEnabled != 0) {
            e = DrawEffect_SpawnDirect(SpawnRisingTextAndBurst);
            Vec3_Copy(&e->pos, &self->position);
        } else {
            e = DrawEffect_SpawnDirect(DebrisArray_Update);
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Copy(&e->vel, &self->velocity);
        }
        SoundMgr_PlaySE_Positional(0xCE, self->position, 0);
        Item_Finish(self);
        break;
    }
}

/* On the course for up to 900 frames (counted in the item-hit registry),
 * sliding to a stop after 10 frames, and reacting to karts, blocks and
 * items. */
void Item_BikuriHako_Fly(ItemObject *self, BobItemWork *sub) {
    float groundY;
    Vec wallN;
    Vec wallPos;
    int collision;
    short alias;
    int lastHit;
    float s;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_HitOnWithShadow(self);
        sub->timers[0] = 900;
        sub->timers[1] = 0;
        sub->timers[2] = 10;
        sub->phase = 0.0f;
        self->subStep++;
        ItemHitRegistry_AddEntry(self);
    case ITEM_DROPPED_SLIDE:
        if (sub->timers[2] == 0) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            self->subStep++;
        }
        break;
    case ITEM_DROPPED_SETTLED:
        break;
    }
    self->velocity.y = -1.0f;
    Item_EaseScale(self, 1.0f);
    collision = ItemCollision_Check(self);
    switch (collision) {
    case ITEMCOLL_HIT:
        if (self->subStep == ITEM_DROPPED_SETTLED) {
            lastHit = 1;
        } else {
            lastHit = 0;
        }
        alias = ItemAlias_HitRemapLookup(self->kind);
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, !!lastHit);
        Item_HitOffKeepTarget(self, &sub->target);
        Item_Stop(self);
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_BLOCKED);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((int)self->hitState == ITEMHIT_HIT) {
        Item_HitOffAndStop(self);
        if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &wallN, &wallPos) != 0) {
        self->position.x = wallPos.x;
        self->position.z = wallPos.z;
    }
    Item_AdvanceFallingDrop(self, 0.0f, 0, &groundY);
    s = sinf(0.017453289f * (360.0f * sub->phase));
    self->position.y = self->position.y - (1.8000000715255737 * s + 1.8000000715255737);
    if (self->position.y + self->velocity.y < 8.0f + groundY) {
        self->position.y = 8.0f + groundY;
        self->velocity.y = 0.0f;
    }
    sub->phase += 0.01f;
    if (1.0f <= sub->phase) {
        sub->phase = 0.0f;
    }
    s = sinf(0.017453289f * (360.0f * sub->phase));
    self->position.y = self->position.y + (1.8000000715255737 * s + 1.8000000715255737);
    if (ItemHitRegistry_RemoveEntry(self, sub->timers[0], 0)) {
        Item_HitOffAndStop(self);
        Item_Dispose(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_BikuriHako_OrbitBack(ItemObject *self, BobItemWork *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 1.0f, 0.26179934f, 0.26179934f);
}

static void Item_BikuriHako_Fade(ItemObject *self, BobItemWork *sub) {
    Item_EaseScale(self, 1.0f);
    Item_FadeOut(self, 0.1f);
}
