/* The cloud missiles (ITEM_RAI_UN, ITEM_YUKI_GUMO, ITEM_AMA_GUMO). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/ItemReactInline.h"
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
#include "game/DrawEffectScatter.h"
#include "game/ItemHitVoice.h"
#include "game/Lerp.h"

/* The animations of the clouds' models. */
enum KumoAnim {
    KUMOANIM_HELD = 0,
    KUMOANIM_WIND_UP = 1,
    KUMOANIM_FLY = 2,
    KUMOANIM_OVER_KART = 3
};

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
    void GetKey(int i, Vec *out);
};


/* Defined below. */
void Item_Kumo_Burst(ItemObject *self, CloudItemWork *work);
static void Item_Kumo_Whirl(ItemObject *self, CloudItemWork *work);
static void Item_Kumo_TetherToKart(ItemObject *self, CloudItemWork *work);
void Item_Kumo_FollowKart(ItemObject *self, CloudItemWork *work);
static void Item_TickFallFade(ItemObject *self, CloudItemWork *work);
void Item_Kumo_HeldThrown(ItemObject *self, CloudItemWork *work);

/* Picks the model of the thunder, snow or rain cloud. */
static inline void Spawn(ItemObject *self) {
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
    self->sprite.flags = SPRITE_OWN_ANIM;
    self->StartActiveWithPriority(ITEMPRI_MEDIUM);
}

/* The cloud missile: held and thrown, then by its reaction it follows the
 * kart it hit, bursts on a block, item or wall, is caught (tether),
 * whirls round the tornado that caught it, or falls and fades. */
void Item_Tick_Kumo(ItemObject *self) {
    CloudItemWork *work = (CloudItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Spawn(self);
    case ITEM_STATE_ACTIVE:
        Item_Kumo_HeldThrown(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_Kumo_FollowKart(self, work);
            break;
        case ITEM_REACT_BLOCKED:
            Item_Kumo_Burst(self, work);
            self->Finish();
            break;
        case ITEM_REACT_TETHER:
            Item_Kumo_TetherToKart(self, work);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_Kumo_Burst(self, work);
            self->Finish();
            break;
        case ITEM_REACT_TORNADO:
            Item_Kumo_Whirl(self, work);
            break;
        case ITEM_REACT_WALL:
            Item_Kumo_Burst(self, work);
            self->Finish();
            break;
        case ITEM_REACT_FELL:
            Item_TickFallFade(self, work);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_TickFallFade(self, work);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }
    self->Move();
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    self->sprite.TickAnim();
    if (work->fx) {
        Vec jointPos;
        switch (self->kind) {
        case ITEM_RAI_UN:
            JointByName_GetWorldPosition(&jointPos, &self->sprite, "item_raiun_center1_joint");
            jointPos.y -= 2.0f;
            if (self->sprite.animated != 0) {
                work->fx->ThunderUp_FollowItem(jointPos, self->scale, self->sprite.alpha);
            } else {
                work->fx->ThunderUp_FollowItem(jointPos, self->scale, 0.0f);
            }
            break;
        case ITEM_YUKI_GUMO:
            JointByName_GetWorldPosition(&jointPos, &self->sprite, "item_yukigumo_center1_joint");
            jointPos.y -= 6.0f;
            if (self->sprite.animated != 0) {
                work->fx->RainOrSnow_FollowItem(jointPos, self->scale, self->sprite.alpha);
            } else {
                work->fx->RainOrSnow_FollowItem(jointPos, self->scale, 0.0f);
            }
            break;
        case ITEM_AMA_GUMO:
            JointByName_GetWorldPosition(&jointPos, &self->sprite, "item_amagumo_center1_joint");
            jointPos.y -= 5.0f;
            if (self->sprite.animated != 0) {
                work->fx->RainOrSnow_FollowItem(jointPos, self->scale, self->sprite.alpha);
            } else {
                work->fx->RainOrSnow_FollowItem(jointPos, self->scale, 0.0f);
            }
            break;
        }
    }
    Timers_Tick(work->timers);
}

/* In the hand, until it is thrown or taken away. */
static inline void TickHeld(ItemObject *self, CloudItemWork *work) {
    switch (self->subStep) {
    case ITEM_STEP_SETUP:
        self->ShowOnHand(KUMOANIM_HELD);
        self->subStep++;
    case ITEM_STEP_RUN:
        self->HoldOnHandJoint(work->driver, 0.5f, DEG_TO_RAD(-15.0f), 1.7f);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            self->Throw(&work->launch, 5.0f, 0.0f, &work->offset);
            break;
        case ITEM_LAUNCH_DISCARD:
            self->Discard(&work->launch);
            break;
        default:
            work->driver->GetJointTranslation(KARTJOINT_HAND, &work->offset);
            break;
        }
        break;
    }
}

