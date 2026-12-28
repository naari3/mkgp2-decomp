/* The nuisance frame (ITEM_OJAMA_FRAME, it_w_01_ojama.dat): held in the
 * hand, thrown, then homes on a kart and circles it. It carries a board
 * (OjamaFrameBoard_Update) that shows the thrower's name sprites; the item
 * always faces the camera and copies its matrix and alpha to the board. */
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
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/types/MtxTypes.h"
#include "game/types/CameraView.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

#include "game/types/math_fns.h"

#include "game/ItemObjectManager.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemHitInline.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"

static void Item_OjamaFrame_GroundFade(ItemObject *self, ItemWorkCommon *sub);
static void Item_OjamaFrame_OrbitBack(ItemObject *self, ItemWorkCommon *sub);
static void Item_TickSpinFall(ItemObject *self, ItemWorkCommon *sub);
void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub);
void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *sub);

/* The frame's states: in the hand until thrown (speed 5) or dropped, then
 * homing; on a kart it circles it, else it spins down or sinks and fades. */
void Item_Tick_OjamaFrame(ItemObject *self) {
    ItemWorkCommon *sub = &self->common;
    Mtx44 m;
    Vec *cam;
    float pitch;
    float yaw;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_01_OJAMA);
        sub->fx = DrawEffect_SpawnDirect(OjamaFrameBoard_Update);
        if (sub->fx != 0) {
            sub->fx->work.driver = sub->driver;
        }
        self->sprite.SetMatrixSourceEnabled(1);
        Item_StartActiveWithPriority(self, 3);
        self->subStep = 0;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                Item_BeginFadeIn(self);
                self->subStep++;
            case ITEM_STEP_RUN:
                Item_BuildLocalTransformFromHandJoint(0.0f, 0.0f, 1.5f, self, 1);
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
            Item_OjamaFrame_Homing(self, sub);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_OjamaFrame_OrbitKart(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_PUSHED:
            Item_OjamaFrame_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_TickSpinFall(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_OjamaFrame_GroundFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (sub->fx != 0) {
            sub->fx->finished = 1;
        }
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
    if (sub->fx != 0) {
        Vec3_Copy(&sub->fx->pos, &self->position);
        Mtx_Copy(sub->fx->slot.mtx, self->sprite.matrix);
        if (self->sprite.animated != 0) {
            sub->fx->slot.alpha = self->sprite.alpha;
        } else {
            sub->fx->slot.alpha = 0.0f;
        }
    }
    ItemObject_TickTimers(sub->timers);
}

/* Flies at its target, bouncing off walls, and turns into the reaction its
 * collision gives (sound 0xCB on a hit). */
void Item_OjamaFrame_Homing(ItemObject *self, ItemWorkCommon *sub) {
    Vec wallResult;
    ItemObject *o;

    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        Item_HitOnWithShadow(self);
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.groundY, 0);
        sub->u14.groundY = self->position.y - sub->u14.groundY;
        sub->timers[0] = 300;
        sub->timers[1] = 0;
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
        RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self), ITEM_OJAMA_FRAME, 0);
        Item_HitOffKeepTarget(self, &sub->target);
        ItemHit_Dispatch(self, 0, &self->position, sub->target);
        if (sub->target->effectsEnabled != 0) {
            o = ItemObject_AllocFromPool(OjamaScreen_Update);
            OjamaScreen_BindKarts(o, sub->driver, sub->target);
        }
        if (sub->target->effectsEnabled == 0) {
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = 0;
            return;
        }
        Item_Finish(self);
        return;
    case ITEMCOLL_BLOCKED:
        RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
        Item_HitOff(self);
        self->velocity.x *= 0.2f;
        self->velocity.z *= 0.2f;
        self->velocity.y = 2.0f;
        self->state = ITEM_STATE_REACT;
        self->step = ITEM_STEP_SETUP;
        self->mode = 1;
        return;
    case ITEMCOLL_DEFLECTED:
        RaceVoice_OnItemDeflected(sub->driver, ItemTracker_GetTargetKart(self));
        sub->homing = 0;
        Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                        self->velocity);
        self->rotation.y = Vec3_ToYaw(&self->velocity);
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
        ItemTracker_SetTrackPhase(self, 0);
        sub->timers[1] = 5;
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
            self->state = ITEM_STATE_REACT;
            self->step = ITEM_STEP_SETUP;
            self->mode = 4;
            return;
        }
        self->state = ITEM_STATE_REACT;
        self->step = ITEM_STEP_SETUP;
        self->mode = 6;
        return;
    }
    if (Item_CheckWallCollision(self, &wallResult, 0) != 0) {
        Item_HitOff(self);
        Item_BounceOffWall(0.2f, 2.0f, self, wallResult, 0, 0);
        SoundMgr_PlaySE_Positional(0xcb, self->position, 0);
        self->state = ITEM_STATE_REACT;
        self->step = ITEM_STEP_SETUP;
        self->mode = 7;
        return;
    }
    if (Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &sub->u14.groundY) == 0) {
        Item_HitOff(self);
        Item_Finish(self);
        return;
    }
    if (sub->timers[0] != 0) {
        return;
    }
    Item_HitOff(self);
    self->state = ITEM_STATE_REACT;
    self->step = ITEM_STEP_SETUP;
    self->mode = 5;
}

/* On the kart it hit: circles it for up to 600 frames, until
 * ITEMFX_OJAMA_FRAME ends or the kart is struck by another item. */
void Item_OjamaFrame_OrbitKart(ItemObject *self, ItemWorkCommon *sub) {
    float m[4][4];
    Vec v;
    float t;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_Stop(self);
        sub->u14.angle = 0.0f;
        sub->timers[0] = 600;
        sub->timers[1] = 3;
        sub->timers[2] = 60;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    default:
        break;
    }
    if (sub->timers[1] == 0) {
        if (sub->target->itemBus->HasFlag(ITEMFX_ITEM_STRUCK)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[2] == 0) {
        if (!(sub->target->itemBus->mask & ITEMFX_OJAMA_FRAME)) {
            sub->timers[0] = 0;
        }
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = ITEM_STEP_SETUP;
            return;
        }
    }
    sub->u14.angle = BuildOrientationFromYaw(0.087266445f + sub->u14.angle);
    v.x = 10.0f * cosf(sub->u14.angle);
    t = sinf(2.0f * sub->u14.angle);
    v.y = 5.0f * t + 5.0f;
    v.z = 10.0f * sinf(sub->u14.angle);
    Mtx_TransposeToMtx44(m, sub->target->GetKartRootMtx());
    Mtx44_TransformVec3(&self->position, m, v);
    Item_EaseScale(self, 2.0f);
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
static void Item_OjamaFrame_OrbitBack(ItemObject *self, ItemWorkCommon *sub) {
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

/* Out of time: settles on the ground and fades. */
static void Item_OjamaFrame_GroundFade(ItemObject *self, ItemWorkCommon *sub) {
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
