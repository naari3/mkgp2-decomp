/* 0x800FEE8C..0x80100284: the Piranha Plant item (ITEM_PAKKUN_FLOWER,
 * it_m_03_peach_pakun.dat). */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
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
#include "game/ItemReactInline.h"

/* The pakkun flower tick addresses its joints relative to this table. */
const PaceKey g_pakkunHandPaceKeys = {
    { 0.0f, 25.0f, 40.0f, 60.0f },
    { 1.0f, 0.8f, 1.2f, 1.0f }
};

/* Defined below. */
void Item_PakkunFlower_ReturnAndAcquireTarget(ItemObject *item, PakkunFlowerWork *work);
static void PakkunFlower_FadeOut(ItemObject *self, PakkunFlowerWork *w);
void Item_PakkunFlower_LaunchAndTickStateMachine(ItemObject *self, PakkunFlowerWork *w);

/* Per-frame tick of the pakkun flower item. On spawn it allocates its partner
 * object (ITEM_PAKKUN_FLOWER_HIT) and splits the two blade joints between
 * them. State 1 is held/flying, state 2 fades it out or tethers it back to
 * the kart. Each frame the partner follows the item's top joint, scaled by
 * the spin pace. */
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
        self->sprite.flags = SPRITE_OWN_ANIM;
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
            Item_PullBackThenFinish(self, &w->tether, w->tetherScale, 0.0f, 0.0f);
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
        Matrix4_RotateZXY(m, self->rotation);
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
    if (x <= t[0]) {
        *out = v[0];
    } else if (t[3] <= x) {
        *out = v[3];
    } else {
        for (int j = 0; j < 3; j++) {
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

/* Held, flying and landed states of the pakkun flower item and its partner
 * object. Sub-state 1 holds it in the kart's hand until it is thrown,
 * sub-state 2 flies it until it lands, and sub-state 3 lets the partner spin
 * on the ground, pacing its animation along a keyframe curve, until its timer
 * runs out and the return flight starts. A kart hit or a kick on either
 * object ends the flight. */
void Item_PakkunFlower_LaunchAndTickStateMachine(ItemObject *self, PakkunFlowerWork *w) {
    Vec n;
    int kicked;
    int hit;
    int landed;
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
            Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 1.5f, self, ITEMHOLD_FADE_IN);
            self->rotation.y =
                Angle_Wrap(DEG_TO_RAD(165.0f) + Mtx_GetYawOfPosZ(w->driver->GetKartRootMtx()));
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
                    w->hand->rotation.y = DEG_TO_RAD(180.0f) + self->rotation.y;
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
            self->AddHitEntry();
        case ITEM_STEP_RUN:
            self->velocity.y += -0.1f;
            self->HomingScanAndSteer(&self->rotation.y, 1);
            self->EaseScale(4.5f);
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
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
                Item_ApplyHitImpulse(self);
                Item_Bounce(self, 1.0f, 0.1f);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                break;
            }
            if (self->CheckWallCollision(&n, 0)) {
                Item_BounceOffWall(0.2f, 0.0f, self, n, SE_ITEM_LAND, HITFX_SMALL);
            }
            if (self->AdvanceFallingDrop(0.0f, &landed, 0)) {
                if (landed != 0) {
                    SoundMgr_PlaySE_Positional(SE_ITEM_LAND, self->position, 0);
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, HITFX_SMALL);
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
                float x = w->hand->sprite.frame;
                PaceKey k = g_pakkunHandPaceKeys;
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
            Item_PakkunFlower_ReturnAndAcquireTarget(self, w);
            break;
        }
        p = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, p, DEG_TO_RAD(3.0f));
        p2 = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, p2, DEG_TO_RAD(3.0f));
        self->EaseScale(4.5f);
        switch (hit = self->CheckCollision()) {
        case ITEMCOLL_NONE:
            break;
        case ITEMCOLL_HIT:
        case ITEMCOLL_BLOCKED:
        case ITEMCOLL_DEFLECTED:
        case ITEMCOLL_NO_HIT:
            if (hit == ITEMCOLL_HIT) {
                ItemTracker_GetTargetKart(self)->CancelItem();
                self->DispatchHit(0, 0, 0);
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
            switch (hit = w->hand->CheckCollision()) {
            case ITEMCOLL_NONE:
                break;
            case ITEMCOLL_HIT:
            case ITEMCOLL_BLOCKED:
            case ITEMCOLL_DEFLECTED:
            case ITEMCOLL_NO_HIT:
                if (hit == ITEMCOLL_HIT) {
                    ItemTracker_GetTargetKart(w->hand)->CancelItem();
                    w->hand->DispatchHit(0, 0, 0);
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
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
            Item_ApplyHitImpulse(self);
            Item_Bounce(self, 1.0f, 0.1f);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        if (self->subStep == PAKKUN_SNAP && self->RemoveHitEntry(w->timers[0], 0)) {
            Item_HitOff(self);
            if (w->hand != 0) {
                ItemTracker_ReleaseLock(w->hand);
            }
            if (w->hand != 0) {
                w->hand->hitState = ITEMHIT_OFF;
            }
            Item_FreeAndClear(&w->hand);
            self->FreeToPool();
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
    Item_FallUnlessTimeout(self, -0.1f);
    self->EaseScale(4.5f);
}

/* PakkunFlowerReturnState::state. */
enum PakkunFlowerState {
    PAKKUN_IDLE = 0,
    PAKKUN_PICK = 1,
    PAKKUN_BITE = 2
};
/* flowerReturn.step in PAKKUN_PICK and in PAKKUN_BITE. */
enum PakkunPickStep { PAKKUN_PICK_START, PAKKUN_PICK_SEARCH };
enum PakkunBiteStep { PAKKUN_BITE_START, PAKKUN_BITE_TURN, PAKKUN_BITE_SNAP };

/* Pakkun flower homing state machine. PICK takes the nearest racer within
 * 300 units, BITE turns toward it (5 deg/frame) until within 100 units or
 * 30 frames, then swings back (10 deg/frame) until the tracker reports the
 * return. */
void Item_PakkunFlower_ReturnAndAcquireTarget(ItemObject *item, PakkunFlowerWork *work) {
    ItemObject *hand = work->hand;
    float bestDist;

    if (hand == 0) {
        return;
    }
    switch (hand->flowerReturn.state) {
    case PAKKUN_IDLE:
        hand->sprite.SetAnim(1, 0.0f);
        hand->flowerReturn.state++;
        hand->flowerReturn.step = 0;
    case PAKKUN_PICK: {
        switch (hand->flowerReturn.step) {
        case PAKKUN_PICK_START:
            hand->common.target = 0;
            hand->flowerReturn.step++;
        case PAKKUN_PICK_SEARCH:
            for (int i = 0; i < RACE_CONTEXT_SLOTS; i++) {
                RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
                if (slot != 0 &&
                    (slot->type == RACESLOT_KART_FIRST || slot->type == RACESLOT_KART_FIRST + 1 ||
                     slot->type == RACESLOT_KART_FIRST + 2 || slot->type == RACESLOT_KART_LAST ||
                     slot->type == RACESLOT_CPU_KART)) {
                    float m[4][4];
                    Vec pos;
                    KartDriver *kart = slot->ownerKart;

                    Mtx_TransposeToMtx44(m, kart->GetKartRootMtx());
                    Mtx44_GetTranslation_ColMajor(&pos, m);
                    float yaw = Mtx44_GetYawOfPosZ(m);
                    Angle_Wrap(Vec3_HorizontalYawTo(&pos, &hand->position) - yaw);
                    float dist = Vec3_HorizontalDistance(&hand->position, &pos);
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
    case PAKKUN_BITE: {
        Vec target;

        Mtx44_GetTranslation_RowMajor(&target, hand->common.target->GetKartRootMtx());
        float dist = Vec3_HorizontalDistance(&hand->position, &target);
        float yaw = Vec3_HorizontalYawTo(&hand->position, &target);
        switch (hand->flowerReturn.step) {
        case PAKKUN_BITE_START:
            hand->common.timers[0] = 30;
            hand->flowerReturn.step++;
        case PAKKUN_BITE_TURN:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, DEG_TO_RAD(5.0f));
            if (dist < 100.0f) {
                hand->sprite.SetAnim(2, 0.0f);
                ItemTracker_SetTrackPhase(hand, 1);
                SoundMgr_PlaySE_Positional(SE_PAKKUN_BITE, item->position, 0);
                hand->flowerReturn.step++;
            } else if (300.0f < dist || hand->common.timers[0] == 0) {
                hand->flowerReturn.state = PAKKUN_PICK;
                hand->flowerReturn.step = 0;
            }
            break;
        case PAKKUN_BITE_SNAP:
            hand->rotation.y = AngleStepTowards_Shortest(hand->rotation.y, yaw, DEG_TO_RAD(10.0f));
            if (hand->sprite.state == SPRITE_ANIM_DONE) {
                ItemTracker_SetTrackPhase(hand, 0);
                hand->flowerReturn.state = PAKKUN_IDLE;
            }
            break;
        }
        break;
    }
    }
}
