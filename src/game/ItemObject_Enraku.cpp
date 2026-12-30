/* 0x800F091C..0x800F17F4: the smoke screen item (ITEM_ENRAKU,
 * it_b_04_enmaku.dat). */
#include "game/DegToRad.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/JointByName.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/EnrakuWork.h"
#include "game/types/Vec.h"
#include "game/ItemTracker.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/ItemFinish.h"
#include "game/ItemLeaveInline.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemReactInline.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/DrawEffectFreeInline.h"

/* Defined below. */
static void Enraku_OrbitBack(ItemObject *self, EnrakuWork *work);
static void Enraku_TetherToKart(ItemObject *self, EnrakuWork *work);
static void Enraku_SpawnAndFade(ItemObject *self, EnrakuWork *work);
static void Enraku_Fall(ItemObject *self, EnrakuWork *work);
void Item_Enraku_Held(ItemObject *self, EnrakuWork *work);

inline void EnrakuWork::KillSmoke() {
    DrawEffect_FinishAndClear(&eff);
}

/* Per-frame tick of the Enraku item. While ITEM_STATE_ACTIVE it is held or
 * flying; ITEM_STATE_REACT goes by how it stopped flying: most endings
 * spawn its hit form (ITEM_ENRAKU_HIT) and fade out, others tether it back
 * to the kart or orbit the hit kart. Its smoke cloud effect follows the
 * item's "enraku_smoke" joint. */
void Item_Tick_Enraku(ItemObject *self) {
    EnrakuWork *work = (EnrakuWork *)(self->work);

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_B_04_ENMAKU);
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->StartActiveWithPriority(ITEMPRI_LIGHT);
    case ITEM_STATE_ACTIVE:
        Item_Enraku_Held(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Enraku_SpawnAndFade(self, work);
            break;
        case ITEM_REACT_TETHER:
            Enraku_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Enraku_SpawnAndFade(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Enraku_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Enraku_SpawnAndFade(self, work);
            break;
        case ITEM_REACT_LANDED:
            Enraku_SpawnAndFade(self, work);
            break;
        case ITEM_REACT_FELL:
            Enraku_Fall(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Enraku_SpawnAndFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        work->KillSmoke();
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (work->eff != 0) {
        Vec jointPos;
        Vec drift;
        JointByName_GetWorldPosition(&jointPos, &self->sprite, "enmaku_effect_joint");
        Vec3_Subtract_DestFirst(&drift, &jointPos, &self->position);
        Vec3_Scale(1.0f / Vec3_Magnitude(&drift), &drift, &drift);
        if (self->sprite.animated) {
            work->eff->SmokeCloud_DriveSubslots(jointPos, drift, self->sprite.alpha);
        } else {
            work->eff->SmokeCloud_DriveSubslots(jointPos, drift, 0.0f);
        }
    }
    Timers_Tick(work->timers);
}

/* The Enraku item held and flying. ITEM_STEP_HELD keeps it on the kart's
 * hand joint (KARTJOINT_HAND) with a smoke cloud until it is thrown;
 * ITEM_STEP_THROWN flies it forward, homing and spinning, until a kart hit,
 * a wall, a landing or a timeout. */
void Item_Enraku_Held(ItemObject *self, EnrakuWork *work) {
    int hit;
    int landed;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            work->eff = DrawEffect_SpawnDirect(Effect_SmokeCloud_Update);
            if (work->eff != 0) {
                Vec3_Copy(&work->eff->pos, &self->position);
            }
            self->BeginFadeIn();
            self->subStep++;
        case ITEM_STEP_RUN: {
            Vec offset = { 0.0f, 1.0f, 0.0f };
            Vec rotation = { 0.0f, 0.0f, DEG_TO_RAD(-90.0f) };
            self->HoldInHandEuler(offset, rotation, ITEMHOLD_FADE_IN, 1.2f);
        }
            self->HideInFirstPerson(work->driver);
            switch (work->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->Throw(&work->launch, 1.0f, 0.0f, 0);
                break;
            case ITEM_LAUNCH_DISCARD:
                work->launch = 0;
                self->sprite.animated = 0;
                work->KillSmoke();
                self->SetState(ITEM_STATE_DONE);
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            Timers_Start(work->timers, 10);
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        self->FallAndSteer();
        Angle_TurnBy(self->rotation.x, 20.0f);
        self->EaseScale(2.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->HitOrBlockedHere(work->driver, hit);
            self->HitOffAndReact(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHit();
            return;
        }
        if (self->CheckWallCollision()) {
            self->StopAndReact(ITEM_REACT_WALL);
            return;
        }
        if (self->AdvanceFallingDrop(0.0f, &landed, 0)) {
            if (landed != 0) {
                self->StopAndReact(ITEM_REACT_LANDED);
                return;
            }
        } else {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOut(work->timers[0]);
        break;
    }
}

/* Drops its smoke, falls tumbling, and fades out after 10 frames. */
static void Enraku_Fall(ItemObject *self, EnrakuWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->timers[0] = 10;
        work->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->velocity.y += -0.1f;
    Angle_TurnBy(self->rotation.x, 20.0f);
    self->EaseScale(2.0f);
    if (work->timers[0] == 0) {
        self->FadeOut(0.05f);
    }
}

/* Leaves the swarm cloud (ITEM_ENRAKU_HIT) in its place, drops its smoke,
 * slows and fades out. */
static void Enraku_SpawnAndFade(ItemObject *self, EnrakuWork *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->LeaveMovingHit(ITEM_ENRAKU_HIT, *work);
        work->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Vec3_Scale(0.5f, &self->velocity, &self->velocity);
    self->FadeOut(0.1f);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Enraku_TetherToKart(ItemObject *self, EnrakuWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StopNoShadow();
        work->tether = 0.0f;
        work->tetherScale = self->scale;
        work->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->PullBackThenFinish(&work->tether, work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Enraku_OrbitBack(ItemObject *self, EnrakuWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->BeginOrbitHitterFor(&work->anchor, &work->timers[0], 30);
        work->KillSmoke();
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(2.0f);
    self->OrbitThenFinish(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
