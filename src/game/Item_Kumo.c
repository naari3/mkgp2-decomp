#include "game/types/ItemObject.h"
#include "game/types/CloudItemWork.h"
#include "game/types/DrawEffect.h"
#include "game/types/Vec.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/CameraView.h"
#include "game/speed_curves.h"

extern void JointByName_GetWorldPosition(void *, void *slot, const char *name);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern void Effect_ExplosionPiece_Update(void);
extern DrawEffect *DrawEffect_SpawnDirect(void *);
extern void Vec3_Copy(void *dst, void *src);
extern float Rand_RangeFloat(float lo, float hi);
extern void Vec2_RotateX(void *dst, void *src, float a);
extern void Vec2_RotateY(void *, void *, float a);
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
extern void SoundMgr_PlaySE_Positional(int id, Vec *pos, int a);
static inline void SoundMgr_PlaySE_Positional_ByValue(int id, Vec pos, int a) { SoundMgr_PlaySE_Positional(id, &pos, a); }
/* 4-key scalar curve and 5-key vector curve read by Item_Kumo_FollowKart. */
typedef struct ScalarCurve4 {
    float t[4];
    float v[4];
} ScalarCurve4;

typedef struct VecCurve5 {
    float t[5];
    float x[5];
    float y[5];
    float z[5];
} VecCurve5;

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
static const char sRaiunCenterJoint[28] = "item_raiun_center1_joint";
static const char sYukigumoCenterJoint[28] = "item_yukigumo_center1_joint";
static const char sAmagumoCenterJoint[28] = "item_amagumo_center1_joint";
static const char sModelJoint[20] = "item_model_joint";
static const char sRaiunJoint[20] = "item_raiun_joint";
static const char sChain6Joint[20] = "item_me_chn6_joint";
static const char sYukigumoJoint[20] = "item_yukigumo_joint";
static const char sAmagumoJoint[20] = "item_amagumo_joint";


void Item_Kumo_Burst(ItemObject *self, CloudItemWork *sub)
{
    Vec pos;
    Vec vel;
    Vec spos;
    int i;
    DrawEffect *e;

    switch (self->kind) {
    case 0x71:
        JointByName_GetWorldPosition(&pos, &self->sprite, sRaiunCenterJoint);
        break;
    case 0x72:
        JointByName_GetWorldPosition(&pos, &self->sprite, sYukigumoCenterJoint);
        break;
    case 0x73:
        JointByName_GetWorldPosition(&pos, &self->sprite, sAmagumoCenterJoint);
        break;
    }
    switch (self->kind) {
    case 0x71:
        GetSpawnPosition(&vel, 0.6000000238418579f, 0.6000000238418579f, 0.699999988079071f);
        break;
    case 0x72:
        GetSpawnPosition(&vel, 1.0f, 1.2000000476837158f, 1.5f);
        break;
    case 0x73:
        GetSpawnPosition(&vel, 0.699999988079071f, 0.800000011920929f, 1.0f);
        break;
    }
    for (i = 0; i < 4; i++) {
        e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
        if (e) {
            Vec3_Copy(&e->pos, &pos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, Rand_RangeFloat(0.699999988079071f, 1.2999999523162842f));
            Vec2_RotateX(&e->vel, &e->vel, 0.017453288659453392f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453288659453392f * Rand_RangeFloat(-180.0f, 180.0f));
            e->flags[0] = 1;
            e->flags[1] = 2;
            e->flags[2] = 0;
            e->driver = sub->target;
            Vec3_Copy(&e->offset, &vel);
            e->flags[3] = 1;
        }
    }
    spos = self->position;
    SoundMgr_PlaySE_Positional(0x87, &spos, 0);
}

/* Item_Kumo_FollowKart: held-item tick for the 0x71..0x73 item kinds. Spawns and
 * fades the attached effect, follows the kart toward the camera side, and
 * scales its joints along keyframe curves. */


