/* The jump seal missile (ITEM_JUMP_FUUIN_MISILE, it_e_05_jump_seal.dat) and
 * the cans (it_c_12_cans.dat), which clamp on a kart, and the bounce of a
 * dropped item. */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/MathLib.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemReactInline.h"
#include "game/ItemOrbitInline.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemMotionInline.h"
#include "game/JointByName.h"
#include "game/types/HSD_JObj.h"
#include "game/GameIds.h"
#include "game/DrawEffectAccess.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/SealMissileWork.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectCallbacks.h"
#include "game/ItemFinish.h"
#include "game/SoundMgr_SE.h"
#include "game/Item.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/KeepWithin.h"

/* The animations of the seal's model. */
enum SealMissileAnim {
    SEALANIM_HELD = 0,
    SEALANIM_WIND_UP = 1,
    SEALANIM_FLY = 2,
    SEALANIM_CLAMPED = 3,
    SEALANIM_LET_GO = 4
};

/* Swings the item to and fro about its joint, between 60 and -150 degrees. */
static inline void SealMissile_SwayPitch(ItemObject *self, SealMissileWork *work) {
    if (Math_FAbs(self->rotation.x) < DEG_TO_RAD(90.0)) {
        work->pitchVel -= DEG_TO_RAD(0.5f);
    } else {
        work->pitchVel += DEG_TO_RAD(0.5f);
    }
    if (work->pitchVel < -DEG_TO_RAD(5.0f)) {
        work->pitchVel = DEG_TO_RAD(-5.0f);
    }
    KeepAtMost(work->pitchVel, DEG_TO_RAD(5.0f));
    Angle_Turn(self->rotation.x, work->pitchVel);
    if (DEG_TO_RAD(60.0f) < self->rotation.x) {
        self->rotation.x = DEG_TO_RAD(60.0f);
        work->pitchVel = 0.0f;
    }
    if (self->rotation.x < -DEG_TO_RAD(150.0f)) {
        self->rotation.x = DEG_TO_RAD(-150.0f);
        work->pitchVel = 0.0f;
    }
}

/* Lets the item fall from the joint at rootPos, turning. */
static inline void SealMissile_SwingOff(ItemObject *self, SealMissileWork *work, const Vec &rootPos) {
    work->motion.y += -0.2f;
    Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->motion);
    Vec3_Add_DestFirst(&self->position, &rootPos, &work->anchor);
    Angle_TurnBy(self->rotation.x, -5.0f);
}

/* Turns the item's yaw and pitch toward target, 3 degrees a frame. */
static inline void SealMissile_TurnToward(ItemObject *self, const Vec &target) {
    self->rotation.y = AngleStepTowards_Shortest(
        self->rotation.y, Vec3_HorizontalYawTo(&self->position, &target), DEG_TO_RAD(3.0f));
    self->rotation.x =
        AngleStepTowards_Shortest(self->rotation.x, Vec3_PitchTo(&self->position, &target), DEG_TO_RAD(3.0f));
}

/* Defined below. */
/* Keeps the missile within 60 degrees of the way the kart (`m`) faces. */
static inline void SealMissile_LimitTurn(ItemObject *self, float (*m)[4]) {
    float yaw = Mtx44_GetYawOfPosZ(m);
    float turn = Angle_Wrap(yaw - self->rotation.y);
    if (DEG_TO_RAD(60.0f) < Math_FAbs(turn)) {
        if (0.0f < turn) {
            self->rotation.y = Angle_Wrap(yaw - DEG_TO_RAD(60.0f));
        } else {
            self->rotation.y = Angle_Wrap(DEG_TO_RAD(60.0f) + yaw);
        }
    }
}

/* Turns the point (x, y, z) with the missile and places it in the world. */
static inline void SealMissile_PlacePoint(ItemObject *self, Vec &point, float x, float y, float z) {
    Vec3_Set(&point, x, y, z);
    Vec2_RotateX(&point, &point, self->rotation.x);
    Vec2_RotateY(&point, &point, self->rotation.y);
    Vec3_Add_DestFirst(&point, &self->position, &point);
}

