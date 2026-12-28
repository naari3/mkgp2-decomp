/* 0x80103144..0x801046C4: the thrown kart parts (ITEM_KAKUKAKU_TIYA,
 * ITEM_DEKATIBI_TIYA, ITEM_ONBORO_HANDLE), which break into six pieces. */
#include "game/voice/RaceVoice.h"
#include "game/ItemMotionInline.h"
#include "game/ItemOrbitInline.h"
#include "game/types/DrawEffect.h"
#include "game/Item.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/ThrownItemWork.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
#include "game/ItemAlias.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#include "game/ItemTicks.h"

/* The part model's base scale; the anim keys below scale it per axis. */
static const Vec sKartPartBaseScale = { 1.0f, 1.0f, 1.0f };

struct DrawEffect;

struct BurstPos {
    Vec v[6];
};

struct KartPartScaleKeys {
    float t[12];
    float v[12];
};

extern void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *w);

KartPartScaleKeys g_kartPartScaleKeys[3] = {
    { { 0.0f, 8.0f, 17.0f, 25.0f, 33.0f, 41.0f, 70.0f, 78.0f, 88.0f, 97.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.5072f, 1.8807f, 1.6317f, 1.706f, 1.706f, 0.6193f, 1.0977f, 0.8751f, 0.999f, 1.0f } },
    { { 0.0f, 11.0f, 20.0f, 28.0f, 36.0f, 41.0f, 70.0f, 82.0f, 90.0f, 102.0f, 110.0f, 140.0f }, { 1.0f, 2.4396f, 1.381f, 1.7734f, 1.6317f, 1.6995f, 1.6995f, 0.5406f, 1.1039f, 0.8203f, 0.9998f, 1.0f } },
    { { 0.0f, 10.0f, 19.0f, 27.0f, 35.0f, 41.0f, 70.0f, 85.0f, 96.0f, 103.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.381f, 1.8801f, 1.6317f, 1.7006f, 1.7006f, 0.5498f, 1.1018f, 0.8584f, 1.0002f, 1.0f } }
};

static void Item_KartPart_Explode(ItemObject *self, ThrownItemWork *w);
static void Item_KartPart_OrbitBack(ItemObject *self, ThrownItemWork *w);
static void Item_KartPart_TetherToKart(ItemObject *self, ThrownItemWork *w);
static void Item_KartPart_Rebound(ItemObject *self, ThrownItemWork *w);
static void Item_KartPart_GroundFade(ItemObject *self, ThrownItemWork *w);

/* A thrown kart part: held and thrown at its target; it rebounds off the
 * kart it hits, breaks up on an item or a wall, circles a kart that pushes
 * it, or falls and fades. The kakukaku tyre carries its smoke and glow
 * (DrawEffect_Kakukaku_SpawnChildren), placed at the part's joint. */
