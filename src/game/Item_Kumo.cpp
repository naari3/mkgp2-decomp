/* 0x8010BF20..0x8010DA90: the cloud missiles (ITEM_RAI_UN, ITEM_YUKI_GUMO,
 * ITEM_AMA_GUMO). */
#include "game/voice/RaceVoice.h"
#include "game/ItemLaunchInline.h"
#include "game/ItemOrbitInline.h"
#include "game/ItemMotionInline.h"
#include "game/ItemSpriteAnim.h"
#include "game/DrawEffectFreeInline.h"
#include "game/ItemObjectManager.h"
#include "game/Item.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/CloudItemWork.h"
#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/CameraView.h"
#include "game/speed_curves.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/MathLib.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/clGame.h"

#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/SoundMgr_SE.h"
#include "game/DrawEffectPool.h"
#include "game/ItemFinish.h"
#include "game/DrawEffectItemFx.h"
#include "game/ItemAlias.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"
/* 4-key scalar curve and 5-key vector curve read by Item_Kumo_FollowKart. */
struct ScalarCurve4 {
    float t[4];
    float v[4];
    void Eval(float x, float *out);
};

struct VecCurve5 {
    float t[5];
    float x[5];
    float y[5];
    float z[5];
};

/* .rodata 0x80331698..0x80331BD8, after the shared speed table. */
static const Vec sFollowOffset = { 0.0f, 25.0f, 5.0f };
static const ScalarCurve4 sGrowCurve = { { 0.0f, 10.0f, 20.0f, 30.0f }, { 1.0f, 0.5f, 1.4f, 1.0f } };
static const VecCurve5 sWobbleCurve = {
    { 0.0f, 8.0f, 15.0f, 23.0f, 30.0f },
    { 1.0f, 1.3458f, 1.7f, 1.8f, 2.0f },
    { 1.0f, 0.8496f, 1.1158f, 0.9f, 1.0f },
    { 1.0f, 1.0817f, 0.9843f, 0.984f, 1.0f },
};
static const Vec sWobbleScaleInit = { 1.0f, 1.0f, 1.0f };

struct DrawEffect;

/* Defined below. */
void Item_Kumo_Burst(ItemObject *self, CloudItemWork *sub);
static void Item_Kumo_OrbitBack(ItemObject *self, CloudItemWork *sub);
static void Item_Kumo_TetherToKart(ItemObject *self, CloudItemWork *sub);
/* Item_Kumo_FollowKart: held-item tick for the 0x71..0x73 item kinds. Spawns
 * and fades the attached effect, follows the kart toward the camera side,
 * and scales its joints along keyframe curves. */
void Item_Kumo_FollowKart(ItemObject *self, CloudItemWork *sub);
static void Item_TickFallFade(ItemObject *self, CloudItemWork *sub);
void Item_Kumo_HeldThrown(ItemObject *self, CloudItemWork *sub);

/* The cloud missile: held and thrown, then by its reaction it follows the
 * kart it hit, bursts on a block, item or wall, is caught (tether),
 * circles the kart that pushed it, or falls and fades. */
