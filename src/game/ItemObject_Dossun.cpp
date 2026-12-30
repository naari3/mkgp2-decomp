/* The Dossun (Thwomp) item (ITEM_DOSSUN, it_n_05_dosn.dat). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
#include "game/MathLib.h"
#include "game/types/ItemObject.h"
#include "game/types/DossunWork.h"
#include "game/types/Vec.h"
#include "game/DrawEffectAccess.h"
#include "game/ItemObjectManager.h"
#include "game/ItemTracker.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"

#include "game/ItemFinish.h"
#include "game/Item.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectCallbacks.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemAlias.h"
#include "game/types/DrawEffect.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"

/* The animations of the Thwomp's model. */
enum DossunAnim {
    DOSSUNANIM_HELD = 0,
    DOSSUNANIM_FALL = 1,
    DOSSUNANIM_LIFT = 2
};

/* Defined below. */
static void Dossun_TetherToKart(ItemObject *self, DossunWork *work);
void Item_Dossun_Drop(ItemObject *self, DossunWork *work);
void Item_Dossun_HeldOrFly(ItemObject *self, DossunWork *work);

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, DossunWork *work) {
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        Item_Dossun_Drop(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_Dossun_Drop(self, work);
        break;
    case ITEM_REACT_HIT_KART:
        Item_Dossun_Drop(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_Dossun_Drop(self, work);
        break;
    case ITEM_REACT_TETHER:
        Dossun_TetherToKart(self, work);
        break;
    }
}

/* Per-frame tick of the Dossun (Thwomp). While ITEM_STATE_ACTIVE it is held
 * or flying; ITEM_STATE_REACT runs its reaction, or reels it back to the
 * kart's teresa joint (KARTJOINT_TERESA) before it is retired. */
void Item_Tick_Dossun(ItemObject *self) {
    DossunWork *work = (DossunWork *)(self->work);

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        work->active = 1;
        self->sprite.Init(ITEMMODEL_IT_N_05_DOSN);
        self->sprite.SetMatrixSourceEnabled(1);
        work->buildMtx = 1;
        self->StartActiveWithPriority(ITEMPRI_HEAVY);
    case ITEM_STATE_ACTIVE:
        Item_Dossun_HeldOrFly(self, work);
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }

    self->Move();
    if (work->buildMtx) {
        float m[4][4];
        self->Place(m);
    }
    Timers_Tick(work->timers);
}

static float Dossun_ClampPitch(float pitch) {
    if (DEG_TO_RAD(10.0f) < Math_FAbs(pitch)) {
        pitch = DEG_TO_RAD(10.0f) * (pitch / Math_FAbs(pitch));
    }
    return pitch;
}

/* The Dossun's (Thwomp's) steps after ITEM_STEP_HELD, and their sub steps
 * (0 is ITEM_STEP_SETUP). */
enum DossunStep {
    DOSSUN_RISE = 2,  /* thrown: homes in while it rises 60 above the ground */
    DOSSUN_STOMP = 3  /* stomps on the spot until its hit registry entry goes */
};
enum DossunRiseSubStep {
    DOSSUN_RISE_DIP = 1, /* sinks for 10 frames */
    DOSSUN_RISE_UP = 2
};
enum DossunStompSubStep {
    DOSSUN_STOMP_FALL = 1, /* slams down; a kart under it ends the item */
    DOSSUN_STOMP_WAIT = 2, /* 30 frames on the ground */
    DOSSUN_STOMP_LIFT = 3  /* back up 60, then falls again */
};

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, DossunWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        work->buildMtx = 0;
        self->BeginFadeIn();
        self->sprite.SetAnim(DOSSUNANIM_HELD);
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, -1.0f, DEG_TO_RAD(165.0f), 1.0f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->sprite.animated = 1;
            work->launch = 0;
            work->buildMtx = 1;
            Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
            self->NextStep(); /* DOSSUN_RISE */
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        }
        break;
    }
}

/* Rises to 60 above the ground, then falls again. */
static inline void LiftOff(ItemObject *self, DossunWork *work) {
    switch (self->mode) {
    case ITEM_STEP_SETUP:
        self->sprite.SetAnim(DOSSUNANIM_LIFT);
        self->mode = ITEM_STEP_RUN;
    case ITEM_STEP_RUN:
        break;
    }
    self->velocity.y += 0.1f;
    if (60.0f + work->groundY < self->position.y) {
        self->SetSubStep(DOSSUN_STOMP_FALL);
    }
}

/* The Dossun's active state (DossunStep). An item that hits it sends it
 * into the drop reaction, as does having no ground below it once it is up. */
