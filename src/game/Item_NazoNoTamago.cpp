/* 0x8011040C..0x80111124: the mystery egg (ITEM_NAZO_NO_TAMAGO,
 * it_p_03_mystery_egg.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/HSD_JObj.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/ItemHitRegistry.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/RaceClock.h"
#include "game/ItemTicks.h"

/* The nazo no tamago (ITEM_NAZO_NO_TAMAGO, it_p_03_mystery_egg.dat), the
 * mystery egg. Held until used, then thrown; it rolls and bounces off walls,
 * steering by Item_HomingScanAndSteer (Item_NazoNoTamago_HeldThrown). On a
 * kart or an item it opens (Item_ResolveHit): a kart it struck directly
 * takes the hit and, by what the egg holds, also a teresa (ITEM_TERESA) or
 * an explosion (ITEM_BOMB_EXPLOSION). A kart that holds it off sends it
 * back; pushed, it circles the pusher; a fall or the hit registry dropping
 * it make it fall and fade. */
extern void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

static void Item_NazoNoTamago_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_NazoNoTamago_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub);

/* The egg cracks open. On a direct kart hit it hits the kart, and by
 * u00.directHit holds nothing (0), lets out a Boo (1, ITEM_TERESA) or
 * blows up (2, ITEM_BOMB_EXPLOSION). */
static inline void Item_ResolveHit(ItemObject *self, ItemWorkCommon *sub) {
    ItemObject *e;

    if (self->mode == ITEM_REACT_HIT_KART && sub->directHit != 0) {
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        switch (sub->u00.directHit) {
        case 0:
            self->sprite.SetJointVisibilityByName("item_mystery_egg_top_joint", JOBJ_HIDDEN, 1);
            break;
        case 1:
            self->sprite.SetJointVisibilityByName("item_mystery_egg_top_joint", JOBJ_HIDDEN, 1);
            e = ItemObject_SpawnWithAlias(ITEM_TERESA, 0xFF);
            if (e != 0) {
                e->variant = 1;
                Vec3_Copy(&e->position, &self->position);
                e->common.owner = sub->owner;
                e->common.driver = sub->driver;
                e->common.target = sub->target;
            }
            break;
        case 2:
            e = ItemObject_SpawnWithAlias(ITEM_BOMB_EXPLOSION, 0xFF);
            if (e != 0) {
                *(unsigned char *)&e->common.aliased =
                    sub->aliased; /* stored as a plain byte: the target reloads after it */
                e->common.aliasKind = sub->aliasKind;
                Vec3_Copy(&e->position, &self->position);
                e->common.owner = sub->owner;
                e->common.driver = sub->driver;
            }
            break;
        }
    } else {
        self->sprite.SetJointVisibilityByName("item_mystery_egg_top_joint", JOBJ_HIDDEN, 1);
    }
    Item_Finish(self);
}

/* The egg's states: held, thrown and homing; a kart hit, an item hit or a
 * push open it, a fall or a time-out make it fall and fade. */
void Item_Tick_NazoNoTamago(ItemObject *self) {
    int i;
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        sub->active = 1;
        self->sprite.Init(ITEMMODEL_IT_P_03_MYSTERY_EGG);
        self->sprite.SetJointVisibilityByName("item_mystery_egg_top_joint", JOBJ_HIDDEN, 0);
        self->sprite.SetJointVisibilityByName("item_hahen_joint", JOBJ_HIDDEN, 1);
        self->hitPriority = 3;
        self->hitState = ITEMHIT_OFF;
        {
            /* What the egg holds (u00.directHit, Item_ResolveHit): 0 only
             * the hit, 1 a teresa, 2 an explosion. In versus mode the fixed
             * sequence, in turn, else at random. */
            unsigned char tbl[9] = { 0, 2, 1, 2, 0, 1, 2, 0, 1 };

            if (g_gameMode == GAMEMODE_VS) {
                sub->u00.directHit = tbl[g_tamagoPickCursor++ % 9];
            } else {
                sub->u00.directHit = Rand_RangeIntMax(15) % 3;
            }
        }
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_NazoNoTamago_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_ResolveHit(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Item_NazoNoTamago_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_ResolveHit(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_NazoNoTamago_OrbitBack(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_TickFall(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFall(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    { self->sprite.SetTransform(self->position, self->rotation, self->scale); }
    for (i = 0; i < 4; i++) {
        ItemObject_TickTimer(&sub->timers[i]);
    }
}

/* In the hand until thrown or dropped, then flies at its target, bouncing
 * off walls (sound 0xCB), and turns into the reaction its collision gives. */
void Item_NazoNoTamago_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    Vec n;
    int landed;
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_ShowFadingIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(3.0f, 0.0f, 1.2f, self, 1);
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
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            sub->timers[0] = 900;
            ItemHitRegistry_AddEntry(self);
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            self->velocity.y += -0.1f;
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            break;
        case 2:
            break;
        }

        Item_EaseScale(self, 3.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT: {
            short alias;
            int last;
            if (self->subStep == 2) {
                last = 1;
            } else {
                last = 0;
            }
            alias = ItemAlias_HitRemapLookup(self->kind);
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), alias, !!last);
        }
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_DEFLECTED:
            if (hit == ITEMCOLL_DEFLECTED) {
                RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                RaceVoice_OnItemHeld(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_DEFLECTED && self->subStep == 1) {
                sub->homing = 0;
                Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                                self->position, self->velocity);
                Item_FlyFreeFor(self, &sub->timers[1], 5);
                break;
            }
            Item_HitOffKeepTarget(self, &sub->target);
            if (hit == ITEMCOLL_HIT) {
                sub->directHit = 1;
            } else {
                sub->directHit = 0;
            }
            if (hit != ITEMCOLL_HELD) {
                Item_React(self, ITEM_REACT_HIT_KART);
            } else {
                Item_React(self, ITEM_REACT_TETHER);
            }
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
        if (self->subStep == 1) {
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(0.2f, 0.0f, self, n, 0xCB, 2);
                self->rotation.y = Vec3_ToYaw(&self->velocity);
            }
            if (Item_AdvanceFallingDrop(self, 4.0f, &landed, 0)) {
                if (landed != 0) {
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 2);
                    Item_Stop(self);
                    self->subStep = 2;
                }
            } else {
                Item_HitOffAndReact(self, ITEM_REACT_FELL);
                return;
            }
        }
        if (ItemHitRegistry_RemoveEntry(self, (int)sub->timers[0], 0)) {
            Item_HitOff(self);
            Item_Dispose(self);
        }
        break;
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_TickFall(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != ITEM_REACT_TIMEOUT) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (self->mode == ITEM_REACT_FELL) {
        self->velocity.y += -0.1f;
    }
    if (self->mode == ITEM_REACT_FELL) {
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
    }
    Item_EaseScale(self, 3.0f);
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void Item_NazoNoTamago_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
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
static void Item_NazoNoTamago_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 3.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}
