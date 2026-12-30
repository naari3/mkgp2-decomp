/* The Piranha Plant item (ITEM_PAKKUN_FLOWER, it_m_03_peach_pakun.dat). */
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
#include "game/types/ScaleCurve4.h"

#include "game/clGame.h"
#include "game/RaceContext.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemTracker.h"
#include "game/SoundMgr_SE.h"
#include "game/KartItem.h"
#include "game/speed_curves.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemAlias.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"
#include "game/ItemReactInline.h"

/* The animations of the flower's model. */
enum PakkunAnim {
    PAKKUNANIM_CLOSED = 0,
    PAKKUNANIM_IDLE = 1,
    PAKKUNANIM_BITE = 2,
    PAKKUNANIM_GROW = 3
};


/* Defined below. */
void Item_PakkunFlower_Hunt(ItemObject *self, PakkunFlowerWork *work);
static void PakkunFlower_FadeOut(ItemObject *self, PakkunFlowerWork *work);
void Item_PakkunFlower_HeldThrownPlanted(ItemObject *self, PakkunFlowerWork *work);

/* The head stops looking for karts and no longer hits. */
static inline void ReleaseHead(PakkunFlowerWork *work) {
    if (work->head != 0) {
        ItemTracker_ReleaseLock(work->head);
    }
    if (work->head != 0) {
        work->head->hitState = ITEMHIT_OFF;
    }
}

/* Closes the mouth, the head back at its normal size. */
static inline void CloseMouth(PakkunFlowerWork *work) {
    if (work->head != 0) {
        work->head->sprite.SetAnim(PAKKUNANIM_CLOSED);
    }
    work->headScale = 1.0f;
}

/* Held back by a barrier: pulled in, then gone. */
static inline void TickTether(ItemObject *self, PakkunFlowerWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        work->tether = 0.0f;
        work->tetherScale = self->scale;
        CloseMouth(work);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->PullBackThenFinish(&work->tether, work->tetherScale, 0.0f, 0.0f);
}

/* Sets up the flower as two objects with one part of the model each: this one
 * shows the pot (item_hati_joint), a second one in work->head the head
 * (item_flower_joint). Neither can hit yet. */
static inline void Spawn(ItemObject *self, PakkunFlowerWork *work) {
    work->spawned = 1;
    self->sprite.Init(ITEMMODEL_IT_M_03_PEACH_PAKUN);
    self->sprite.ShowJoint("item_hati_joint");
    self->sprite.HideJoint("item_flower_joint");
    self->sprite.SetMatrixSourceEnabled(1);
    work->thrown = 1;
    self->sprite.flags = SPRITE_OWN_ANIM;
    self->hitPriority = ITEMPRI_HEAVY;
    self->hitState = ITEMHIT_OFF;
    work->head = ItemObject_AllocFromPool(Item_Tick_Null);
    if (work->head != 0) {
        work->head->pakkunFlower.aliased = work->aliased;
        work->head->common.active = 1;
        work->head->kind = ITEM_PAKKUN_FLOWER_HIT;
        work->head->parent = self;
        work->head->sprite.Init(ITEMMODEL_IT_M_03_PEACH_PAKUN_56);
        work->head->sprite.HideJoint("item_hati_joint");
        work->head->sprite.ShowJoint("item_flower_joint");
        work->head->common.ownerSlot = work->ownerSlot;
        work->head->common.driver = work->driver;
        work->head->hitPriority = ITEMPRI_HEAVY;
        work->head->hitState = ITEMHIT_OFF;
    }
    work->headScale = 1.0f;
    self->SetState(ITEM_STATE_ACTIVE);
}

/* The piranha plant's frame: held, thrown and planted while it is active, then
 * it fades out or is pulled back to the kart. The head is an object of its own
 * (ITEM_PAKKUN_FLOWER_HIT) and sits on the stem's item_top_joint, scaled by
 * work->headScale. */
