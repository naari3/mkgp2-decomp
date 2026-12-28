/* 0x801092B0..0x8010A384: the petit monster item (ITEM_PETIT_MONSTER,
 * it_t_01_petit_monster.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/types/HSD_JObj.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The petit monster (ITEM_PETIT_MONSTER, it_t_01_petit_monster.dat): a small
 * ghost that blinks (two eye joints, every 30 frames). Held until used, then
 * thrown (speed 5); it spins along for 300 frames at the height it started
 * at over the ground (Item_PetitMonster_HeldThrown). On a kart it rides
 * along it and, when the rebound ends, delivers the hit if it struck
 * directly, then pops up and fades (Item_PetitMonster_HitRebound). Pushed,
 * it circles the pusher; an item, a wall, a fall or its time running out
 * make it drop and fade. */
static void PetitMonster_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void PetitMonster_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *sub);
void Item_PetitMonster_HeldThrown(ItemObject *self, ItemWorkCommon *sub);

/* Hit by an item, against a wall, off the course or out of time: falls
 * (not on a time-out) and fades after 10 frames. */
static inline void Item_TickFallFade(ItemObject *self, ItemWorkCommon *sub) {
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        if (self->mode != ITEM_REACT_TIMEOUT) {
            sub->timers[1] = 10;
        } else {
            sub->timers[1] = 0;
        }
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[1] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (self->mode != ITEM_REACT_TIMEOUT) {
        self->velocity.y += -0.1f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y = self->position.y + (gy - sub->u14.groundY);
        sub->u14.groundY = gy;
    }
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    Item_EaseScale(self, 5.0f);
}

/* The ghost's states, by the reaction its flight ends in. */
void Item_Tick_PetitMonster(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_T_01_PETIT_MONSTER);
        self->hitPriority = 3;
        self->hitState = ITEMHIT_OFF;
        self->rotation.y = 0.0f;
        sub->timers[0] = 0;
        sub->u00.directHit = 0;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_PetitMonster_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_PetitMonster_HitRebound(self, sub);
            break;
        case ITEM_REACT_TETHER:
            PetitMonster_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_TickFallFade(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            PetitMonster_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_TickFallFade(self, sub);
            break;
        case ITEM_REACT_FELL:
            Item_TickFallFade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFallFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    if (sub->timers[0] == 0) {
        sub->u00.directHit ^= 1;
        if (sub->u00.directHit) {
            self->sprite.SetJointVisibilityByName("item_eye1_joint", JOBJ_HIDDEN, 0);
            self->sprite.SetJointVisibilityByName("item_eye2_joint", JOBJ_HIDDEN, 1);
        } else {
            self->sprite.SetJointVisibilityByName("item_eye1_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetJointVisibilityByName("item_eye2_joint", JOBJ_HIDDEN, 0);
        }
        sub->timers[0] = 30;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* In the hand until thrown or dropped, then spins along at its target,
 * bouncing off walls (sound 0xCB), and turns into the reaction its
 * collision gives. */
void Item_PetitMonster_HeldThrown(ItemObject *self, ItemWorkCommon *sub) {
    Vec n;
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
            Item_BuildLocalTransformFromHandJoint(0.5f, 2.8797927f, 1.6666666f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case 1:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->anchor);
                break;
            case 2:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[1] = 300;
            sub->timers[2] = 0;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        Item_AccelForClass(self, 17.0f, 22.0f);
        self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
        Item_EaseScale(self, 5.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &sub->target);
            if (hit == ITEMCOLL_HIT) {
                sub->directHit = 1;
            } else {
                sub->directHit = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &sub->driver, &sub->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.1f);
                Vec se = self->position;
                SoundMgr_PlaySE_Positional(0xCB, se, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, &n, 0)) {
            Item_BounceOffWall(0.1f, 2.0f, self, n, 0xCB, 2);
            Item_HitOffAndReact(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY)) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[1] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* After a kart hit: rides along with that kart for the rebound, hits it if
 * it struck directly (sound 0xCB), then pops up and fades. */
void Item_PetitMonster_HitRebound(ItemObject *self, ItemWorkCommon *sub) {
    Vec t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[1]);
        self->step++;
    case ITEM_STEP_RUN:
        Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
        if (sub->timers[1] == 0) {
            if (sub->directHit) {
                ItemHit_Dispatch(self, 0, 0, sub->target);
            }
            Vec pos = self->position;
            SoundMgr_PlaySE_Positional(0xCB, pos, 0);
            Item_NextStep(self);
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            sub->anchor.y = 2.0f;
            sub->anchor.x *= 0.2f;
            sub->anchor.z *= 0.2f;
            sub->timers[1] = 10;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        sub->anchor.y += -0.1f;
        Vec3_Add_DestFirst(&sub->vel, &sub->vel, &sub->anchor);
        if (sub->timers[1] == 0) {
            if (Item_FadeStep(self, 0.05f)) {
                Item_Finish(self);
                return;
            }
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&t, sub->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &t, &sub->vel);
    self->rotation.y = BuildOrientationFromYaw(0.34906578f + self->rotation.y);
    Item_EaseScale(self, 5.0f);
    if (Kart_IsFirstPersonViewer(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

static void PetitMonster_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginReturnToOwner(self, &sub->u14.tether, &sub->u18.tetherScale);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.0f, 0.34906578f, self, &sub->u14.tether)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void PetitMonster_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[1], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 5.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[1], 0.0f, 0.34906578f)) {
        Item_Finish(self);
    }
}
