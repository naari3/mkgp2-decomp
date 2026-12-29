/* 0x80105CC4..0x80107040: the fire balls (ITEM_FIRE_BALL_M,
 * ITEM_FIRE_BALL_L). */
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
static void Item_FireBall_OrbitBack(ItemObject *self, ThrownItemWork *w);
static void Item_FireBall_TetherToKart(ItemObject *self, ThrownItemWork *w);
static void Item_FireBall_GroundFade(ItemObject *self, ThrownItemWork *w);
void Item_FireBall_HeldThrown(ItemObject *self, ThrownItemWork *w);

/* Bursts into sparks fitting how it ended (blocked, hit by an item, or a
 * wall, facing away from it) and is gone. */
static void Item_FireBall_Finish(ItemObject *self, ThrownItemWork *w) {
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Item_FireBall_SpawnHitSplash(self, w, SPLASH_BLOCKED, 0.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_FireBall_SpawnHitSplash(self, w, SPLASH_ITEM_HIT, 0.0f);
        break;
    case ITEM_REACT_WALL:
        Item_FireBall_SpawnHitSplash(self, w, SPLASH_WALL_END, self->rotation.y);
        break;
    }
    Item_Finish(self);
}

/* After a kart hit: bounces off that kart, hits it (when it had bounces
 * left) and bursts. */