/* How far it was carried since the last frame, 2 at most. */
static inline float SealMissile_DistanceMoved(ItemObject *self, SealMissileWork *work) {
    float dist = Vec3_Distance(&work->anchor, &self->position);
    KeepAtMost(dist, 2.0f);
    Vec3_Copy(&work->anchor, &self->position);
    return dist;
}

/* The clamp lets go: the missile jumps up, away from the kart. */
static inline void LetGo(ItemObject *self, SealMissileWork *work, const Vec &rootPos, const char *joint) {
    Vec3_Set(&self->velocity, 0.0f, 3.5f, 0.2f);
    Vec2_RotateY(&self->velocity, &self->velocity, self->rotation.y);
    self->StartSpriteAnim(SEALANIM_LET_GO);
    self->sprite.ShowJoint(joint);
    work->timers[0] = 10;
    Vec3_Subtract_DestFirst(&work->anchor, &self->position, &rootPos);
    Vec3_Copy(&work->motion, &self->velocity);
    self->Stop();
}

/* Turns the way it moves, at most `step` a frame. */
static inline void TurnWithMotion(ItemObject *self, SealMissileWork *work, const Vec &fwd, float step) {
    self->rotation.y = AngleStepTowards_Shortest(
        self->rotation.y, Vec3_HorizontalYawTo(&work->motion, &self->position), step);
    Vec3_Copy(&work->motion, &fwd);
}

static void Item_SealMissile_Whirl(ItemObject *self, SealMissileWork *work);
static void Item_SealMissile_TetherToKart(ItemObject *self, SealMissileWork *work);
void Item_SealMissile_ClampOn(ItemObject *self, SealMissileWork *work);
void Item_SealMissile_ClampOnJump(ItemObject *self, SealMissileWork *work);
void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *work);
void Item_SealMissile_Flight(ItemObject *self, SealMissileWork *work);

/* What the end of the flight looks like, by its cause (self->mode). */
static inline void TickReact(ItemObject *self, SealMissileWork *work) {
    switch (self->mode) {
    case ITEM_REACT_HIT_KART:
        if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
            Item_SealMissile_ClampOnJump(self, work);
        } else {
            Item_SealMissile_ClampOn(self, work);
        }
        break;
    case ITEM_REACT_BLOCKED:
        Item_SealMissile_BounceSettle(self, work);
        break;
    case ITEM_REACT_TETHER:
        Item_SealMissile_TetherToKart(self, work);
        break;
    case ITEM_REACT_ITEM_HIT:
        Item_SealMissile_BounceSettle(self, work);
        break;
    case ITEM_REACT_TORNADO:
        Item_SealMissile_Whirl(self, work);
        break;
    case ITEM_REACT_WALL:
        Item_SealMissile_BounceSettle(self, work);
        break;
    case ITEM_REACT_FELL:
        Item_SealMissile_BounceSettle(self, work);
        break;
    case ITEM_REACT_TIMEOUT:
        Item_SealMissile_BounceSettle(self, work);
        break;
    }
}

/* The jump seal missile's and the cans' tick: held and launched, then
 * their reaction (clamp on the kart they hit, whirl round a tornado, else
 * bounce and settle); moves and places the sprite. */