void Item_Dossun_HeldOrFly(ItemObject *self, DossunWork *work) {
    Vec normal;
    Vec next;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case DOSSUN_RISE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->hitState = ITEMHIT_ACTIVE;
            self->sprite.castShadow = 1;
            work->timers[0] = 10;
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->height = 0.0f;
            self->subStep++;
        case DOSSUN_RISE_DIP:
            self->velocity.y += -0.1f;
            if (work->timers[0] == 0) {
                self->subStep++;
            }
            break;
        case DOSSUN_RISE_UP:
            self->velocity.y += 0.1f;
            self->velocity.x *= 0.98f;
            self->velocity.z *= 0.98f;
            break;
        }
        self->HomingScanAndSteer(0, 1);
        Angle_TurnBy(self->rotation.y, 10.0f);
        self->EaseScale(5.0f);
        if (self->hitState == ITEMHIT_HIT) {
            self->hitState = ITEMHIT_OFF;
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            self->ApplyHitImpulse();
            self->Bounce(3.0f, 0.1f);
            self->React(ITEM_REACT_ITEM_HIT);
            break;
        }
        if (self->CheckWallCollision(&normal)) {
            Item_BounceOffWall(0.2f, 0.0f, self, normal, SE_ITEM_LAND, HITFX_LARGE);
        }
        Vec3_Add_DestFirst(&next, &self->position, &self->velocity);
        if (ItemObject_GetGroundTypeAt(next, &groundY)) {
            self->RideGround(groundY, work->groundY);
            if (next.y < groundY && self->velocity.y < 0.0f) {
                self->velocity.y = 0.0f;
            }
        }
        work->height += self->velocity.y;
        if (60.0f < work->height) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            if (ItemObject_GetGroundTypeAt(self->position, &work->groundY)) {
                self->SetStep(DOSSUN_STOMP);
            } else {
                self->hitState = ITEMHIT_OFF;
                self->React(ITEM_REACT_FELL);
            }
        }
        break;
    case DOSSUN_STOMP:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->BeginTracking();
            work->yaw = Vec3_ToYaw(&work->dir);
            work->timers[0] = 900;
            self->AddHitEntry();
            self->SetSubStep(DOSSUN_STOMP_FALL);
        case DOSSUN_STOMP_FALL:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                work->landed = 0;
                work->hitKart = 0;
                work->stopped = 0;
                self->sprite.SetAnim(DOSSUNANIM_FALL);
                self->mode = ITEM_STEP_RUN;
            case ITEM_STEP_RUN:
                break;
            }
            if (work->stopped == 0) {
                self->velocity.y += -0.5f;
            }
            if (self->position.y + self->velocity.y < work->groundY - 3.0f || work->stopped != 0) {
                if (work->stopped == 0) {
                    SoundMgr_PlaySE_Positional(SE_HEAVY_LAND, self->position);
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, HITFX_LARGE);
                    self->position.y = work->groundY - 3.0f;
                    if (work->hitKart != 0) {
                        DrawEffect *press = DrawEffect_SpawnDirect(Effect_DossunPressSpawner_Update);
                        if (press != 0) {
                            Vec3_Copy(&press->pos, &self->position);
                        }
                    }
                }
                self->velocity.y = 0.0f;
                work->landed = 1;
                if (work->hitKart == 0) {
                    self->SetSubStep(DOSSUN_STOMP_WAIT);
                } else {
                    self->HitOffAndReact(ITEM_REACT_HIT_KART);
                    return;
                }
                return;
            }
            break;
        case DOSSUN_STOMP_WAIT:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                work->timers[1] = 30;
                self->mode = ITEM_STEP_RUN;
            case ITEM_STEP_RUN:
                break;
            }
            if (work->timers[1] == 0) {
                if (!self->RemoveHitEntry(work->timers[0])) {
                    self->SetSubStep(DOSSUN_STOMP_LIFT);
                } else {
                    self->HitOff();
                    self->Dispose();
                    return;
                }
            }
            break;
        case DOSSUN_STOMP_LIFT:
            LiftOff(self, work);
            break;
        }
        self->EaseScale(5.0f);
        self->rotation.y = AngleStepForward_OrSnap(self->rotation.y, work->yaw, DEG_TO_RAD(10.0f));
        if (self->subStep == DOSSUN_STOMP_FALL || self->subStep == DOSSUN_STOMP_WAIT) {
            self->rotation.x = AngleStepTowards_Shortest(
                self->rotation.x,
                Dossun_ClampPitch(Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 10.0f,
                                                               self->position.y - work->groundY)),
                DEG_TO_RAD(1.0f));
            self->rotation.z = AngleStepTowards_Shortest(
                self->rotation.z,
                Dossun_ClampPitch(Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 10.0f,
                                                               self->position.y - work->groundY)),
                DEG_TO_RAD(1.0f));
        } else {
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, DEG_TO_RAD(1.0f));
            self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, 0.0f, DEG_TO_RAD(1.0f));
        }
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
            if (work->landed == 0) {
                self->DispatchHit(0, &self->position, 0);
                self->HitOff();
                work->hitKart = 1;
            } else {
                self->DispatchHit(1, &self->position, 0);
                ItemTracker_SetTrackPhase(self, 1);
            }
            break;
        case ITEMCOLL_BLOCKED:
            self->SayBlocked(work->driver);
        case ITEMCOLL_DEFLECTED:
            /* Checked a second time (docs/notes/original_bugs.md). */
            if (self->CheckCollision() == ITEMCOLL_DEFLECTED) {
                self->SayDeflected(work->driver);
            }
            ItemTracker_SetTrackPhase(self, 1);
            if (work->landed == 0) {
                self->velocity.y = 0.0f;
                work->stopped = 1;
            }
            break;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
            self->ApplyHitImpulse();
            self->Bounce(3.0f, 0.1f);
            self->React(ITEM_REACT_ITEM_HIT);
        }
        break;
    }
}