void Item_Tick_KartPart(ItemObject *self) {
    ThrownItemWork *w = (ThrownItemWork *)self->work;
    float m[4][4];
    float mA[4][4];
    float mB[4][4];
    KartPartScaleKeys *key;
    float *out;
    int j;
    int k;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_ONBORO_HANDLE:
            self->sprite.Init(ITEMMODEL_IT_C_03_OLD_HANDLE);
            break;
        case ITEM_DEKATIBI_TIYA:
            self->sprite.Init(ITEMMODEL_IT_C_02_DEKACHIBI_TIRE);
            break;
        case ITEM_KAKUKAKU_TIYA:
            self->sprite.Init(ITEMMODEL_IT_C_01_KAKU_TIRE);
            break;
        }
        self->sprite.SetMatrixSourceEnabled(1);
        w->applyTransform = 1;
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = ITEMHIT_OFF;
        w->frame = 0.0f;
        w->fx = DrawEffect_SpawnDirect(DrawEffect_Kakukaku_SpawnChildren);
        if (w->fx != 0) {
            w->fx->variant = self->kind;
        }
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        Item_KartPart_HeldThrown(self, w);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case ITEM_REACT_HIT_KART:
            Item_KartPart_Rebound(self, w);
            break;
        case ITEM_REACT_TETHER:
            Item_KartPart_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item_KartPart_Explode(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Item_KartPart_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Item_KartPart_Explode(self, w);
            break;
        case ITEM_REACT_FELL:
            Item_KartPart_GroundFade(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item_KartPart_GroundFade(self, w);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        if (w->fx != 0) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        if (w->fx2 != 0) {
            w->fx2->finished = 1;
        }
        w->fx2 = 0;
        Item_Dispose(self);
        return;
    }
    Item_Move(self);
    if (w->applyTransform) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m);
    }
    if (self->kind == ITEM_DEKATIBI_TIYA) {
        if (self->sprite.anim != 1) {
            w->frame += 2.0f;
            if (140.0f <= w->frame) {
                w->frame -= 140.0f;
            }
        } else {
            w->frame = 0.0f;
        }
        Vec scale = sKartPartBaseScale;
        for (j = 0; j < 3; j++) {
            key = &g_kartPartScaleKeys[j];
            out = &(&scale.x)[j];
            for (k = 0; k < 11; k++) {
                if (key->t[k] <= w->frame && w->frame <= key->t[k + 1]) {
                    *out =
                        (w->frame - key->t[k]) * ((key->v[k + 1] - key->v[k]) / (key->t[k + 1] - key->t[k])) +
                        key->v[k];
                    *out *= 0.7f;
                }
            }
        }
        Mtx_TransposeToMtx44(mA, self->sprite.matrix);
        Matrix4_Identity(mB);
        Mtx44_Scale_PerAxis(mB, mB, scale.x, scale.y, scale.z);
        Matrix4_Multiply(mA, mB, mA);
        Mtx_TransposeFromMtx44(self->sprite.matrix, mA);
    }
    self->sprite.TickAnim();
    Vec jp;
    switch (self->kind) {
    case ITEM_ONBORO_HANDLE:
        JointByName_GetWorldPosition(&jp, &self->sprite, "handle_motion_4_motion_joint");
        break;
    case ITEM_DEKATIBI_TIYA:
        JointByName_GetWorldPosition(&jp, &self->sprite, "taiya_5_center_joint");
        break;
    case ITEM_KAKUKAKU_TIYA:
        JointByName_GetWorldPosition(&jp, &self->sprite, "kaku_taiya_motion_motion_joint");
        break;
    }
    if (w->fx != 0) {
        if (self->kind == ITEM_DEKATIBI_TIYA) {
            w->fx->work.ramp.t = w->frame / 140.0f;
        } else {
            w->fx->work.ramp.t += 0.007142857f;
            if (1.0f < w->fx->work.ramp.t) {
                w->fx->work.ramp.t -= 1.0f;
            }
        }
        if (self->sprite.animated) {
            DrawEffect_Kakukaku_Update(w->fx, jp, self->scale, self->sprite.alpha);
        } else {
            DrawEffect_Kakukaku_Update(w->fx, jp, self->scale, 0.0f);
        }
    }
    Effect_GlowTrail_FollowItem(w->fx2, jp, self->scale, self->sprite.alpha);
    ItemObject_TickTimers(w->timers);
}

/* In the hand until thrown or dropped, then rolls at its target and turns
 * into the reaction its collision gives. */
void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *w) {
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            w->applyTransform = 0;
            self->sprite.SetAnim(0, 0.0f);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            if (self->kind != ITEM_ONBORO_HANDLE) {
                Item_BuildLocalTransformFromHandJoint(3.0f, -0.785398f, 1.2f, self, 1);
            } else {
                Item_BuildLocalTransformFromHandJoint(3.0f, -0.26179934f, 1.2f, self, 1);
            }
            Item_HideInFirstPerson(self, w->driver);
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                w->applyTransform = 1;
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &w->anchor);
                Item_NextStep(self);
                break;
            case 2:
                w->launch = 0;
                self->sprite.alpha = 0.0f;
                Item_SetState(self, ITEM_STATE_DONE);
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->anchor, KartDriver_GetJointByIdx(w->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            Item_HitOnWithShadow(self);
            ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
            w->u18.groundY = self->position.y - w->u18.groundY;
            w->timers[0] = 300;
            w->timers[1] = 0;
            self->sprite.SetAnim(1, 0.0f);
            w->fx2 = DrawEffect_SpawnDirect(Effect_GlowTrail_Update);
            Effect_GlowTrail_SetVariantAndColor(w->fx2, 0, 0.5f, 0.0f, 0.8f);
            self->subStep++;
        case ITEM_STEP_RUN:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                self->sprite.SetAnim(2, 0.0f);
                self->subStep++;
            }
            break;
        case 2:
            Item_AccelClampVelocity(self, g_ccClass == CCCLASS_50 ? 17.0f : 22.0f,
                                    g_ccClass == CCCLASS_50 ? 1.0f : 2.0f);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_EaseScale(self, 2.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case ITEMCOLL_HIT:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                    ItemAlias_HitRemapLookup(self->kind), 0);
        case ITEMCOLL_BLOCKED:
            if (hit == ITEMCOLL_BLOCKED) {
                RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            }
            Item_HitOffKeepTarget(self, &w->target);
            if (hit == ITEMCOLL_HIT) {
                w->bounces = 1;
            } else {
                w->bounces = 0;
            }
            Item_React(self, ITEM_REACT_HIT_KART);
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
            if ((signed char)self->hitSource == ITEMHIT_SRC_ITEM) {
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
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &w->u18.groundY) && self->subStep == 2) {
            Item_HitOffAndReact(self, ITEM_REACT_FELL);
            return;
        }
        if (w->timers[0] == 0 && self->subStep == 2) {
            Item_HitOffAndReact(self, ITEM_REACT_TIMEOUT);
        }
        break;
    }
}