void Item_Tick_SealMissile(ItemObject *self) {
    SealMissileWork *work = (SealMissileWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
            self->sprite.Init(ITEMMODEL_IT_E_05_JUMP_SEAL);
        } else {
            self->sprite.Init(ITEMMODEL_IT_C_12_CANS);
        }
        self->StartActiveWithPriority(ITEMPRI_MEDIUM);
    case ITEM_STATE_ACTIVE:
        Item_SealMissile_Flight(self, work);
        break;
    case ITEM_STATE_REACT:
        TickReact(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

static inline void EaseToFlightScale(ItemObject *self) {
    if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
        self->EaseScale(2.0f);
    } else {
        self->EaseScale(1.5f);
    }
}

/* In the hand until thrown or discarded; then it homes (speed 17 at 50cc,
 * else 22) nose along its velocity for up to 300 frames and reacts like the
 * other thrown items. */
void Item_SealMissile_Flight(ItemObject *self, SealMissileWork *work) {
    Vec normal;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->NextStep();
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->ShowOnHand(SEALANIM_HELD);
            self->subStep++;
        case ITEM_STEP_RUN:
            if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
                Vec offset = { 0.0f, 0.0f, 0.0f };
                Vec rotation = { DEG_TO_RAD(-90.0f), DEG_TO_RAD(90.0f), 0.0f };
                self->HoldInHandEuler(offset, rotation, ITEMHOLD_FADE_IN, 2.0f);
            } else {
                Vec offset = { 0.0f, 0.0f, 0.0f };
                Vec rotation = { DEG_TO_RAD(180.0f), DEG_TO_RAD(120.0f), DEG_TO_RAD(-30.0f) };
                self->HoldInHandEuler(offset, rotation, ITEMHOLD_FADE_IN, 1.4f);
            }
            self->HideInFirstPerson(work->driver);
            switch (work->launch) {
            case ITEM_LAUNCH_RELEASE:
                self->Throw(&work->launch, 5.0f, 0.0f, &work->anchor);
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
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->HitOnWithShadow();
            ItemObject_GetGroundTypeAt(self->position, &work->height);
            work->height = self->position.y - work->height;
            self->StartSpriteAnim(SEALANIM_WIND_UP);
            Timers_Start(work->timers, 300);
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            self->StartAnimAfter(SEALANIM_FLY);
            break;
        case ITEM_CHASE_RUN:
            self->RunOn();
            break;
        }
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->rotation.x = Vec3_ToPitch(&self->velocity);
        EaseToFlightScale(self);
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
            work->target = ItemTracker_GetTargetKart(self);
            self->DispatchHit(0, 0, 0);
            self->HitOff();
            self->PopUp(0.2f);
            self->React(ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            self->SayBlockedHitOff(work);
            self->PopUp(0.2f);
            self->rotation.y = DEG_TO_RAD(180.0f) + Vec3_ToYaw(&self->velocity);
            self->React(ITEM_REACT_BLOCKED);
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
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                self->KnockUp(0.2f);
                self->rotation.y = DEG_TO_RAD(180.0f) + Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position);
                self->React(ITEM_REACT_ITEM_HIT);
                return;
            }
            self->React(ITEM_REACT_TORNADO);
            return;
        }
        if (self->CheckWallCollision(&normal)) {
            self->HitOff();
            if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
                Item_BounceOffWall(0.2f, 2.0f, self, normal, SE_ITEM_LAND, HITFX_MEDIUM);
            } else {
                Item_BounceOffWall(0.2f, 2.0f, self, normal, SE_SEAL_MISSILE_WALL, HITFX_MEDIUM);
            }
            self->rotation.y = DEG_TO_RAD(180.0f) + Vec3_ToYaw(&self->velocity);
            self->React(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->height) && self->subStep == ITEM_CHASE_RUN) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Bounce-off/settle motion of a dropped item. Bound to a kart it keeps its
 * offset and falls; free it settles on the ground. It fades out after 10
 * frames (at once after ITEM_REACT_TIMEOUT) and tumbles by
 * its reaction. */
void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->BeginFallFade(&work->timers[0]);
        if (work->target != 0) {
            Vec kartPos;
            Item_SetOffsetFromKart(self, work->target, work->anchor, kartPos);
            Vec3_Copy(&work->motion, &self->velocity);
            self->Stop();
        }
        if (self->sprite.anim == SEALANIM_WIND_UP) {
            self->StartSpriteAnim(SEALANIM_FLY);
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }

    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    if (work->target == 0) {
        float groundY;
        self->FallUnlessTimeout(-0.2f);
        self->FollowGround(groundY, work->groundY);
    } else {
        Vec kartPos;
        work->motion.y += -0.2f;
        Vec3_Add_DestFirst(&work->anchor, &work->anchor, &work->motion);
        Item_StayBesideKart(self, work->target, work->anchor, kartPos);
    }
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        Angle_TurnBackBy(self->rotation.x, 3.0f);
        break;
    case ITEM_REACT_ITEM_HIT:
        Angle_TurnBackBy(self->rotation.x, 3.0f);
        break;
    case ITEM_REACT_WALL:
        Angle_TurnBackBy(self->rotation.x, 3.0f);
        break;
    case ITEM_REACT_FELL:
        Angle_TurnBy(self->rotation.x, 3.0f);
        break;
    }
    EaseToFlightScale(self);
}

