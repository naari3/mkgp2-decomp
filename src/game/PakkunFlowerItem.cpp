/* 0x800FEE8C..0x80100284: the Piranha Plant item (ITEM_PAKKUN_FLOWER,
 * it_m_03_peach_pakun.dat). */
#include "game/types/PakkunFlowerWork.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/JointByName.h"
#include "game/types/HSD_JObj.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/Vec.h"
#include "game/types/PaceKey.h"

#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemTracker.h"
#include "game/SoundMgr_SE.h"
#include "game/KartItem.h"
#include "game/speed_curves.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/ItemHitRegistry.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemAlias.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"
struct SpriteSlot;

/* The pakkun flower tick addresses its joints relative to this table. */

const PaceKey g_pakkunHandPaceKeys = {
    { 0.0f, 25.0f, 40.0f, 60.0f },
    { 1.0f, 0.8f, 1.2f, 1.0f }
};
struct KartDriver;
struct Vec;

/* Defined below. */
void Item_PakkunFlower_ReturnAndAcquireTargetTick(ItemObject *item, PakkunFlowerWork *work);
static void PakkunFlower_FadeOut(ItemObject *self, PakkunFlowerWork *w);
void Item_PakkunFlower_LaunchAndTickStateMachine(ItemObject *self, PakkunFlowerWork *w);

/* Item_Tick_PakkunFlower (0x800FFBB8): per-frame tick of the pakkun flower item.
 * On spawn it allocates its partner object (ITEM_PAKKUN_FLOWER_HIT) and splits the two
 * blade joints between them. State 1 is held/flying, state 2 fades it out
 * or tethers it back to the kart. Each frame the partner follows the
 * item's top joint, scaled by the spin pace. */
void Item_Tick_PakkunFlower(ItemObject *self) {
    PakkunFlowerWork *w = &self->pakkunFlower;
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        w->spawned = 1;
        self->sprite.Init(ITEMMODEL_IT_M_03_PEACH_PAKUN);
        self->sprite.SetJointVisibilityByName("item_hati_joint", JOBJ_HIDDEN, 0);
        self->sprite.SetJointVisibilityByName("item_flower_joint", JOBJ_HIDDEN, 1);
        self->sprite.SetMatrixSourceEnabled(1);
        w->thrown = 1;
        self->sprite.flags = 4;
        self->hitPriority = 4;
        self->hitState = ITEMHIT_OFF;
        w->hand = ItemObject_AllocFromPool(Item_Tick_Null);
        if (w->hand != 0) {
            w->hand->pakkunFlower.aliased = w->aliased;
            w->hand->common.active = 1;
            w->hand->kind = ITEM_PAKKUN_FLOWER_HIT;
            w->hand->parent = self;
            w->hand->sprite.Init(ITEMMODEL_IT_M_03_PEACH_PAKUN_56);
            w->hand->sprite.SetJointVisibilityByName("item_hati_joint", JOBJ_HIDDEN, 1);
            w->hand->sprite.SetJointVisibilityByName("item_flower_joint", JOBJ_HIDDEN, 0);
            w->hand->common.ownerSlot = w->owner.slot;
            w->hand->common.driver = w->driver;
            w->hand->hitPriority = 4;
            w->hand->hitState = ITEMHIT_OFF;
        }
        w->pace = 1.0f;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_PakkunFlower_LaunchAndTickStateMachine(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_ITEM_HIT:
            PakkunFlower_FadeOut(self, w);
            break;
        case ITEM_REACT_FELL:
            PakkunFlower_FadeOut(self, w);
            break;
        case ITEM_REACT_TETHER:
            switch (self->step) {
            case ITEM_STEP_SETUP:
                Item_StopNoShadow(self);
                w->tether = 0.0f;
                w->tetherScale = self->scale;
                if (w->hand != 0) {
                    w->hand->sprite.SetAnim(0, 0.0f);
                }
                w->pace = 1.0f;
                self->step++;
            case ITEM_STEP_RUN:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.0f, 0.0f, self, &w->tether)) {
                Item_Finish(self);
            }
            break;
        case ITEM_REACT_TIMEOUT:
            PakkunFlower_FadeOut(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_FreeAndClear(&w->hand);
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    if (w->thrown != 0) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m);
    }
    self->sprite.TickAnim();
    if (w->hand != 0) {
        JointByName_GetWorldPosition(&w->hand->position, &self->sprite, "item_top_joint");
        w->hand->scale = self->scale * w->pace;
        w->hand->sprite.alpha = self->sprite.alpha;
        w->hand->sprite.animated = self->sprite.animated;
        w->hand->sprite.SetTransform(w->hand->position, w->hand->rotation, w->hand->scale);
    }
    ItemObject_TickTimers(w->timers);
}

