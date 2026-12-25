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
#include "game/SpriteSlot.h"
#include "game/KartItem.h"
#include "game/ItemTracker.h"
#include "game/clGame.h"

/* The part model's base scale; the anim keys below scale it per axis. */
static const Vec sKartPartBaseScale = { 1.0f, 1.0f, 1.0f };

#include "game/ItemObjectManager.h"
#include "game/byvalue/ItemObject_GetGroundTypeAt.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSpawn.h"
extern void VfxEffect_InitVariantAndResetPos(DrawEffect *self, int variant, float x, float y, float z); /* DrawEffectHitFx.c takes the variant as unsigned char; this unit passes an int */
#include "game/ItemAlias.h"
#include "game/byvalue/Item_ComputeYawRelativeApproach.h"



typedef struct BurstPos {
    Vec v[6];
} BurstPos;

typedef struct KartPartScaleKeys {
    float t[12];
    float v[12];
} KartPartScaleKeys;

extern void DrawEffect_KartWheel_TripleChildSpawn(struct DrawEffect *); /* with DrawEffectSmokeFx.h in place of this copy the unit does not build the same */
extern void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *w);
#include "game/byvalue/Vec3_AddNormalizedXZ.h"
#include "game/SoundMgr_SE.h"
#include "game/byvalue/Mtx44_Translate.h"
#include "game/DbgScene_CopyMatrix3x4Transpose.h"
#include "game/Mtx_TransposeToMtx44.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/ItemHitInline.h"
#include "game/ItemDispose.h"
#include "game/ItemSpriteInline.h"
#ifdef __MWERKS__
extern void DrawEffect_KartWheel_TripleChildUpdate(DrawEffect *child, Vec pos, float scale, float alpha); /* the MWCC callers' by-value view; the definition takes the address (docs/notes/port_abi.md) */
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void DrawEffect_KartWheel_TripleChildUpdate(DrawEffect *, Vec *, float, float);
static inline void DrawEffect_KartWheel_TripleChildUpdate_ByValue(void *child, Vec pos, float scale, float alpha) { DrawEffect_KartWheel_TripleChildUpdate(child, &pos, scale, alpha); }
#define DrawEffect_KartWheel_TripleChildUpdate DrawEffect_KartWheel_TripleChildUpdate_ByValue
#endif
extern void DrawEffect_ApplyScaleAndIntensity(DrawEffect *effect, Vec pos, float scale, float alpha); /* with DrawEffectHitFx.h in place of this copy the unit does not build the same */

/* The part breaks into six pieces: which piece model each one uses, by part
 * kind, and the pieces' scales. */
static inline void Item8010376C_SpawnPieces(ItemObject *self, ThrownItemWork *w)
{
    unsigned char idx[3][6] = { { 0, 0, 1, 1, 2, 2 }, { 0, 0, 1, 1, 1, 1 }, { 0, 0, 5, 5, 5, 5 } };
    BurstPos pos = { { { 1.5f, 1.5f, 1.5f }, { 0.3f, 0.2f, 0.3f }, { 0.5f, 0.0f, 1.0f },
                       { 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.0f }, { 0.4f, 0.4f, 0.8f } } };
    DrawEffect *e;
    int i;
    unsigned char k;

    for (i = 0; i < 6; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->position);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->flags[0] = 1;
            e->flags[1] = 2;
            e->driver = w->target;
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
                e->flags[2] = 2;
            } else {
                e->flags[2] = 0;
            }
            Vec3_Copy(&e->offset, &pos.v[k]);
            e->flags[3] = 1;
        }
    }
    SoundMgr_PlaySE_Positional(0x87, self->position, 0);
    Item_SetState(self, ITEM_STATE_DONE);
}

static inline void Item8010376C_Burst(ItemObject *self, ThrownItemWork *w)
{
    self->sprite.animated = 0;
    Item8010376C_SpawnPieces(self, w);
}

static void Item8010376C_Explode(ItemObject *self, ThrownItemWork *w)
{
    Item8010376C_Burst(self, w);
}

static void Item_KartPart_OrbitBack(ItemObject *self, ThrownItemWork *w)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_BeginOrbitHitterFor(self, &w->anchor, &w->timers[0], 30);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    Item_DecayVelocityScalar(self, 2.0f);
    if (Item_OrbitAnchorKart(self, &w->anchor, w->timers[0], 0.26179934f, 0.26179934f)) {
        Item_Finish(self);
    }
}

static void Item_KartPart_TetherToKart(ItemObject *self, ThrownItemWork *w)
{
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

static void Item8010376C_Rebound(ItemObject *self, ThrownItemWork *w)
{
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
                Item8010376C_Burst(self, w);
                return;
            }
        }
        break;
    case 2:
        Vec3_Scale(0.9f, &w->offset, &w->offset);
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            Item_Finish(self);
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&p, KartDriver_GetKartRootMtx(w->target));
    Vec3_Add_DestFirst(&self->position, &p, &w->offset);
    Item_DecayVelocityScalar(self, 2.0f);
}

static void Item8010376C_GroundFade(ItemObject *self, ThrownItemWork *w)
{
    float gy;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        ItemObject_GetGroundTypeAt(self->position, &w->u18.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    if (w->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.alpha = 0.0f;
            Item_SetState(self, ITEM_STATE_DONE);
            return;
        }
    }
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    if (ItemObject_GetGroundTypeAt(self->position, &gy, 0)) {
        self->position.y = self->position.y + (gy - w->u18.groundY);
        w->u18.groundY = gy;
    }
    Item_DecayVelocityScalar(self, 2.0f);
}

