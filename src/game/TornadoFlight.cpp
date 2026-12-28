/* Homing child, flight and held tornado states. */
#include "game/ItemDispose.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemFinish.h"
#include "game/ItemTimer.h"
#include "game/ItemMotionInline.h"
#include "game/types/HSD_JObj.h"
#include "game/Item.h"
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/ItemObjectManager.h"
#include "game/speed_curves.h"
#include "game/ItemStateInline.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemTracker.h"
#include "game/GameIds.h"
#include "game/ItemAlias.h"
#include "game/clGame.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectCallbacks.h"
#include "game/types/math_fns.h"
#include "game/ItemTicks.h"

/* Held and thrown tornadoes keep TORNADO_CHILDREN child sprites in the
 * common child slot and the two slots that follow it. */
enum { TORNADO_CHILDREN = 3 };
union TornadoFlightWork {
    ItemWorkCommon common;
    struct {
        unsigned char finished;
        unsigned char pad01[0x17];
        float scaleStep;
        float phase;
        float widthScale;
        unsigned char pad24[0x1c];
        Vec previousTargetPosition;
        unsigned char *fx;
        unsigned char pad50[12];
        ItemObject *children[TORNADO_CHILDREN];
    } tornado;
};

/* Defined below. */
void Item_Tornado_HomingChildTick(ItemObject *self);
static void TornadoFlight_TetherToKart(ItemObject *self, TornadoFlightWork *sub);
static void TornadoFlight_Shrink(ItemObject *self, TornadoFlightWork *sub);
void Item_Tornado_LockOnHomingTick(ItemObject *self, ItemWorkCommon *work);
void Item_Tornado_FlightTick(ItemObject *self);

/* The sub steps of the tornado's flight, and the steps of its two endings
 * (0 is ITEM_STEP_SETUP in both). */
enum TornadoFlightSubStep {
    TORNADO_DROP = 1,     /* falls to the ground */
    TORNADO_ON_GROUND = 2 /* grows and runs at its target */
};
enum TornadoEndStep {
    TORNADO_SHRINK = 1, /* fades out, or shrinks into the kart's teresa joint (KARTJOINT_TERESA) */
    TORNADO_HIDDEN = 2  /* invisible, done 120 frames later */
};