/* Off the course or out of time: falls (not on a time-out) and fades. */
static void Item_KartPart_GroundFade(ItemObject *self, ThrownItemWork *w) {
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
        if (self->mode != ITEM_REACT_TIMEOUT) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == ITEM_REACT_TIMEOUT) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (w->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            self->sprite.alpha = 0.0f;
            Item_SetState(self, ITEM_STATE_DONE);
            return;
        }
    }
    if (self->mode != ITEM_REACT_TIMEOUT) {
        self->velocity.y += -0.1f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y = self->position.y + (gy - w->u18.groundY);
        w->u18.groundY = gy;
    }
    Item_EaseScale(self, 2.0f);
}

/* The part breaks into six pieces: which piece model each one uses, by part
 * kind, and the pieces' scales. */
static inline void Item_KartPart_SpawnPieces(ItemObject *self, ThrownItemWork *w) {
    unsigned char idx[3][6] = { { 0, 0, 1, 1, 2, 2 }, { 0, 0, 1, 1, 1, 1 }, { 0, 0, 5, 5, 5, 5 } };
    BurstPos pos = { { { 1.5f, 1.5f, 1.5f },
                       { 0.3f, 0.2f, 0.3f },
                       { 0.5f, 0.0f, 1.0f },
                       { 1.0f, 1.0f, 1.0f },
                       { 1.0f, 1.0f, 0.0f },
                       { 0.4f, 0.4f, 0.8f } } };
    DrawEffect *e;
    int i;
    unsigned char k;

    for (i = 0; i < 6; i++) {
        e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->position);
            Vec3_Set(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->work.flags[0] = 1;
            e->work.flags[1] = 2;
            e->work.driver = w->target;
            switch (self->kind) {
            case ITEM_ONBORO_HANDLE:
                k = idx[0][i];
                break;
            case ITEM_DEKATIBI_TIYA:
                k = idx[1][i];
                break;
            case ITEM_KAKUKAKU_TIYA:
                k = idx[2][i];
                break;
            }
            if (k == 0) {
                e->work.flags[2] = 2;
            } else {
                e->work.flags[2] = 0;
            }
            Vec3_Copy(&e->work.offset, &pos.v[k]);
            e->work.flags[3] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
    Item_SetState(self, ITEM_STATE_DONE);
}

static inline void Item_KartPart_Burst(ItemObject *self, ThrownItemWork *w) {
    self->sprite.animated = 0;
    Item_KartPart_SpawnPieces(self, w);
}

/* After a kart hit: bounces off that kart, hits it and fades. */
static void Item_KartPart_Rebound(ItemObject *self, ThrownItemWork *w) {
    Vec p;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_PrepareHitRebound(self, &w->offset, &w->anchor, &w->timers[0]);
        self->step++;
    case ITEM_STEP_RUN:
        Vec3_AddNormalizedXZ(self, &w->offset, w->anchor);
        if (w->timers[0] == 0) {
            if (w->bounces) {
                ItemHit_Dispatch(self, 0, &self->position, w->target);
            }
            if (w->bounces) {
                self->step++;
            } else {
                Item_KartPart_Burst(self, w);
                return;
            }
        }
        break;
    case 2:
        Vec3_Scale(0.9f, &w->offset, &w->offset);
        if (Item_FadeStep(self, 0.05f)) {
            Item_Finish(self);
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&p, w->target->GetKartRootMtx());
    Vec3_Add_DestFirst(&self->position, &p, &w->offset);
    Item_EaseScale(self, 2.0f);
}

/* ITEMCOLL_HELD (never returned by ItemCollision_Check): shrinks into the
 * target's joint 13, and the target gets the item. */
static void Item_KartPart_TetherToKart(ItemObject *self, ThrownItemWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StopNoShadow(self);
        w->u18.groundY = 0.0f;
        w->tetherScale = self->scale;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(w->tetherScale, 0.087266445f, 0.087266445f, self, &w->u18.groundY)) {
        Item_Finish(self);
    }
}

/* Pushed by a kart (ITEM_REACT_PUSHED): circles it for 30 frames. */
static void Item_KartPart_OrbitBack(ItemObject *self, ThrownItemWork *w) {
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &w->anchor, &w->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_EaseScale(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

static void Item_KartPart_Explode(ItemObject *self, ThrownItemWork *w) {
    Item_KartPart_Burst(self, w);
}
