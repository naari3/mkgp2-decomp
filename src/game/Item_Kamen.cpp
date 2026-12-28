/* 0x8011AD98..0x8011BE4C: the mask (ITEM_KAMEN, it_w_00_mask_*.dat). */
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"
#include "game/types/MtxTypes.h"
#include "game/types/CameraView.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/SoundMgr_SE.h"

#include "game/MathInline.h"
#include "game/ItemFinish.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"

/* The kamen (ITEM_KAMEN): a mask, it_w_00_mask_01..03.dat (the first one
 * in versus mode, else a random one). Held until used, then thrown (speed
 * 5) and flying for 300 frames (Item_Kamen_Homing). On a kart it slides to
 * a spot 20 up and 10 ahead of it, flashes big, then drops onto the kart and
 * bursts in smoke as the hit (Item_Kamen_StickToKart). A blocking kart, an
 * item or a wall make it spin down; pushed, it circles the pusher; its time
 * up, it fades on the ground. */
static void Item_Kamen_GroundFade(ItemObject *self, ItemWorkCommon *sub);
static void Item_Kamen_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub);
void Item_Kamen_StickToKart(ItemObject *self, ItemWorkCommon *sub);
void Item_Kamen_Homing(ItemObject *self, ItemWorkCommon *sub);

/* The mask's states: one of three masks (always the first in versus), held
 * and thrown at speed 5, then homing; it sticks to the kart it hits, and
 * spins down when blocked, hit by an item or pushed. */
void Item_Tick_Kamen(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;
    Mtx44 m;
    Vec *cam;
    float pitch;
    float yaw;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        if (g_gameMode == GAMEMODE_VS) {
            self->variant = 0;
        } else {
            self->variant = Rand_RangeIntMax(2);
        }
        switch (self->variant) {
        case 0:
            self->sprite.Init(ITEMMODEL_IT_W_00_MASK_01);
            break;
        case 1:
            self->sprite.Init(ITEMMODEL_IT_W_00_MASK_02);
            break;
        case 2:
            self->sprite.Init(ITEMMODEL_IT_W_00_MASK_03);
            break;
        }
        self->sprite.SetMatrixSourceEnabled(1);
        Item_StartActiveWithPriority(self, 3);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                self->sprite.SetAnim(0, 0.0f);
                Item_BeginFadeIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                Item_BuildLocalTransformFromHandJoint(3.0f, 0.0f, 1.2f, self, 1);
                Item_HideInFirstPerson(self, sub->driver);
                switch (sub->launch) {
                case 1:
                    Item_BeginFadeIn(self);
                    sub->launch = 0;
                    Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                    Item_NextStep(self);
                    break;
                case 2:
                    Item_Discard(self, &sub->launch);
                    break;
                default:
                    Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, 0xC));
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_RUN:
            Item_Kamen_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Kamen_StickToKart(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_Kamen_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_Kamen_GroundFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    cam = &g_drawEffectCamera.eye;
    pitch = Vec3_PitchTo(&self->position, cam);
    yaw = Vec3_HorizontalYawTo(&self->position, cam);
    Matrix4_Identity(m);
    Mtx44_Scale_Uniform(self->scale, m, m);
    Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
    Matrix4_PreMultiplyRotX(pitch, m, m);
    Matrix4_PreMultiplyRotY(yaw, m, m);
    Mtx44_Translate(m, m, self->position);
    Mtx_TransposeFromMtx44(self->sprite.matrix, m);
    ItemObject_TickTimers(sub->timers);
}

/* Flies at its target, bouncing off walls, and turns into the reaction its
 * collision gives. */