/* The steps of either item on the kart it hit (0 is ITEM_STEP_SETUP). */
enum SealMissileClampStep {
    SEALMISSILE_MOVE_ON = 1, /* drawn onto the clamp point */
    SEALMISSILE_CLAMPED = 2, /* held there, the jump seal for up to 1200 frames, the cans for 10 */
    SEALMISSILE_DROP = 3     /* dropped and faded out */
};

/* The clamp ends when the kart is struck or the jump seal is gone. */
static inline void CheckJumpSeal(SealMissileWork *work) {
    ItemEffectBus *bus = work->target->itemBus;
    if (bus->HasFlag(ITEMFX_ITEM_STRUCK)) {
        bus->ClearMask(ITEMFX_JUMP_FUUIN);
        work->timers[0] = 0;
    }
    if (!bus->HasFlag(ITEMFX_JUMP_FUUIN)) {
        work->timers[0] = 0;
    }
}

/* The jump seal missile on the kart it hit (the cans: Item_SealMissile_ClampOn
 * below): drawn onto the clamp point, then dragged along behind the kart,
 * scraping the ground, until ITEMFX_JUMP_FUUIN ends or the kart is struck. */
void Item_SealMissile_ClampOnJump(ItemObject *self, SealMissileWork *work) {
    float m[4][4];
    Vec rootPos;
    Vec target;
    Vec probe;
    Vec fwd;
    Vec ground;
    float groundY;
    float dist;

    work->target->GetRootMatrix44(m, &rootPos);
    Vec clampOffset = { 0.0f, 1.0f, -6.0f };
    Mtx44_TransformVec3(&target, m, clampOffset);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->Stop();
        self->step++;
        self->subStep++;
    case SEALMISSILE_MOVE_ON:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->StartSpriteAnim(SEALANIM_FLY);
            work->blend = 0.0f;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        Vec3_Lerp(&self->position, target, self->position, work->blend);
        SealMissile_TurnToward(self, target);
        work->blend += 0.3f;
        if (1.0f <= work->blend) {
            self->NextStep();
        }
        break;
    case SEALMISSILE_CLAMPED:
        self->HideInFirstPerson(work->target);
        SealMissile_PlacePoint(self, probe, 0.0f, -3.0f, -10.0f);
        SealMissile_PlacePoint(self, fwd, 0.0f, 0.0f, -1.0f);
        Vec3_Copy(&self->position, &target);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.HideJoint("item_kase_joint");
            self->StartSpriteAnim(SEALANIM_CLAMPED);
            Timers_Start(work->timers, 1200);
            work->timers[2] = 10;
            work->pitchVel = 0.0f;
            Vec3_Copy(&work->anchor, &self->position);
            Vec3_Copy(&work->motion, &fwd);
            work->seCh = -1;
            self->subStep++;
        case ITEM_STEP_RUN:
            dist = SealMissile_DistanceMoved(self, work);
            self->sprite.SetSpeed(dist / 2.0f);
            if (0.1f < dist) {
                TurnWithMotion(self, work, fwd, DEG_TO_RAD(1.0f));
            }
            SealMissile_LimitTurn(self, m);
            if (ItemObject_GetGroundTypeAt(probe, &groundY)) {
                if (probe.y < groundY) {
                    if (work->pitchVel < 0.0f) {
                        work->pitchVel = -1.0f * work->pitchVel;
                    }
                    Vec3_Copy(&ground, &probe);
                    ground.y = groundY;
                    float groundPitch = Vec3_PitchTo(&self->position, &ground);
                    self->rotation.x += Vec3_PitchTo(&self->position, &probe) - groundPitch;
                    if (0.1f < dist && work->timers[1] == 0) {
                        DrawEffect_ItemHitOriented_Spawn(ground, self->velocity, HITFX_MEDIUM);
                        work->timers[1] = 3;
                    }
                }
            }
            SealMissile_SwayPitch(self, work);
            break;
        }
        if (work->timers[2] == 0) {
            CheckJumpSeal(work);
        }
        if (work->timers[0] == 0) {
            SoundMgr_EndSE(SE_SEAL_MISSILE_CLAMP_JUMP, work->seCh);
            self->NextStep();
            return;
        }
        SoundMgr_LoopSE(SE_SEAL_MISSILE_CLAMP_JUMP, self->position, work->seCh);
        break;
    case SEALMISSILE_DROP:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            LetGo(self, work, rootPos, "item_kase_joint");
            self->subStep++;
        case ITEM_STEP_RUN:
            SealMissile_SwingOff(self, work, rootPos);
            if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
            break;
        }
        break;
    }
    self->EaseScale(2.0f * work->target->GetItemSizeFactor());
}