void Item_Tick_Kumo(ItemObject *self) {
    CloudItemWork *sub = (CloudItemWork *)self->work;
    Vec jp;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_RAI_UN:
            self->sprite.Init(ITEMMODEL_IT_C_09_THUNDER_MISSILE);
            break;
        case ITEM_YUKI_GUMO:
            self->sprite.Init(ITEMMODEL_IT_C_10_SNOW_MISSILE);
            break;
        case ITEM_AMA_GUMO:
            self->sprite.Init(ITEMMODEL_IT_E_03_RAIN_MISSILE);
            break;
        }
        self->sprite.flags = 4;
        Item_StartActiveWithPriority(self, 3);
    case ITEM_STATE_ACTIVE:
        Item_Kumo_HeldThrown(self, sub);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Kumo_FollowKart(self, sub);
            break;
        case ITEM_REACT_BLOCKED:
            Item_Kumo_Burst(self, sub);
            Item_Finish(self);
            break;
        case ITEM_REACT_TETHER:
            Item_Kumo_TetherToKart(self, sub);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Kumo_Burst(self, sub);
            Item_Finish(self);
            break;
        case ITEM_REACT_PUSHED:
            Item_Kumo_OrbitBack(self, sub);
            break;
        case ITEM_REACT_WALL:
            Item_Kumo_Burst(self, sub);
            Item_Finish(self);
            break;
        case ITEM_REACT_FELL:
            Item_TickFallFade(self, sub);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFallFade(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (sub->fx) {
        switch (self->kind) {
        case ITEM_RAI_UN:
            JointByName_GetWorldPosition(&jp, &self->sprite, "item_raiun_center1_joint");
            jp.y -= 2.0f;
            if (self->sprite.animated != 0) {
                Effect_ThunderUp_FollowItem(sub->fx, jp, self->scale, self->sprite.alpha);
            } else {
                Effect_ThunderUp_FollowItem(sub->fx, jp, self->scale, 0.0f);
            }
            break;
        case ITEM_YUKI_GUMO:
            JointByName_GetWorldPosition(&jp, &self->sprite, "item_yukigumo_center1_joint");
            jp.y -= 6.0f;
            if (self->sprite.animated != 0) {
                Effect_RainOrSnow_FollowItem(sub->fx, jp, self->scale, self->sprite.alpha);
            } else {
                Effect_RainOrSnow_FollowItem(sub->fx, jp, self->scale, 0.0f);
            }
            break;
        case ITEM_AMA_GUMO:
            JointByName_GetWorldPosition(&jp, &self->sprite, "item_amagumo_center1_joint");
            jp.y -= 5.0f;
            if (self->sprite.animated != 0) {
                Effect_RainOrSnow_FollowItem(sub->fx, jp, self->scale, self->sprite.alpha);
            } else {
                Effect_RainOrSnow_FollowItem(sub->fx, jp, self->scale, 0.0f);
            }
            break;
        }
    }
    ItemObject_TickTimers(sub->timers);
}

/* In the hand until thrown (launch 1) or dropped (launch 2), then flies at
 * its target for 300 frames and turns into the reaction its collision
 * gives. */
void Item_Kumo_HeldThrown(ItemObject *self, CloudItemWork *sub) {
    int hit;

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
            Item_BuildLocalTransformFromHandJoint(0.5f, -0.26179934f, 1.7f, self, 1);
            Item_HideInFirstPerson(self, sub->driver);
            switch (sub->launch) {
            case ITEM_LAUNCH_RELEASE:
                Item_Throw(self, &sub->launch, 5.0f, 0.0f, &sub->offset);
                break;
            case ITEM_LAUNCH_DISCARD:
                Item_Discard(self, &sub->launch);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->offset, KartDriver_GetJointByIdx(sub->driver, KARTJOINT_HAND));
                break;
            }
            break;
        }
        break;
    case ITEM_STEP_THROWN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            Item_StartSpriteAnim(self, 1);
            ItemObject_GetGroundTypeAt(self->position, &sub->u14.grow, 0);
            sub->u14.grow = self->position.y - sub->u14.grow;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                Item_StartSpriteAnim(self, 2);
                self->subStep++;
            }
            break;
        case ITEM_CHASE_RUN:
            Item_AccelForClass(self, 17.0f, 22.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_EaseScale(self, 3.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                RaceVoice_OnItemHeld(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == ITEMCOLL_HIT) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            Item_HitOffKeepTarget(self, &sub->target);
            if (hit == ITEMCOLL_HIT) {
                Item_React(self, ITEM_REACT_HIT_KART);
            } else if (hit == ITEMCOLL_BLOCKED) {
                Item_React(self, ITEM_REACT_BLOCKED);
            } else {
                Item_React(self, ITEM_REACT_TETHER);
            }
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
                Item_Stop(self);
                Item_React(self, ITEM_REACT_ITEM_HIT);
                return;
            }
            Item_React(self, ITEM_REACT_PUSHED);
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0)) {
            Item_HitOffAndStop(self);
            Item_React(self, ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &sub->u14.grow) && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == ITEM_CHASE_RUN) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_TickFallFade(ItemObject *self, CloudItemWork *sub) {
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &sub->u14.grow, 0);
        Item_SetFadeDelay(self, &sub->timers[0]);
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (sub->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
    }
    if (self->mode != ITEM_REACT_TIMEOUT) {
        self->velocity.y += -0.1f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y += (gy - sub->u14.grow);
        sub->u14.grow = gy;
    }
    Item_EaseScale(self, 3.0f);
}