extern float BuildOrientationFromYaw(float yaw);
extern void DrawEffect_Free(void *effect);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);
extern void ItemEffectBus_OrMask(void *bus, ItemEffectMask mask);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern void *KartDriver_GetKartRootMtx(void *driver);
extern float KartFxParam_GetConst1p5(void *driver);
extern void Mtx44_GetTranslation_RowMajor(void *, void *mtx);
extern int SoundMgr_CountActiveSEInstances(int se);
#ifdef __MWERKS__
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
static inline void SoundMgr_PlaySE_WithChannel_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#define SoundMgr_PlaySE_WithChannel SoundMgr_PlaySE_WithChannel_ByValue
#endif
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetJointScaleByName(void *slot, const char *name, float x, float y, float z);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Vec3_Add_DestFirst(void *, void *, void *);
extern float Vec3_HorizontalYawTo(Vec *from, Vec *to);
#ifdef __MWERKS__
extern void Vec3_Lerp(void *dst, Vec a, Vec b, float t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(void *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(void *dst, Vec a, Vec b, float t) { Vec3_Lerp(dst, &a, &b, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif
extern void Effect_Res5F_Init(unsigned char *effect);
extern void Effect_Res7Eor62_Variant_Init(unsigned char *effect);

extern CameraView g_drawEffectCamera;


static inline unsigned char ItemBus_Has(ItemEffectBus *bus, ItemEffectMask bits)
{
    if ((bus->mask & bits) == 0) {
        return 0;
    }
    return 1;
}

static inline void ScalarCurve4_Eval(ScalarCurve4 *c, float x, float *out)
{
    int j;

    if (x <= c->t[0]) {
        *out = c->v[0];
        return;
    }
    if (c->t[3] <= x) {
        *out = c->v[3];
        return;
    }
    for (j = 0; j < 3; j++) {
        if (c->t[j] <= x && x <= c->t[j + 1]) {
            float k = (x - c->t[j]) * (1.0f / (c->t[j + 1] - c->t[j]));
            *out = k * (c->v[j + 1] - c->v[j]) + c->v[j];
        }
    }
}

extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);

static void Item_Kumo_OrbitBack(ItemObject *self, CloudItemWork *sub)
{
    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->offset, &self->position, &self->hitBy->position);
        sub->timers[0] = 30;
        self->step++;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 3.0f);
    if (Item_OrbitAnchorKart(self, &sub->offset, sub->timers[0], 0.26179934f, 0.26179934f)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void Item_Kumo_TetherToKart(ItemObject *self, CloudItemWork *sub)
{
    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        sub->u14.grow = 0.0f;
        sub->tetherScale = self->scale;
        self->step++;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->tetherScale, 0.087266445f, 0.087266445f, self, &sub->u14.grow)) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

void Item_Kumo_FollowKart(ItemObject *self, CloudItemWork *sub)
{
    Vec kartPos;
    Vec offset;
    Vec target;
    ScalarCurve4 curveA;
    VecCurve5 curveB;
    Vec scaleB;
    Vec *camera;
    float scaleA;
    float scaleC;
    float yaw;
    float x;
    int i;
    ItemEffectBus *bus;

    switch (self->step) {
    case 0:
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        sub->u14.grow = 0.0f;
        sub->timers[0] = 1800;
        sub->timers[1] = 0;
        sub->timers[2] = 10;
        sub->seLoop = 0;
        sub->seCh = -1;
        self->step++;
    case 1:
        sub->u14.grow += 0.05f;
        if (1.0f < sub->u14.grow) {
            sub->u14.grow = 1.0f;
            switch (self->kind) {
            case 0x71:
                sub->fx = DrawEffect_SpawnDirect(Effect_Res5F_Init);
                sub->seLoop = 1;
                break;
            case 0x72:
                sub->fx = DrawEffect_SpawnDirect(Effect_Res7Eor62_Variant_Init);
                if (sub->fx != 0) {
                    sub->fx->flags[0] = 1;
                    sub->fx->variant = 1;
                }
                break;
            case 0x73:
                sub->fx = DrawEffect_SpawnDirect(Effect_Res7Eor62_Variant_Init);
                if (sub->fx != 0) {
                    sub->fx->flags[0] = 1;
                }
                sub->seLoop = 1;
                break;
            }
            self->step++;
        }
        break;
    case 2:
        if (self->kind == 0x71 && sub->timers[1] == 0) {
            if (sub->target->itemBus != 0) {
                ItemEffectBus_OrMask(sub->target->itemBus, 0x4000000000000000ULL);
            }
            if (sub->fx != 0) {
                sub->fx->flags[1] = 1;
            }
            SoundMgr_PlaySE_Positional_ByValue(0x93, self->position, 0);
            sub->timers[1] = 60;
        }
        if (sub->timers[0] == 0) {
            if ((self->kind == 0x73 || self->kind == 0x72) && sub->fx != 0) {
                sub->fx->flags[0] = 0;
            }
            if (self->kind == 0x71) {
                if (sub->seCh >= 0) {
                    SoundMgr_StopSE_OrSpecial(0x92, sub->seCh);
                    sub->seCh = -1;
                }
                sub->seLoop = 0;
            }
            if (self->kind == 0x73) {
                if (sub->seCh >= 0) {
                    SoundMgr_StopSE_OrSpecial(0x9B, sub->seCh);
                    sub->seCh = -1;
                }
                sub->seLoop = 0;
            }
            self->step++;
        }
        break;
    case 3:
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            DrawEffect_Free(sub->fx);
            sub->fx = 0;
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(sub->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    if (1.0f == sub->u14.grow && (bus = sub->target->itemBus) != 0) {
        if (ItemBus_Has(bus, 0x10000ULL)) {
            Item_Kumo_Burst(self, sub);
            DrawEffect_Free(sub->fx);
            sub->fx = 0;
            if (self->kind == 0x71) {
                if (sub->seLoop != 0) {
                    SoundMgr_StopSE_OrSpecial(0x92, 0);
                }
                sub->seLoop = 0;
            }
            if (self->kind == 0x73) {
                if (sub->seLoop != 0) {
                    SoundMgr_StopSE_OrSpecial(0x9B, 0);
                }
                sub->seLoop = 0;
            }
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
        switch (self->kind) {
        case 0x71:
            if (!ItemBus_Has(bus, 0x200000ULL)) {
                sub->timers[0] = 0;
            }
            break;
        case 0x72:
            if (!ItemBus_Has(bus, 0x400000ULL)) {
                sub->timers[0] = 0;
            }
            break;
        case 0x73:
            if (!ItemBus_Has(bus, 0x100000ULL)) {
                sub->timers[0] = 0;
            }
            break;
        }
    }

    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->target));
    offset = sFollowOffset;
    camera = (Vec *)(&g_drawEffectCamera.eye);
    Vec2_RotateY(&offset, &offset, Vec3_HorizontalYawTo(&kartPos, camera));
    Vec3_Add_DestFirst(&target, &kartPos, &offset);
    Vec3_Lerp(&self->position, target, self->position, sub->u14.grow);
    yaw = Vec3_HorizontalYawTo(camera, &target);
    self->rotation.x = BuildOrientationFromYaw(self->rotation.x * (1.0f - sub->u14.grow) + -0.26179934f * sub->u14.grow);
    self->rotation.y = BuildOrientationFromYaw(yaw * sub->u14.grow + self->rotation.y * (1.0f - sub->u14.grow));
    Item_DecayVelocityScalar(self, 1.2f * KartFxParam_GetConst1p5(sub->target));
    if (self->sprite.state == 1) {
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
    }

    curveA = sGrowCurve;
    curveB = sWobbleCurve;
    scaleB = sWobbleScaleInit;
    scaleA = 1.0f;
    if (self->sprite.anim == 3) {
        x = self->sprite.frame;
        ScalarCurve4_Eval(&curveA, x, &scaleA);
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
    case 0x71:
        SpriteSlot_SetJointScaleByName(&self->sprite, sModelJoint, scaleA, scaleA, scaleA);
        SpriteSlot_SetJointScaleByName(&self->sprite, sRaiunJoint, scaleB.x, scaleB.y, scaleB.z);
        SpriteSlot_SetJointScaleByName(&self->sprite, sChain6Joint, scaleC, scaleC, 1.0f);
        break;
    case 0x72:
        SpriteSlot_SetJointScaleByName(&self->sprite, sModelJoint, scaleA, scaleA, scaleA);
        SpriteSlot_SetJointScaleByName(&self->sprite, sYukigumoJoint, scaleB.x, scaleB.y, scaleB.z);
        SpriteSlot_SetJointScaleByName(&self->sprite, sChain6Joint, scaleC, scaleC, 1.0f);
        break;
    case 0x73:
        SpriteSlot_SetJointScaleByName(&self->sprite, sModelJoint, scaleA, scaleA, scaleA);
        SpriteSlot_SetJointScaleByName(&self->sprite, sAmagumoJoint, scaleB.x, scaleB.y, scaleB.z);
        SpriteSlot_SetJointScaleByName(&self->sprite, sChain6Joint, scaleC, scaleC, 1.0f);
        break;
    }

    if (self->kind == 0x71) {
        if (sub->seCh < 0) {
            if (sub->seLoop != 0) {
                sub->seCh = SoundMgr_CountActiveSEInstances(0x92);
                if (sub->seCh >= 0) {
                    SoundMgr_PlaySE_Positional_ByValue(0x92, self->position, sub->seCh);
                }
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x92, self->position, sub->seCh);
        }
    }
    if (self->kind == 0x73) {
        if (sub->seCh < 0) {
            if (sub->seLoop != 0) {
                sub->seCh = SoundMgr_CountActiveSEInstances(0x9B);
                if (sub->seCh >= 0) {
                    SoundMgr_PlaySE_Positional_ByValue(0x9B, self->position, sub->seCh);
                }
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x9B, self->position, sub->seCh);
        }
    }
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enable);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Item_InitLaunchFromKart(float a, float b, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern char ItemObject_GetGroundTypeAt(Vec *pos, float *y, void *n);
extern void Item_AccelClampVelocity(ItemObject *self, float speedCap, float range);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec *pos, Vec *v);
extern void ItemTracker_ReleaseLock(ItemObject *self);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec *n, int a, int b);
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern void RaceVoice_OnItemMove(void *pos);
extern void ItemHit_Dispatch(ItemObject *self, int a, void *pos, void *b);
extern float Vec3_ToYaw(void *v);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern int g_ccClass;

static void Item_TickFallFade(ItemObject *self, CloudItemWork *sub)
{
    Vec g1;
    Vec g2;
    float gy;

    switch (self->step) {
    case 0:
        g1 = self->position;
        ItemObject_GetGroundTypeAt(&g1, &sub->u14.grow, 0);
        if (self->mode != 5) {
            sub->timers[0] = 10;
        } else {
            sub->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = 0.0f;
        }
        self->step++;
    case 1:
        break;
    }
    if (sub->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (self->mode != 5) {
        self->velocity.y += -0.1f;
    }
    g2 = self->position;
    if (ItemObject_GetGroundTypeAt(&g2, &gy, 0)) {
        self->position.y = self->position.y + (gy - sub->u14.grow);
        sub->u14.grow = gy;
    }
    Item_DecayVelocityScalar(self, 3.0f);
}

void Item_Kumo_HeldThrown(ItemObject *self, CloudItemWork *sub)
{
    Vec g;
    Vec apPos;
    Vec apVel;
    float range;
    float speedCap;
    int hit;

    switch (self->step) {
    case 0:
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->sprite.animated = 1;
            self->sprite.alpha = 0.0f;
            self->subStep++;
        case 1:
            GabyouItem_BuildLocalTransformFromHandJoint(0.5f, -0.26179934f, 1.7f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (sub->launch) {
            case 1:
                self->sprite.animated = 1;
                sub->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &sub->offset);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                sub->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&sub->offset, KartDriver_GetJointByIdx(sub->driver, 0xC));
                break;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            ItemTracker_AcquireLock(self);
            ItemTracker_SetTrackPhase(self, 1);
            self->hitState = 1;
            self->sprite.castShadow = 1;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            g = self->position;
            ItemObject_GetGroundTypeAt(&g, &sub->u14.grow, 0);
            sub->u14.grow = self->position.y - sub->u14.grow;
            sub->timers[0] = 300;
            sub->timers[1] = 0;
            self->subStep++;
        case 1:
            if (self->sprite.state == 1) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->subStep++;
            }
            break;
        case 2:
            range = (g_ccClass == 0) ? 1.0f : 2.0f;
            speedCap = (g_ccClass == 0) ? 17.0f : 22.0f;
            Item_AccelClampVelocity(self, speedCap, range);
            RaceVoice_OnItemMove(&self->position);
            break;
        }
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_DecayVelocityScalar(self, 3.0f);
        hit = ItemCollision_Check(self);
        switch (hit) {
        case 1:
            RaceVoice_OnItemHitKart(sub->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
        case 2:
            if (hit == 2) {
                RaceVoice_OnItemBlocked(sub->driver, ItemTracker_GetTargetKart(self));
            }
        case 4:
            if (hit == 4) {
                RaceVoice_OnItemResult4(sub->driver, ItemTracker_GetTargetKart(self));
            }
            if (hit == 1) {
                ItemHit_Dispatch(self, 0, 0, 0);
            }
            sub->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if (hit == 1) {
                self->state = 2;
                self->step = 0;
                self->mode = 0;
            } else if (hit == 2) {
                self->state = 2;
                self->step = 0;
                self->mode = 1;
            } else {
                self->state = 2;
                self->step = 0;
                self->mode = 3;
            }
            return;
        case 3:
            RaceVoice_OnItemResult3(sub->driver, ItemTracker_GetTargetKart(self));
            sub->approach = 0;
            apVel = self->velocity;
            apPos = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self), &apPos, &apVel);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timers[1] = 5;
            break;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (sub->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->state = 2;
                self->step = 0;
                self->mode = 4;
                return;
            }
            self->state = 2;
            self->step = 0;
            self->mode = 6;
            return;
        }
        if (Item_CheckWallCollision(self, 0, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 7.0f, self, &sub->u14.grow) &&
            self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (sub->timers[0] == 0 && self->subStep == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 5;
        }
        break;
    }
}

extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void Item_Kumo_HeldThrown(ItemObject *self, CloudItemWork *sub);
extern void Item_Kumo_FollowKart(ItemObject *self, CloudItemWork *sub);
extern int Item_AdvanceTetherToJoint13(float b, float c, float d, ItemObject *self, void *a);
extern void Vec3_Subtract_DestFirst(void *dst, void *a, void *b);
extern int Item_OrbitAnchorKart(ItemObject *self, void *off, unsigned int t, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void SpriteSlot_SetTransform(void *slot, float *pos, float *rot, float scale);
extern void SpriteSlot_TickAnim(void *slot);
extern void VfxEffect_UpdateChildPosScaleAlpha_Helper(void *e, Vec *pos, float scale, float alpha);
extern void VfxEffect_UpdateChildVisScale_Helper(void *e, Vec *pos, float scale, float alpha);

static inline void ItemObject_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_Kumo(ItemObject *self)
{
    CloudItemWork *sub = (CloudItemWork *)self->work;
    Vec jp;
    Vec pos;
    Vec rot;
    Vec c1;
    Vec c2;
    Vec c3;
    Vec c4;
    Vec c5;
    Vec c6;

    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0x71:
            SpriteSlot_InitNonLoop(&self->sprite, 0x6C);
            break;
        case 0x72:
            SpriteSlot_InitNonLoop(&self->sprite, 0x6D);
            break;
        case 0x73:
            SpriteSlot_InitNonLoop(&self->sprite, 0x6E);
            break;
        }
        self->sprite.flags = 4;
        self->hitPriority = 3;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_Kumo_HeldThrown(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_Kumo_FollowKart(self, sub);
            break;
        case 1:
            Item_Kumo_Burst(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 3:
            Item_Kumo_TetherToKart(self, sub);
            break;
        case 4:
            Item_Kumo_Burst(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 6:
            Item_Kumo_OrbitBack(self, sub);
            break;
        case 7:
            Item_Kumo_Burst(self, sub);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            Item_TickFallFade(self, sub);
            break;
        case 5:
            Item_TickFallFade(self, sub);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, (float *)&pos, (float *)&rot, self->scale);
    SpriteSlot_TickAnim(&self->sprite);
    if (sub->fx) {
        switch (self->kind) {
        case 0x71:
            JointByName_GetWorldPosition(&jp, &self->sprite, sRaiunCenterJoint);
            jp.y -= 2.0f;
            if (self->sprite.animated != 0) {
                c1 = jp;
                VfxEffect_UpdateChildPosScaleAlpha_Helper(sub->fx, &c1, self->scale, self->sprite.alpha);
            } else {
                c2 = jp;
                VfxEffect_UpdateChildPosScaleAlpha_Helper(sub->fx, &c2, self->scale, 0.0f);
            }
            break;
        case 0x72:
            JointByName_GetWorldPosition(&jp, &self->sprite, sYukigumoCenterJoint);
            jp.y -= 6.0f;
            if (self->sprite.animated != 0) {
                c3 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c3, self->scale,
                                                     self->sprite.alpha);
            } else {
                c4 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c4, self->scale,
                                                     0.0f);
            }
            break;
        case 0x73:
            JointByName_GetWorldPosition(&jp, &self->sprite, sAmagumoCenterJoint);
            jp.y -= 5.0f;
            if (self->sprite.animated != 0) {
                c5 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c5, self->scale,
                                                     self->sprite.alpha);
            } else {
                c6 = jp;
                VfxEffect_UpdateChildVisScale_Helper(sub->fx, &c6, self->scale,
                                                     0.0f);
            }
            break;
        }
    }
    ItemObject_TickTimer(&sub->timers[0]);
    ItemObject_TickTimer(&sub->timers[1]);
    ItemObject_TickTimer(&sub->timers[2]);
    ItemObject_TickTimer(&sub->timers[3]);
}