/* The three funnel sprites orbit the hand joint until the item is launched. */
void Item_Tick_TornadoHold(ItemObject *self) {
    float handMtx[4][4];
    float m[4][4];
    TornadoFlightWork *sub = (TornadoFlightWork *)&self->common;
    int i;
    ItemObject *shot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        for (i = 0; i < TORNADO_CHILDREN; i++) {
            sub->tornado.children[i] = ItemObject_AllocFromPool(Item_Tick_Null);
            if (sub->tornado.children[i] != 0) {
                sub->tornado.children[i]->sprite.Init(ITEMMODEL_TORNADO_ITEM);
                sub->tornado.children[i]->sprite.flags = 4;
                sub->tornado.children[i]->sprite.SetMatrixSourceEnabled(1);
                switch (i) {
                case 0:
                    sub->tornado.children[i]->sprite.SetJointVisibilityByName("tornado_item_trunado_item1_joint", JOBJ_HIDDEN,
                                                                              0);
                    sub->tornado.children[i]->sprite.SetJointVisibilityByName("tornado_item_trunado_item2_joint", JOBJ_HIDDEN,
                                                                              1);
                    sub->tornado.children[i]->sprite.SetJointVisibilityByName("tornado_item_tornado_item3_joint", JOBJ_HIDDEN,
                                                                              1);
                    break;
                case 1:
                    /* the target really addresses slot 0 here and slot 1 in case 2 */
                    sub->tornado.children[0]->sprite.SetJointVisibilityByName("tornado_item_trunado_item1_joint", JOBJ_HIDDEN,
                                                                              1);
                    sub->tornado.children[0]->sprite.SetJointVisibilityByName("tornado_item_trunado_item2_joint", JOBJ_HIDDEN,
                                                                              0);
                    sub->tornado.children[0]->sprite.SetJointVisibilityByName("tornado_item_tornado_item3_joint", JOBJ_HIDDEN,
                                                                              1);
                    break;
                case 2:
                    sub->tornado.children[1]->sprite.SetJointVisibilityByName("tornado_item_trunado_item1_joint", JOBJ_HIDDEN,
                                                                              1);
                    sub->tornado.children[1]->sprite.SetJointVisibilityByName("tornado_item_trunado_item2_joint", JOBJ_HIDDEN,
                                                                              1);
                    sub->tornado.children[1]->sprite.SetJointVisibilityByName("tornado_item_tornado_item3_joint", JOBJ_HIDDEN,
                                                                              0);
                    break;
                }
                sub->tornado.children[i]->common.u14.angle = 0.0f;
            }
        }
        self->sprite.alpha = 0.0f;
        self->state = ITEM_STATE_ACTIVE;
        break;
    case ITEM_STATE_ACTIVE:
        break;
    }

    Item_HideInFirstPerson(self, sub->common.driver);

    if (sub->common.launch != 0) {
        if (sub->common.launch == ITEM_LAUNCH_RELEASE) {
            shot = ItemObject_AllocFromPool(Item_Tornado_FlightTick);
            if (shot != 0) {
                shot->common.aliased = sub->common.aliased;
                shot->common.aliasKind = sub->common.aliasKind;
                Mtx44_GetTranslation_RowMajor(&shot->position,
                                              KartDriver_GetJointByIdx(sub->common.driver, KARTJOINT_HAND));
                Vec3_Copy(&shot->common.dir, &sub->common.dir);
                shot->common.owner = sub->common.owner;
                shot->common.driver = sub->common.driver;
                Item_InitLaunchFromKart(1.0f, 0.0f, shot, &sub->common.anchor);
            }
        }
        for (i = 0; i < TORNADO_CHILDREN; i++) {
            ItemObject_FreeToPool(sub->tornado.children[i]);
            sub->tornado.children[i] = 0;
        }
        Item_Dispose(self);
        return;
    }

    Mtx44_GetTranslation_RowMajor(&sub->common.anchor, KartDriver_GetJointByIdx(sub->common.driver, KARTJOINT_HAND));
    Item_BuildLocalTransformFromHandJoint(0.0f, 0.0f, 1.2f, self, 1);
    Mtx_TransposeToMtx44(handMtx, self->sprite.matrix);
    i = 0;
    for (; i < TORNADO_CHILDREN; i++) {
        if (sub->tornado.children[i] == 0) {
            continue;
        }
        switch (i) {
        case 0:
            sub->tornado.children[i]->common.u14.angle = Angle_Wrap(
                (-0.069813155f) + sub->tornado.children[i]->common.u14.angle);
            break;
        case 1:
            sub->tornado.children[i]->common.u14.angle = Angle_Wrap(
                0.13962631f + sub->tornado.children[i]->common.u14.angle);
            break;
        case 2:
            sub->tornado.children[i]->common.u14.angle = Angle_Wrap(
                0.20943946f + sub->tornado.children[i]->common.u14.angle);
            break;
        }
        Matrix4_Identity(m);
        Matrix4_PreMultiplyRotY(sub->tornado.children[i]->common.u14.angle, m, m);
        Matrix4_Multiply(m, m, handMtx);
        Mtx_TransposeFromMtx44(sub->tornado.children[i]->sprite.matrix, m);
        Mtx44_GetTranslation_ColMajor(&sub->tornado.children[i]->position, m);
        sub->tornado.children[i]->scale = self->scale;
        sub->tornado.children[i]->sprite.alpha = self->sprite.alpha;
        sub->tornado.children[i]->sprite.animated = self->sprite.animated;
        sub->tornado.children[i]->sprite.TickAnim();
    }
}