void Item_Tick_PakkunFlower(ItemObject *self) {
    PakkunFlowerWork *work = &self->pakkunFlower;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Spawn(self, work);
    case ITEM_STATE_ACTIVE:
        Item_PakkunFlower_HeldThrownPlanted(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_ITEM_HIT:
            PakkunFlower_FadeOut(self, work);
            break;
        case ITEM_REACT_FELL:
            PakkunFlower_FadeOut(self, work);
            break;
        case ITEM_REACT_TETHER:
            TickTether(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            PakkunFlower_FadeOut(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_FreeAndClear(&work->head);
        self->Dispose();
        return;
    }
    self->Move();
    if (work->thrown != 0) {
        float m[4][4];
        Matrix4_FromScale(m, self->scale);
        Matrix4_RotateZXY(m, self->rotation);
        Mtx44_Translate(m, m, self->position);
        self->sprite.SetMatrix(m);
    }
    self->sprite.TickAnim();
    if (work->head != 0) {
        JointByName_GetWorldPosition(&work->head->position, &self->sprite, "item_top_joint");
        work->head->scale = self->scale * work->headScale;
        work->head->sprite.alpha = self->sprite.alpha;
        work->head->sprite.animated = self->sprite.animated;
        work->head->sprite.SetTransform(work->head->position, work->head->rotation, work->head->scale);
    }
    Timers_Tick(work->timers);
}

/* The value at x of the four-key piecewise linear curve, held at the ends. */
inline void ScaleCurve4::Eval(float x, float *out) {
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

/* 1 when an item hit the pot or the head; a push on the head goes to the
 * whole plant. */
static inline int WasKicked(ItemObject *self, ItemObject *&head) {
    int kicked = 0;
    if (self->hitState == ITEMHIT_HIT) {
        kicked = 1;
    }
    if (head != 0 && head->hitState == ITEMHIT_HIT) {
        Vec3_Copy(&self->hitImpulse, &head->hitImpulse);
        kicked = 1;
    }
    return kicked;
}

/* No more hits for the pot and the head. */
static inline void HitOffWithHead(ItemObject *self, PakkunFlowerWork *work) {
    self->hitState = ITEMHIT_OFF;
    if (work->head != 0) {
        work->head->hitState = ITEMHIT_OFF;
    }
}

/* The piranha plant's step after ITEM_STEP_THROWN, where it lands, and its
 * sub steps (0 is ITEM_STEP_SETUP). */
enum PakkunStep {
    PAKKUN_PLANTED = 3
};
enum PakkunPlantedSubStep {
    PAKKUN_GROW = 1, /* the head's growing animation, up to 120 frames */
    PAKKUN_SNAP = 2  /* snaps at karts until its hit registry entry goes */
};

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, PakkunFlowerWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        work->thrown = 0;
        if (work->head != 0) {
            work->head->sprite.SetAnim(PAKKUNANIM_CLOSED);
        }
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 1.5f, self, ITEMHOLD_FADE_IN);
        self->rotation.y =
            Angle_Wrap(DEG_TO_RAD(165.0f) + Mtx_GetYawOfPosZ(work->driver->GetKartRootMtx()));
        if (work->head != 0) {
            work->head->rotation.y = self->rotation.y;
        }
        self->HideInFirstPerson(work->driver);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            work->launch = 0;
            work->thrown = 1;
            Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
            if (work->head != 0) {
                work->head->rotation.y = DEG_TO_RAD(180.0f) + self->rotation.y;
            }
            self->NextStep();
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        }
        break;
    }
}

/* Stands on the ground, the head growing for up to 120 frames. */
static inline void Plant(ItemObject *self, PakkunFlowerWork *work) {
    self->BeginTracking();
    if (work->head != 0) {
        ItemTracker_AcquireLock(work->head);
        ItemTracker_SetTrackPhase(work->head, 0);
    }
    work->timers[0] = 120;
    if (work->head != 0) {
        work->head->sprite.SetAnim(PAKKUNANIM_GROW);
    }
    self->NextSubStep();
}

/* A bite takes the kart's item; the third one ends the plant. */
static inline void CountBite(PakkunFlowerWork *work, int hit) {
    if (hit == ITEMCOLL_HIT) {
        ItemTracker_GetTargetKart(work->head)->CancelItem();
        work->head->DispatchHit(0, 0, 0);
        work->hits++;
        if (work->hits >= 3) {
            work->timers[0] = 0;
        }
    }
}