/* The value of the four-point curve c at x, linear between the points and
 * held at the ends. */
inline void ScalarCurve4::Eval(float x, float *out) {
    int j;

    if (x <= t[0]) {
        *out = v[0];
        return;
    }
    if (t[3] <= x) {
        *out = v[3];
        return;
    }
    for (j = 0; j < 3; j++) {
        if (t[j] <= x && x <= t[j + 1]) {
            float k = (x - t[j]) * (1.0f / (t[j + 1] - t[j]));
            *out = k * (v[j + 1] - v[j]) + v[j];
        }
    }
}

/* The steps of a cloud over the kart it hit (0 is ITEM_STEP_SETUP). */
enum KumoStep {
    KUMO_GROW = 1,  /* grows to full size, then starts its weather */
    KUMO_RAIN = 2,  /* for 1800 frames (thunder every 60) */
    KUMO_FADE = 3
};

/* Over the kart it hit for up to 1800 frames: the thunder cloud shocks it
 * (ITEMFX_THUNDER_SHOCK, sound 0x93), the snow and rain clouds start their
 * weather effect, with their looping sounds; it leaves when the kart's
 * item effect bit ends or the kart is struck. */
void Item_Kumo_FollowKart(ItemObject *self, CloudItemWork *sub) {
    Vec *camera;
    float scaleA;
    float scaleC;
    float yaw;
    float x;
    int i;
    ItemEffectBus *bus;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 3);
        Item_StopNoShadow(self);
        sub->u14.grow = 0.0f;
        sub->timers[0] = 1800;
        sub->timers[1] = 0;
        sub->timers[2] = 10;
        sub->seLoop = 0;
        sub->seCh = -1;
        self->step++;
    case KUMO_GROW:
        sub->u14.grow += 0.05f;
        if (1.0f < sub->u14.grow) {
            sub->u14.grow = 1.0f;
            switch (self->kind) {
            case ITEM_RAI_UN:
                sub->fx = DrawEffect_SpawnDirect(Effect_ThunderUp_Init);
                sub->seLoop = 1;
                break;
            case ITEM_YUKI_GUMO:
                sub->fx = DrawEffect_SpawnDirect(Effect_RainOrSnow_Init);
                if (sub->fx != 0) {
                    sub->fx->work.flags[0] = 1;
                    sub->fx->variant = 1;
                }
                break;
            case ITEM_AMA_GUMO:
                sub->fx = DrawEffect_SpawnDirect(Effect_RainOrSnow_Init);
                if (sub->fx != 0) {
                    sub->fx->work.flags[0] = 1;
                }
                sub->seLoop = 1;
                break;
            }
            self->step++;
        }
        break;
    case KUMO_RAIN:
        if (self->kind == ITEM_RAI_UN && sub->timers[1] == 0) {
            if (sub->target->itemBus != 0) {
                sub->target->itemBus->OrMask(ITEMFX_THUNDER_SHOCK);
            }
            if (sub->fx != 0) {
                sub->fx->work.flags[1] = 1;
            }
            SoundMgr_PlaySE_Positional(0x93, self->position, 0);
            sub->timers[1] = 60;
        }
        if (sub->timers[0] == 0) {
            if ((self->kind == ITEM_AMA_GUMO || self->kind == ITEM_YUKI_GUMO) && sub->fx != 0) {
                sub->fx->work.flags[0] = 0;
            }
            if (self->kind == ITEM_RAI_UN) {
                if (sub->seCh >= 0) {
                    SoundMgr_StopSE_OrSpecial(0x92, sub->seCh);
                    sub->seCh = -1;
                }
                sub->seLoop = 0;
            }
            if (self->kind == ITEM_AMA_GUMO) {
                if (sub->seCh >= 0) {
                    SoundMgr_StopSE_OrSpecial(0x9B, sub->seCh);
                    sub->seCh = -1;
                }
                sub->seLoop = 0;
            }
            self->step++;
        }
        break;
    case KUMO_FADE:
        if (Item_FadeStep(self, 0.05f)) {
            DrawEffect_FreeAndClear(&sub->fx);
            Item_Finish(self);
            return;
        }
        break;
    }

    Item_HideInFirstPerson(self, sub->target);

    if (1.0f == sub->u14.grow && (bus = sub->target->itemBus) != 0) {
        if (bus->HasFlag(ITEMFX_ITEM_STRUCK)) {
            Item_Kumo_Burst(self, sub);
            DrawEffect_FreeAndClear(&sub->fx);
            if (self->kind == ITEM_RAI_UN) {
                if (sub->seLoop != 0) {
                    SoundMgr_StopSE_OrSpecial(0x92, 0);
                }
                sub->seLoop = 0;
            }
            if (self->kind == ITEM_AMA_GUMO) {
                if (sub->seLoop != 0) {
                    SoundMgr_StopSE_OrSpecial(0x9B, 0);
                }
                sub->seLoop = 0;
            }
            Item_Finish(self);
            return;
        }
        switch (self->kind) {
        case ITEM_RAI_UN:
            if (!bus->HasFlag(ITEMFX_RAI_UN)) {
                sub->timers[0] = 0;
            }
            break;
        case ITEM_YUKI_GUMO:
            if (!bus->HasFlag(ITEMFX_YUKI_GUMO)) {
                sub->timers[0] = 0;
            }
            break;
        case ITEM_AMA_GUMO:
            if (!bus->HasFlag(ITEMFX_AMA_GUMO)) {
                sub->timers[0] = 0;
            }
            break;
        }
    }

    Vec kartPos;
    Mtx44_GetTranslation_RowMajor(&kartPos, sub->target->GetKartRootMtx());
    Vec offset = sFollowOffset;
    camera = &g_drawEffectCamera.eye;
    Vec2_RotateY(&offset, &offset, Vec3_HorizontalYawTo(&kartPos, camera));
    Vec target;
    Vec3_Add_DestFirst(&target, &kartPos, &offset);
    Vec3_Lerp(&self->position, target, self->position, sub->u14.grow);
    yaw = Vec3_HorizontalYawTo(camera, &target);
    self->rotation.x =
        Angle_Wrap(self->rotation.x * (1.0f - sub->u14.grow) + -0.26179934f * sub->u14.grow);
    self->rotation.y =
        Angle_Wrap(yaw * sub->u14.grow + self->rotation.y * (1.0f - sub->u14.grow));
    Item_EaseScale(self, 1.2f * sub->target->GetItemSizeFactor());
    if (self->sprite.state == SPRITE_ANIM_DONE) {
        Item_StartSpriteAnim(self, 0);
    }

    ScalarCurve4 curveA = sGrowCurve;
    VecCurve5 curveB = sWobbleCurve;
    Vec scaleB = sWobbleScaleInit;
    scaleA = 1.0f;
    if (self->sprite.anim == 3) {
        x = self->sprite.frame;
        curveA.Eval(x, &scaleA);
        if (x <= curveB.t[0]) {
            scaleB.x = curveB.x[0];
            scaleB.y = curveB.y[0];
            scaleB.z = curveB.z[0];
        } else if (curveB.t[4] <= x) {
            scaleB.x = curveB.x[4];
            scaleB.y = curveB.y[4];
            scaleB.z = curveB.z[4];
        } else {
            for (i = 0; i < 4; i++) {
                if (curveB.t[i] <= x && x <= curveB.t[i + 1]) {
                    float k = (x - curveB.t[i]) * (1.0f / (curveB.t[i + 1] - curveB.t[i]));
                    scaleB.x = k * (curveB.x[i + 1] - curveB.x[i]) + curveB.x[i];
                    scaleB.y = k * (curveB.y[i + 1] - curveB.y[i]) + curveB.y[i];
                    scaleB.z = k * (curveB.z[i + 1] - curveB.z[i]) + curveB.z[i];
                }
            }
        }
        scaleC = 0.39999998f * (x / 30.0f) + 1.0f;
    } else {
        scaleB.x = curveB.x[4];
        scaleB.y = curveB.y[4];
        scaleB.z = curveB.z[4];
        scaleA = curveA.v[3];
        scaleC = 1.4f;
    }
    scaleB.x *= 0.85f;

    switch (self->kind) {
    case ITEM_RAI_UN:
        self->sprite.SetJointScaleByName("item_model_joint", scaleA, scaleA, scaleA);
        self->sprite.SetJointScaleByName("item_raiun_joint", scaleB.x, scaleB.y, scaleB.z);
        self->sprite.SetJointScaleByName("item_me_chn6_joint", scaleC, scaleC, 1.0f);
        break;
    case ITEM_YUKI_GUMO:
        self->sprite.SetJointScaleByName("item_model_joint", scaleA, scaleA, scaleA);
        self->sprite.SetJointScaleByName("item_yukigumo_joint", scaleB.x, scaleB.y, scaleB.z);
        self->sprite.SetJointScaleByName("item_me_chn6_joint", scaleC, scaleC, 1.0f);
        break;
    case ITEM_AMA_GUMO:
        self->sprite.SetJointScaleByName("item_model_joint", scaleA, scaleA, scaleA);
        self->sprite.SetJointScaleByName("item_amagumo_joint", scaleB.x, scaleB.y, scaleB.z);
        self->sprite.SetJointScaleByName("item_me_chn6_joint", scaleC, scaleC, 1.0f);
        break;
    }

    if (self->kind == ITEM_RAI_UN) {
        if (sub->seCh < 0) {
            if (sub->seLoop != 0) {
                sub->seCh = SoundMgr_FindFreeSEChannel(0x92);
                if (sub->seCh >= 0) {
                    SoundMgr_PlaySE_Positional(0x92, self->position, sub->seCh);
                }
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x92, self->position, sub->seCh);
        }
    }
    if (self->kind == ITEM_AMA_GUMO) {
        if (sub->seCh < 0) {
            if (sub->seLoop != 0) {
                sub->seCh = SoundMgr_FindFreeSEChannel(0x9B);
                if (sub->seCh >= 0) {
                    SoundMgr_PlaySE_Positional(0x9B, self->position, sub->seCh);
                }
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x9B, self->position, sub->seCh);
        }
    }
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's teresa joint (KARTJOINT_TERESA), and the target gets the item. */
static void Item_Kumo_TetherToKart(ItemObject *self, CloudItemWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 2);
        Item_StopNoShadow(self);
        sub->u14.grow = 0.0f;
        sub->tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.grow)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart: circles it for 30 frames. */