/* Thrown tornado. Three funnel sprites follow its flight, spin and fade. */
void Item_Tornado_FlightTick(ItemObject *self) {
    int j;
    TornadoFlightWork *sub;
    float phase;
    Vec scale;
    int i;

    sub = (TornadoFlightWork *)&self->common;
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->kind = ITEM_TATUMAKI_HIT;
        self->sprite.Init(ITEMMODEL_TORNADO);
        self->sprite.animated = 0;
        self->hitPriority = 5;
        self->hitState = ITEMHIT_OFF;
        sub->tornado.phase = 0.0f;
        sub->tornado.widthScale = 1.0f;
        sub->common.rollSeCh = -1;

        for (i = 0; i < TORNADO_CHILDREN; i++) {
            sub->tornado.children[i] = ItemObject_AllocFromPool(Item_Tick_Null);
            if (sub->tornado.children[i] != 0) {
                sub->tornado.children[i]->sprite.Init(ITEMMODEL_TORNADO);
                if (i == 0) {
                    sub->tornado.children[i]->sprite.SetTranslateDxDy(0.08888889f, 0.0f);
                }
                if (i == 0) {
                    sub->tornado.children[i]->sprite.SetJointVisibilityByName("tornado_tornado_joint", JOBJ_HIDDEN,
                                                                              0);
                    sub->tornado.children[i]->sprite.SetJointVisibilityByName("tornado_tornado2_joint",
                                                                              JOBJ_HIDDEN, 1);
                } else {
                    sub->tornado.children[i]->sprite.SetJointVisibilityByName("tornado_tornado_joint", JOBJ_HIDDEN,
                                                                              1);
                    sub->tornado.children[i]->sprite.SetJointVisibilityByName("tornado_tornado2_joint",
                                                                              JOBJ_HIDDEN, 0);
                }
            }
        }
        self->state = ITEM_STATE_ACTIVE;
        self->step = ITEM_STEP_SETUP;
        /* fall through */
    case ITEM_STATE_ACTIVE:
        Item_Tornado_LockOnHomingTick(self, &sub->common);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_TETHER:
            TornadoFlight_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            TornadoFlight_Shrink(self, sub);
            break;
        case ITEM_REACT_WALL:
            TornadoFlight_Shrink(self, sub);
            break;
        case ITEM_REACT_FELL:
            TornadoFlight_Shrink(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            TornadoFlight_Shrink(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:

        for (i = 0; i < TORNADO_CHILDREN; i++) {
            ItemObject_FreeToPool(sub->tornado.children[i]);
            sub->tornado.children[i] = 0;
        }
        if (sub->common.rollSeCh >= 0) {
            SoundMgr_StopSE_OrSpecial(0x82, sub->common.rollSeCh);
            sub->common.rollSeCh = -1;
        }
        ItemObject_FreeToPool(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (sub->common.rollSeCh < 0) {
        sub->common.rollSeCh = SoundMgr_FindFreeSEChannel(0x82);
        if (sub->common.rollSeCh >= 0) {
            SoundMgr_PlaySE_Positional(0x82, self->position, sub->common.rollSeCh);
        }
    } else {
        SoundMgr_PlaySE_WithChannel(0x82, self->position, sub->common.rollSeCh);
    }

    sub->tornado.phase += 0.0055555557f;
    if (1.0f < sub->tornado.phase) {
        sub->tornado.phase -= 1.0f;
    }

    j = 0;
    for (; j < TORNADO_CHILDREN; j++) {
        if (sub->tornado.children[j] == 0) {
            continue;
        }
        Vec3_Copy(&sub->tornado.children[j]->position, &self->position);
        sub->tornado.children[j]->sprite.SetPositionFromVec(sub->tornado.children[j]->position);
        phase = sub->tornado.phase;
        if (j == 2) {
            phase += 0.5f;
            if (1.0f < phase) {
                phase -= 1.0f;
            }
        }
        Vec3_Copy(&sub->tornado.children[j]->rotation, &self->rotation);
        switch (j) {
        case 0:
            sub->tornado.children[j]->rotation.y =
                Angle_Wrap(-12.566368f * phase + sub->tornado.children[j]->rotation.y);
            break;
        case 1:
            sub->tornado.children[j]->rotation.y =
                Angle_Wrap(25.132736f * phase + sub->tornado.children[j]->rotation.y);
            break;
        case 2:
            sub->tornado.children[j]->rotation.y =
                Angle_Wrap(25.132736f * phase + sub->tornado.children[j]->rotation.y);
            break;
        }
        sub->tornado.children[j]->sprite.SetRotationQuatFromVec(sub->tornado.children[j]->rotation);
        sub->tornado.children[j]->scale = self->scale;
        scale.y = sub->tornado.children[j]->scale;
        scale.x = scale.z = scale.y * sub->tornado.widthScale;
        if (j != 0) {
            scale.y *= (0.8f * phase + 0.2f);
        }
        sub->tornado.children[j]->sprite.SetScaleXYZ(scale.x, scale.y, scale.z);
        sub->tornado.children[j]->sprite.alpha = self->sprite.alpha;
        if (j != 0) {
            float k = sinf(0.017453289f * (360.0f * phase + 270.0f));
            sub->tornado.children[j]->sprite.alpha *= (1.0f + k) / 2.0f;
        }
    }

    ItemObject_TickTimers(sub->common.timers);
}

/* The tornado's flight: fades in and runs at its target for 300 frames; a
 * kart it hits gets a Item_Tornado_HomingChildTick that carries the kart along
 * with it. */
void Item_Tornado_LockOnHomingTick(ItemObject *self, ItemWorkCommon *work) {
    int landed;
    float groundY;
    ItemObject *child;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->step = (unsigned char)self->step + 1;
        self->subStep = 0;
        /* fall through */
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOn(self);
            work->timers[0] = 300;
            work->timers[1] = 0;
            work->timers[2] = 0;
            self->sprite.alpha = 0.0f;
            self->scale = 0.1f;
            self->subStep++;
            /* fall through */
        case TORNADO_DROP:
            self->velocity.y += (-0.6f);
            break;
        case TORNADO_ON_GROUND:
            Item_EaseScale(self, 1.0f);
            Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 12.0f : 17.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        switch (ItemCollision_Check(self)) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(work->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
            ItemHit_Dispatch(self, 0, 0, 0);
            child = ItemObject_AllocFromPool(Item_Tornado_HomingChildTick);
            if (child != 0) {
                ((TornadoFlightWork *)&child->common)->tornado.children[0] = self;
                child->common.driver = ItemTracker_GetTargetKart(self);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(work->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[2] = 5;
            break;
        case ITEMCOLL_HELD:
            RaceVoice_OnItemHeld(work->driver, ItemTracker_GetTargetKart(self));
            work->target = ItemTracker_GetTargetKart(self);
            Item_HitOff(self);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_TETHER;
            return;
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(work->driver, ItemTracker_GetTargetKart(self));
            /* fall through */
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (work->timers[2] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_ITEM_HIT;
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0) != 0) {
            Item_HitOff(self);
            Vec3_Set(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_WALL;
            return;
        }
        if (Item_AdvanceFallingDrop(self, 0.0f, &landed, &groundY) != 0) {
            if (landed != 0 || self->subStep == TORNADO_ON_GROUND) {
                self->position.y = groundY;
                self->velocity.y = 0.0f;
                if (work->timers[1] == 0) {
                    DrawEffect_ItemHitOriented_Spawn(self->position, self->velocity, 3);
                    DrawEffect_ItemHitFx_Spawn(self->position, self);
                    work->timers[1] = 3;
                }
                if (self->subStep == TORNADO_DROP) {
                    self->subStep = TORNADO_ON_GROUND;
                }
            }
        } else {
            Item_HitOff(self);
            Vec3_Set(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_FELL;
            return;
        }
        if (work->timers[0] == 0) {
            Item_HitOff(self);
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = ITEM_REACT_TIMEOUT;
        }
        break;
    }
}

/* Hit by an item, against a wall, off the course or out of time: slows and
 * spreads as it fades out, and is gone 120 frames later. */
static void TornadoFlight_Shrink(ItemObject *self, TornadoFlightWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->tornado.scaleStep = 0.2f;
        self->step++;
        /* fall through */
    case TORNADO_SHRINK:
        if (Item_FadeStep(self, 0.05f)) {
            self->sprite.alpha = 0.0f;
            sub->common.timers[0] = 0x78;
            self->step = self->step + 1;
            break;
        }
        Vec3_Scale(0.9f, &self->velocity, &self->velocity);
        if (Item_AdvanceFallingDrop(self, 0.0f, 0, 0) != 0) {
            self->velocity.y += -0.6f;
        } else {
            self->velocity.y = 0.0f;
        }
        sub->tornado.scaleStep *= 0.8f;
        sub->tornado.widthScale += sub->tornado.scaleStep;
        break;
    case TORNADO_HIDDEN:
        if (sub->common.timers[0] == 0) {
            Item_SetState(self, ITEM_STATE_DONE);
        }
        break;
    }
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's teresa joint (KARTJOINT_TERESA), and the target gets the item. */
static void TornadoFlight_TetherToKart(ItemObject *self, TornadoFlightWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(self);
        sub->common.u14.tether = 0.0f;
        sub->tornado.scaleStep = self->scale;
        self->step++;
        /* fall through */
    case TORNADO_SHRINK:
        if (Item_AdvanceTetherToJoint13(sub->tornado.scaleStep, 0.0f, 0.0f, self, &sub->common.u14.tether) !=
            0) {
            self->sprite.alpha = 0.0f;
            sub->common.timers[0] = 0x78;
            self->step = self->step + 1;
        }
        break;
    case TORNADO_HIDDEN:
        if (sub->common.timers[0] == 0) {
            Item_SetState(self, ITEM_STATE_DONE);
        }
        break;
    }
}

/* HoldTick addresses the five joint names relative to the start of this pool. */
static void Tornado_SetBusPosition(float *v, float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Carries the caught kart with the tornado (through the kart's item bus
 * position) until ITEMFX_ITEM_HIT ends or the tornado is done. */
void Item_Tornado_HomingChildTick(ItemObject *self) {
    Vec kartPos;
    Vec prev;
    Vec moved;
    Vec toTarget;
    Vec sum;
    ItemEffectBus *ctrl;
    TornadoFlightWork *work = (TornadoFlightWork *)&self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Mtx44_GetTranslation_RowMajor(&kartPos, self->common.driver->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&self->common.anchor, &kartPos, &work->tornado.children[0]->position);
        Vec3_Copy(&work->tornado.previousTargetPosition, &work->tornado.children[0]->position);
        work->tornado.finished = 0;
        self->state++;
        break;
    case ITEM_STATE_ACTIVE:
        break;
    }
    ctrl = self->common.driver->itemBus;
    if (!ctrl->HasFlag(ITEMFX_ITEM_HIT)) {
        work->tornado.finished = 1;
    }
    Vec3_Copy(&prev, &self->common.anchor);
    if (Item_AdvanceTrackedHomingState(work->tornado.children[0], &self->common.anchor, 1.0f) != 0) {
        work->tornado.finished = 1;
    }
    Vec3_Subtract_DestFirst(&moved, &self->common.anchor, &prev);
    Vec3_Subtract_DestFirst(&toTarget, &work->tornado.children[0]->position,
                            &work->tornado.previousTargetPosition);
    Vec3_Add_DestFirst(&sum, &moved, &toTarget);
    Tornado_SetBusPosition(ctrl->position, sum.x, sum.y, sum.z);
    Vec3_Copy(&work->tornado.previousTargetPosition, &work->tornado.children[0]->position);
    if (work->tornado.finished != 0) {
        ItemObject_FreeToPool(self);
    }
}
