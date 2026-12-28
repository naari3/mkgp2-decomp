/* 0x800F4C28..0x800F5B7C: the rolling mushrooms. ITEM_DOKU_KINOKO
 * (it_q_01_poison_kinoko.dat) and ITEM_GENKAKU_KINOKO
 * (it_q_05_magic_kinoko.dat) are held over the kart's item-set effect, then
 * thrown ahead (speed 10) and roll for 300 frames, the genkaku one homing
 * and slower. ITEM_KINOKO_HOU_2_HIT (it_f_00_dash_kinoko.dat, the dash
 * mushroom cannon's shot) starts already rolling, homing and slowing as it
 * nears its kart. A kart hit rides along with the kart and hits it
 * (DokuKinokoItem_TickReboundOrCarry); an item, a wall, a fall or the end of
 * its time make it fall and fade; pushed, it circles the pusher. */

#include "game/ItemTimer.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/Item.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
struct KartDriver;

static void DokuKinokoItem_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void DokuKinokoItem_TetherToKart(ItemObject *self, ItemWorkCommon *sub);
void DokuKinokoItem_TickReboundOrCarry(ItemObject *self, ItemWorkCommon *sub);
void DokuKinokoItem_TickHitResolve(ItemObject *self, ItemWorkCommon *sub);
void DokuKinokoItem_TickActive(ItemObject *self, ItemWorkCommon *sub);

/* The mushroom's states, by the reaction its roll ends in. */
void DokuKinokoItem_Update(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_DOKU_KINOKO:
            self->sprite.Init(ITEMMODEL_IT_Q_01_POISON_KINOKO);
            break;
        case ITEM_GENKAKU_KINOKO:
            self->sprite.Init(ITEMMODEL_IT_Q_05_MAGIC_KINOKO);
            break;
        case ITEM_KINOKO_HOU_2_HIT:
            self->sprite.Init(ITEMMODEL_IT_F_00_DASH_KINOKO);
            break;
        }
        Item_StartActiveWithPriority(self, 2);
        /* fallthrough */
    case ITEM_STATE_ACTIVE:
        DokuKinokoItem_TickActive(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            DokuKinokoItem_TickReboundOrCarry(self, sub);
            break;
        case ITEM_REACT_TETHER:
            DokuKinokoItem_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            DokuKinokoItem_TickHitResolve(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            DokuKinokoItem_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            DokuKinokoItem_TickHitResolve(self, sub);
            break;
        case ITEM_REACT_FELL:
            DokuKinokoItem_TickHitResolve(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            DokuKinokoItem_TickHitResolve(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (self->kind != ITEM_KINOKO_HOU_2_HIT) {
            ItemObject_DecrementCategoryBudget(self);
        }
        ItemObject_FreeToPool(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(sub->timers);
}

/* Held, then thrown (launch 1) or dropped (launch 2); rolls at its target,
 * bouncing off walls (sound 0xCB), and turns into the reaction its
 * collision gives. */
void DokuKinokoItem_TickActive(ItemObject *self, ItemWorkCommon *sub) {
    int collision;
    float speedCap;
    float scaleF;
    float dist;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->kind == ITEM_KINOKO_HOU_2_HIT) {
            Item_SpawnGroundExplosionAndFX(self);
            self->scale = 2.0f;
            self->sprite.alpha = 1.0f;
            self->sprite.animated = 0;
            Item_SetStep(self, 2);
            return;
        }
        self->step = (unsigned char)self->step + 1;
        self->subStep = 0;
        /* fallthrough */
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            sub->child = ItemObject_AllocItemSetEffect();
            Item_BeginFadeIn(self);
            self->subStep = (unsigned char)self->subStep + 1;
            /* fallthrough */
        case ITEM_STEP_RUN:
            Item_RenderFlyingFromKart(self, sub->child, 1, 0.5f, 2.8797927f, 1.0f);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                self->sprite.SetMatrixSourceEnabled(0);
                Item_FreeAndClear(&sub->child);
                Item_InitLaunchFromKart(10.0f, 0.0f, self, &sub->anchor);
                self->step = (unsigned char)self->step + 1;
                self->subStep = 0;
                return;
            case 2:
                sub->launch = 0;
                Item_FreeAndClear(&sub->child);
                Item_Finish(self);
                return;
            }
            Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xc));
            break;
        }
        break;
    case 2: {
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            Item_HitOnWithShadow(self);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
            sub->u14.groundY = self->position.y - sub->u14.groundY;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep = 1;
            /* fallthrough */
        case ITEM_STEP_RUN:
            break;
        }
        self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
        switch (self->kind) {
        case ITEM_DOKU_KINOKO:
            Item_AccelForClass(self, 17.0f, 22.0f);
            RaceVoice_OnItemMove(&self->position.x);
            break;
        case ITEM_GENKAKU_KINOKO:
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            Item_AccelForClass(self, 12.0f, 17.0f);
            break;
        case ITEM_KINOKO_HOU_2_HIT:
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            speedCap = 1.0f / Vec3_HorizontalMagnitude(&self->velocity);
            scaleF = speedCap * ((g_ccClass == CCCLASS_50) ? 30.0f : 40.0f);
            if (sub->homing != 0) {
                Vec kartPos;
                Mtx44_GetTranslation_RowMajor(&kartPos, sub->homing->GetKartRootMtx());
                Vec relPos = { 0.0f, 0.0f, 0.0f };
                relPos.x = kartPos.x - self->position.x;
                relPos.z = kartPos.z - self->position.z;
                dist = Vec3_HorizontalMagnitude(&relPos);
                if (dist < ((g_ccClass == CCCLASS_50) ? 30.0f : 40.0f)) {
                    scaleF = speedCap * dist;
                }
            }
            Vec3_ScaleXZ(&self->velocity, &self->velocity, scaleF);
            break;
        }
        Item_EaseScale(self, 2.0f);
        collision = ItemCollision_Check(self);
        switch (collision) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
            /* fallthrough */
        case ITEMCOLL_BLOCKED:
            if (collision == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &sub->target);
            if (collision == ITEMCOLL_HIT) {
                sub->u00.directHit = 1;
            } else {
                sub->u00.directHit = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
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
        if ((int)self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        Vec wallResult;
        if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
            Item_HitOff(self);
            Item_BounceOffWall(0.2f, 2.0f, self, wallResult, 0xcb, 2);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            Item_React(self, ITEM_REACT_WALL);
            return;
        }
        if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
            Item_HitOff(self);
            self->sprite.castShadow = 0;
            Item_React(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] != 0) {
            return;
        }
        Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        return;
    }
    }
}