static void Item_FireBall_Rebound(ItemObject *self, ThrownItemWork *w) {
    Vec tp;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->PrepareHitRebound(&w->offset, &w->anchor, &w->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (w->timers[0] == 0) {
        if (w->bounces) {
            self->DispatchHit(0, 0, w->target);
        }
        Item_FireBall_SpawnHitSplash(self, w, SPLASH_BLOCKED, 0.0f);
        Item_Finish(self);
    }
    Vec3_AddNormalizedXZ(self, &w->offset, w->anchor);
    Mtx44_GetTranslation_RowMajor(&tp, w->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &tp, &w->offset);
    self->EaseScale(1.2f);
}

/* A fire ball (billboard fireball_mario / fireball_luigi.dat): held and
 * thrown, bouncing along the ground; its reaction decides how it ends. It
 * pulses in size, and its glow trail follows it. */
void Item_Tick_FireBall(ItemObject *self) {
    ThrownItemWork *w = (ThrownItemWork *)self->work;
    float mA[4][4];
    float mB[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        if (self->kind == ITEM_FIRE_BALL_M) {
            self->sprite.InitBillboard(ITEMMODEL_FIREBALL_MARIO);
        } else {
            self->sprite.InitBillboard(ITEMMODEL_FIREBALL_LUIGI);
        }
        w->applyTransform = 0;
        self->sprite.SetAnim(6, 0.0f);
        self->sprite.SetSpeed(0.5f);
        self->hitPriority = 2;
        self->hitState = ITEMHIT_OFF;
        w->frame = 0.0f;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_FireBall_HeldThrown(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_FireBall_Rebound(self, w);
            break;
        case ITEM_REACT_BLOCKED:
            Item_FireBall_Finish(self, w);
            break;
        case ITEM_REACT_TETHER:
            Item_FireBall_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_FireBall_Finish(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Item_FireBall_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Item_FireBall_Finish(self, w);
            break;
        case ITEM_REACT_FELL:
            Item_FireBall_GroundFade(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_FireBall_GroundFade(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (w->fx != 0) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    w->frame = Angle_Wrap(DEG_TO_RAD(6.0f) + w->frame);
    float s = 0.15f * sinf(w->frame) + 1.0f;
    if (w->applyTransform == 0) {
        self->sprite.SetPositionFromVec(self->position);
        self->sprite.SetRotationQuat(0.0f, 0.0f, 0.0f);
        self->sprite.SetScaleUniform(self->scale * s);
    } else {
        Mtx_TransposeToMtx44(mA, self->sprite.matrix);
        Matrix4_Identity(mB);
        Mtx44_Scale_Uniform(s, mB, mB);
        Matrix4_Multiply(mA, mB, mA);
        Mtx_TransposeFromMtx44(self->sprite.matrix, mA);
    }
    if (w->fx != 0) {
        Vec3_Copy(&w->fx->pos, &self->position);
        w->fx->scale = self->scale;
        w->fx->slot.alpha = self->sprite.alpha;
        w->fx->slot.SetVisible(self->sprite.animated);
        w->fx->work.param[1] = self->sprite.frame / 15.0f;
    }
    for (int i = 0; i < 4; i++) {
        ItemObject_TickTimer(&w->timers[i]);
    }
}

/* The thrown fireball's sub steps (0 is ITEM_STEP_SETUP). */
enum FireBallSubStep {
    FIREBALL_BOUNCE = 1, /* rolls and bounces */
    FIREBALL_PAUSE = 2   /* stops for 3 frames at a bounce (with sparks) */
};

/* In the hand until thrown (ITEM_LAUNCH_RELEASE) or taken away
 * (ITEM_LAUNCH_DISCARD); thrown, it bounces on the ground and off walls up to
 * 8 times within 300 frames, with sparks at each bounce and
 * SE_FIREBALL_THROW. */
void Item_FireBall_HeldThrown(ItemObject *self, ThrownItemWork *w) {
    Vec n;
    int landed;
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            w->applyTransform = 1;
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            Item_BuildLocalTransformFromHandJoint(4.0f, 0.0f, 0.7f, self, 1);
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.animated = 1;
                w->launch = 0;
                self->sprite.SetMatrixSourceEnabled(0);
                w->applyTransform = 0;
                Item_InitLaunchFromKart(10.0f, 0.0f, self, &w->anchor);
                Item_NextStep(self);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &w->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, KARTJOINT_HAND));
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
            w->bounces = 8;
            w->timers[0] = 300;
            w->timers[1] = 0;
            w->timers[2] = 30;
            w->timers[3] = 0;
            Vec3_Copy(&w->anchor, &self->velocity);
            self->sprite.SetSpeed(1.0f);
            Item_FireBall_SpawnHitSplash(self, w, SPLASH_THROW, 0.0f);
            w->fx = DrawEffect_SpawnDirect(Effect_GlowTrail_Update);
            if (w->fx != 0) {
                switch (self->kind) {
                case ITEM_FIRE_BALL_M:
                    w->fx->variant = GLOWTRAIL_MARIO_SPARK;
                    break;
                case ITEM_FIRE_BALL_L:
                    w->fx->variant = GLOWTRAIL_LUIGI_SPARK;
                    break;
                }
                Vec3_Set(&w->fx->slot.color, 1.0f, 1.0f, 1.0f);
            }
            SoundMgr_PlaySE_Positional(SE_FIREBALL_THROW, self->position, 0);
            self->subStep++;
        case FIREBALL_BOUNCE:
            self->velocity.y += -0.5f;
            self->AccelClampVelocity(g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        case FIREBALL_PAUSE:
            if (w->timers[1] == 0) {
                Vec3_Copy(&self->velocity, &w->anchor);
                self->subStep = FIREBALL_BOUNCE;
            }
            break;
        }
        self->EaseScale(1.2f);
        int hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
            Item_HitOffKeepTarget(self, &w->target);
            if (hit == ITEMCOLL_HIT) {
                w->bounces = 1;
            } else {
                w->bounces = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            Item_HitOffKeepTarget(self, &w->target);
            Item_React(self, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[3] = 5;
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &w->driver, &w->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[3] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->subStep == FIREBALL_BOUNCE) {
            if (self->CheckWallCollision(&n, 0)) {
                Item_BounceOffWall(1.0f, 0.0f, self, n, 0, HITFX_NONE);
                self->rotation.y = Vec3_ToYaw(&n);
                if (w->bounces != 0) {
                    w->bounces--;
                }
                if (w->bounces != 0) {
                    if (w->timers[2] == 0) {
                        Item_FireBall_SpawnHitSplash(self, w, SPLASH_WALL_BOUNCE, self->rotation.y);
                    }
                    if (w->timers[2] == 0) {
                        w->timers[1] = 3;
                        Vec3_Copy(&w->anchor, &self->velocity);
                        Item_Stop(self);
                        self->subStep = FIREBALL_PAUSE;
                        return;
                    }
                } else {
                    Item_Stop(self);
                    Item_HitOffAndReact(self, ITEM_REACT_WALL);
                    return;
                }
            }
            self->position.y -= self->velocity.y;
            if (self->AdvanceFallingDrop(0.6f, &landed, &gy)) {
                self->position.y += self->velocity.y;
                self->position.y += gy - w->u18.groundY;
                w->u18.groundY = gy;
                if (self->position.y < 0.6f * self->scale + gy) {
                    self->position.y = 0.6f * self->scale + gy;
                    self->velocity.y = 4.0f;
                    if (w->timers[2] == 0) {
                        Item_FireBall_SpawnHitSplash(self, w, SPLASH_GROUND_BOUNCE, 0.0f);
                    }
                    if (w->timers[2] == 0) {
                        w->timers[1] = 3;
                        Vec3_Copy(&w->anchor, &self->velocity);
                        Item_Stop(self);
                        self->subStep = FIREBALL_PAUSE;
                        return;
                    }
                }
            } else {
                self->position.y += self->velocity.y;
                Item_HitOffAndReact(self, ITEM_REACT_FELL);
                return;
            }
        }
        if (w->timers[0] == 0) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Off the course or out of time: keeps bouncing and fades. */
static void Item_FireBall_GroundFade(ItemObject *self, ThrownItemWork *w) {
    int landed;
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
        Item_SetFadeDelay(self, &w->timers[0]);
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
    self->position.y -= self->velocity.y;
    if (self->AdvanceFallingDrop(0.6f, &landed, &gy)) {
        self->position.y += self->velocity.y;
        self->position.y += gy - w->u18.groundY;
        w->u18.groundY = gy;
        if (self->position.y < 0.6f * self->scale + gy) {
            self->position.y = 0.6f * self->scale + gy;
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
static void Item_FireBall_TetherToKart(ItemObject *self, ThrownItemWork *w) {
    Item_ReturnToOwner(self, &w->u18.groundY, &w->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart: sparks and circles it for 30 frames. */
static void Item_FireBall_OrbitBack(ItemObject *self, ThrownItemWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &w->anchor, &w->timers[0], 30);
        Item_FireBall_SpawnHitSplash(self, w, SPLASH_PUSHED, 0.0f);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(1.2f);
    if (self->OrbitAnchorKart(&w->anchor, w->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f))) {
        Item_Finish(self);
    }
}

/* Eight sparks in the ball's colour (Effect_HitSplash_Update), sprayed up
 * and round, back from a wall at yaw (SPLASH_WALL_*) or held on the kart that
 * pushed it (SPLASH_PUSHED). */
void Item_FireBall_SpawnHitSplash(ItemObject *src, ThrownItemWork *work, signed char type, float yaw) {
    Vec dir;

    for (int i = 0; i < 8; i++) {
        DrawEffect *e = DrawEffect_SpawnDirect(Effect_HitSplash_Update);
        if (e != 0) {
            if (src->kind == ITEM_FIRE_BALL_M) {
                e->variant = HITSPLASH_MARIO_SPARK;
            } else {
                e->variant = HITSPLASH_LUIGI_SPARK;
            }
            Vec3_Copy(&e->pos, &src->position);
            Vec3_Set(&dir, 0.0f, 0.0f, 1.5f * Rand_RangeFloat(0.8f, 1.2f));
            switch (type) {
            case SPLASH_THROW:
            case SPLASH_GROUND_BOUNCE:
            case SPLASH_BLOCKED:
            case SPLASH_ITEM_HIT:
                Vec2_RotateX(&dir, &dir, DEG_TO_RAD(Rand_RangeFloat(-90.0f, -30.0f)));
                Vec2_RotateY(&dir, &dir, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                break;
            case SPLASH_WALL_BOUNCE:
            case SPLASH_WALL_END:
                Vec2_RotateX(&dir, &dir, DEG_TO_RAD(Rand_RangeFloat(-90.0f, -30.0f)));
                Vec2_RotateY(&dir, &dir,
                             Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(90.0f, 270.0f)) + yaw));
                break;
            case SPLASH_PUSHED:
                Vec3_Set(&dir, 0.0f, 0.0f, 0.0f);
                break;
            }
            Vec3_Copy(&e->vel, &dir);
            if (type == SPLASH_THROW) {
                e->work.driver = work->driver;
            } else {
                e->work.driver = work->target;
            }
            if (type == SPLASH_PUSHED) {
                e->work.target = src->hitBy;
            }
            if (type == SPLASH_BLOCKED || type == SPLASH_ITEM_HIT || type == SPLASH_WALL_END) {
                e->work.hitSplash.big = 1;
            }
        }
    }
}
