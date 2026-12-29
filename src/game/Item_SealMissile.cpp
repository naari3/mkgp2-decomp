/* 0x80100F64..0x80103144: the jump seal missile (ITEM_JUMP_FUUIN_MISILE,
 * it_e_05_jump_seal.dat) and the cans (it_c_12_cans.dat), which clamp on a
 * kart, and the bounce of a dropped item. */
#include "game/DegToRad.h"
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

/* .rodata 0x803307E8..0x80330D10, after the shared speed table: where the
 * jump seal missile and the cans sit in the hand and on the kart they clamp. */
static const Vec sJumpSealHandOffset = { 0.0f, 0.0f, 0.0f };
static const Vec sJumpSealHandRotation = { DEG_TO_RAD(-90.0f), DEG_TO_RAD(90.0f), 0.0f };
static const Vec sCansHandOffset = { 0.0f, 0.0f, 0.0f };
static const Vec sCansHandRotation = { 3.141592f, DEG_TO_RAD(120.0f), DEG_TO_RAD(-30.0f) };
static const Vec sJumpSealClampOffset = { 0.0f, 1.0f, -6.0f };
static const Vec sCansClampOffset = { 0.0f, 3.0f, -9.0f };

/* Defined below. */
static void Item_SealMissile_OrbitBack(ItemObject *self, SealMissileWork *w);
static void Item_SealMissile_TetherToKart(ItemObject *self, SealMissileWork *w);
void Item_SealMissile_ClampOn(ItemObject *self, SealMissileWork *w);
void Item_SealMissile_ClampOnJump(ItemObject *self, SealMissileWork *w);
void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *w);
void Item_SealMissile_Flight(ItemObject *self, SealMissileWork *w);

/* The jump seal missile's and the cans' tick: held and launched, then
 * their reaction (clamp on the kart they hit, circle back when pushed, else
 * bounce and settle); moves and places the sprite. */