/* In the hand until thrown (ITEM_LAUNCH_RELEASE) or taken away
 * (ITEM_LAUNCH_DISCARD), then flies at its target for 300 frames and turns
 * into the reaction its collision gives. */
void Item_Kumo_HeldThrown(ItemObject *self, CloudItemWork *work) {
    int hit;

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
            self->StartSpriteAnim(KUMOANIM_WIND_UP);
            ItemObject_GetGroundTypeAt(self->position, &work->groundY);
            work->groundY = self->position.y - work->groundY;
            Timers_Start(work->timers, 300);
            self->subStep++;
        case ITEM_CHASE_WIND_UP:
            self->StartAnimAfter(KUMOANIM_FLY);
            break;
        case ITEM_CHASE_RUN:
            self->RunOn();
            break;
        }
        self->HomingScanAndSteer(&self->rotation.y, 0);
        self->EaseScale(3.0f);
        hit = self->CheckCollision();
        switch (hit) {
        case ITEMCOLL_HIT:
            self->SayHit(work->driver);
        case ITEMCOLL_BLOCKED:
            self->SayIfBlocked(work, hit);
        case ITEMCOLL_HELD:
            if (hit == ITEMCOLL_HELD) {
                self->SayHeld(work->driver);
            }
            self->StrikeAndEnd(hit, &work->target);
            if (hit == ITEMCOLL_HIT) {
                self->React(ITEM_REACT_HIT_KART);
            } else if (hit == ITEMCOLL_BLOCKED) {
                self->React(ITEM_REACT_BLOCKED);
            } else {
                self->React(ITEM_REACT_TETHER);
            }
            return;
        case ITEMCOLL_DEFLECTED:
            self->SayDeflected(work->driver);
            work->homing = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), self->position,
                                            self->velocity);
            self->FlyFreeFor(&work->timers[1], 5);
            break;
        case ITEMCOLL_NO_HIT:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        self->BackOnTrackAfter(work->timers[1]);
        if (self->hitState == ITEMHIT_HIT) {
            self->HitOff();
            self->ReactToHitStopping();
            return;
        }
        if (self->CheckWallCollision()) {
            self->StopAndReact(ITEM_REACT_WALL);
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &work->groundY) && self->subStep == ITEM_CHASE_RUN) {
            self->HitOffAndReact(ITEM_REACT_FELL);
            return;
        }
        self->TimeOutChase(work->timers[0]);
        break;
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_TickFallFade(ItemObject *self, CloudItemWork *work) {
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &work->groundY);
        self->BeginFallFade(&work->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0 && self->FadeStep(0.05f)) {
        self->Finish();
        return;
    }
    self->FallUnlessTimeout(-0.1f);
    if (ItemObject_GetGroundTypeAt(self->position, &groundY)) {
        self->RideGround(groundY, work->groundY);
    }
    self->EaseScale(3.0f);
}

/* The value of the four-point curve c at x, linear between the points and
 * held at the ends. */
inline void ScalarCurve4::Eval(float x, float *out) {
    if (x <= t[0]) {
        *out = v[0];
        return;
    }
    if (t[3] <= x) {
        *out = v[3];
        return;
    }
    for (int j = 0; j < 3; j++) {
        if (t[j] <= x && x <= t[j + 1]) {
            float blend = (x - t[j]) * (1.0f / (t[j + 1] - t[j]));
            *out = blend * (v[j + 1] - v[j]) + v[j];
        }
    }
}