/* The value at x of the four-key piecewise linear curve, held at the ends. */
inline void PaceKey::Eval(float x, float *out) {
    int j;

    if (x <= t[0]) {
        *out = v[0];
    } else if (t[3] <= x) {
        *out = v[3];
    } else {
        for (j = 0; j < 3; j++) {
            if (t[j] < x && x <= t[j + 1]) {
                *out = (x - t[j]) * ((v[j + 1] - v[j]) / (t[j + 1] - t[j])) + v[j];
            }
        }
    }
}

/* The piranha plant's step after ITEM_STEP_THROWN, where it lands, and its
 * sub steps (0 is ITEM_STEP_SETUP). */
enum PakkunStep {
    PAKKUN_PLANTED = 3
};
enum PakkunPlantedSubStep {
    PAKKUN_GROW = 1, /* the hand's animation, up to 120 frames */
    PAKKUN_SNAP = 2  /* snaps at karts until its hit registry entry goes */
};

/* Item_PakkunFlower_LaunchAndTickStateMachine: held, flying and landed states of
 * the pakkun flower item and its partner object. Sub-state 1 holds it in the
 * kart's hand until it is thrown, sub-state 2 flies it until it lands, and
 * sub-state 3 lets the partner spin on the ground, pacing its animation
 * along a keyframe curve, until its timer runs out and the return flight
 * starts. A kart hit or a kick on either object ends the flight. */