void Item_Tick_SealMissile(ItemObject *self) {
    SealMissileWork *w = (SealMissileWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
            self->sprite.Init(ITEMMODEL_IT_E_05_JUMP_SEAL);
        } else {
            self->sprite.Init(ITEMMODEL_IT_C_12_CANS);
        }
        Item_StartActiveWithPriority(self, 3);
    case ITEM_STATE_ACTIVE:
        Item_SealMissile_Flight(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
                Item_SealMissile_ClampOnJump(self, w);
            } else {
                Item_SealMissile_ClampOn(self, w);
            }
            break;
        case ITEM_REACT_BLOCKED:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case ITEM_REACT_TETHER:
            Item_SealMissile_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Item_SealMissile_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case ITEM_REACT_FELL:
            Item_SealMissile_BounceSettle(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_SealMissile_BounceSettle(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(w->timers);
}

/* In the hand until thrown or discarded; then it homes (speed 17 at 50cc,
 * else 22) nose along its velocity for up to 300 frames and reacts like the
 * other thrown items. */
void Item_SealMissile_Flight(ItemObject *self, SealMissileWork *w) {
    Vec n;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_HELD:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetMatrixSourceEnabled(1);
            Item_StartSpriteAnim(self, 0);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
                self->HoldInHandEuler(sJumpSealHandOffset, sJumpSealHandRotation, 1, 2.0f);
            } else {
                self->HoldInHandEuler(sCansHandOffset, sCansHandRotation, 1, 1.4f);
            }
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case ITEM_LAUNCH_RELEASE:
                Item_Throw(self, &w->launch, 5.0f, 0.0f, &w->anchor);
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
            ItemObject_GetGroundTypeAt(self->position, &w->u14.height, 0);
            w->u14.height = self->position.y - w->u14.height;
            Item_StartSpriteAnim(self, 1);
            w->timers[0] = 300;
            w->timers[1] = 0;
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                Item_StartSpriteAnim(self, 2);
                self->subStep++;
            }
            break;
        case ITEM_CHASE_RUN:
            self->AccelClampVelocity(g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->rotation.x = Vec3_ToPitch(&self->velocity);
        if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
            self->EaseScale(2.0f);
        } else {
            self->EaseScale(1.5f);
        }
        switch (self->CheckCollision()) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
            w->target = ItemTracker_GetTargetKart(self);
            self->DispatchHit(0, 0, 0);
            Item_HitOff(self);
            Item_PopUp(self, 0.2f);
            Item_React(self, ITEM_REACT_HIT_KART);
            return;
        case ITEMCOLL_BLOCKED:
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            Item_HitOffKeepTarget(self, &w->target);
            Item_PopUp(self, 0.2f);
            self->rotation.y = 3.141592f + Vec3_ToYaw(&self->velocity);
            Item_React(self, ITEM_REACT_BLOCKED);
            return;
        case ITEMCOLL_DEFLECTED:
            RaceVoice_OnItemDeflected(w->driver, ItemTracker_GetTargetKart(self));
            w->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            Item_FlyFreeFor(self, &w->timers[1], 5);
            break;
        case ITEMCOLL_HELD:
            Item_ReportHitKeepTarget(self, &w->driver, &w->target);
            Item_React(self, ITEM_REACT_TETHER);
            return;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if (self->hitState == ITEMHIT_HIT) {
            Item_HitOff(self);
            if (self->hitSource == ITEMHIT_SRC_ITEM) {
                Item_KnockUp(self, 0.2f);
                self->rotation.y = 3.141592f + Vec3_ToYaw(&self->velocity);
                SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (self->CheckWallCollision(&n, 0)) {
            Item_HitOff(self);
            if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
                Item_BounceOffWall(0.2f, 2.0f, self, n, 0xAA, 2);
            } else {
                Item_BounceOffWall(0.2f, 2.0f, self, n, 0x95, 2);
            }
            self->rotation.y = 3.141592f + Vec3_ToYaw(&self->velocity);
            Item_React(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &w->u14.height) && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (w->timers[0] == 0 && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Bounce-off/settle motion of a dropped item. Bound to a kart it keeps its
 * offset and falls; free it settles on the ground. It fades out after 10
 * frames (at once after ITEM_REACT_TIMEOUT) and spins by kind. */
void Item_SealMissile_BounceSettle(ItemObject *self, SealMissileWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &w->u14.groundY, 0);
        Item_SetFadeDelay(self, &w->timers[0]);
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
        }
        if (w->target != 0) {
            Vec kartPos;
            Mtx44_GetTranslation_RowMajor(&kartPos, w->target->GetKartRootMtx());
            Vec3_Subtract_DestFirst(&w->anchor, &self->position, &kartPos);
            Vec3_Copy(&w->motion, &self->velocity);
            Item_Stop(self);
        }
        if (self->sprite.anim == 1) {
            Item_StartSpriteAnim(self, 2);
        }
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
    if (w->target == 0) {
        float groundY;
        if (self->mode != ITEM_REACT_TIMEOUT) {
            self->velocity.y += -0.2f;
        }
        if (ItemObject_GetGroundTypeAt(self->position, &groundY, 0)) {
            self->position.y += groundY - w->u14.groundY;
            w->u14.groundY = groundY;
        }
    } else {
        Vec kartPos;
        w->motion.y += -0.2f;
        Vec3_Add_DestFirst(&w->anchor, &w->anchor, &w->motion);
        Mtx44_GetTranslation_RowMajor(&kartPos, w->target->GetKartRootMtx());
        Vec3_Add_DestFirst(&self->position, &kartPos, &w->anchor);
    }
    switch (self->mode) {
    case ITEM_REACT_BLOCKED:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(3.0f));
        break;
    case ITEM_REACT_ITEM_HIT:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(3.0f));
        break;
    case ITEM_REACT_WALL:
        self->rotation.x = Angle_Wrap(self->rotation.x - DEG_TO_RAD(3.0f));
        break;
    case ITEM_REACT_FELL:
        self->rotation.x = Angle_Wrap(DEG_TO_RAD(3.0f) + self->rotation.x);
        break;
    }
    if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
        self->EaseScale(2.0f);
    } else {
        self->EaseScale(1.5f);
    }
}

/* The steps of the cans on the kart they hit (0 is ITEM_STEP_SETUP), in
 * both clamp ticks. */
enum SealMissileClampStep {
    SEALMISSILE_MOVE_ON = 1, /* drawn onto the clamp point */
    SEALMISSILE_CLAMPED = 2, /* held there for 1200 frames */
    SEALMISSILE_DROP = 3     /* dropped and faded out */
};