void Item_KartPart_HeldThrown(ItemObject *self, ThrownItemWork *w)
{
    int hit;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_NextStep(self);
    case ITEM_STEP_RUN:
        switch (self->subStep) {
        case ITEM_STEP_SETUP:
            w->applyTransform = 0;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            Item_BeginFadeIn(self);
            self->subStep++;
        case ITEM_STEP_RUN:
            if (self->kind != ITEM_ONBORO_HANDLE) {
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, -0.785398f, 1.2f, self, 1);
            } else {
                GabyouItem_BuildLocalTransformFromHandJoint(3.0f, -0.26179934f, 1.2f, self, 1);
            }
            Item_HideDuringCoinJump(self, w->driver);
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
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            w->fx2 = DrawEffect_SpawnDirect(Effect_Cluster16_Update);
            VfxEffect_InitVariantAndResetPos(w->fx2, 0, 0.5f, 0.0f, 0.8f);
            self->subStep++;
        case ITEM_STEP_RUN:
            if (self->sprite.state == SPRITE_ANIM_DONE) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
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
        Item_DecayVelocityScalar(self, 2.0f);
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
            w->approach = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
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
        if ((signed char)self->hitState == ITEMHIT_HIT) {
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

KartPartScaleKeys g_kartPartScaleKeys[3] = {
    { { 0.0f, 8.0f, 17.0f, 25.0f, 33.0f, 41.0f, 70.0f, 78.0f, 88.0f, 97.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.5072f, 1.8807f, 1.6317f, 1.706f, 1.706f, 0.6193f, 1.0977f, 0.8751f, 0.999f, 1.0f } },
    { { 0.0f, 11.0f, 20.0f, 28.0f, 36.0f, 41.0f, 70.0f, 82.0f, 90.0f, 102.0f, 110.0f, 140.0f }, { 1.0f, 2.4396f, 1.381f, 1.7734f, 1.6317f, 1.6995f, 1.6995f, 0.5406f, 1.1039f, 0.8203f, 0.9998f, 1.0f } },
    { { 0.0f, 10.0f, 19.0f, 27.0f, 35.0f, 41.0f, 70.0f, 85.0f, 96.0f, 103.0f, 110.0f, 140.0f }, { 1.0f, 2.6036f, 1.381f, 1.8801f, 1.6317f, 1.7006f, 1.7006f, 0.5498f, 1.1018f, 0.8584f, 1.0002f, 1.0f } }
};

void Item_Tick_KartPart(ItemObject *self)
{
    ThrownItemWork *w = (ThrownItemWork *)self->work;
    float m[4][4];
    float mA[4][4];
    float mB[4][4];
    Vec scale;
    Vec jp;
    KartPartScaleKeys *key;
    float *out;
    int j;
    int k;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_ONBORO_HANDLE:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5A);
            break;
        case ITEM_DEKATIBI_TIYA:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5B);
            break;
        case ITEM_KAKUKAKU_TIYA:
            SpriteSlot_InitNonLoop(&self->sprite, 0x5C);
            break;
        }
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        w->applyTransform = 1;
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = ITEMHIT_OFF;
        w->frame = 0.0f;
        w->fx = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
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
            Item8010376C_Rebound(self, w);
            break;
        case ITEM_REACT_TETHER:
            Item_KartPart_TetherToKart(self, w);
            break;
        case ITEM_REACT_ITEM_HIT:
            Item8010376C_Explode(self, w);
            break;
        case ITEM_REACT_PUSHED:
            Item_KartPart_OrbitBack(self, w);
            break;
        case ITEM_REACT_WALL:
            Item8010376C_Explode(self, w);
            break;
        case ITEM_REACT_FELL:
            Item8010376C_GroundFade(self, w);
            break;
        case ITEM_REACT_TIMEOUT:
            Item8010376C_GroundFade(self, w);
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
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m);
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
        scale = sKartPartBaseScale;
        for (j = 0; j < 3; j++) {
            key = &g_kartPartScaleKeys[j];
            out = &(&scale.x)[j];
            for (k = 0; k < 11; k++) {
                if (key->t[k] <= w->frame && w->frame <= key->t[k + 1]) {
                    *out = (w->frame - key->t[k]) * ((key->v[k + 1] - key->v[k]) / (key->t[k + 1] - key->t[k])) + key->v[k];
                    *out *= 0.7f;
                }
            }
        }
        Mtx_TransposeToMtx44(mA, self->sprite.matrix);
        Matrix4_Identity(mB);
        Mtx44_Scale_PerAxis(mB, mB, scale.x, scale.y, scale.z);
        Matrix4_Multiply(mA, mB, mA);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, mA);
    }
    SpriteSlot_TickAnim(&self->sprite);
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
            w->fx->ramp.t = w->frame / 140.0f;
        } else {
            w->fx->ramp.t += 0.007142857f;
            if (1.0f < w->fx->ramp.t) {
                w->fx->ramp.t -= 1.0f;
            }
        }
        if (self->sprite.animated) {
            DrawEffect_KartWheel_TripleChildUpdate(w->fx, jp, self->scale, self->sprite.alpha);
        } else {
            DrawEffect_KartWheel_TripleChildUpdate(w->fx, jp, self->scale, 0.0f);
        }
    }
    DrawEffect_ApplyScaleAndIntensity(w->fx2, jp, self->scale, self->sprite.alpha);
    ItemObject_TickTimers(w->timers);
}