/* The steps of the Dossun's reaction (0 is ITEM_STEP_SETUP). */
enum DossunDropStep {
    DOSSUN_DROP_FALL = 1,
    DOSSUN_DROP_FADE = 2
};

static inline void StartFade(ItemObject *self, DossunWork *work) {
    if (self->mode == ITEM_REACT_ITEM_HIT) {
        if (DEG_TO_RAD(90.0f) < Math_FAbs(Angle_Wrap(Vec3_ToYaw(&self->velocity) -
                                                                   self->rotation.y))) {
            work->spinDir = -1.0f;
        } else {
            work->spinDir = 1.0f;
        }
    }
}

/* The Dossun's reaction (the ItemReaction in mode): step 0 finds the ground
 * (60 below for ITEM_REACT_FELL), step 1 waits until the item has fallen to
 * it (or, after a kart hit or the time-out, risen 60 above it), step 2 fades
 * it out, after 10 frames when an item hit it. */
void Item_Dossun_Drop(ItemObject *self, DossunWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != ITEM_REACT_FELL) {
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        } else {
            work->groundY = self->position.y - 60.0f;
        }
        self->step++;
    case DOSSUN_DROP_FALL:
        switch (self->mode) {
        case ITEM_REACT_ITEM_HIT:
            self->NextStep();
            break;
        case ITEM_REACT_FELL:
            if (self->position.y < work->groundY) {
                self->NextStep();
            }
            break;
        case ITEM_REACT_HIT_KART:
        case ITEM_REACT_TIMEOUT:
            if (60.0f + work->groundY < self->position.y) {
                self->NextStep();
            }
            break;
        }
        break;
    case DOSSUN_DROP_FADE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            StartFade(self, work);
            switch (self->mode) {
            case ITEM_REACT_ITEM_HIT:
                work->timers[0] = 10;
                break;
            case ITEM_REACT_FELL:
                work->timers[0] = 0;
                break;
            case ITEM_REACT_HIT_KART:
                work->timers[0] = 0;
                break;
            case ITEM_REACT_TIMEOUT:
                work->timers[0] = 0;
                break;
            }
            self->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        if (work->timers[0] == 0 && self->FadeStep(0.1f)) {
            self->Finish();
            return;
        }
        break;
    }
    self->EaseScale(5.0f);
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        self->velocity.y += -0.1f;
        break;
    case ITEM_REACT_FELL:
        self->velocity.y += -0.5f;
        break;
    case ITEM_REACT_HIT_KART:
        self->velocity.y += 0.1f;
        break;
    case ITEM_REACT_TIMEOUT:
        self->velocity.y += 0.1f;
        break;
    }
    switch (self->mode) {
    case ITEM_REACT_ITEM_HIT:
        self->rotation.x = Angle_Wrap(DEG_TO_RAD(2.0f) * work->spinDir + self->rotation.x);
        break;
    case ITEM_REACT_FELL:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, DEG_TO_RAD(1.0f));
        break;
    case ITEM_REACT_HIT_KART:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, DEG_TO_RAD(1.0f));
        break;
    case ITEM_REACT_TIMEOUT:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, DEG_TO_RAD(1.0f));
        break;
    }
    self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, 0.0f, DEG_TO_RAD(1.0f));
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item.
 * Defined after its user: its constants open the unit's pool. */
static void Dossun_TetherToKart(ItemObject *self, DossunWork *work) {
    self->ReturnToOwner(&work->groundY, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}