/* Item_SealMissile_ClampOn for ITEM_JUMP_FUUIN_MISILE (0x59). */
void Item_SealMissile_ClampOnJump(ItemObject *self, SealMissileWork *w) {
    float m[4][4];
    Vec rootPos;
    Vec target;
    Vec probe;
    Vec fwd;
    Vec tmpv;
    float gy;
    float dist;

    Mtx_TransposeToMtx44(m, w->target->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&rootPos, m);
    Mtx44_TransformVec3(&target, m, sJumpSealClampOffset);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(self);
        self->step++;
        self->subStep++;
    case SEALMISSILE_MOVE_ON:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_StartSpriteAnim(self, 2);
            w->u14.pitchVel = 0.0f;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        Vec3_Lerp(&self->position, target, self->position, w->u14.pitchVel);
        self->rotation.y = AngleStepTowards_Shortest(
            self->rotation.y, Vec3_HorizontalYawTo(&self->position, &target), DEG_TO_RAD(3.0f));
        self->rotation.x =
            AngleStepTowards_Shortest(self->rotation.x, Vec3_PitchTo(&self->position, &target), DEG_TO_RAD(3.0f));
        w->u14.pitchVel += 0.3f;
        if (1.0f <= w->u14.pitchVel) {
            Item_NextStep(self);
        }
        break;
    case SEALMISSILE_CLAMPED:
        Item_HideInFirstPerson(self, w->target);
        Vec3_Set(&probe, 0.0f, -3.0f, -10.0f);
        Vec2_RotateX(&probe, &probe, self->rotation.x);
        Vec2_RotateY(&probe, &probe, self->rotation.y);
        Vec3_Add_DestFirst(&probe, &self->position, &probe);
        Vec3_Set(&fwd, 0.0f, 0.0f, -1.0f);
        Vec2_RotateX(&fwd, &fwd, self->rotation.x);
        Vec2_RotateY(&fwd, &fwd, self->rotation.y);
        Vec3_Add_DestFirst(&fwd, &self->position, &fwd);
        Vec3_Copy(&self->position, &target);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetJointVisibilityByName("item_kase_joint", JOBJ_HIDDEN, 1);
            Item_StartSpriteAnim(self, 3);
            w->timers[0] = 1200;
            w->timers[1] = 0;
            w->timers[2] = 10;
            w->u14.pitchVel = 0.0f;
            Vec3_Copy(&w->anchor, &self->position);
            Vec3_Copy(&w->motion, &fwd);
            w->seCh = -1;
            self->subStep++;
        case ITEM_STEP_RUN:
            dist = Vec3_Distance(&w->anchor, &self->position);
            if (2.0f < dist) {
                dist = 2.0f;
            }
            Vec3_Copy(&w->anchor, &self->position);
            self->sprite.SetSpeed(dist / 2.0f);
            if (0.1f < dist) {
                self->rotation.y = AngleStepTowards_Shortest(
                    self->rotation.y, Vec3_HorizontalYawTo(&w->motion, &self->position), DEG_TO_RAD(1.0f));
                Vec3_Copy(&w->motion, &fwd);
            }
            float yaw = Mtx44_GetYawOfPosZ(m);
            float d = Angle_Wrap(yaw - self->rotation.y);
            if (DEG_TO_RAD(60.0f) < Math_FAbs(d)) {
                if (0.0f < d) {
                    self->rotation.y = Angle_Wrap(yaw - DEG_TO_RAD(60.0f));
                } else {
                    self->rotation.y = Angle_Wrap(DEG_TO_RAD(60.0f) + yaw);
                }
            }
            if (ItemObject_GetGroundTypeAt(probe, &gy, 0)) {
                if (probe.y < gy) {
                    if (w->u14.pitchVel < 0.0f) {
                        w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                    }
                    Vec3_Copy(&tmpv, &probe);
                    tmpv.y = gy;
                    float groundPitch = Vec3_PitchTo(&self->position, &tmpv);
                    self->rotation.x += Vec3_PitchTo(&self->position, &probe) - groundPitch;
                    if (0.1f < dist && w->timers[1] == 0) {
                        DrawEffect_ItemHitOriented_Spawn(tmpv, self->velocity, 2);
                        w->timers[1] = 3;
                    }
                }
            }
            if (Math_FAbs(self->rotation.x) < 1.5707959793508053) {
                w->u14.pitchVel -= DEG_TO_RAD(0.5f);
            } else {
                w->u14.pitchVel += DEG_TO_RAD(0.5f);
            }
            if (w->u14.pitchVel < -DEG_TO_RAD(5.0f)) {
                w->u14.pitchVel = DEG_TO_RAD(-5.0f);
            }
            if (DEG_TO_RAD(5.0f) < w->u14.pitchVel) {
                w->u14.pitchVel = DEG_TO_RAD(5.0f);
            }
            self->rotation.x = Angle_Wrap(self->rotation.x + w->u14.pitchVel);
            if (DEG_TO_RAD(60.0f) < self->rotation.x) {
                self->rotation.x = DEG_TO_RAD(60.0f);
                w->u14.pitchVel = 0.0f;
            }
            if (self->rotation.x < -DEG_TO_RAD(150.0f)) {
                self->rotation.x = DEG_TO_RAD(-150.0f);
                w->u14.pitchVel = 0.0f;
            }
            break;
        }
        if (w->timers[2] == 0) {
            ItemEffectBus *bus = w->target->itemBus;
            if (bus->HasFlag(ITEMFX_ITEM_STRUCK)) {
                bus->ClearMask(ITEMFX_JUMP_FUUIN);
                w->timers[0] = 0;
            }
            if (!(bus->mask & ITEMFX_JUMP_FUUIN)) {
                w->timers[0] = 0;
            }
        }
        if (w->timers[0] == 0) {
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(SE_SEAL_MISSILE_CLAMP_JUMP, w->seCh);
                w->seCh = -1;
            }
            Item_NextStep(self);
            return;
        }
        if (w->seCh < 0) {
            w->seCh = SoundMgr_FindFreeSEChannel(SE_SEAL_MISSILE_CLAMP_JUMP);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(SE_SEAL_MISSILE_CLAMP_JUMP, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(SE_SEAL_MISSILE_CLAMP_JUMP, self->position, w->seCh);
        }
        break;
    case SEALMISSILE_DROP:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            Vec3_Set(&self->velocity, 0.0f, 3.5f, 0.2f);
            Vec2_RotateY(&self->velocity, &self->velocity, self->rotation.y);
            Item_StartSpriteAnim(self, 4);
            self->sprite.SetJointVisibilityByName("item_kase_joint", JOBJ_HIDDEN, 0);
            w->timers[0] = 10;
            Vec3_Subtract_DestFirst(&w->anchor, &self->position, &rootPos);
            Vec3_Copy(&w->motion, &self->velocity);
            Item_Stop(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            w->motion.y += -0.2f;
            Vec3_Add_DestFirst(&w->anchor, &w->anchor, &w->motion);
            Vec3_Add_DestFirst(&self->position, &rootPos, &w->anchor);
            self->rotation.x = Angle_Wrap(DEG_TO_RAD(-5.0f) + self->rotation.x);
            if (w->timers[0] == 0) {
                if (Item_FadeStep(self, 0.05f)) {
                    Item_Finish(self);
                    return;
                }
            }
            break;
        }
        break;
    }
    self->EaseScale(2.0f * w->target->GetItemSizeFactor());
}