void Item_PakkunFlower_LaunchAndTickStateMachine(ItemObject *self, PakkunFlowerWork *w) {
    PaceKey k;
    Vec n;
    int kicked;
    int hit;
    int landed;
    float x;
    float p;
    float p2;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            w->thrown = 0;
            if (w->hand != 0) {
                w->hand->sprite.SetAnim(0, 0.0f);
            }
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 1.5f, self, 1);
            self->rotation.y =
                Angle_Wrap(2.8797927f + Mtx44_GetYawOfPosZ_Padded(w->driver->GetKartRootMtx()));
            if (w->hand != 0) {
                w->hand->rotation.y = self->rotation.y;
            }
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.animated = 1;
                w->launch = 0;
                w->thrown = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                if (w->hand != 0) {
                    w->hand->rotation.y = 3.141592f + self->rotation.y;
                }
                Item_NextStep(self);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &w->launch);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->hitState = ITEMHIT_ACTIVE;
            if (w->hand != 0) {
                w->hand->hitState = ITEMHIT_ACTIVE;
            }
            self->sprite.castShadow = 1;
            self->subStep++;
            ItemHitRegistry_AddEntry(self);
        case ITEM_STEP_RUN:
            self->velocity.y += -0.1f;
            Item_HomingScanAndSteer(self, &self->rotation.y, 1);
            Item_EaseScale(self, 4.5f);
            kicked = 0;
            if (self->hitState == ITEMHIT_HIT) {
                kicked = 1;
            }
            if (w->hand != 0 && w->hand->hitState == ITEMHIT_HIT) {
                Vec3_Copy(&self->hitImpulse, &w->hand->hitImpulse);
                kicked = 1;
            }
            if (kicked) {
                self->hitState = ITEMHIT_OFF;
                if (w->hand != 0) {
                    w->hand->hitState = ITEMHIT_OFF;
                }
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                Item_ApplyHitImpulse(self);
                self->velocity.y = 1.0f;
                self->velocity.x *= 0.1f;
                self->velocity.z *= 0.1f;
                Item_React(self, ITEM_REACT_ITEM_HIT);
                break;
            }
            if (Item_CheckWallCollision(self, &n, 0)) {
                Item_BounceOffWall(0.2f, 0.0f, self, n, 0xAA, 1);
            }
            if (Item_AdvanceFallingDrop(self, 0.0f, &landed, 0)) {
                if (landed != 0) {
                    SoundMgr_PlaySE_Positional(0xAA, self->position, 0);
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, 1);
                    Item_Stop(self);
                    Item_NextStep(self);
                }
            } else {
                self->hitState = ITEMHIT_OFF;
                if (w->hand != 0) {
                    w->hand->hitState = ITEMHIT_OFF;
                }
                Item_React(self, ITEM_REACT_FELL);
            }
            break;
        }
        break;
    case PAKKUN_PLANTED:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            if (w->hand != 0) {
                ItemTracker_AcquireLock(w->hand);
                ItemTracker_SetTrackPhase(w->hand, 0);
            }
            w->timers[0] = 120;
            if (w->hand != 0) {
                w->hand->sprite.SetAnim(3, 0.0f);
            }
            self->subStep++;
            self->mode = 0;
        case PAKKUN_GROW:
            if (w->hand != 0) {
                x = w->hand->sprite.frame;
                k = g_pakkunHandPaceKeys;
                k.Eval(x, &w->pace);
                if (w->hand->sprite.state == SPRITE_ANIM_DONE) {
                    w->timers[0] = 0;
                }
            }
            if (w->timers[0] == 0) {
                w->timers[0] = 900;
                w->pace = 1.0f;
                if (w->hand != 0) {
                    w->hand->sprite.SetAnim(1, 0.0f);
                }
                w->hits = 0;
                self->subStep++;
            }
            break;
        case PAKKUN_SNAP:
            Item_PakkunFlower_ReturnAndAcquireTargetTick(self, w);
            break;
        }
        p = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, p, 0.052359864f);
        p2 = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, p2, 0.052359864f);
        Item_EaseScale(self, 4.5f);
        switch (hit = ItemCollision_Check(self)) {
        case ITEMCOLL_NONE:
            break;
        case ITEMCOLL_HIT:
        case ITEMCOLL_BLOCKED:
        case ITEMCOLL_DEFLECTED:
        case ITEMCOLL_NO_HIT:
            if (hit == ITEMCOLL_HIT) {
                ItemTracker_GetTargetKart(self)->CancelItem();
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            ItemTracker_SetTrackPhase(self, 1);
            break;
        case ITEMCOLL_HELD:
            Item_HitOffKeepTarget(self, &w->target);
            if (w->hand != 0) {
                ItemTracker_ReleaseLock(w->hand);
            }
            if (w->hand != 0) {
                w->hand->hitState = ITEMHIT_OFF;
            }
            Item_React(self, ITEM_REACT_TETHER);
            return;
        }
        if (w->hand != 0) {
            switch (hit = ItemCollision_Check(w->hand)) {
            case ITEMCOLL_NONE:
                break;
            case ITEMCOLL_HIT:
            case ITEMCOLL_BLOCKED:
            case ITEMCOLL_DEFLECTED:
            case ITEMCOLL_NO_HIT:
                if (hit == ITEMCOLL_HIT) {
                    ItemTracker_GetTargetKart(w->hand)->CancelItem();
                    ItemHit_Dispatch(w->hand, 0, 0, 0);
                    w->hits++;
                    if (w->hits >= 3) {
                        w->timers[0] = 0;
                    }
                }
                ItemTracker_SetTrackPhase(w->hand, 0);
                break;
            case ITEMCOLL_HELD:
                w->target = ItemTracker_GetTargetKart(w->hand);
                Item_HitOff(self);
                ItemTracker_ReleaseLock(w->hand);
                w->hand->hitState = ITEMHIT_OFF;
                Item_React(self, ITEM_REACT_TETHER);
                return;
            }
        }
        kicked = 0;
        if (self->hitState == ITEMHIT_HIT) {
            kicked = 1;
        }
        if (w->hand != 0 && w->hand->hitState == ITEMHIT_HIT) {
            Vec3_Copy(&self->hitImpulse, &w->hand->hitImpulse);
            kicked = 1;
        }
        if (kicked) {
            Item_HitOff(self);
            if (w->hand != 0) {
                ItemTracker_ReleaseLock(w->hand);
            }
            if (w->hand != 0) {
                w->hand->hitState = ITEMHIT_OFF;
            }
            SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
            Item_ApplyHitImpulse(self);
            self->velocity.y = 1.0f;
            self->velocity.x *= 0.1f;
            self->velocity.z *= 0.1f;
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        if (self->subStep == PAKKUN_SNAP && ItemHitRegistry_RemoveEntry(self, w->timers[0], 0)) {
            Item_HitOff(self);
            if (w->hand != 0) {
                ItemTracker_ReleaseLock(w->hand);
            }
            if (w->hand != 0) {
                w->hand->hitState = ITEMHIT_OFF;
            }
            Item_FreeAndClear(&w->hand);
            ItemObject_FreeToPool(self);
        }
        break;
    }
}

