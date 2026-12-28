/* 0x80100284..0x80100F64: the mushroom powder item (ITEM_KINOKO_NO_KONA,
 * it_q_03_kinoko_powder.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
#include "game/Item.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The kinoko no kona (ITEM_KINOKO_NO_KONA, it_q_03_kinoko_powder.dat):
 * mushroom powder. Held over the kart's item-set effect, then tossed (launch
 * 1; launch 2 drops it) and falling while it spins, steering by
 * Item_HomingScanAndSteer (Item_KinokoNoKona_HeldThrown). Whatever it meets
 * (a kart, an item, a wall, the ground) or its time running out turns it
 * into its powder cloud (ITEM_KINOKO_NO_KONA_HIT) where it is, and it fades;
 * pushed, it circles the pusher; off the course it falls and fades. */
struct SpriteSlot;

static void Item_KinokoNoKona_OrbitBack(ItemObject *self, ItemWorkCommon *w);
static void Item_KinokoNoKona_TetherToKart(ItemObject *self, ItemWorkCommon *w);
static void Item_KinokoNoKona_SpawnAndFade(ItemObject *self, ItemWorkCommon *w);
static void Item_KinokoNoKona_Fall(ItemObject *self, ItemWorkCommon *w);
void Item_KinokoNoKona_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* The powder's states, by the reaction its flight ends in. */
void Item_Tick_KinokoNoKona(ItemObject *self) {
    int i;
    ItemWorkCommon *w = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_Q_03_KINOKO_POWDER);
        Item_StartSpriteAnim(self, 8);
        Item_StartActiveWithPriority(self, 2);
    case ITEM_STATE_ACTIVE:
        Item_KinokoNoKona_HeldThrown(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_KinokoNoKona_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_TETHER:
            Item_KinokoNoKona_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_KinokoNoKona_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Item_KinokoNoKona_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Item_KinokoNoKona_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_LANDED:
            Item_KinokoNoKona_SpawnAndFade(self, w);
            break;
        case ITEM_REACT_FELL:
            Item_KinokoNoKona_Fall(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_KinokoNoKona_SpawnAndFade(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer(&w->timers[i]);
    }
}

/* Held, then tossed (launch 1) or dropped (launch 2); falls and spins at
 * its target, and turns into the reaction its collision or the ground
 * gives. */
void Item_KinokoNoKona_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    int landed;
    int hit;
    ItemObject *g;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            sub->child = ItemObject_AllocItemSetEffect();
            self->sprite.SetSpeed(0.0f);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_RenderFlyingFromKart(self, sub->child, 1, -0.8f, 2.356194f, 1.2f);
            g = sub->child;
            if (g != 0) {
                self->sprite.SetAnim(self->sprite.anim, g->sprite.frame);
            }
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                self->sprite.SetMatrixSourceEnabled(0);
                Item_FreeAndClear(&sub->child);
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                self->sprite.SetSpeed(1.0f);
                Item_NextStep(self);
                break;
            case 2:
                sub->launch = 0;
                Item_FreeAndClear(&sub->child);
                Item_Finish(self);
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            sub->timers[0] = 10;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
        Item_EaseScale(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            Item_HitOffAndReact(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            Item_FlyFreeFor(self, &sub->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0)) {
            Item_HitOffAndStop(self);
            Item_React(self, ITEM_REACT_WALL);
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed) {
                Item_HitOffAndStop(self);
                Item_React(self, ITEM_REACT_LANDED);
                return;
            }
        } else {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Off the course: falls and fades after 10 frames. */
static void Item_KinokoNoKona_Fall(ItemObject *self, ItemWorkCommon *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        w->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->velocity.y += -0.1f;
    self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
    Item_EaseScale(self, 2.0f);
    if (w->timers[0] == 0) {
        Item_FadeOut(self, 0.05f);
    }
}

/* Lets out its powder cloud (ITEM_KINOKO_NO_KONA_HIT) where it is, and
 * fades. */
static void Item_KinokoNoKona_SpawnAndFade(ItemObject *self, ItemWorkCommon *w) {
    ItemObject *p;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        p = ItemObject_SpawnWithAlias(ITEM_KINOKO_NO_KONA_HIT, 0xFF);
        if (p != 0) {
            *(unsigned char *)&p->common.aliased =
                w->aliased; /* stored as a plain byte: the target reloads after it */
            p->common.aliasKind = w->aliasKind;
            Vec3_Copy(&p->position, &self->position);
            Vec3_Copy(&p->velocity, &self->velocity);
            p->common.owner = w->owner;
            p->common.driver = w->driver;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
    Item_FadeOut(self, 0.1f);
}

static void Item_KinokoNoKona_TetherToKart(ItemObject *self, ItemWorkCommon *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &w->u14.tether, &w->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.087266445f, 0.087266445f, self, &w->u14.tether)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_KinokoNoKona_OrbitBack(ItemObject *self, ItemWorkCommon *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &w->anchor, &w->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}