/* The cans on the kart they hit: drawn onto the clamp point, then held
 * there, sparking from the coloured joints and playing sound 0x96 while
 * they last, then dropped and faded out. Sized by the kart's item size. */
void Item_SealMissile_ClampOn(ItemObject *self, SealMissileWork *w) {
    float m[4][4];
    Vec pts[3];
    float m2[4][4];
    Vec rootPos;
    Vec target;
    Vec fwd;
    Vec tmpv;
    Vec diff;
    float gy;
    float gy2;
    float dist;

    Mtx_TransposeToMtx44(m, w->target->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&rootPos, m);
    Mtx44_TransformVec3(&target, m, sCansClampOffset);
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(self);
        self->step++;
        self->subStep++;
    case SEALMISSILE_MOVE_ON:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_StartSpriteAnim(self, 2);
            w->u14.pitchVel = 0.0f;
            self->subStep++;
        case ITEM_STEP_RUN:
            break;
        }
        Vec3_Lerp(&self->position, target, self->position, w->u14.pitchVel);
        self->rotation.y = AngleStepTowards_Shortest(
            self->rotation.y, Vec3_HorizontalYawTo(&self->position, &target), DEG_TO_RAD(3.0f));
        self->rotation.x =
            AngleStepTowards_Shortest(self->rotation.x, Vec3_PitchTo(&self->position, &target), DEG_TO_RAD(3.0f));
        w->u14.pitchVel += 0.3f;
        if (1.0f <= w->u14.pitchVel) {
            Item_NextStep(self);
        }
        break;
    case SEALMISSILE_CLAMPED:
        Item_HideInFirstPerson(self, w->target);
        for (int i = 0; i < 3; i++) {
            char names[3][0x40] = { "item_center_aka_joint", "item_center_midori_joint",
                                    "item_center_ao_joint" };
            JointByName_GetWorldPosition(&pts[i], &self->sprite, names[i]);
            pts[i].y -= 3.0f * self->scale;
        }
        Vec3_Set(&fwd, 0.0f, 0.0f, -1.0f);
        Vec2_RotateX(&fwd, &fwd, self->rotation.x);
        Vec2_RotateY(&fwd, &fwd, self->rotation.y);
        Vec3_Add_DestFirst(&fwd, &self->position, &fwd);
        Vec3_Copy(&self->position, &target);
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.SetJointVisibilityByName("item_null2_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetMatrixSourceEnabled(1);
            self->sprite.flags = 4;
            Item_StartSpriteAnim(self, 3);
            Item_Stop(self);
            w->sparkPoint = 0;
            w->shaken = 0;
            w->timers[0] = 1200;
            w->timers[1] = 0;
            w->timers[2] = 10;
            w->u14.pitchVel = 0.0f;
            w->u18.rollVel = 0.0f;
            Vec3_Copy(&w->anchor, &self->position);
            Vec3_Copy(&w->motion, &fwd);
            w->seCh = -1;
            self->subStep++;
        case ITEM_STEP_RUN:
            dist = Vec3_Distance(&w->anchor, &self->position);
            if (2.0f < dist) {
                dist = 2.0f;
            }
            Vec3_Copy(&w->anchor, &self->position);
            if (0.1f < dist) {
                self->rotation.y = AngleStepTowards_Shortest(
                    self->rotation.y, Vec3_HorizontalYawTo(&w->motion, &self->position), DEG_TO_RAD(3.0f));
                Vec3_Copy(&w->motion, &fwd);
            }
            float yaw = Mtx44_GetYawOfPosZ(m);
            float d = Angle_Wrap(yaw - self->rotation.y);
            if (DEG_TO_RAD(60.0f) < Math_FAbs(d)) {
                if (0.0f < d) {
                    self->rotation.y = Angle_Wrap(yaw - DEG_TO_RAD(60.0f));
                } else {
                    self->rotation.y = Angle_Wrap(DEG_TO_RAD(60.0f) + yaw);
                }
            }
            if (ItemObject_GetGroundTypeAt(pts[1], &gy, 0)) {
                if (pts[1].y < gy) {
                    if (w->u14.pitchVel < 0.0f) {
                        w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                    }
                    Vec3_Copy(&tmpv, &pts[1]);
                    tmpv.y = gy;
                    float groundPitch = Vec3_PitchTo(&self->position, &tmpv);
                    self->rotation.x += Vec3_PitchTo(&self->position, &pts[1]) - groundPitch;
                    if (0.1f < dist && w->timers[1] == 0) {
                        Vec3_Subtract_DestFirst(&diff, &w->anchor, &self->position);
                        DrawEffect_ItemHitOriented_Spawn(pts[w->sparkPoint], diff, 1);
                        w->sparkPoint = (w->sparkPoint + 1) % 3;
                        w->timers[1] = 3;
                    }
                }
            }
            if (Math_FAbs(self->rotation.x) < 1.5707959793508053) {
                w->u14.pitchVel -= DEG_TO_RAD(0.5f);
            } else {
                w->u14.pitchVel += DEG_TO_RAD(0.5f);
            }
            if (w->u14.pitchVel < -DEG_TO_RAD(5.0f)) {
                w->u14.pitchVel = DEG_TO_RAD(-5.0f);
            }
            if (DEG_TO_RAD(5.0f) < w->u14.pitchVel) {
                w->u14.pitchVel = DEG_TO_RAD(5.0f);
            }
            self->rotation.x = Angle_Wrap(self->rotation.x + w->u14.pitchVel);
            if (DEG_TO_RAD(60.0f) < self->rotation.x) {
                self->rotation.x = DEG_TO_RAD(60.0f);
                w->u14.pitchVel = 0.0f;
            }
            if (self->rotation.x < -DEG_TO_RAD(150.0f)) {
                self->rotation.x = DEG_TO_RAD(-150.0f);
                w->u14.pitchVel = 0.0f;
            }
            if (ItemObject_GetGroundTypeAt(pts[0], &gy2, 0)) {
                if (pts[0].y < gy2) {
                    if (w->u14.pitchVel < 0.0f) {
                        w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                    }
                    if (w->u18.rollVel < 0.0f) {
                        w->u18.rollVel *= -1.0f;
                    } else {
                        w->u18.rollVel += DEG_TO_RAD(1.0f);
                    }
                }
            }
            if (ItemObject_GetGroundTypeAt(pts[2], &gy2, 0)) {
                if (pts[2].y < gy2) {
                    if (w->u14.pitchVel < 0.0f) {
                        w->u14.pitchVel = -1.0f * w->u14.pitchVel;
                    }
                    if (0.0f < w->u18.rollVel) {
                        w->u18.rollVel *= -1.0f;
                    } else {
                        w->u18.rollVel += -DEG_TO_RAD(1.0f);
                    }
                }
            }
            if (w->u18.rollVel < -DEG_TO_RAD(5.0f)) {
                w->u18.rollVel = DEG_TO_RAD(-5.0f);
            }
            if (DEG_TO_RAD(5.0f) < w->u18.rollVel) {
                w->u18.rollVel = DEG_TO_RAD(5.0f);
            }
            self->rotation.z = Angle_Wrap(self->rotation.z + w->u18.rollVel);
            if (DEG_TO_RAD(45.0f) < Math_FAbs(self->rotation.z)) {
                if (0.0f < self->rotation.z) {
                    self->rotation.z = DEG_TO_RAD(45.0f);
                } else {
                    self->rotation.z = DEG_TO_RAD(-45.0f);
                }
                w->u18.rollVel = 0.0f;
            }
            break;
        }
        Matrix4_Identity(m2);
        Mtx44_Scale_Uniform(self->scale, m2, m2);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m2, m2);
        Matrix4_PreMultiplyRotX(self->rotation.x, m2, m2);
        Matrix4_PreMultiplyRotY(self->rotation.y, m2, m2);
        Mtx44_Translate(m2, m2, self->position);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m2);
        self->sprite.TickAnim();
        if (w->timers[2] == 0) {
            if (w->target->itemBus->HasFlag(ITEMFX_ITEM_STRUCK)) {
                w->timers[0] = 0;
                w->shaken = 1;
            }
            w->timers[0] = 0;
        }
        if (w->timers[0] == 0) {
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(SE_SEAL_MISSILE_CLAMP, w->seCh);
                w->seCh = -1;
            }
            Item_NextStep(self);
            return;
        }
        if (w->seCh < 0) {
            w->seCh = SoundMgr_FindFreeSEChannel(SE_SEAL_MISSILE_CLAMP);
            if (w->seCh >= 0) {
                SoundMgr_PlaySE_Positional(SE_SEAL_MISSILE_CLAMP, self->position, w->seCh);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(SE_SEAL_MISSILE_CLAMP, self->position, w->seCh);
        }
        break;
    case SEALMISSILE_DROP:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            self->sprite.animated = 1;
            self->sprite.SetMatrixSourceEnabled(0);
            self->sprite.flags = 0;
            Vec3_Set(&self->velocity, 0.0f, 3.5f, 0.2f);
            Vec2_RotateY(&self->velocity, &self->velocity, self->rotation.y);
            Item_StartSpriteAnim(self, 4);
            self->sprite.SetJointVisibilityByName("item_null2_joint", JOBJ_HIDDEN, 0);
            w->timers[0] = 10;
            Vec3_Subtract_DestFirst(&w->anchor, &self->position, &rootPos);
            Vec3_Copy(&w->motion, &self->velocity);
            Item_Stop(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            w->motion.y += -0.2f;
            Vec3_Add_DestFirst(&w->anchor, &w->anchor, &w->motion);
            Vec3_Add_DestFirst(&self->position, &rootPos, &w->anchor);
            self->rotation.x = Angle_Wrap(DEG_TO_RAD(-5.0f) + self->rotation.x);
            if (w->timers[0] == 0) {
                if (Item_FadeStep(self, 0.05f)) {
                    Item_Finish(self);
                    return;
                }
            }
            break;
        }
        break;
    }
    self->EaseScale(0.8f * w->target->GetItemSizeFactor());
}

static void Item_SealMissile_TetherToKart(ItemObject *self, SealMissileWork *w) {
    Item_ReturnToOwner(self, &w->u14.tether, &w->u18.tetherScale, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_SealMissile_OrbitBack(ItemObject *self, SealMissileWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 2);
        Item_BeginOrbitHitter(self, &w->anchor);
        w->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (self->kind == ITEM_JUMP_FUUIN_MISILE) {
        self->EaseScale(2.0f);
    } else {
        self->EaseScale(1.5f);
    }
    if (self->OrbitAnchorKart(&w->anchor, w->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f))) {
        Item_Finish(self);
    }
}