/* A point of the clamp hit the ground: the nose swings up again. */
static inline void SwingUp(SealMissileWork *work) {
    if (work->pitchVel < 0.0f) {
        work->pitchVel = -1.0f * work->pitchVel;
    }
}

/* 10 frames in, the cans come off, whether the kart was struck by another item
 * or not (docs/notes/original_bugs.md). */
static inline void CheckShakenOff(SealMissileWork *work) {
    if (work->timers[2] == 0) {
        if (work->target->itemBus->HasFlag(ITEMFX_ITEM_STRUCK)) {
            work->timers[0] = 0;
            work->shaken = 1;
        }
        work->timers[0] = 0;
    }
}

/* The cans hang on the kart from here on. */
static inline void StartClamped(ItemObject *self, SealMissileWork *work, Vec &fwd) {
    self->sprite.HideJoint("item_null2_joint");
    self->sprite.SetMatrixSourceEnabled(1);
    self->sprite.flags = SPRITE_OWN_ANIM;
    self->StartSpriteAnim(SEALANIM_CLAMPED);
    self->Stop();
    work->sparkPoint = 0;
    work->shaken = 0;
    Timers_Start(work->timers, 1200);
    work->timers[2] = 10;
    work->pitchVel = 0.0f;
    work->rollVel = 0.0f;
    Vec3_Copy(&work->anchor, &self->position);
    Vec3_Copy(&work->motion, &fwd);
    work->seCh = -1;
    self->subStep++;
}

/* The cans lean no further than 45 degrees to either side. */
static inline void LimitRoll(ItemObject *self, SealMissileWork *work) {
    if (DEG_TO_RAD(45.0f) < Math_FAbs(self->rotation.z)) {
        if (0.0f < self->rotation.z) {
            self->rotation.z = DEG_TO_RAD(45.0f);
        } else {
            self->rotation.z = DEG_TO_RAD(-45.0f);
        }
        work->rollVel = 0.0f;
    }
}

/* The cans on the kart they hit: drawn onto the clamp point, then held there,
 * sparking from the coloured joints and playing SE_SEAL_MISSILE_CLAMP, for 10
 * frames (CheckShakenOff), then dropped and faded out. Sized by the kart's item
 * size. */