static void Item_Kumo_OrbitBack(ItemObject *self, CloudItemWork *sub) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 2);
        Item_BeginOrbitHitter(self, &sub->offset);
        sub->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 3.0f);
    if (Item_OrbitAnchorKart(self, &sub->offset, sub->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

/* Bursts into four puffs of smoke tinted for the kind, with sound 0x87. */
void Item_Kumo_Burst(ItemObject *self, CloudItemWork *sub) {
    Vec pos;
    Vec vel;
    int i;
    DrawEffect *e;

    switch (self->kind) {
    case ITEM_RAI_UN:
        JointByName_GetWorldPosition(&pos, &self->sprite, "item_raiun_center1_joint");
        break;
    case ITEM_YUKI_GUMO:
        JointByName_GetWorldPosition(&pos, &self->sprite, "item_yukigumo_center1_joint");
        break;
    case ITEM_AMA_GUMO:
        JointByName_GetWorldPosition(&pos, &self->sprite, "item_amagumo_center1_joint");
        break;
    }
    switch (self->kind) {
    case ITEM_RAI_UN:
        Vec3_Set(&vel, 0.6f, 0.6f, 0.7f);
        break;
    case ITEM_YUKI_GUMO:
        Vec3_Set(&vel, 1.0f, 1.2f, 1.5f);
        break;
    case ITEM_AMA_GUMO:
        Vec3_Set(&vel, 0.7f, 0.8f, 1.0f);
        break;
    }
    for (i = 0; i < 4; i++) {
        e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (e) {
            Vec3_Copy(&e->pos, &pos);
            Vec3_Set(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->work.flags[0] = 1;
            e->work.flags[1] = 2;
            e->work.flags[2] = 0;
            e->work.driver = sub->target;
            Vec3_Copy(&e->work.offset, &vel);
            e->work.flags[3] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
}