/* Settled on the ground: starts to hunt. */
static inline void StartHunting(ItemObject *self, PakkunFlowerWork *work) {
    if (work->timers[0] == 0) {
        work->timers[0] = 900;
        work->headScale = 1.0f;
        if (work->head != 0) {
            work->head->sprite.SetAnim(PAKKUNANIM_IDLE);
        }
        work->hits = 0;
        self->subStep++;
    }
}

/* In the hand until used, then thrown until it lands (ITEM_STEP_THROWN), then
 * planted: the head grows, its size following a curve, and hunts karts until
 * the hit registry drops it or for three bites. Karts that touch the pot lose
 * their item too; an item that hits either part knocks the plant away. */
void Item_PakkunFlower_HeldThrownPlanted(ItemObject *self, PakkunFlowerWork *work) {
    Vec normal;
    int hit;
    int landed;
    float pitch;
    float roll;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->hitState = ITEMHIT_ACTIVE;
            if (work->head != 0) {
                work->head->hitState = ITEMHIT_ACTIVE;
            }
            self->sprite.castShadow = 1;
            self->subStep++;
            self->AddHitEntry();
        case ITEM_STEP_RUN:
            self->FallAndSteer();
            self->EaseScale(4.5f);
            if (WasKicked(self, work->head)) {
                HitOffWithHead(self, work);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->ApplyHitImpulse();
                self->Bounce(1.0f, 0.1f);
                self->React(ITEM_REACT_ITEM_HIT);
                break;
            }
            if (self->CheckWallCollision(&normal)) {
                Item_BounceOffWall(0.2f, 0.0f, self, normal, SE_ITEM_LAND, HITFX_SMALL);
            }
            if (self->AdvanceFallingDrop(0.0f, &landed, 0)) {
                if (landed != 0) {
                    SoundMgr_PlaySE_Positional(SE_ITEM_LAND, self->position);
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, HITFX_SMALL);
                    self->Stop();
                    self->NextStep();
                }
            } else {
                HitOffWithHead(self, work);
                self->React(ITEM_REACT_FELL);
            }
            break;
        }
        break;
    case PAKKUN_PLANTED:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Plant(self, work);
        case PAKKUN_GROW:
            if (work->head != 0) {
                float x = work->head->sprite.frame;
                ScaleCurve4 k = {
                    { 0.0f, 25.0f, 40.0f, 60.0f },
                    { 1.0f, 0.8f, 1.2f, 1.0f }
                };
                k.Eval(x, &work->headScale);
                if (work->head->sprite.state == SPRITE_ANIM_DONE) {
                    work->timers[0] = 0;
                }
            }
            StartHunting(self, work);
            break;
        case PAKKUN_SNAP:
            Item_PakkunFlower_Hunt(self, work);
            break;
        }
        pitch = Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, pitch, DEG_TO_RAD(3.0f));
        roll = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, 0.0f);
        self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, roll, DEG_TO_RAD(3.0f));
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
            self->HitOffKeepTarget(&work->target);
            ReleaseHead(work);
            self->React(ITEM_REACT_TETHER);
            return;
        }
        if (work->head != 0) {
            switch (hit = work->head->CheckCollision()) {
            case ITEMCOLL_NONE:
                break;
            case ITEMCOLL_HIT:
            case ITEMCOLL_BLOCKED:
            case ITEMCOLL_DEFLECTED:
            case ITEMCOLL_NO_HIT:
                CountBite(work, hit);
                ItemTracker_SetTrackPhase(work->head, 0);
                break;
            case ITEMCOLL_HELD:
                work->target = ItemTracker_GetTargetKart(work->head);
                self->HitOff();
                ItemTracker_ReleaseLock(work->head);
                work->head->hitState = ITEMHIT_OFF;
                self->React(ITEM_REACT_TETHER);
                return;
            }
        }
        if (WasKicked(self, work->head)) {
            self->HitOff();
            ReleaseHead(work);
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            self->ApplyHitImpulse();
            self->Bounce(1.0f, 0.1f);
            self->React(ITEM_REACT_ITEM_HIT);
            return;
        }
        if (self->subStep == PAKKUN_SNAP && self->RemoveHitEntry(work->timers[0])) {
            self->HitOff();
            ReleaseHead(work);
            Item_FreeAndClear(&work->head);
            self->FreeToPool();
        }
        break;
    }
}