/* The steps of a cloud over the kart it hit (0 is ITEM_STEP_SETUP). */
enum KumoStep {
    KUMO_GROW = 1,  /* grows to full size, then starts its weather */
    KUMO_RAIN = 2,  /* for 1800 frames (thunder every 60) */
    KUMO_FADE = 3
};

static inline void ScaleCloud(ItemObject *self, const char *body, float modelScale, Vec &bodyScale, float chn6Scale) {
    self->sprite.SetJointScaleByName("item_model_joint", modelScale, modelScale, modelScale);
    self->sprite.SetJointScaleByName(body, bodyScale.x, bodyScale.y, bodyScale.z);
    self->sprite.SetJointScaleByName("item_me_chn6_joint", chn6Scale, chn6Scale, 1.0f);
}

inline void VecCurve5::GetKey(int i, Vec *out) {
    out->x = x[i];
    out->y = y[i];
    out->z = z[i];
}

/* Two ways to end the weather's looping sound: on its channel, and by its
 * id. */
static inline void EndLoop(CloudItemWork *work, int id) {
    SoundMgr_EndSE(id, work->seCh);
    work->seLoop = 0;
}

static inline void StopLoop(CloudItemWork *work, int id) {
    if (work->seLoop != 0) {
        SoundMgr_StopSE_OrSpecial(id, 0);
    }
    work->seLoop = 0;
}

/* The time is up: rain, snow or thunder stops. */
static inline void StopWeather(ItemObject *self, CloudItemWork *work) {
    if (work->timers[0] == 0) {
        if ((self->kind == ITEM_AMA_GUMO || self->kind == ITEM_YUKI_GUMO) && work->fx != 0) {
            work->fx->work.cloud.raining = 0;
        }
        if (self->kind == ITEM_RAI_UN) {
            EndLoop(work, SE_RAIUN_LOOP);
        }
        if (self->kind == ITEM_AMA_GUMO) {
            EndLoop(work, SE_AMAGUMO_LOOP);
        }
        self->step++;
    }
}

/* Grows to full size over its kart, then the weather starts. */
static inline void Grow(ItemObject *self, CloudItemWork *work) {
    work->grow += 0.05f;
    if (1.0f < work->grow) {
        work->grow = 1.0f;
        switch (self->kind) {
        case ITEM_RAI_UN:
            work->fx = DrawEffect_SpawnDirect(Effect_ThunderUp_Init);
            work->seLoop = 1;
            break;
        case ITEM_YUKI_GUMO:
            work->fx = DrawEffect_SpawnDirect(Effect_RainOrSnow_Init);
            if (work->fx != 0) {
                work->fx->work.cloud.raining = 1;
                work->fx->variant = WEATHERFX_SNOW;
            }
            break;
        case ITEM_AMA_GUMO:
            work->fx = DrawEffect_SpawnDirect(Effect_RainOrSnow_Init);
            if (work->fx != 0) {
                work->fx->work.cloud.raining = 1;
            }
            work->seLoop = 1;
            break;
        }
        self->step++;
    }
}

/* Over the kart it hit for up to 1800 frames: the thunder cloud shocks it
 * (ITEMFX_THUNDER_SHOCK, SE_THUNDER_SHOCK), the snow and rain clouds start
 * their weather effect (thunder and rain with a looping sound); it leaves when
 * the kart's item effect bit ends or the kart is struck. */
