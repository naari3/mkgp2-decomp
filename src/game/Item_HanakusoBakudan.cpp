#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/Item.h"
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
#include "game/ItemTicks.h"

static void Hanakuso_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Hanakuso_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *sub);
void Item_HanakusoBakudan_HeldAndThrown(ItemObject *self, ItemWorkCommon *sub);

void Item_Tick_HanakusoBakudan(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.InitNonLoop(0x70); /* it_o_01_hanakuso_bom.dat */
        Item_StartActiveWithPriority(self, 2);
    case ITEM_STATE_ACTIVE:
        Item_HanakusoBakudan_HeldAndThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case ITEM_REACT_TETHER:
            Hanakuso_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Hanakuso_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case ITEM_REACT_LANDED:
            Item_HanakusoBakudan_StickAndFade(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_HanakusoBakudan_StickAndFade(self, sub);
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

void Item_HanakusoBakudan_HeldAndThrown(ItemObject *self, ItemWorkCommon *sub) {
    int landed;
    int collision;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            switch (sub->launch) {
            case 1:
                sub->launch = 0;
                Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(sub->driver, 12));
                Item_InitLaunchFromKart(10.0f, 0.0f, self, &sub->anchor);
                Item_NextStep(self);
                break;
            case 2:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 12));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            self->sprite.animated = 1;
            self->sprite.alpha = 1.0f;
            self->scale = 1.0f;
            sub->timers[0] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->velocity.y += -0.05f;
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
                Item_React(self, ITEM_REACT_HIT_KART);
                return;
            }
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[0] = 5;
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[0] == 0) {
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
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
            if (landed) {
                Item_Stop(self);
                Item_HitOffAndReact(self, ITEM_REACT_LANDED);
            }
        } else {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
        }
        break;
    }
}

void Item_HanakusoBakudan_StickAndFade(ItemObject *self, ItemWorkCommon *sub) {
    float m1[4][4];
    float inv[4][4];
    float m[4][4];

    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->timers[0] = 10;
        if (sub->target) {
            Vec3_Subtract_DestFirst(&self->position, &self->position, &self->velocity);
            Mtx_TransposeToMtx44(m1, sub->target->GetKartRootMtx());
            Mtx44_Inverse_GaussJordan(inv, m1);
            Mtx44_TransformVec3(&sub->anchor, inv, self->position);
            Vec3_ScaleXZ(&sub->anchor, &sub->anchor, 6.0f * (1.0f / Vec3_HorizontalMagnitude(&sub->anchor)));
            Item_Stop(self);
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
    }
    if (sub->target == 0) {
        if (self->mode == ITEM_REACT_ITEM_HIT || self->mode == ITEM_REACT_FELL) {
            self->velocity.y += -0.1f;
        }
    } else {
        if (Kart_IsFirstPersonViewer(sub->target)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        Mtx_TransposeToMtx44(m, sub->target->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, m, sub->anchor);
    }
    Item_EaseScale(self, 1.0f);
}

static void Hanakuso_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.0f, self, &sub->u14.tether)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = ITEM_STEP_SETUP;
    }
}

/* The hanakuso bakudan (ITEM_HANAKUSO_BAKUDAN, it_o_01_hanakuso_bom.dat).
 * Held at the kart's joint 12 until used, then thrown ahead (speed 10) and
 * falling (Item_HanakusoBakudan_HeldAndThrown). On a kart it hits or on an
 * item, a wall or the ground it sticks and fades out after 10 frames
 * (Item_HanakusoBakudan_StickAndFade); a kart that holds it off sends it
 * back to its owner, and pushed it circles the pusher. */
static void Hanakuso_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 1.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.0f, 0.0f)) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = ITEM_STEP_SETUP;
    }
}
