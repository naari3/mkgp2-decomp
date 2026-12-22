#include "game/types/ItemObject.h"
#include "game/types/StickyItemWork.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/Vec.h"
#include "game/speed_curves.h"
#include "game/DrawEffectAccess.h"

extern void *KartDriver_GetKartRootMtx(void *kart);
extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern void VfxLaughInner_Tick(unsigned char *self);
extern void SpriteSlot_SetAnimFrameAndApplyScale(void *slot, int frame, float scale);
extern void SpriteSlot_SetScale(void *slot, float scale);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(void *out, float m[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(void *, float m[4][4], Vec *);
static inline void Mtx44_TransformVec3_ByValue(void *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif
extern float Vec3_ToYaw(void *v);
extern float FAbs_FloatAsDouble(float x);
extern float Vec3_HorizontalMagnitude(void *v);
extern void Vec3_ScaleXZ(void *dst, void *src, float s);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void DrawEffect_Free(void *e);
extern float BuildOrientationFromYaw(float yaw);
extern double sin(double);
extern double cos(double);
extern float Vec3_HorizontalYawTo(void *a, void *b);
extern float KartFxParam_GetConst1p5(void *kart);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);


/* .rodata 0x803311D0..0x80331692, after the shared speed table. The tail is
 * the data of the item units that follow (Item_FireBall.c to
 * Item_BossGaraga.c), which have no .rodata of their own. */
static const Vec sScaleInit = { 1.0f, 1.0f, 1.0f };
static const Vec sHomeOffset = { 0.0f, 12.0f, 15.0f };
static const char sChain6Joint[16] = "item_chn6_joint";
static const char sEffectJoint[28] = "item_warai_effect_joint";
const Vec g_rarryXHeldOffset = { 0.0f, 1.0f, 0.0f };
const Vec g_rarryXHeldRotation = { 0.26179934f, 2.530727f, 0.0f };
const char lbl_80331628[] = "kansaku_motion_80f_purple_joint";
const char lbl_80331648[] = "item_eye1_joint";
const char lbl_80331658[] = "item_eye2_joint";
const Vec g_bossGaragaHeldOffset = { 0.0f, 2.0f, 0.0f };
const Vec g_bossGaragaHeldRotation = { 0.785398f, 2.356194f, 0.0f };
const char lbl_80331680[] = "item_center_joint";

/* Scale keyframes of the two laugh-bag animations (.data, ahead of the
 * jump tables of the functions below). */
typedef struct WaraiBukuroScaleKeys {
    float t[9];
    float v[9];
} WaraiBukuroScaleKeys;
WaraiBukuroScaleKeys g_waraiBukuroScaleKeys[2] = {
    { { 680.0f, 692.0f, 701.0f, 712.0f, 724.0f, 737.0f, 744.0f, 760.0f, 770.0f }, { 0.85f, 1.2f, 0.87f, 1.2f, 0.88f, 1.2f, 0.87f, 1.2f, 0.85f } },
    { { 680.0f, 693.0f, 702.0f, 713.0f, 726.0f, 734.0f, 750.0f, 761.0f, 770.0f }, { 1.2f, 0.8f, 1.2f, 0.84f, 1.2f, 0.83f, 1.2f, 0.84f, 1.2f } }
};

static inline unsigned char Bus_TestFlag(ItemEffectBus *bus, ItemEffectMask mask)
{
    if ((bus->mask & mask) == 0) {
        return 0;
    } else {
        return 1;
    }
}

static inline float LerpF(float a, float b, float t)
{
    b = t * b;
    t = 1.0f - t;
    t = a * t + b;
    return t;
}

void Item_WaraiBukuro_ClingToKart(ItemObject *self, StickyItemWork *w)
{
    Vec home = sHomeOffset;
    float m[4][4];
    float inv[4][4];
    Vec root;
    Vec rot;
    Vec fw;
    ItemEffectBus *bus;
    unsigned long long flags;
    int boost;
    int mode;
    float y0;
    float t;
    float m0;
    float mag;

    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(w->target));
    Mtx44_GetTranslation_ColMajor(&root, m);
    boost = 0;
    bus = w->target->itemBus;
    if (Bus_TestFlag(bus, 0x10000)) {
        boost = 1;
    }
    flags = bus->mask;
    mode = 0;
    if (flags & 0x80000000) {
        mode = 1;
    }
    if (flags & 0x100000000ULL) {
        mode = 2;
    }
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        w->fx = (void *)DrawEffect_SpawnDirect(VfxLaughInner_Tick);
        w->timers[1] = 10;
        self->step++;
        self->subStep = 0;
    case 1:
        switch (self->subStep) {
        case 0:
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            GetSpawnPosition(&self->rotation, 0.0f, 0.0f, 0.0f);
            Mtx44_Inverse_GaussJordan(inv, m);
            Mtx44_TransformVec3(&w->offset, inv, self->position);
            w->u14.angle = 0.0f;
            w->u18.amplitude = 0.785398f;
            w->t = 0.0f;
            y0 = Vec3_ToYaw(&w->offset);
            w->rate = (1.0f / FAbs_FloatAsDouble(Vec3_ToYaw(&home) - y0)) / 0.17453289f;
            if (0.03f < w->rate) {
                w->rate = 0.03f;
            }
            if (w->longLife) {
                w->timers[0] = 660;
            } else {
                w->timers[0] = 480;
            }
            self->subStep++;
        case 1:
            t = w->t;
            w->offset.y = w->offset.y * (1.0f - t) + home.y * t;
            m0 = Vec3_HorizontalMagnitude(&w->offset);
            t = w->t;
            mag = m0 * (1.0f - t) + t * Vec3_HorizontalMagnitude(&home);
            if (m0) {
                Vec3_ScaleXZ(&w->offset, &w->offset, (1.0f / m0) * mag);
            } else {
                GetSpawnPosition(&w->offset, 0.0f, w->offset.y, mag);
            }
            y0 = Vec3_ToYaw(&w->offset);
            t = w->t;
            Vec2_RotateY(&w->offset, &w->offset, -y0 + LerpF(y0, Vec3_ToYaw(&home), t));
            w->t += w->rate;
            if (1.0f < w->t) {
                Vec3_Copy(&w->offset, &home);
                self->subStep++;
            }
            break;
        case 2:
            switch (mode) {
            case 1:
                if (self->sprite.anim != 3) {
                    SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 2, 0.0f);
                    SoundMgr_PlaySE_Positional(0xA5, self->position, 0);
                }
                break;
            case 2:
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 3, 0.0f);
                SoundMgr_PlaySE_Positional(0xA6, self->position, 0);
                break;
            }
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                DrawEffect_Free(w->fx);
                w->fx = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        switch (self->sprite.anim) {
        case 4:
            if (0.785398f < w->u18.amplitude) {
                w->u18.amplitude = BuildOrientationFromYaw(w->u18.amplitude - 0.017453289f);
            }
            break;
        case 2:
            if (0.785398f < w->u18.amplitude) {
                w->u18.amplitude = BuildOrientationFromYaw(w->u18.amplitude - 0.017453289f);
            }
            if (self->sprite.state == 2) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            }
            break;
        case 3:
            if (w->u18.amplitude < 1.3089967f) {
                w->u18.amplitude = BuildOrientationFromYaw(0.034906577f + w->u18.amplitude);
            }
            if (self->sprite.state == 2) {
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 4, 0.0f);
            }
            break;
        }
        switch (self->sprite.anim) {
        case 0:
            w->u14.angle = BuildOrientationFromYaw(0.034906577f + w->u14.angle);
            break;
        case 2:
            w->u14.angle = BuildOrientationFromYaw(0.034906577f + w->u14.angle);
            break;
        case 3:
            w->u14.angle = BuildOrientationFromYaw(0.078539796f + w->u14.angle);
            break;
        }
        Vec2_RotateY(&rot, &w->offset, w->u18.amplitude * (float)sin(w->u14.angle));
        rot.y += 4.0f * FAbs_FloatAsDouble((float)cos(w->u14.angle)) + -4.0f;
        Mtx44_TransformVec3(&self->position, m, rot);
        GetSpawnPosition(&fw, 0.0f, 0.0f, -10.0f);
        Mtx44_TransformVec3(&fw, m, fw);
        self->rotation.y = Vec3_HorizontalYawTo(&self->position, &fw);
        if (boost && w->timers[1] == 0) {
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &root);
            self->step++;
            self->subStep = 0;
            return;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            w->timers[0] = 10;
            GetSpawnPosition(&w->vel, 0.0f, 2.0f, -1.0f);
            Vec2_RotateY(&w->vel, &w->vel, self->rotation.y);
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 0.0f);
            self->subStep++;
        case 1:
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.05f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                DrawEffect_Free(w->fx);
                w->fx = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        w->vel.y += -0.1f;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->vel);
        Vec3_Add_DestFirst(&self->position, &root, &w->offset);
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.17453289f);
        break;
    }
    Item_DecayVelocityScalar(self, 0.8f * KartFxParam_GetConst1p5(w->target));
    if (FinalLapCoinJump_CheckActiveForObject(w->target)) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
}

