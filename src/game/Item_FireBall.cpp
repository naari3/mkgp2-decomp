/* 0x80105CC4..0x80107040: the fire balls (ITEM_FIRE_BALL_M,
 * ITEM_FIRE_BALL_L). */
#include "game/ItemLaunchInline.h"
#include "game/ItemPlaceInline.h"
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/clGame.h"

#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/ItemAlias.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/ItemDispose.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/RandAngleInline.h"
#include "game/DrawEffectFreeInline.h"

/* The fire balls (ITEM_FIRE_BALL_M, ITEM_FIRE_BALL_L). Held until used, then
 * thrown with a glow trail; for 300 frames the ball hops along the ground
 * and bounces off walls, eight times at most, with a splash at each bounce
 * (Item_FireBall_HeldThrown). On a kart it rides along it and delivers the
 * hit at the end of the rebound (`bounces` is 1 there when it struck); a
 * blocking kart, an item or the last wall put it out with a splash; pushed,
 * it circles the pusher; a fall or its time running out make it fade on the
 * ground. */

/* What the ball did when Item_FireBall_SpawnHitSplash sprays its sparks. */
enum FireBallSplash {
    SPLASH_THROW = 0,
    SPLASH_WALL_BOUNCE = 1,
    SPLASH_GROUND_BOUNCE = 2,
    SPLASH_BLOCKED = 3, /* or rebound; this and the next two are the end bursts */
    SPLASH_ITEM_HIT = 4,
    SPLASH_WALL_END = 5,
    SPLASH_PUSHED = 6
};

/* Defined below. */
void Item_FireBall_SpawnHitSplash(ItemObject *src, ThrownItemWork *work, signed char type, float yaw);
static void Item_FireBall_OrbitBack(ItemObject *self, ThrownItemWork *work);
static void Item_FireBall_TetherToKart(ItemObject *self, ThrownItemWork *work);
static void Item_FireBall_GroundFade(ItemObject *self, ThrownItemWork *work);
void Item_FireBall_HeldThrown(ItemObject *self, ThrownItemWork *work);

/* Bursts into sparks fitting how it ended (blocked, hit by an item, or a
 * wall, facing away from it) and is gone. */
static void Item_FireBall_Finish(ItemObject *self, ThrownItemWork *work) {
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Item_FireBall_SpawnHitSplash(self, work, SPLASH_BLOCKED, 0.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_FireBall_SpawnHitSplash(self, work, SPLASH_ITEM_HIT, 0.0f);
        break;
    case ITEM_REACT_WALL:
        Item_FireBall_SpawnHitSplash(self, work, SPLASH_WALL_END, self->rotation.y);
        break;
    }
    self->Finish();
}

/* After a kart hit: bounces off that kart, hits it (when it had bounces
 * left) and bursts. */
static void Item_FireBall_Rebound(ItemObject *self, ThrownItemWork *work) {
    Vec tip;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&work->offset, &work->anchor, &work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (work->bounces) {
            self->DispatchHit(0, 0, work->target);
        }
        Item_FireBall_SpawnHitSplash(self, work, SPLASH_BLOCKED, 0.0f);
        self->Finish();
    }
    Vec3_AddNormalizedXZ(self, &work->offset, work->anchor);
    work->target->GetRootPosition(&tip);
    Vec3_Add_DestFirst(&self->position, &tip, &work->offset);
    self->EaseScale(1.2f);
}

static inline void Spawn(ItemObject *self) {
    if (self->kind == ITEM_FIRE_BALL_M) {
        self->sprite.InitBillboard(ITEMMODEL_FIREBALL_MARIO);
    } else {
        self->sprite.InitBillboard(ITEMMODEL_FIREBALL_LUIGI);
    }
}

/* A fire ball (billboard fireball_mario / fireball_luigi.dat): held and
 * thrown, bouncing along the ground; its reaction decides how it ends. It
 * pulses in size, and its glow trail follows it. */
