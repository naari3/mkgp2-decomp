/* 0x8011AD98..0x8011BE4C: the mask (ITEM_KAMEN, it_w_00_mask_*.dat). */
#include "game/DrawEffectCallbacks.h"
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemReactInline.h"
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
        case ITEM_STEP_IN_HAND:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                self->sprite.SetAnim(0, 0.0f);
                Item_BeginFadeIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                Item_BuildLocalTransformFromHandJoint(3.0f, 0.0f, 1.2f, self, 1);
                Item_HideInFirstPerson(self, sub->driver);
                switch (sub->launch) {
                case ITEM_LAUNCH_RELEASE:
                    Item_BeginFadeIn(self);
                    sub->launch = 0;
                    Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->anchor);
                    Item_NextStep(self);
                    break;
                case ITEM_LAUNCH_DISCARD:
                    Item_Discard(self, &sub->launch);
                    break;
                default:
                    Mtx44_GetTranslation_RowMajor(&sub->anchor, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
                    break;
                }
                break;
            }
            break;
        case ITEM_STEP_LET_GO:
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
    self->HomingScanAndSteer(&self->rotation.y, 0);
    Item_AccelForClass(self, 17.0f, 22.0f);
    RaceVoice_OnItemMove(&self->position.x);
    self->EaseScale(2.0f);
    switch (self->CheckCollision()) {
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
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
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
    if (self->hitState == ITEMHIT_HIT) {
        Item_HitOff(self);
        if (self->hitSource == ITEMHIT_SRC_ITEM) {
            Item_ApplyHitImpulse(self);
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->velocity.y = 2.0f;
            SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
            Item_React(self, ITEM_REACT_ITEM_HIT);
            return;
        }
        Item_React(self, ITEM_REACT_PUSHED);
        return;
    }
    if (self->CheckWallCollision(&wallResult, 0) != 0) {
        Item_HitOff(self);
        Item_BounceOffWall(0.2f, 2.0f, self, wallResult, 0, HITFX_NONE);
        SoundMgr_PlaySE_Positional(SE_ITEM_HIT, self->position, 0);
        Item_React(self, ITEM_REACT_WALL);
        return;
    }
    self->position.y -= 1.5f * sinf(sub->u18.angle);
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOff(self);
        Item_Finish(self);
        return;
    }
    sub->u18.angle = Angle_Wrap(DEG_TO_RAD(15.0f) + sub->u18.angle);
    self->position.y += 1.5f * sinf(sub->u18.angle);
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
}

static void PlaySE(ItemObject *self) {
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position, 0);
}

static void ApplyKartTransform(ItemObject *self, ItemWorkCommon *sub) {
    float kartMtx[4][4];
    Mtx_TransposeToMtx44(kartMtx, sub->target->GetKartRootMtx());
    Mtx44_TransformVec3(&self->position, kartMtx, sub->anchor);
}

/* The steps of the mask on the kart it hit (0 is ITEM_STEP_SETUP). */
enum KamenStep {
    KAMEN_MOVE_IN = 1, /* moves to (0, 20, 10) in kart space */
    KAMEN_SHOW = 2,    /* plays its animation for 20 frames */
    KAMEN_HIT = 3      /* pushes in for 5 frames, then hits the kart in a puff */
};

/* On the kart it hit: slides over 10 frames to (0, 20, 10) in kart space,
 * in front of the driver, plays its animation for 20 frames, then after 5
 * more hits the kart in a puff of smoke and is gone. */
void Item_Kamen_StickToKart(ItemObject *self, ItemWorkCommon *sub) {
    Vec target = { 0.0f, 20.0f, 10.0f };
    float kartMtx[4][4];
    float startDist;
    float targetDist;
    float dist;
    float startYaw;
    float targetYaw;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(self);
        sub->u14.t = 0.0f;
        Mtx_TransposeToMtx44(kartMtx, sub->target->GetKartRootMtx());
        Mtx44_Inverse_GaussJordan(kartMtx, kartMtx);
        Mtx44_TransformVec3(&sub->anchor, kartMtx, self->position);
        self->step++;
    case KAMEN_MOVE_IN:
        sub->u14.t += 0.1f;
        startDist = sqrtf(sub->anchor.x * sub->anchor.x + sub->anchor.z * sub->anchor.z);
        targetDist = sqrtf(target.x * target.x + target.z * target.z);
        dist = targetDist * sub->u14.t + startDist * (1.0f - sub->u14.t);
        sub->anchor.x = dist * (sub->anchor.x / startDist);
        sub->anchor.z = dist * (sub->anchor.z / startDist);
        startYaw = Vec3_ToYaw(&sub->anchor);
        targetYaw = Vec3_ToYaw(&target);
        Vec2_RotateY(&sub->anchor, &sub->anchor, (targetYaw * sub->u14.t + startYaw * (1.0f - sub->u14.t)) - startYaw);
        sub->anchor.y = target.y * sub->u14.t + sub->anchor.y * (1.0f - sub->u14.t);
        if (1.0f < sub->u14.t) {
            sub->u14.t = 1.0f;
            Vec3_Copy(&sub->anchor, &target);
            sub->timers[0] = 20;
            self->sprite.SetAnim(9, 0.0f);
            self->sprite.SetSpeed(5.0f);
            self->step++;
        }
        break;
    case KAMEN_SHOW:
        if (sub->timers[0] == 0) {
            sub->timers[0] = 5;
            self->sprite.SetAnim(0, 0.0f);
            self->step++;
        }
        break;
    case KAMEN_HIT:
        sub->anchor.z -= 2.0f;
        sub->anchor.y -= 1.0f;
        if (sub->timers[0] == 0) {
            self->DispatchHit(0, &self->position, sub->target);
            for (int i = 0; i < 6; i++) {
                DrawEffect *e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
                if (e) {
                    Vec3_Copy(&e->pos, &self->position);
                    Vec3_Set(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
                    Vec2_RotateX(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                    Vec2_RotateY(&e->vel, &e->vel, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
                    e->work.smoke.grows = 1;
                    e->work.smoke.size = SMOKE_NORMAL;
                    e->work.smoke.kind = SMOKE_SIRATAMA;
                    e->work.driver = sub->target;
                    Vec3_Set(&e->work.offset, 1.0f, 1.0f, 1.0f);
                    e->work.smoke.shade = SMOKE_FULL;
                }
            }
            PlaySE(self);
            Item_Finish(self);
            return;
        }
        break;
    }
    Item_HideInFirstPerson(self, sub->target);
    ApplyKartTransform(self, sub);
    self->EaseScale(1.5f);
}

/* Blocked, hit by an item or pushed: spins and fades after 10 frames. */
static void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->rotation.z = DEG_TO_RAD(45.0f);
        sub->timers[0] = 10;
        self->step++;
    case ITEM_STEP_RUN:
        self->velocity.y += -0.1f;
        self->EaseScale(2.0f);
        if (sub->timers[0] == 0) {
            Item_FadeOut(self, 0.1f);
        }
        break;
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_Kamen_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
    Item_OrbitHitter(self, &sub->anchor, &sub->timers[0], 2.0f, DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Out of time: drops to the ground and fades. */
static void Item_Kamen_GroundFade(ItemObject *self, ItemWorkCommon *sub) {
    Item_DropAndFade(self, &sub->u14.groundY, 2.0f, 7.0f);
}