/* Closes the mouth and fades out once the fade delay is up, falling unless it
 * timed out, at 4.5 times its size. */
static void PakkunFlower_FadeOut(ItemObject *self, PakkunFlowerWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->SetFadeDelay(&work->timers[0]);
        CloseMouth(work);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->FallUnlessTimeout(-0.1f);
    self->EaseScale(4.5f);
}

/* PakkunFlowerHunt::state. */
enum PakkunFlowerState {
    PAKKUN_IDLE = 0,
    PAKKUN_PICK = 1,
    PAKKUN_BITE = 2
};

/* flowerHunt.step in PAKKUN_PICK and in PAKKUN_BITE. */
enum PakkunPickStep { PAKKUN_PICK_START, PAKKUN_PICK_SEARCH };
enum PakkunBiteStep { PAKKUN_BITE_START, PAKKUN_BITE_TURN, PAKKUN_BITE_SNAP };

/* Turns to the kart; bites within 100, lets it go beyond 300. */
static inline void TurnToBite(ItemObject *self, float yaw, float dist, ItemObject *head) {
    head->rotation.y = AngleStepTowards_Shortest(head->rotation.y, yaw, DEG_TO_RAD(5.0f));
    if (dist < 100.0f) {
        head->sprite.SetAnim(PAKKUNANIM_BITE);
        ItemTracker_SetTrackPhase(head, 1);
        SoundMgr_PlaySE_Positional(SE_PAKKUN_BITE, self->position);
        head->flowerHunt.step++;
    } else if (300.0f < dist || head->common.timers[0] == 0) {
        head->flowerHunt.state = PAKKUN_PICK;
        head->flowerHunt.step = PAKKUN_PICK_START;
    }
}

/* The planted head: PICK takes the nearest racer within 300 units. BITE turns
 * to it (5 degrees a frame) and snaps once it is within 100; if it gets beyond
 * 300, or after 30 frames, it picks again. While it snaps it can hit (track
 * phase 1) and keeps turning, 10 degrees a frame, until the animation ends. */
void Item_PakkunFlower_Hunt(ItemObject *self, PakkunFlowerWork *work) {
    ItemObject *head = work->head;
    float bestDist;

    if (head == 0) {
        return;
    }
    switch (head->flowerHunt.state) {
    case PAKKUN_IDLE:
        head->sprite.SetAnim(PAKKUNANIM_IDLE);
        head->flowerHunt.state++;
        head->flowerHunt.step = PAKKUN_PICK_START;
    case PAKKUN_PICK: {
        switch (head->flowerHunt.step) {
        case PAKKUN_PICK_START:
            head->common.target = 0;
            head->flowerHunt.step++;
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

                    kart->GetRootMatrix44(m, &pos);
                    Angle_Wrap(Vec3_HorizontalYawTo(&pos, &head->position) - Mtx44_GetYawOfPosZ(m));
                    float dist = Vec3_HorizontalDistance(&head->position, &pos);
                    if (dist < 300.0f && (head->common.target == 0 || dist < bestDist)) {
                        head->common.target = kart;
                        bestDist = dist;
                    }
                }
            }
            if (head->common.target != 0) {
                head->flowerHunt.state++;
                head->flowerHunt.step = PAKKUN_BITE_START;
            }
            break;
        }
        break;
    }
    case PAKKUN_BITE: {
        Vec target;

        head->common.target->GetRootPosition(&target);
        float dist = Vec3_HorizontalDistance(&head->position, &target);
        float yaw = Vec3_HorizontalYawTo(&head->position, &target);
        switch (head->flowerHunt.step) {
        case PAKKUN_BITE_START:
            head->common.timers[0] = 30;
            head->flowerHunt.step++;
        case PAKKUN_BITE_TURN:
            TurnToBite(self, yaw, dist, head);
            break;
        case PAKKUN_BITE_SNAP:
            head->rotation.y = AngleStepTowards_Shortest(head->rotation.y, yaw, DEG_TO_RAD(10.0f));
            if (head->sprite.state == SPRITE_ANIM_DONE) {
                ItemTracker_SetTrackPhase(head, 0);
                head->flowerHunt.state = PAKKUN_IDLE;
            }
            break;
        }
        break;
    }
    }
}
