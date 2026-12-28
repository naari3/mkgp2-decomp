/* ITEM_KILLER_2_HIT: the shot ITEM_KILLER_2 (Item_Tick_Hou2) turns into
 * when fired (g_itemAliasTable). Item_Killer2Shot_Fly is its homing flight
 * step: lock on, fly at 30 (40 above 50 cc), report the hit. */
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/DrawEffectItemFx.h"
#include "game/types/SpriteSlot.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"

struct SpriteSlot;

static void Item_Killer2Shot_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
static void Item_Killer2Shot_Fade(ItemObject *self, ItemWorkCommon *sub);
void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *sub);
static void Item_Killer2Shot_Shatter(ItemObject *self, ItemWorkCommon *sub);
static void Item_Killer2Shot_Rebound(ItemObject *self, ItemWorkCommon *sub);

/* The shot's states: flies; it rebounds off the kart it hits, shatters on
 * an item or a wall, and fades when it leaves the course. Its fire trail
 * follows item_center_joint. */
void Item_Tick_Killer2Shot(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;
    float m[3][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = ITEM_KILLER_2_HIT;
        self->sprite.Init(ITEMMODEL_IT_N_03_KILLER);
        self->sprite.flags = 4;
        Item_StartActiveWithPriority(self, 4);
    case ITEM_STATE_ACTIVE:
        Item_Killer2Shot_Fly(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Killer2Shot_Rebound(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_Killer2Shot_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Killer2Shot_Shatter(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_Killer2Shot_Shatter(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_Killer2Shot_Fade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FreeAndClear(&sub->fx);
        ItemObject_FreeToPool(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    JointByName_GetMatrix(m, &self->sprite, "item_center_joint");
    Effect_KillerFire_FollowItem(sub->fx, m);
    ItemObject_TickTimers(sub->timers);
}

/* After a kart hit: rides along with that kart for the rebound, then hits
 * it if it struck directly and shatters. */
static void Item_Killer2Shot_Rebound(ItemObject *self, ItemWorkCommon *sub) {
    Vec kartPos;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (sub->u00.directHit != 0) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
        }
        Item_Killer2Shot_Shatter(self, sub);
    } else {
        Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
        Mtx44_GetTranslation_RowMajor(&kartPos, sub->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->position, &kartPos, &sub->vel);
    }
}

static void Item_Killer2Shot_Shatter(ItemObject *self, ItemWorkCommon *sub) {
    ItemObject *o;

    o = ItemObject_SpawnWithAlias(ITEM_SMALL_EXPLOSION, 0xFF);
    if (o) {
        Vec3_Copy(&o->position, &self->position);
        o->common.owner = sub->owner;
        o->common.driver = sub->driver;
    }
    Item_Finish(self);
}

/* Locks on, flies at 30 (40 above 50 cc) close over the ground with its
 * fire trail (Effect_KillerFire_Init), and turns into the reaction its
 * collision gives; it can be hit by items after 3 frames. */
void Item_Killer2Shot_Fly(ItemObject *self, ItemWorkCommon *sub) {
    float speed;
    float mag;
    int collision;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = ITEMHIT_OFF;
        self->sprite.castShadow = 1;
        Item_SpawnGroundExplosionAndFX(self);
        speed = (g_ccClass == CCCLASS_50) ? 30.0f : 40.0f;
        mag = 1.0f / Vec3_Magnitude(&self->velocity);
        Vec3_Scale(mag * speed, &self->velocity, &self->velocity);
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->scale = 1.5f;
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 0;
        sub->timers[1] = 3;
        sub->fx = DrawEffect_SpawnDirect(Effect_KillerFire_Init);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->rotation.x = Vec3_ToPitch(&self->velocity);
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
        Item_HitOffKeepTarget(self, &sub->target);
        if (collision == ITEMCOLL_HIT) {
            sub->u00.directHit = 1;
        } else {
            sub->u00.directHit = 0;
        }
        if (collision != ITEMCOLL_HELD) {
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        }
        Item_React(self, ITEM_REACT_TETHER);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        Item_FlyFreeFor(self, &sub->timers[0], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[0] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (sub->timers[1] == 0 && self->hitState == ITEMHIT_OFF) {
        self->hitState = ITEMHIT_ACTIVE;
    }
    if ((int)self->hitState == ITEMHIT_HIT) {
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_ITEM_HIT);
        return;
    }
    if (Item_CheckWallCollision(self, 0, 0) != 0) {
        Item_HitOffAndStop(self);
        Item_React(self, ITEM_REACT_WALL);
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOffAndReact(self, ITEM_REACT_FELL);
    }
}

/* Off the course: fades after 10 frames. */
static void Item_Killer2Shot_Fade(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
        }
    }
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void Item_Killer2Shot_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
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