void Item_Kumo_FollowKart(ItemObject *self, CloudItemWork *work) {
    float chn6Scale;
    ItemEffectBus *bus;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(KUMOANIM_OVER_KART);
        self->StopNoShadow();
        work->grow = 0.0f;
        Timers_Start(work->timers, 1800);
        work->timers[2] = 10;
        work->seLoop = 0;
        work->seCh = -1;
        self->step++;
    case KUMO_GROW:
        Grow(self, work);
        break;
    case KUMO_RAIN:
        if (self->kind == ITEM_RAI_UN && work->timers[1] == 0) {
            if (work->target->itemBus != 0) {
                work->target->itemBus->OrMask(ITEMFX_THUNDER_SHOCK);
            }
            if (work->fx != 0) {
                work->fx->work.thunder.strike = 1;
            }
            SoundMgr_PlaySE_Positional(SE_THUNDER_SHOCK, self->position);
            work->timers[1] = 60;
        }
        StopWeather(self, work);
        break;
    case KUMO_FADE:
        if (self->FadeStep(0.05f)) {
            DrawEffect_FreeAndClear(&work->fx);
            self->Finish();
            return;
        }
        break;
    }

    self->HideInFirstPerson(work->target);

    if (work->grow == 1.0f && (bus = work->target->itemBus) != 0) {
        if (bus->HasFlag(ITEMFX_ITEM_STRUCK)) {
            Item_Kumo_Burst(self, work);
            DrawEffect_FreeAndClear(&work->fx);
            if (self->kind == ITEM_RAI_UN) {
                StopLoop(work, SE_RAIUN_LOOP);
            }
            if (self->kind == ITEM_AMA_GUMO) {
                StopLoop(work, SE_AMAGUMO_LOOP);
            }
            self->Finish();
            return;
        }
        switch (self->kind) {
        case ITEM_RAI_UN:
            if (!bus->HasFlag(ITEMFX_RAI_UN)) {
                work->timers[0] = 0;
            }
            break;
        case ITEM_YUKI_GUMO:
            if (!bus->HasFlag(ITEMFX_YUKI_GUMO)) {
                work->timers[0] = 0;
            }
            break;
        case ITEM_AMA_GUMO:
            if (!bus->HasFlag(ITEMFX_AMA_GUMO)) {
                work->timers[0] = 0;
            }
            break;
        }
    }

    Vec kartPos;
    work->target->GetRootPosition(&kartPos);
    Vec offset = { 0.0f, 25.0f, 5.0f };
    Vec *camera = &g_drawEffectCamera.eye;
    Vec2_RotateY(&offset, &offset, Vec3_HorizontalYawTo(&kartPos, camera));
    Vec target;
    Vec3_Add_DestFirst(&target, &kartPos, &offset);
    Vec3_Lerp(&self->position, target, self->position, work->grow);
    float yaw = Vec3_HorizontalYawTo(camera, &target);
    self->rotation.x =
        Angle_Wrap(self->rotation.x * (1.0f - work->grow) + -DEG_TO_RAD(15.0f) * work->grow);
    self->rotation.y =
        Angle_Wrap(BlendTo(yaw, self->rotation.y, work->grow));
    self->EaseScale(1.2f * work->target->GetItemSizeFactor());
    if (self->sprite.state == SPRITE_ANIM_DONE) {
        self->StartSpriteAnim(KUMOANIM_HELD);
    }

    ScalarCurve4 modelCurve = { { 0.0f, 10.0f, 20.0f, 30.0f }, { 1.0f, 0.5f, 1.4f, 1.0f } };
    VecCurve5 bodyCurve = {
        { 0.0f, 8.0f, 15.0f, 23.0f, 30.0f },
        { 1.0f, 1.3458f, 1.7f, 1.8f, 2.0f },
        { 1.0f, 0.8496f, 1.1158f, 0.9f, 1.0f },
        { 1.0f, 1.0817f, 0.9843f, 0.984f, 1.0f },
    };
    Vec bodyScale = { 1.0f, 1.0f, 1.0f };
    float modelScale = 1.0f;
    if (self->sprite.anim == KUMOANIM_OVER_KART) {
        float x = self->sprite.frame;
        modelCurve.Eval(x, &modelScale);
        if (x <= bodyCurve.t[0]) {
            bodyCurve.GetKey(0, &bodyScale);
        } else if (bodyCurve.t[4] <= x) {
            bodyCurve.GetKey(4, &bodyScale);
        } else {
            for (int i = 0; i < 4; i++) {
                if (bodyCurve.t[i] <= x && x <= bodyCurve.t[i + 1]) {
                    float blend = (x - bodyCurve.t[i]) * (1.0f / (bodyCurve.t[i + 1] - bodyCurve.t[i]));
                    bodyScale.x = blend * (bodyCurve.x[i + 1] - bodyCurve.x[i]) + bodyCurve.x[i];
                    bodyScale.y = blend * (bodyCurve.y[i + 1] - bodyCurve.y[i]) + bodyCurve.y[i];
                    bodyScale.z = blend * (bodyCurve.z[i + 1] - bodyCurve.z[i]) + bodyCurve.z[i];
                }
            }
        }
        chn6Scale = (1.4f - 1.0f) * (x / 30.0f) + 1.0f;
    } else {
        bodyCurve.GetKey(4, &bodyScale);
        modelScale = modelCurve.v[3];
        chn6Scale = 1.4f;
    }
    bodyScale.x *= 0.85f;

    switch (self->kind) {
    case ITEM_RAI_UN:
        ScaleCloud(self, "item_raiun_joint", modelScale, bodyScale, chn6Scale);
        break;
    case ITEM_YUKI_GUMO:
        ScaleCloud(self, "item_yukigumo_joint", modelScale, bodyScale, chn6Scale);
        break;
    case ITEM_AMA_GUMO:
        ScaleCloud(self, "item_amagumo_joint", modelScale, bodyScale, chn6Scale);
        break;
    }

    if (self->kind == ITEM_RAI_UN) {
        if (work->seCh < 0) {
            if (work->seLoop != 0) {
                work->seCh = SoundMgr_FindFreeSEChannel(SE_RAIUN_LOOP);
                if (work->seCh >= 0) {
                    SoundMgr_PlaySE_Positional(SE_RAIUN_LOOP, self->position, work->seCh);
                }
            }
        } else {
            SoundMgr_SetPos_WithChannel(SE_RAIUN_LOOP, self->position, work->seCh);
        }
    }
    if (self->kind == ITEM_AMA_GUMO) {
        if (work->seCh < 0) {
            if (work->seLoop != 0) {
                work->seCh = SoundMgr_FindFreeSEChannel(SE_AMAGUMO_LOOP);
                if (work->seCh >= 0) {
                    SoundMgr_PlaySE_Positional(SE_AMAGUMO_LOOP, self->position, work->seCh);
                }
            }
        } else {
            SoundMgr_SetPos_WithChannel(SE_AMAGUMO_LOOP, self->position, work->seCh);
        }
    }
}