void Item_Tick_FireBall(ItemObject *self) {
    ThrownItemWork *work = (ThrownItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Spawn(self);
        work->applyTransform = 0;
        self->sprite.SetAnim(6);
        self->sprite.SetSpeed(0.5f);
        self->hitPriority = ITEMPRI_LIGHT;
        self->hitState = ITEMHIT_OFF;
        work->frame = 0.0f;
        self->SetState(ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_FireBall_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_FireBall_Rebound(self, work);
            break;
        case ITEM_REACT_BLOCKED:
            Item_FireBall_Finish(self, work);
            break;
        case ITEM_REACT_TETHER:
            Item_FireBall_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_FireBall_Finish(self, work);
            break;
        case ITEM_REACT_PUSHED:
            Item_FireBall_OrbitBack(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_FireBall_Finish(self, work);
            break;
        case ITEM_REACT_FELL:
            Item_FireBall_GroundFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_FireBall_GroundFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        DrawEffect_FinishAndClear(&work->fx);
        self->Dispose();
        return;
    }
    self->Move();
    Angle_TurnBy(work->frame, 6.0f);
    float pulse = 0.15f * sinf(work->frame) + 1.0f;
    if (work->applyTransform == 0) {
        self->sprite.SetPositionFromVec(self->position);
        self->sprite.SetRotationQuat(0.0f, 0.0f, 0.0f);
        self->sprite.SetScaleUniform(self->scale * pulse);
    } else {
        float base[4][4];
        float scaled[4][4];
        self->GetMatrix44(base);
        Matrix4_Identity(scaled);
        Mtx44_Scale_Uniform(pulse, scaled, scaled);
        Matrix4_Multiply(base, scaled, base);
        self->sprite.SetMatrix(base);
    }
    if (work->fx != 0) {
        Vec3_Copy(&work->fx->pos, &self->position);
        work->fx->scale = self->scale;
        work->fx->slot.alpha = self->sprite.alpha;
        work->fx->slot.SetVisible(self->sprite.animated);
        work->fx->work.param[1] = self->sprite.frame / 15.0f;
    }
    Timers_Tick(work->timers);
}

/* The thrown fireball's sub steps (0 is ITEM_STEP_SETUP). */
enum FireBallSubStep {
    FIREBALL_BOUNCE = 1, /* rolls and bounces */
    FIREBALL_PAUSE = 2   /* stops for 3 frames at a bounce (with sparks) */
};

/* Holds the ball still for three frames after a bounce; its speed waits in
 * the anchor. */
static inline void Pause(ItemObject *self, ThrownItemWork *work) {
    work->timers[1] = 3;
    Vec3_Copy(&work->anchor, &self->velocity);
    self->Stop();
    self->subStep = FIREBALL_PAUSE;
}

/* Sparks in the thrower's colour follow the ball. */
static inline void StartTrail(ItemObject *self, ThrownItemWork *work) {
    work->fx = DrawEffect_SpawnDirect(Effect_GlowTrail_Update);
    if (work->fx != 0) {
        switch (self->kind) {
        case ITEM_FIRE_BALL_M:
            work->fx->variant = GLOWTRAIL_MARIO_SPARK;
            break;
        case ITEM_FIRE_BALL_L:
            work->fx->variant = GLOWTRAIL_LUIGI_SPARK;
            break;
        }
        Vec3_Set(&work->fx->slot.color, 1.0f, 1.0f, 1.0f);
    }
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, ThrownItemWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->sprite.SetMatrixSourceEnabled(1);
        work->applyTransform = 1;
        self->BeginFadeIn();
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 4.0f, 0.0f, 0.7f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->LetGo(&work->launch);
            work->applyTransform = 0;
            self->Launch(10.0f, 0.0f, work->anchor);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->anchor);
            break;
        }
        break;
    }
}

/* In the hand until thrown (ITEM_LAUNCH_RELEASE) or taken away
 * (ITEM_LAUNCH_DISCARD); thrown, it bounces on the ground and off walls up to
 * 8 times within 300 frames, with sparks at each bounce and
 * SE_FIREBALL_THROW. */
void Item_FireBall_HeldThrown(ItemObject *self, ThrownItemWork *work) {
    Vec normal;
    int landed;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        TickHeld(self, work);
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->bounces = 8;
            Timers_Start(work->timers, 300);
            work->timers[2] = 30;
            work->timers[3] = 0;
            Vec3_Copy(&work->anchor, &self->velocity);
            self->sprite.SetSpeed(1.0f);
            Item_FireBall_SpawnHitSplash(self, work, SPLASH_THROW, 0.0f);
            StartTrail(self, work);
            SoundMgr_PlaySE_Positional(SE_FIREBALL_THROW, self->position);
            self->subStep++;
        case FIREBALL_BOUNCE:
            self->velocity.y += -0.5f;
            self->RunOn();
            break;
        case FIREBALL_PAUSE:
            if (work->timers[1] == 0) {
                Vec3_Copy(&self->velocity, &work->anchor);
                self->subStep = FIREBALL_BOUNCE;
            }
            break;
        }
        self->EaseScale(1.2f);
        int hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
            self->EndHit(&work->target, &work->bounces, hit);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            self->SayBlockedHitOff(work);
            self->React(ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            work->timers[3] = 5;
            break;
        case ITEMCOLL_HELD:
            self->TetherToKart(work);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[3]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_PUSHED);
            return;
        }
        if (self->subStep == FIREBALL_BOUNCE) {
            if (self->CheckWallCollision(&normal)) {
                Item_BounceOffWall(1.0f, 0.0f, self, normal, 0, HITFX_NONE);
                self->rotation.y = Vec3_ToYaw(&normal);
                Item_UseBounce(work->bounces);
                if (work->bounces != 0) {
                    if (work->timers[2] == 0) {
                        Item_FireBall_SpawnHitSplash(self, work, SPLASH_WALL_BOUNCE, self->rotation.y);
                    }
                    if (work->timers[2] == 0) {
                        Pause(self, work);
                        return;
                    }
                } else {
                    self->Stop();
                    self->HitOffAndReact(ITEM_REACT_WALL);
                    return;
                }
            }
            self->position.y -= self->velocity.y;
            if (self->AdvanceFallingDrop(0.6f, &landed, &groundY)) {
                self->position.y += self->velocity.y;
                self->RideGround(groundY, work->groundY);
                if (self->position.y < 0.6f * self->scale + groundY) {
                    self->position.y = 0.6f * self->scale + groundY;
                    self->velocity.y = 4.0f;
                    if (work->timers[2] == 0) {
                        Item_FireBall_SpawnHitSplash(self, work, SPLASH_GROUND_BOUNCE, 0.0f);
                    }
                    if (work->timers[2] == 0) {
                        Pause(self, work);
                        return;
                    }
                }
            } else {
                self->position.y += self->velocity.y;
                self->HitOffAndReact(ITEM_REACT_FELL);
                return;
            }
        }
        self->TimeOut(work->timers[0]);
        break;
    }
}