void Item_SealMissile_ClampOn(ItemObject *self, SealMissileWork *work) {
    float m[4][4];
    Vec pts[3];
    float m2[4][4];
    Vec rootPos;
    Vec target;
    Vec fwd;
    Vec ground;
    Vec diff;
    float groundY;
    float groundY2;
    float dist;

    work->target->GetRootMatrix44(m, &rootPos);
    Vec clampOffset = { 0.0f, 3.0f, -9.0f };
    Mtx44_TransformVec3(&target, m, clampOffset);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->Stop();
        self->step++;
        self->subStep++;
    case SEALMISSILE_MOVE_ON:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->StartSpriteAnim(SEALANIM_FLY);
            work->blend = 0.0f;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        Vec3_Lerp(&self->position, target, self->position, work->blend);
        SealMissile_TurnToward(self, target);
        work->blend += 0.3f;
        if (1.0f <= work->blend) {
            self->NextStep();
        }
        break;
    case SEALMISSILE_CLAMPED:
        self->HideInFirstPerson(work->target);
        for (int i = 0; i < 3; i++) {
            char names[3][0x40] = { "item_center_aka_joint", "item_center_midori_joint",
                                    "item_center_ao_joint" };
            JointByName_GetWorldPosition(&pts[i], &self->sprite, names[i]);
            pts[i].y -= 3.0f * self->scale;
        }
        SealMissile_PlacePoint(self, fwd, 0.0f, 0.0f, -1.0f);
        Vec3_Copy(&self->position, &target);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            StartClamped(self, work, fwd);
        case ITEM_STEP_RUN:
            dist = SealMissile_DistanceMoved(self, work);
            if (0.1f < dist) {
                TurnWithMotion(self, work, fwd, DEG_TO_RAD(3.0f));
            }
            SealMissile_LimitTurn(self, m);
            if (ItemObject_GetGroundTypeAt(pts[1], &groundY)) {
                if (pts[1].y < groundY) {
                    SwingUp(work);
                    Vec3_Copy(&ground, &pts[1]);
                    ground.y = groundY;
                    float groundPitch = Vec3_PitchTo(&self->position, &ground);
                    self->rotation.x += Vec3_PitchTo(&self->position, &pts[1]) - groundPitch;
                    if (0.1f < dist && work->timers[1] == 0) {
                        Vec3_Subtract_DestFirst(&diff, &work->anchor, &self->position);
                        DrawEffect_ItemHitOriented_Spawn(pts[work->sparkPoint], diff, HITFX_SMALL);
                        work->sparkPoint = (work->sparkPoint + 1) % 3;
                        work->timers[1] = 3;
                    }
                }
            }
            SealMissile_SwayPitch(self, work);
            if (ItemObject_GetGroundTypeAt(pts[0], &groundY2)) {
                if (pts[0].y < groundY2) {
                    SwingUp(work);
                    if (work->rollVel < 0.0f) {
                        work->rollVel *= -1.0f;
                    } else {
                        work->rollVel += DEG_TO_RAD(1.0f);
                    }
                }
            }
            if (ItemObject_GetGroundTypeAt(pts[2], &groundY2)) {
                if (pts[2].y < groundY2) {
                    SwingUp(work);
                    if (0.0f < work->rollVel) {
                        work->rollVel *= -1.0f;
                    } else {
                        work->rollVel += -DEG_TO_RAD(1.0f);
                    }
                }
            }
            if (work->rollVel < -DEG_TO_RAD(5.0f)) {
                work->rollVel = DEG_TO_RAD(-5.0f);
            }
            KeepAtMost(work->rollVel, DEG_TO_RAD(5.0f));
            Angle_Turn(self->rotation.z, work->rollVel);
            LimitRoll(self, work);
            break;
        }
        self->Place(m2);
        self->sprite.TickAnim();
        CheckShakenOff(work);
        if (work->timers[0] == 0) {
            SoundMgr_EndSE(SE_SEAL_MISSILE_CLAMP, work->seCh);
            self->NextStep();
            return;
        }
        SoundMgr_LoopSE(SE_SEAL_MISSILE_CLAMP, self->position, work->seCh);
        break;
    case SEALMISSILE_DROP:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            self->sprite.SetMatrixSourceEnabled(0);
            self->sprite.flags = 0;
            LetGo(self, work, rootPos, "item_null2_joint");
            self->subStep++;
        case ITEM_STEP_RUN:
            SealMissile_SwingOff(self, work, rootPos);
            if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
                self->Finish();
                return;
            }
            break;
        }
        break;
    }
    self->EaseScale(0.8f * work->target->GetItemSizeFactor());
}

static void Item_SealMissile_TetherToKart(ItemObject *self, SealMissileWork *work) {
    self->ReturnToOwner(&work->tether, &work->tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Caught by a tornado (ITEM_REACT_TORNADO): whirls round it for 30 frames. */
static void Item_SealMissile_Whirl(ItemObject *self, SealMissileWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(SEALANIM_FLY);
        self->BeginWhirl(&work->anchor);
        work->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    EaseToFlightScale(self);
    self->WhirlThenFinish(&work->anchor, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}