/* Stops the hand's animation and fades out once the fade delay is up,
 * falling unless it timed out, at 4.5 times its size. */
static void PakkunFlower_FadeOut(ItemObject *self, PakkunFlowerWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_SetFadeDelay(self, &w->timers[0]);
        if (w->hand != 0) {
            w->hand->sprite.SetAnim(0, 0.0f);
        }
        w->pace = 1.0f;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (w->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (self->mode != ITEM_REACT_TIMEOUT) {
        self->velocity.y += -0.1f;
    }
    Item_EaseScale(self, 4.5f);
}

/* Item_PakkunFlower_ReturnAndAcquireTargetTick: pakkun flower homing state
 * machine. State 1 picks the nearest racer within 300 units, state 2 turns
 * toward it (5 deg/frame) until within 100 units or 30 frames, then swings
 * back (10 deg/frame) until the tracker reports the return. */
void Item_PakkunFlower_ReturnAndAcquireTargetTick(ItemObject *item, PakkunFlowerWork *work) {
    ItemObject *hand = work->hand;
    float bestDist;

    if (hand == 0) {
        return;
    }
    switch (hand->flowerReturn.state) {
    case 0:
        hand->sprite.SetAnim(1, 0.0f);
        hand->flowerReturn.state++;
        hand->flowerReturn.step = 0;
    case 1: {
        int i;

        switch (hand->flowerReturn.step) {
        case 0:
            hand->common.target = 0;
            hand->flowerReturn.step++;
        case 1:
            for (i = 0; i < 0x80; i++) {
                RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
                if (slot != 0 &&
                    (slot->type == RACESLOT_KART_FIRST || (unsigned int)(slot->type - 1) <= 2 || slot->type == RACESLOT_CPU_KART)) {
                    float m[4][4];
                    Vec pos;
                    float yaw;
                    float dist;
                    KartDriver *kart = slot->ownerKart;

                    Mtx_TransposeToMtx44(m, kart->GetKartRootMtx());
                    Mtx44_GetTranslation_ColMajor(&pos, m);
                    yaw = Mtx44_GetYawOfPosZ(m);
                    Angle_Wrap(Vec3_HorizontalYawTo(&pos, &hand->position) - yaw);
                    dist = Vec3_HorizontalDistance(&hand->position, &pos);
                    if (dist < 300.0f && (hand->common.target == 0 || dist < bestDist)) {
                        hand->common.target = kart;
                        bestDist = dist;
                    }
                }
            }
            if (hand->common.target != 0) {
                hand->flowerReturn.state++;
                hand->flowerReturn.step = 0;
            }
            break;
        }
        break;
    }
    case 2: {
        Vec target;
        float dist;
        float yaw;

        Mtx44_GetTranslation_RowMajor(&target, hand->common.target->GetKartRootMtx());
        dist = Vec3_HorizontalDistance(&hand->position, &target);
        yaw = Vec3_HorizontalYawTo(&hand->position, &target);
        switch (hand->flowerReturn.step) {
        case 0:
            hand->common.timers[0] = 30;
            hand->flowerReturn.step++;
        case 1:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, 0.087266445f);
            if (dist < 100.0f) {
                hand->sprite.SetAnim(2, 0.0f);
                ItemTracker_SetTrackPhase(hand, 1);
                SoundMgr_PlaySE_Positional(0xAF, item->position, 0);
                hand->flowerReturn.step++;
            } else if (300.0f < dist || hand->common.timers[0] == 0) {
                hand->flowerReturn.state = 1;
                hand->flowerReturn.step = 0;
            }
            break;
        case 2:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, 0.17453289f);
            if (hand->sprite.state == SPRITE_ANIM_DONE) {
                ItemTracker_SetTrackPhase(hand, 0);
                hand->flowerReturn.state = 0;
            }
            break;
        }
        break;
    }
    }
}