/* Item_WaraiBukuro_SettleOnGround (0x80104ED4): bounce-off/settle motion of a dropped item.
 * Bound to a kart it keeps its offset and falls; free it settles on the
 * ground. It fades out after 10 frames (immediately for kind 5) and spins
 * by kind. */

extern const float lbl_806D65E0; /* 0.0 */
extern const float lbl_806D65E4; /* 1.0 */
extern const float lbl_806D65F4; /* 10 deg */
extern const float lbl_806D65FC; /* 0.05 */
extern const float lbl_806D6624; /* -0.1 */
#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif

void Item_WaraiBukuro_SettleOnGround(ItemObject *self, StickyItemWork *w)
{
    switch (self->step) {
    case 0:
        ItemObject_GetGroundTypeAt(*&self->position, &w->u14.groundY, 0);
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        if (self->mode == 5) {
            self->velocity.y = lbl_806D65E0;
        }
        if (w->target != 0) {
            Vec kartPos;
            Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
            Vec3_Subtract_DestFirst(&w->offset, &self->position, &kartPos);
            Vec3_Copy(&w->vel, &self->velocity);
            GetSpawnPosition(&self->velocity, lbl_806D65E0, lbl_806D65E0, lbl_806D65E0);
        }
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, lbl_806D65E0);
        SpriteSlot_SetScale(&self->sprite, lbl_806D65E4);
        self->step++;
    case 1:
        break;
    }

    if (w->timers[0] == 0) {
        self->sprite.alpha -= lbl_806D65FC;
        if (self->sprite.alpha < lbl_806D65E0) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    if (w->target == 0) {
        float groundY;
        if (self->mode != 5) {
            self->velocity.y += lbl_806D6624;
        }
        if (ItemObject_GetGroundTypeAt(*&self->position, &groundY, 0)) {
            self->position.y += groundY - w->u14.groundY;
            w->u14.groundY = groundY;
        }
    } else {
        Vec kartPos;
        w->vel.y += lbl_806D6624;
        Vec3_Add_DestFirst(&w->offset, &w->offset, &w->vel);
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(w->target));
        Vec3_Add_DestFirst(&self->position, &kartPos, &w->offset);
    }
    switch (self->mode) {
    case 1:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D65F4);
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D65F4);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D65F4);
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(lbl_806D65F4 + self->rotation.x);
        break;
    }
}

extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *slot, int enabled);
extern void GabyouItem_BuildLocalTransformFromHandJoint(float a, float b, float c, ItemObject *self, int flag);
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void ItemTracker_AcquireLock(ItemObject *self);
extern void ItemTracker_SetTrackPhase(ItemObject *self, int phase);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern void RaceVoice_OnItemMove(void *pos);
extern void Item_HomingScanAndSteer(ItemObject *self, void *yaw, int flag);
extern float Vec3_ToPitch(void *v);
extern int ItemCollision_Check(ItemObject *self);
extern short ItemAlias_HitRemapLookup(int id);
extern void *ItemTracker_GetTargetKart(ItemObject *self);
extern void RaceVoice_OnItemHitKart(void *kart, void *target, int alias, int flag);
extern void RaceVoice_OnItemBlocked(void *kart, void *target);
extern void RaceVoice_OnItemResult3(void *kart, void *target);
extern void RaceVoice_OnItemResult4(void *kart, void *target);
extern void ItemHit_Dispatch(void *self, int kind, void *pos, void *kart);
extern void ItemTracker_ReleaseLock(ItemObject *self);
#ifdef __MWERKS__
extern void Item_ComputeYawRelativeApproach(void *vel, void *target, Vec pos, Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_ComputeYawRelativeApproach(void *, void *, Vec *, Vec *);
static inline void Item_ComputeYawRelativeApproach_ByValue(void *vel, void *target, Vec pos, Vec v) { Item_ComputeYawRelativeApproach(vel, target, &pos, &v); }
#define Item_ComputeYawRelativeApproach Item_ComputeYawRelativeApproach_ByValue
#endif
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(float k1, float k2, ItemObject *self, Vec n, int se, int flag);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(float, float, ItemObject *, Vec *, int, int);
static inline void Item_BounceOffWall_ByValue(float k1, float k2, ItemObject *self, Vec n, int se, int flag) { Item_BounceOffWall(k1, k2, self, &n, se, flag); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceProjectileSimple(float a, float b, ItemObject *self, void *y);

extern int g_ccClass;

void Item_WaraiBukuro_HeldThrown(ItemObject *self, StickyItemWork *w)
{
    Vec n;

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
            GabyouItem_BuildLocalTransformFromHandJoint(0.0f, 2.8797927f, 0.56f, self, 1);
            if (FinalLapCoinJump_CheckActiveForObject(w->driver)) {
                self->sprite.animated = 0;
            } else {
                self->sprite.animated = 1;
            }
            switch (w->launch) {
            case 1:
                self->sprite.animated = 1;
                w->launch = 0;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 0);
                Item_InitLaunchFromKart(5.0f, 0.0f, self, &w->offset);
                self->step++;
                self->subStep = 0;
                break;
            case 2:
                w->launch = 0;
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                break;
            default:
                Mtx44_GetTranslation_RowMajor(&w->offset, KartDriver_GetJointByIdx(w->driver, 0xC));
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
            ItemObject_GetGroundTypeAt(self->position, &w->u14.groundY, 0);
            w->u14.groundY = self->position.y - w->u14.groundY;
            w->timers[0] = 300;
            w->timers[1] = 0;
            SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 1, 0.0f);
            SpriteSlot_SetScale(&self->sprite, 1.0f);
            self->subStep++;
        case 1:
            break;
        }
        Item_AccelClampVelocity(self, g_ccClass == 0 ? 17.0f : 22.0f,
                                g_ccClass == 0 ? 1.0f : 2.0f);
        RaceVoice_OnItemMove(&self->position);
        Item_HomingScanAndSteer(self, &self->rotation.y, 0);
        Item_DecayVelocityScalar(self, 1.0f);
        switch (ItemCollision_Check(self)) {
        case 1:
            RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                        ItemAlias_HitRemapLookup(self->kind), 0);
            ItemHit_Dispatch(self, 0, &self->position, 0);
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 0;
            return;
        case 2:
            RaceVoice_OnItemBlocked(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
            self->state = 2;
            self->step = 0;
            self->mode = 1;
            return;
        case 3:
            RaceVoice_OnItemResult3(w->driver, ItemTracker_GetTargetKart(self));
            w->approach = 0;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            self->position, self->velocity);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            w->timers[1] = 5;
            break;
        case 4:
            RaceVoice_OnItemResult4(w->driver, ItemTracker_GetTargetKart(self));
            w->target = ItemTracker_GetTargetKart(self);
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 3;
            return;
        case 5:
            ItemTracker_SetTrackPhase(self, 1);
            break;
        }
        if (w->timers[1] == 0) {
            ItemTracker_SetTrackPhase(self, 1);
        }
        if ((signed char)self->hitState == 2) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            if ((signed char)self->hitSource == 1) {
                Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
                self->velocity.y = 2.0f;
                self->velocity.x *= 0.2f;
                self->velocity.z *= 0.2f;
                SoundMgr_PlaySE_Positional(0xCB, self->position, 0);
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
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
        if (Item_CheckWallCollision(self, &n, 0)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            Item_BounceOffWall(0.2f, 2.0f, self, n, 0xCB, 2);
            self->state = 2;
            self->step = 0;
            self->mode = 7;
            return;
        }
        if (!Item_AdvanceProjectileSimple(7.0f, 1.0f, self, &w->u14.groundY)) {
            ItemTracker_ReleaseLock(self);
            self->hitState = 0;
            self->state = 2;
            self->step = 0;
            self->mode = 9;
            return;
        }
        if (w->timers[0] == 0) {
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
extern void Item_WaraiBukuro_HeldThrown(ItemObject *self, StickyItemWork *w);
extern void Item_WaraiBukuro_ClingToKart(ItemObject *self, StickyItemWork *w);
extern void Item_WaraiBukuro_SettleOnGround(ItemObject *self, StickyItemWork *w);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, ItemObject *self, float *tether);
extern int Item_OrbitAnchorKart(ItemObject *self, void *offset, unsigned int timer, float a, float b);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif

extern void SpriteSlot_SetJointScaleByName(void *slot, const unsigned char *name, float x, float y, float z);
extern void SpriteSlot_TickAnim(void *slot);
extern void JointByName_GetWorldPosition(Vec *out, void *slot, const unsigned char *name);
#ifdef __MWERKS__
extern void VfxLaugh_Tick(void *e, Vec pos, unsigned char visible, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxLaugh_Tick(void *, Vec *, unsigned char, float, float);
static inline void VfxLaugh_Tick_ByValue(void *e, Vec pos, unsigned char visible, float scale, float alpha) { VfxLaugh_Tick(e, &pos, visible, scale, alpha); }
#define VfxLaugh_Tick VfxLaugh_Tick_ByValue
#endif


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void Item_Tick_WaraiBukuro(ItemObject *self)
{
    StickyItemWork *w = (StickyItemWork *)self->work;
    Vec scale;
    Vec jp;
    WaraiBukuroScaleKeys *key;
    float *out;
    float x;
    float t0, v0, t1, v1;
    unsigned char vis;
    int i;
    int j;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x5D);
        self->sprite.flags = 4;
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        Item_WaraiBukuro_HeldThrown(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            Item_WaraiBukuro_ClingToKart(self, w);
            break;
        case 1:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->u14.tether = 0.0f;
                w->u18.tetherScale = self->scale;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(w->u18.tetherScale, 0.087266445f, 0.087266445f, self, &w->u14.tether)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 6:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&w->offset, &self->position, &self->hitBy->position);
                w->timers[0] = 30;
                SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
                SpriteSlot_SetScale(&self->sprite, 1.0f);
                self->step++;
            case 1:
                break;
            }
            Item_DecayVelocityScalar(self, 1.0f);
            if (Item_OrbitAnchorKart(self, &w->offset, w->timers[0], 0.26179934f, 0.26179934f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 7:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 9:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        case 5:
            Item_WaraiBukuro_SettleOnGround(self, w);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    scale = sScaleInit;
    if (self->sprite.anim == 1) {
        x = 680.0f + self->sprite.frame;
        for (i = 0; i < 2; i++) {
            key = &g_waraiBukuroScaleKeys[i];
            out = &(&scale.x)[i];
            for (j = 0; j < 8; j++) {
                t0 = key->t[j];
                v0 = key->v[j];
                t1 = key->t[j + 1];
                v1 = key->v[j + 1];
                if (t0 <= x && x <= t1) {
                    *out = (x - t0) * ((v1 - v0) / (t1 - t0)) + v0;
                }
            }
        }
    }
    SpriteSlot_SetJointScaleByName(&self->sprite, (const unsigned char *)sChain6Joint, scale.x, scale.y, scale.z);
    SpriteSlot_TickAnim(&self->sprite);
    if (w->fx != 0) {
        JointByName_GetWorldPosition(&jp, &self->sprite, (const unsigned char *)sEffectJoint);
        if (self->sprite.anim == 2 || self->sprite.anim == 3) {
            vis = self->sprite.animated;
        } else {
            vis = 0;
        }
        VfxLaugh_Tick(w->fx, jp, vis, self->scale, self->sprite.alpha);
    }
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}