/* ITEMCOLL_HELD (ItemObject::CheckCollision never returns it): shrinks into
 * the target's teresa joint (KARTJOINT_TERESA); the target gets the item. */
static void Item_Kumo_TetherToKart(ItemObject *self, CloudItemWork *work) {
    self->ReturnToOwnerAnimFirst(&work->grow, &work->tetherScale, 2, DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f));
}

/* Caught by a tornado: whirls round it for 30 frames. */
static void Item_Kumo_Whirl(ItemObject *self, CloudItemWork *work) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(KUMOANIM_FLY);
        self->BeginWhirl(&work->offset);
        work->timers[0] = 30;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    self->EaseScale(3.0f);
    self->WhirlThenFinish(&work->offset, work->timers[0], DEG_TO_RAD(15.0f), DEG_TO_RAD(15.0f));
}

/* Bursts into four puffs of smoke tinted for the kind, with SE_ITEM_BURST. */
void Item_Kumo_Burst(ItemObject *self, CloudItemWork *work) {
    Vec pos;
    Vec tint;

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
        Vec3_Set(&tint, 0.6f, 0.6f, 0.7f);
        break;
    case ITEM_YUKI_GUMO:
        Vec3_Set(&tint, 1.0f, 1.2f, 1.5f);
        break;
    case ITEM_AMA_GUMO:
        Vec3_Set(&tint, 0.7f, 0.8f, 1.0f);
        break;
    }
    for (int i = 0; i < 4; i++) {
        DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (smoke) {
            Vec3_Copy(&smoke->pos, &pos);
            Vec3_Set(&smoke->vel, 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            smoke->Scatter(-180.0f, 180.0f);
            smoke->work.smoke.grows = 1;
            smoke->work.smoke.size = SMOKE_NORMAL;
            smoke->work.smoke.kind = SMOKE_WHITE;
            smoke->work.driver = work->target;
            Vec3_Copy(&smoke->work.offset, &tint);
            smoke->work.smoke.shade = SMOKE_FULL;
        }
    }
    SoundMgr_PlaySE_Positional(SE_ITEM_BURST, self->position);
}
