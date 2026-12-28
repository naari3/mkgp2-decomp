#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/ItemObject.h"
#include "game/types/BombWork.h"
#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/DrawEffectItemFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/Item.h"
#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemObjectManager.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTicks.h"

/* BombItem_TickActive (0x800F6F54): held and flying states of the bomb
 * item. Sub-state 1 holds it in the character's hand until it is thrown,
 * sub-state 2 flies it forward with homing, bounces it off walls and
 * leaves the flying state on a kart hit, a landing or a timeout. */

static const Vec sHeldOffset = { 0.0f, -1.0f, -2.5f };
static const Vec sHeldRotation = { -0.5235987f, 2.8797927f, 0.0f };
struct SpriteSlot;
struct KartDriver;
struct Vec;

extern void BombItem_TickActive(ItemObject *, BombWork *);

static void BombItem_OrbitBack(ItemObject *item, ItemWorkCommon *work);
static void BombItem_TetherToKart(ItemObject *item, ItemWorkCommon *work);
static void BombItem_UpdateFade(ItemObject *item, ItemWorkCommon *work);

void BombItem_Update(ItemObject *item) {
    ItemWorkCommon *work = &item->common;
    ItemObject *spawn;
    Vec joint;
    switch (item->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        item->sprite.InitNonLoop(0x4D); /* it_o_05_bom_hei.dat */
        item->sprite.flags = 4;
        Item_StartActiveWithPriority(item, 3);
        /* fall through */
    case ITEM_STATE_ACTIVE:
        BombItem_TickActive(item, (BombWork *)work);
        break;
    case ITEM_STATE_REACT:
        switch (item->mode) {
        case ITEM_REACT_HIT_KART:
            spawn = ItemObject_SpawnWithAlias(ITEM_BOMB_EXPLOSION, 0xFF);
            if (spawn) {
                spawn->common.aliased = work->aliased;
                spawn->common.aliasKind = work->aliasKind;
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = work->owner;
                spawn->common.driver = work->driver;
            }
            Item_Finish(item);
            break;
        case ITEM_REACT_TETHER:
            BombItem_TetherToKart(item, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            spawn = ItemObject_SpawnWithAlias(ITEM_BOMB_EXPLOSION, 0xFF);
            if (spawn) {
                spawn->common.aliased = work->aliased;
                spawn->common.aliasKind = work->aliasKind;
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = work->owner;
                spawn->common.driver = work->driver;
            }
            Item_Finish(item);
            break;
        case ITEM_REACT_PUSHED:
            BombItem_OrbitBack(item, work);
            break;
        case ITEM_REACT_FELL:
            BombItem_UpdateFade(item, work);
            break;
        case ITEM_REACT_TIMEOUT:
            BombItem_UpdateFade(item, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (work->fx) {
            ((ItemObject *)work->fx)->step = 1;
        }
        work->fx = 0;
        Item_Dispose(item);
        return;
    }
    Item_Move(item);
    item->sprite.SetTransform(item->position, item->rotation, item->scale);
    item->sprite.TickAnim();
    JointByName_GetWorldPosition(&joint, &item->sprite, "item_effect_joint");
    Effect_TipSparkPair_FollowItem(work->fx, joint, item->scale, item->sprite.alpha);
    ItemObject_TickTimers(work->timers);
}

void BombItem_TickActive(ItemObject *self, BombWork *w) {
    int hit;
    int landed;
    float groundY;
    Vec n;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled_WithReseed(1);
            self->sprite.SetAnimFrameAndApplyScale(0, 0.0f);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_RenderHandheldByCharacter(self, sHeldOffset, sHeldRotation, 1, 1.0f);
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case 1:
                Item_Throw(self, &w->launch, 1.0f, 0.0f, 0);
                break;
            case 2:
                Item_Discard(self, &w->launch);
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            self->sprite.SetAnimFrameAndApplyScale(1, 0.0f);
            w->fx[0] = DrawEffect_SpawnDirect(Effect_TipSparkPair_Update);
            w->timers[0] = 900;
            w->timers[1] = 0;
            self->subStep++;
            ItemHitRegistry_AddEntry(self);
        case ITEM_STEP_RUN:
            self->velocity.y += -0.1f;
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }
        Item_EaseScale(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_DEFLECTED && self->subStep == 1) {
                w->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                Item_FlyFreeFor(self, &w->timers[1], 5);
                break;
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, &self->position, 0);
            }
            Item_HitOffAndReact(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &w->driver, &w->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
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
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(0.2f, 0.0f, self, n, 0xCB, 2);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
            if (Item_AdvanceFallingDrop(self, 0.0f, &landed, &groundY)) {
                if (landed != 0) {
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 2);
                    Item_Stop(self);
                    self->sprite.SetAnimFrameAndApplyScale(2, 0.0f);
                    if (self->subStep == 1) {
                        self->subStep = 2;
                    }
                }
            } else {
                Item_HitOffAndReact(self, ITEM_REACT_FELL);
                return;
            }
        }
        if (ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            Item_HitOff(self);
            if (w->fx[0] != 0) {
                w->fx[0]->finished = 1;
            }
            w->fx[0] = 0;
            Item_Dispose(self);
        }
        break;
    }
}

static void BombItem_UpdateFade(ItemObject *item, ItemWorkCommon *work) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        if (item->mode != ITEM_REACT_TIMEOUT) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        item->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            Item_Finish(item);
            return;
        }
    }
    Item_EaseScale(item, 2.0f);
    if (item->mode == ITEM_REACT_FELL) {
        item->velocity.y += -0.1f;
        item->rotation.x = BuildOrientationFromYaw(0.087266445f + item->rotation.x);
    }
}

static void BombItem_TetherToKart(ItemObject *item, ItemWorkCommon *work) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(item, &work->u14.tether, &work->u18.tetherScale);
        item->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.087266445f, 0.087266445f, item,
                                    &work->u14.tether)) {
        Item_Finish(item);
    }
}

/* Plain static helpers of BombItem_Update, inlined there: defined here, their
 * constants open the unit's pool. */
static void BombItem_OrbitBack(ItemObject *item, ItemWorkCommon *work) {
    switch (item->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(item, &work->anchor, &work->timers[0], 30);
        item->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(item, 2.0f);
    if (Item_OrbitAnchorKart(item, &work->anchor, work->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(item);
    }
}
