/* 0x80111D8C..0x80112738: the surprise ball (ITEM_BIKUURI_BALL,
 * it_t_03_surprise_ball.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemOrbitInline.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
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
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The bikuuri ball (ITEM_BIKUURI_BALL, it_t_03_surprise_ball.dat), the
 * surprise ball. Held until used, then tossed and falling for up to 60
 * frames, steering by Item_HomingScanAndSteer (Item_BikuuriBall_HeldThrown).
 * Whatever it meets (a kart, an item, a wall, the ground) or the end of its
 * time make it burst into its cloud (ITEM_BIKUURI_BALL_HIT,
 * Item_Tick_BikuuriBallBurst in Item_Explosion.cpp); a kart that holds it
 * off sends it back; pushed, it circles the pusher. */
static void Item_BikuuriBall_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_BikuuriBall_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* The ball bursts: its cloud takes over the alias, place and owner, and
 * the ball is done. */
static inline void BikuuriBall_Burst(ItemObject *self, ItemWorkCommon *sub) {
    ItemObject *o;

    o = ItemObject_SpawnWithAlias(ITEM_BIKUURI_BALL_HIT, 0xFF);
    if (o) {
        *(unsigned char *)&o->common.aliased =
            sub->aliased; /* stored as a plain byte: the target reloads after it */
        o->common.aliasKind = sub->aliasKind;
        Vec3_Copy(&o->position, &self->position);
        o->common.owner = sub->owner;
        o->common.driver = sub->driver;
    }
    Item_Finish(self);
}

void Item_Tick_BikuuriBall(ItemObject *self) {
    int i;
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_T_03_SURPRISE_BALL);
        Item_StartSpriteAnim(self, 3);
        Item_StartActiveWithPriority(self, 3);
    case ITEM_STATE_ACTIVE:
        Item_BikuuriBall_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_BikuuriBall_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_BikuuriBall_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_LANDED:
            BikuuriBall_Burst(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            BikuuriBall_Burst(self, sub);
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
        ItemObject_TickTimer(&sub->timers[i]);
    }
}

void Item_BikuuriBall_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    int landed;
    int collision;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 1.0f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case 1:
                Item_Throw(self, &sub->launch, 1.0f, -0.034906577f, 0);
                break;
            case 2:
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
            sub->timers[0] = 60;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.1f;
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        Item_EaseScale(self, 1.0f);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_HELD:
            if (collision == ITEMCOLL_HELD) {
                RaceVoice_OnItemHeld(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (collision == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            Item_HitOffKeepTarget(self, &sub->target);
            if (collision != ITEMCOLL_HELD) {
                Item_Stop(self);
                Item_React(self, ITEM_REACT_HIT_KART);
                return;
            }
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            sub->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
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
            Item_HitOff(self);
            if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_Stop(self);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            Item_Stop(self);
            Item_HitOffAndReact(self, ITEM_REACT_WALL);
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0) && landed) {
            Item_Stop(self);
            Item_HitOffAndReact(self, ITEM_REACT_LANDED);
            return;
        }
        if (sub->timers[0] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void Item_BikuuriBall_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self,
                                    &sub->u14.tether)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_BikuuriBall_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}