static inline void DokuKinokoItem_Fall(float *v, float g) {
    *v = *v + g;
}

/* Hit by an item, against a wall, off the course or out of time: falls
 * (not on a time-out), tumbling, and fades after 10 frames. */
void DokuKinokoItem_TickHitResolve(ItemObject *self, ItemWorkCommon *sub) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        if (self->mode != ITEM_REACT_TIMEOUT) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
        }
        self->step = (unsigned char)self->step + 1;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (self->mode != ITEM_REACT_TIMEOUT) {
        DokuKinokoItem_Fall(&self->velocity.y, -0.1f);
    }
    if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0) != 0) {
        self->position.y = self->position.y + (groundY - sub->u14.groundY);
        sub->u14.groundY = groundY;
    }
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        self->rotation.x = BuildOrientationFromYaw(-0.052359864f + self->rotation.x);
        break;
    case ITEM_REACT_WALL:
        self->rotation.x = BuildOrientationFromYaw(-0.052359864f + self->rotation.x);
        break;
    case ITEM_REACT_FELL:
        self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
        break;
    case ITEM_REACT_TIMEOUT:
        self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
        break;
    }
    Item_EaseScale(self, 2.0f);
}

/* After a kart hit: rides along with that kart for the rebound, then hits
 * it if it struck directly (sound 0xCB), pops up and fades. */
void DokuKinokoItem_TickReboundOrCarry(ItemObject *self, ItemWorkCommon *sub) {
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, sub->target->GetKartRootMtx());
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_PrepareHitRebound(self, &sub->vel, &sub->anchor, &sub->timers[0]);
        self->step = (unsigned char)self->step + 1;
        /* fallthrough */
    case ITEM_STEP_RUN:
        Vec3_AddNormalizedXZ(self, &sub->vel, sub->anchor);
        if (sub->timers[0] == 0) {
            Item_SetStep(self, 2);
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            if (sub->u00.directHit != 0) {
                ItemHit_Dispatch(self, 0, &self->position, sub->target);
            }
            SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
            sub->anchor.y = 2.0f;
            sub->anchor.x *= 0.2f;
            sub->anchor.z *= 0.2f;
            sub->timers[0] = 10;
            self->subStep = (unsigned char)self->subStep + 1;
            break;
        case 1:
            break;
        }
        DokuKinokoItem_Fall(&sub->anchor.y, -0.1f);
        Vec3_Add_DestFirst(&sub->vel, &sub->vel, &sub->anchor);
        if (sub->timers[0] == 0) {
            if (Item_FadeStep(self, 0.05f)) {
                Item_Finish(self);
                return;
            }
        }
        break;
    }
    Vec3_Add_DestFirst(&self->position, &kartPos, &sub->vel);
    self->rotation.x = BuildOrientationFromYaw(0.052359864f + self->rotation.x);
    Item_EaseScale(self, 2.0f);
    Item_HideInFirstPerson(self, sub->target);
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void DokuKinokoItem_TetherToKart(ItemObject *self, ItemWorkCommon *sub) {
    int code;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        sub->u14.groundY = 0.0f;
        sub->u18.tetherScale = self->scale;
        self->step = (unsigned char)self->step + 1;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    code = Item_AdvanceTetherToJoint13(sub->u18.tetherScale, 0.087266445f, 0.087266445f, self,
                                       &sub->u14.groundY);
    if (code != 0) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void DokuKinokoItem_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    int code;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitter(self, &sub->anchor);
        sub->timers[0] = 0x1e;
        self->step = (unsigned char)self->step + 1;
        break;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    code = Item_OrbitAnchorKart(self, &sub->anchor, (int)sub->timers[0], 0.26179934f, 0.26179934f);
    if (code != 0) {
        Item_Finish(self);
    }
}