/* Off the course or out of time: keeps bouncing and fades. */
static void Item_FireBall_GroundFade(ItemObject *self, ThrownItemWork *work) {
    int landed;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->SetFadeDelay(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->Finish();
            return;
        }
    }
    self->position.y -= self->velocity.y;
    if (self->AdvanceFallingDrop(0.6f, &landed, &groundY)) {
        self->position.y += self->velocity.y;
        self->RideGround(groundY, work->groundY);
        if (self->position.y < 0.6f * self->scale + groundY) {
            self->position.y = 0.6f * self->scale + groundY;
            self->velocity.y = 4.0f;
        }
    } else {
        self->position.y += self->velocity.y;
    }
    self->velocity.y += -0.5f;
    self->EaseScale(1.2f);
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_FireBall_TetherToKart(ItemObject *self, ThrownItemWork *work) {
    self->ReturnToOwner(&work->groundY, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart: sparks and circles it for 30 frames. */
static void Item_FireBall_OrbitBack(ItemObject *self, ThrownItemWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->BeginOrbitHitterFor(&work->anchor, &work->timers[0], 30);
        Item_FireBall_SpawnHitSplash(self, work, SPLASH_PUSHED, 0.0f);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.2f);
    self->OrbitThenFinish(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Eight sparks in the ball's colour (Effect_HitSplash_Update), sprayed up
 * and round, back from a wall at yaw (SPLASH_WALL_*) or held on the kart that
 * pushed it (SPLASH_PUSHED). */
void Item_FireBall_SpawnHitSplash(ItemObject *src, ThrownItemWork *work, signed char type, float yaw) {

    for (int i = 0; i < 8; i++) {
        DrawEffect *splash = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        if (splash != 0) {
            Vec dir;
            if (src->kind == ITEM_FIRE_BALL_M) {
                splash->variant = HITSPLASH_MARIO_SPARK;
            } else {
                splash->variant = HITSPLASH_LUIGI_SPARK;
            }
            Vec3_Copy(&splash->pos, &src->position);
            Vec3_Set(&dir, 0.0f, 0.0f, 1.5f * Rand_RangeFloat(0.8f, 1.2f));
            switch (type) {
            case SPLASH_THROW:
            case SPLASH_GROUND_BOUNCE:
            case SPLASH_BLOCKED:
            case SPLASH_ITEM_HIT:
                Vec2_RotateX(&dir, &dir, Rand_Angle(-90.0f, -30.0f));
                Vec2_RotateY(&dir, &dir, Rand_Angle(-180.0f, 180.0f));
                break;
            case SPLASH_WALL_BOUNCE:
            case SPLASH_WALL_END:
                Vec2_RotateX(&dir, &dir, Rand_Angle(-90.0f, -30.0f));
                Vec2_RotateY(&dir, &dir,
                             Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(90.0f, 270.0f)) + yaw));
                break;
            case SPLASH_PUSHED:
                Vec3_Set(&dir, 0.0f, 0.0f, 0.0f);
                break;
            }
            Vec3_Copy(&splash->vel, &dir);
            if (type == SPLASH_THROW) {
                splash->work.driver = work->driver;
            } else {
                splash->work.driver = work->target;
            }
            if (type == SPLASH_PUSHED) {
                splash->work.item = src->hitBy;
            }
            if (type == SPLASH_BLOCKED || type == SPLASH_ITEM_HIT || type == SPLASH_WALL_END) {
                splash->work.hitSplash.big = 1;
            }
        }
    }
}
