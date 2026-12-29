/* 0x800ED010..0x800EE120: the Dossun (Thwomp) item (ITEM_DOSSUN,
 * it_n_05_dosn.dat). */
#include "game/DegToRad.h"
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
static void Dossun_TetherToKart(ItemObject *self, DossunWork *w);
void Item_Dossun_Drop(ItemObject *self, DossunWork *w);
void Item_Dossun_HeldOrFly(ItemObject *self, DossunWork *w);

/* Per-frame tick of the Dossun (Thwomp) item. State 1 is held/flying, state 2
 * dispatches on the drop sub-state, sub-state 3 reels the item back to the
 * kart's teresa joint (KARTJOINT_TERESA) before it is retired. */
void Item_Tick_Dossun(ItemObject *self) {
    DossunWork *w = (DossunWork *)(self->work);

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        w->active = 1;
        self->sprite.Init(ITEMMODEL_IT_N_05_DOSN);
        self->sprite.SetMatrixSourceEnabled(1);
        w->buildMtx = 1;
        self->StartActiveWithPriority(4);
    case ITEM_STATE_ACTIVE:
        Item_Dossun_HeldOrFly(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_ITEM_HIT:
            Item_Dossun_Drop(self, w);
            break;
        case ITEM_REACT_FELL:
            Item_Dossun_Drop(self, w);
            break;
        case ITEM_REACT_HIT_KART:
            Item_Dossun_Drop(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_Dossun_Drop(self, w);
            break;
        case ITEM_REACT_TETHER:
            Dossun_TetherToKart(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }

    self->Move();
    if (w->buildMtx) {
        float m[4][4];
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_RotateZXY(m, self->rotation);
        Mtx44_Translate(m, m, self->position);
        self->sprite.SetMatrix(m);
    }
    DrawEffect_TickTimers(w->timers);
}

static float Dossun_ClampPitch(float p) {
    if (DEG_TO_RAD(10.0f) < Math_FAbs(p)) {
        p = DEG_TO_RAD(10.0f) * (p / Math_FAbs(p));
    }
    return p;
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

/* The Dossun's active state (DossunStep). An item that hits it while it
 * rises sends it into the drop reaction, as does rising off the ground. */
void Item_Dossun_HeldOrFly(ItemObject *self, DossunWork *w) {
    Vec n;
    Vec p;
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            w->buildMtx = 0;
            self->BeginFadeIn();
            self->sprite.SetAnim(DOSSUNANIM_HELD);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(-1.0f, DEG_TO_RAD(165.0f), 1.0f, self, ITEMHOLD_FADE_IN);
            self->HideInFirstPerson(w->driver);
            switch (w->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.animated = 1;
                w->launch = 0;
                w->buildMtx = 1;
                Item_InitLaunchFromKart(1.0f, 0.0f, self, 0);
                self->NextStep(); /* DOSSUN_RISE */
                break;
            case ITEM_LAUNCH_DISCARD:
                self->Discard(&w->launch);
                break;
            }
            break;
        }
        break;
    case DOSSUN_RISE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->hitState = ITEMHIT_ACTIVE;
            self->sprite.castShadow = 1;
            w->timers[0] = 10;
            ItemObject_GetGroundTypeAt(self->position, &w->groundY);
            w->height = 0.0f;
            self->subStep++;
        case DOSSUN_RISE_DIP:
            self->velocity.y += -0.1f;
            if (w->timers[0] == 0) {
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
        if (self->CheckWallCollision(&n)) {
            Item_BounceOffWall(0.2f, 0.0f, self, n, SE_ITEM_LAND, HITFX_LARGE);
        }
        Vec3_Add_DestFirst(&p, &self->position, &self->velocity);
        if (ItemObject_GetGroundTypeAt(p, &gy)) {
            self->position.y += gy - w->groundY;
            w->groundY = gy;
            if (p.y < gy && self->velocity.y < 0.0f) {
                self->velocity.y = 0.0f;
            }
        }
        w->height += self->velocity.y;
        if (60.0f < w->height) {
            self->velocity.x = 0.0f;
            self->velocity.z = 0.0f;
            if (ItemObject_GetGroundTypeAt(self->position, &w->groundY)) {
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
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            w->yaw = Vec3_ToYaw(&w->dir);
            w->timers[0] = 900;
            self->AddHitEntry();
            self->subStep = DOSSUN_STOMP_FALL;
            self->mode = ITEM_STEP_SETUP;
        case DOSSUN_STOMP_FALL:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                w->landed = 0;
                w->hitKart = 0;
                w->stopped = 0;
                self->sprite.SetAnim(DOSSUNANIM_FALL);
                self->mode = ITEM_STEP_RUN;
            case ITEM_STEP_RUN:
                break;
            }
            if (w->stopped == 0) {
                self->velocity.y += -0.5f;
            }
            if (self->position.y + self->velocity.y < w->groundY - 3.0f || w->stopped != 0) {
                if (w->stopped == 0) {
                    SoundMgr_PlaySE_Positional(SE_HEAVY_LAND, self->position);
                    DrawEffect_ItemHitBurst_Spawn(self->position, self->velocity, HITFX_LARGE);
                    self->position.y = w->groundY - 3.0f;
                    if (w->hitKart != 0) {
                        DrawEffect *e = DrawEffect_SpawnDirect(Effect_DossunPressSpawner_Update);
                        if (e != 0) {
                            Vec3_Copy(&e->pos, &self->position);
                        }
                    }
                }
                self->velocity.y = 0.0f;
                w->landed = 1;
                if (w->hitKart == 0) {
                    self->subStep = DOSSUN_STOMP_WAIT;
                    self->mode = ITEM_STEP_SETUP;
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
                w->timers[1] = 30;
                self->mode = ITEM_STEP_RUN;
            case ITEM_STEP_RUN:
                break;
            }
            if (w->timers[1] == 0) {
                if (!self->RemoveHitEntry(w->timers[0])) {
                    self->subStep = DOSSUN_STOMP_LIFT;
                    self->mode = ITEM_STEP_SETUP;
                } else {
                    self->HitOff();
                    self->Dispose();
                    return;
                }
            }
            break;
        case DOSSUN_STOMP_LIFT:
            switch (self->mode) {
            case ITEM_STEP_SETUP:
                self->sprite.SetAnim(DOSSUNANIM_LIFT);
                self->mode = ITEM_STEP_RUN;
            case ITEM_STEP_RUN:
                break;
            }
            self->velocity.y += 0.1f;
            if (60.0f + w->groundY < self->position.y) {
                self->subStep = DOSSUN_STOMP_FALL;
                self->mode = ITEM_STEP_SETUP;
            }
            break;
        }
        self->EaseScale(5.0f);
        self->rotation.y = AngleStepForward_OrSnap(self->rotation.y, w->yaw, DEG_TO_RAD(10.0f));
        if (self->subStep == DOSSUN_STOMP_FALL || self->subStep == DOSSUN_STOMP_WAIT) {
            self->rotation.x = AngleStepTowards_Shortest(
                self->rotation.x,
                Dossun_ClampPitch(Item_ProbeForwardGroundPitch(self->position, self->rotation.y, 10.0f,
                                                               self->position.y - w->groundY)),
                DEG_TO_RAD(1.0f));
            self->rotation.z = AngleStepTowards_Shortest(
                self->rotation.z,
                Dossun_ClampPitch(Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 10.0f,
                                                               self->position.y - w->groundY)),
                DEG_TO_RAD(1.0f));
        } else {
            self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, DEG_TO_RAD(1.0f));
            self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, 0.0f, DEG_TO_RAD(1.0f));
        }
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            Item_SayHit(self, w->driver);
            if (w->landed == 0) {
                self->DispatchHit(0, &self->position, 0);
                self->HitOff();
                w->hitKart = 1;
            } else {
                self->DispatchHit(1, &self->position, 0);
                ItemTracker_SetTrackPhase(self, 1);
            }
            break;
        case ITEMCOLL_BLOCKED:
            Item_SayBlocked(self, w->driver);
        case ITEMCOLL_DEFLECTED:
            if (self->CheckCollision() == ITEMCOLL_DEFLECTED) {
                Item_SayDeflected(self, w->driver);
            }
            ItemTracker_SetTrackPhase(self, 1);
            if (w->landed == 0) {
                self->velocity.y = 0.0f;
                w->stopped = 1;
            }
            break;
        case ITEMCOLL_HELD:
            self->ReportHitKeepTarget(&w->driver, &w->target);
            self->React(ITEM_REACT_TETHER);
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

/* The Dossun's reaction (the ItemReaction in mode): step 0 finds the ground
 * (60 below for ITEM_REACT_FELL), step 1 waits until the item has fallen to
 * it (or, after a kart hit or the time-out, risen 60 above it), step 2 fades
 * it out, after 10 frames when an item hit it. */
void Item_Dossun_Drop(ItemObject *self, DossunWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        if (self->mode != ITEM_REACT_FELL) {
            ItemObject_GetGroundTypeAt(self->position, &w->groundY);
        } else {
            w->groundY = self->position.y - 60.0f;
        }
        self->step++;
    case DOSSUN_DROP_FALL:
        switch (self->mode) {
        case ITEM_REACT_ITEM_HIT:
            self->NextStep();
            break;
        case ITEM_REACT_FELL:
            if (self->position.y < w->groundY) {
                self->NextStep();
            }
            break;
        case ITEM_REACT_HIT_KART:
        case ITEM_REACT_TIMEOUT:
            if (60.0f + w->groundY < self->position.y) {
                self->NextStep();
            }
            break;
        }
        break;
    case DOSSUN_DROP_FADE:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            if (self->mode == ITEM_REACT_ITEM_HIT) {
                if (DEG_TO_RAD(90.0f) < Math_FAbs(Angle_Wrap(Vec3_ToYaw(&self->velocity) -
                                                                           self->rotation.y))) {
                    w->spinDir = -1.0f;
                } else {
                    w->spinDir = 1.0f;
                }
            }
            switch (self->mode) {
            case ITEM_REACT_ITEM_HIT:
                w->timers[0] = 10;
                break;
            case ITEM_REACT_FELL:
                w->timers[0] = 0;
                break;
            case ITEM_REACT_HIT_KART:
                w->timers[0] = 0;
                break;
            case ITEM_REACT_TIMEOUT:
                w->timers[0] = 0;
                break;
            }
            self->subStep++;
            break;
        case ITEM_STEP_RUN:
            break;
        }
        if (w->timers[0] == 0) {
            if (self->FadeStep(0.1f)) {
                self->Finish();
                return;
            }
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
        self->rotation.x = Angle_Wrap(DEG_TO_RAD(2.0f) * w->spinDir + self->rotation.x);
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

/* A plain static helper of Item_Tick_Dossun, inlined there:
 * defined here, its constants open the unit's pool. */
static void Dossun_TetherToKart(ItemObject *self, DossunWork *w) {
    self->ReturnToOwner(&w->groundY, &w->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}