void Item_Kamen_Homing(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallResult;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_HitOnWithShadow(self);
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
        sub->u18.angle = 0.0f;
        self->subStep++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_HomingScanAndSteer(self, &self->rotation.y, 0);
    Item_AccelForClass(self, 17.0f, 22.0f);
    RaceVoice_OnItemMove(&self->position.x);
    Item_EaseScale(self, 2.0f);
    switch (ItemCollision_Check(self)) {
    case ITEMCOLL_HIT:
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
        Item_HitOffKeepTarget(self, &sub->target);
        Item_React(self, ITEM_REACT_HIT_KART);
        return;
    case ITEMCOLL_BLOCKED:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        Item_HitOff(self);
        self->velocity.x *= 0.2f;
        self->velocity.z *= 0.2f;
        self->velocity.y = 2.0f;
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
        Item_React(self, ITEM_REACT_BLOCKED);
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        Item_FlyFreeFor(self, &sub->timers[1], 5);
        break;
    case ITEMCOLL_NO_HIT:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timers[1] == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if ((int)self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if ((int)self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_ApplyHitImpulse(self);
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->velocity.y = 2.0f;
            SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        Item_HitOff(self);
        Item_BounceOffWall(0.2f, 2.0f, self, wallResult, 0, 0);
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
        Item_React(self, ITEM_REACT_WALL);
        return;
    }
    self->position.y = self->position.y - 1.5f * sinf(sub->u18.angle);
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOff(self);
        Item_Finish(self);
        return;
    }
    sub->u18.angle = BuildOrientationFromYaw(0.26179934f + sub->u18.angle);
    self->position.y = 1.5f * sinf(sub->u18.angle) + self->position.y;
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
}

static inline void PlaySE(ItemObject *self) {
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
}

static inline void ApplyKartTransform(ItemObject *self, ItemWorkCommon *sub) {
    float m2[4][4];
    Mtx_TransposeToMtx44(m2, sub->target->GetKartRootMtx());
    Mtx44_TransformVec3(&self->position, m2, sub->anchor);
}

/* On the kart it hit: slides over 10 frames to (0, 20, 10) in kart space, in
 * front of the driver, plays
 * its animation for 20 frames, then after 5 more hits the kart in a puff of
 * smoke and is gone. */
void Item_Kamen_StickToKart(ItemObject *self, ItemWorkCommon *sub) {
    Vec tgt = { 0.0f, 20.0f, 10.0f };
    float m[4][4];
    float l1;
    float l2;
    float s;
    float yaw;
    float yaw2;
    int i;
    DrawEffect *e;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(self);
        sub->u14.t = 0.0f;
        Mtx_TransposeToMtx44(m, sub->target->GetKartRootMtx());
        Mtx44_Inverse_GaussJordan(m, m);
        Mtx44_TransformVec3(&sub->anchor, m, self->position);
        self->step++;
    case ITEM_STEP_RUN:
        sub->u14.t += 0.1f;
        l1 = sqrtf(sub->anchor.x * sub->anchor.x + sub->anchor.z * sub->anchor.z);
        l2 = sqrtf(tgt.x * tgt.x + tgt.z * tgt.z);
        s = l2 * sub->u14.t + l1 * (1.0f - sub->u14.t);
        sub->anchor.x = s * (sub->anchor.x / l1);
        sub->anchor.z = s * (sub->anchor.z / l1);
        yaw = Vec3_ToYaw(&sub->anchor);
        yaw2 = Vec3_ToYaw(&tgt);
        Vec2_RotateY(&sub->anchor, &sub->anchor, (yaw2 * sub->u14.t + yaw * (1.0f - sub->u14.t)) - yaw);
        sub->anchor.y = tgt.y * sub->u14.t + sub->anchor.y * (1.0f - sub->u14.t);
        if (1.0f < sub->u14.t) {
            sub->u14.t = 1.0f;
            Vec3_Copy(&sub->anchor, &tgt);
            sub->timers[0] = 20;
            self->sprite.SetAnim(9, 0.0f);
            self->sprite.SetSpeed(5.0f);
            self->step++;
        }
        break;
    case 2:
        if (sub->timers[0] == 0) {
            sub->timers[0] = 5;
            self->sprite.SetAnim(0, 0.0f);
            self->step++;
        }
        break;
    case 3:
        sub->anchor.z = sub->anchor.z - 2.0f;
        sub->anchor.y = sub->anchor.y - 1.0f;
        if (sub->timers[0] == 0) {
            ItemHit_Dispatch(self, 0, &self->position, sub->target);
            for (i = 0; i < 6; i++) {
                e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (e) {
                    Vec3_Copy(&e->pos, &self->position);
                    Vec3_Set(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                    e->work.flags[0] = 1;
                    e->work.flags[1] = 2;
                    e->work.flags[2] = 1;
                    e->work.driver = sub->target;
                    Vec3_Set(&e->work.offset, 1.0f, 1.0f, 1.0f);
                    e->work.flags[3] = 1;
                }
            }
            PlaySE(self);
            Item_Finish(self);
            return;
        }
        break;
    }
    if (Kart_IsFirstPersonViewer(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    ApplyKartTransform(self, sub);
    Item_EaseScale(self, 1.5f);
}

/* Blocked, hit by an item or pushed: spins and fades after 10 frames. */
static void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->rotation.z = 0.785398f;
        sub->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        self->velocity.y += -0.1f;
        Item_EaseScale(self, 2.0f);
        if (sub->timers[0] == 0) {
            if (Item_FadeStep(self, 0.1f)) {
                Item_Finish(self);
            }
        }
        break;
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_Kamen_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &sub->anchor, &sub->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &sub->anchor, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

/* Out of time: drops to the ground and fades. */
static void Item_Kamen_GroundFade(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        self->step++;
    case ITEM_STEP_RUN:
        Item_EaseScale(self, 2.0f);
        Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY);
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
        }
        break;
    }
}
