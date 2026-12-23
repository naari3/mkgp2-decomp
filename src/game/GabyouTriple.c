#include "game/voice/RaceVoice.h"
#include "game/types/Vec.h"
#include "game/types/FloatTriple.h"
#include "game/types/GabyouTripleWork.h"
#include "game/types/ItemWorkCommon.h"
#include "game/SpriteSlot.h"
#include "game/KartItem.h"

/*
 * ItemObject (0x800F3B20..0x800F4914) - unit claim #67.
 *
 * Triple-gabyou (pin) child item: per-frame state machines for the homing
 * phase (TickActive), the post-hit / anchored-follow resolve (TickHitResolve)
 * and the master dispatch (Update).
 *
 * Field offsets recovered from the target asm; no shared header exists yet,
 * so the layout is declared locally.
 */

typedef float Mtx44[4][4];

typedef struct GabyouTripleChildSub {
    /* 0x00 */ unsigned char flag_00;
    /* 0x01 */ char pad_01[3];
    /* 0x04 */ unsigned int timer_04;
    /* 0x08 */ unsigned int timer_08;
    /* 0x0C */ unsigned int timer_0c;
    /* 0x10 */ unsigned int timer_10;
    /* 0x14 */ float f_14;
    /* 0x18 */ float f_18;
    /* 0x1C */ char pad_1c[0x18];
    /* 0x34 */ Vec relPos_34;
    /* 0x40 */ Vec velCopy_40;
    /* 0x4C */ void *effect_4c;
    /* 0x50 */ char pad_50[0x2C];
    /* 0x7C */ int f_7c;
    /* 0x80 */ char pad_80[0x10];
    /* 0x90 */ unsigned char flag_90;
    /* 0x91 */ char pad_91[7];
    /* 0x98 */ void *f_98;
    /* 0x9C */ void *kart_9c;
} GabyouTripleChildSub;


typedef struct DrawEffectPartial {
    /* 0x00 */ char pad_00[0x8C];
    /* 0x8C */ Vec trailEnd_8c;
    /* 0x98 */ char pad_98[0x18];
    /* 0xB0 */ float scale_b0;
} DrawEffectPartial;

extern signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outGroundY, int mode);
extern void Mtx44_GetTranslation_RowMajor(void *, void *);
extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern void Vec3_Copy(void *, void *);
extern void Vec3_Scale(float scale, Vec *dst, const Vec *src);
extern float Vec3_ToYaw(const Vec *v);
extern void GetSpawnPosition(Vec *v, float x, float y, float z);
extern void Item_DecayVelocityScalar(void *item, float scalar);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *object);
extern void ItemTracker_AcquireLock(void *self);
extern void ItemTracker_SetTrackPhase(void *self, int phase);
extern void ItemTracker_ReleaseLock(void *self);
extern void *ItemTracker_GetTargetKart(void *self);
extern void SpriteSlot_Container_Free(void *self);
extern void ItemHitRegistry_AddEntry(void *self, int phase);
extern unsigned char ItemHitRegistry_RemoveEntry(void *self, int entryId, int mode);
extern void Item_HomingScanAndSteer(void *self, float *yaw, int mode);
extern int ItemCollision_Check(void *self);
#include "game/ItemAlias.h"
extern void Item_ComputeYawRelativeApproach(Vec *vel, void *kart, Vec *pos, Vec *prevVel);
extern void ItemHit_Dispatch(void *self, int a, Vec *pos, int b);
extern int Item_CheckWallCollision(void *self, Vec *outNormal, int mode);
extern void Item_BounceOffWall(float f1, float f2, void *self, Vec *normal, int a, int b);
extern float Item_ProbeForwardGroundPitch(Vec *pos, float yaw, float a, float b);
extern float Item_ProbeLateralGroundPitch(Vec *pos, float yaw, float a, float b);
extern float AngleStepForward_OrSnap(float current, float target, float step);
/* The definition takes three floats. Declaring `target` as double is what
 * makes MWCC pass the double pitch values below without rounding them first; on
 * PowerPC both travel in the same register, elsewhere they do not. */
#ifdef __MWERKS__
extern float AngleStepTowards_Shortest(float current, double target, float step);
#else
extern float AngleStepTowards_Shortest(float current, float target, float step);
#endif
extern double atan(double x);
extern double sin(double x);
extern void DrawEffect_ItemHitOriented_Spawn(Vec *pos, Vec *vel, int mode);
extern void *DrawEffect_SpawnDirect(void *factory);
extern void DrawEffect_Free(void *effect);
extern void EffectVfx7F_PulseFan_Tick(void);
extern void ItemObject_DecrementCategoryBudget(void *self);
extern int Item_AdvanceTetherToJoint13(float scale, float a, float b, void *self, float *time);
#ifdef __MWERKS__
extern int Item_OrbitAnchorKart(void *self, Vec *anchor, float a, float b, int timer);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern int Item_OrbitAnchorKart(void *, Vec *, int, float, float);
static inline int Item_OrbitAnchorKart_Reordered(void *self, Vec *anchor, float a, float b, int timer) { return Item_OrbitAnchorKart(self, anchor, timer, a, b); }
#define Item_OrbitAnchorKart Item_OrbitAnchorKart_Reordered
#endif
extern void Matrix4_Identity(Mtx44 m);
extern void Mtx44_Scale_Uniform(float scale, Mtx44 dst, const Mtx44 src);
extern void Matrix4_PreMultiplyRotZ(float angle, Mtx44 dst, const Mtx44 src);
extern void Matrix4_PreMultiplyRotX(float angle, Mtx44 dst, const Mtx44 src);
extern void Matrix4_PreMultiplyRotY(float angle, Mtx44 dst, const Mtx44 src);
extern void Mtx44_Translate(Mtx44 dst, const Mtx44 src, const Vec *offset);
extern void DbgScene_CopyMatrix3x4Transpose(float *dst, const Mtx44 src);
extern void Mtx_TransposeToMtx44(Mtx44 dst, const float *src);
#ifdef __MWERKS__
extern void Mtx44_TransformVec3(Vec *out, const Mtx44 m, Vec in);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_TransformVec3(Vec *, const Mtx44, Vec *);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, const Mtx44 m, Vec in) { Mtx44_TransformVec3(out, m, &in); }
#define Mtx44_TransformVec3 Mtx44_TransformVec3_ByValue
#endif

/* Built with -inline deferred, which emits functions in reverse: written
 * Parent, Update, TickActive, TickHitResolve to come out in target order. */
void GabyouTripleChild_TickActive(ItemObject *self, GabyouTripleChildSub *sub);
static void GabyouTriple_OrbitBack(ItemObject *self, GabyouTripleChildSub *sub);
static void GabyouTriple_TetherToKart(ItemObject *self, GabyouTripleChildSub *sub);

void GabyouTripleChild_Update(ItemObject *self);
void GabyouTripleChild_TickHitResolve(ItemObject *self, GabyouTripleChildSub *sub);

/* GabyouTripleParent_Update (0x800F4914): triple-gabyou (thumbtack) item
 * held over the kart. It shows three sprite children around a carried
 * gabyou. When released (launch == 1) it launches three
 * ItemObject objects in a spread and frees itself. */

extern ItemObject *ItemObject_AllocFromPool(void (*fn)(void));
extern ItemObject *ItemObject_AllocGabyou(void);
extern void Item_RenderFlyingFromKart(ItemObject *self, ItemObject *obj, int a, float x, float y, float z);
extern void Mtx_Copy(void *dst, void *src);
#define WORK(o) ((ItemWorkCommon *)(o)->work)
extern void Item_InitLaunchFromKart(float x, float y, ItemObject *self, void *pos);
extern void Vec2_RotateY(void *dst, void *src, float a);

void GabyouTripleParent_Update(ItemObject *self)
{
    GabyouTripleWork *sub = (GabyouTripleWork *)self->work;
    ItemObject *c;
    int i;

    switch (self->state) {
    case 0:
        self->scale = 0.6f;
        self->sprite.alpha = 0.0f;
        for (i = 0; i < 3; i++) {
            sub->items[i] = ItemObject_AllocFromPool((void (*)())ItemObject_NullTick);
            if (sub->items[i] != 0) {
                SpriteSlot_InitNonLoop(&sub->items[i]->sprite, 0x49);
                sub->items[i]->sprite.flags = 4;
                SpriteSlot_SetMatrixSourceEnabled_WithReseed(&sub->items[i]->sprite, 1);
                SpriteSlot_SetScale(&sub->items[i]->sprite, 0.0f);
                sub->items[i]->scale = self->scale;
            }
        }
        sub->held = ItemObject_AllocGabyou();
        if (sub->held != 0) {
            sub->held->variant = 1;
        }
        self->state++;
    case 1:
        Item_RenderFlyingFromKart(self, sub->held, 1, (-0.5f), 0.0f, 0.6f);
        if (sub->held != 0) {
            self->sprite.frame = sub->held->sprite.frame;
        }
        if (FinalLapCoinJump_CheckActiveForObject(sub->driver)) {
            self->sprite.animated = 0;
        } else {
            self->sprite.animated = 1;
        }
        for (i = 0; i < 3; i++) {
            if (sub->items[i] != 0) {
                sub->items[i]->sprite.animated = self->sprite.animated;
                sub->items[i]->sprite.alpha = self->sprite.alpha;
                Mtx_Copy(sub->items[i]->sprite.matrix, self->sprite.matrix);
                Vec3_Copy(&sub->items[i]->position, &self->position);
                SpriteSlot_SetAnimFrameAndApplyScale(&sub->items[i]->sprite, (signed char)(i + 1), self->sprite.frame);
                SpriteSlot_TickAnim(&sub->items[i]->sprite);
            }
        }
        if (sub->launch) {
            if (sub->launch == 1) {
                for (i = 0; i < 3; i++) {
                    c = ItemObject_AllocFromPool((void (*)())GabyouTripleChild_Update);
                    if (c != 0) {
                        c->variant = i;
                        WORK(c)->aliased = sub->aliased;
                        WORK(c)->aliasKind = sub->aliasKind;
                        Mtx44_GetTranslation_RowMajor(&c->position, KartDriver_GetJointByIdx(sub->driver, 0xC));
                        Vec3_Copy(&WORK(c)->dir, &sub->launchDir);
                        WORK(c)->owner = sub->owner;
                        WORK(c)->driver = sub->driver;
                        {
                            /* launch yaw and speed of each shell */
                            FloatTriple angles = { { 0.087266445f, 0.5235987f, -0.5235987f } };
                            FloatTriple speeds = { { 0.0f, -0.087266445f, -0.26179934f } };

                            Item_InitLaunchFromKart(1.0f, speeds.v[self->variant], c, 0);
                            Vec2_RotateY(&c->velocity, &c->velocity, angles.v[c->variant]);
                        }
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                SpriteSlot_Container_Free(sub->items[i]);
                sub->items[i] = 0;
            }
            SpriteSlot_Container_Free(sub->held);
            sub->held = 0;
            SpriteSlot_Container_Free(self);
        }
        break;
    }
}

/* Where a flying shell's trail ends, in its own space (after the parent's
 * launch tables: deferred inlining emits those first). */
static const Vec sTrailEnd = { 0.0f, 4.0f, 0.0f };

void GabyouTripleChild_Update(ItemObject *self)
{
    GabyouTripleChildSub *sub;
    Mtx44 m44;
    Mtx44 m44b;
    Vec trail;
    Vec pos;

    sub = (GabyouTripleChildSub *)self->work;
    switch (self->state) {
    case 0:
        sub->flag_90 = 1;
        self->kind = 0x46;
        SpriteSlot_InitNonLoop(&self->sprite, 0x49);
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&self->sprite, 1);
        sub->flag_00 = 1;
        self->hitPriority = 2;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        /* fall through */
    case 1:
        GabyouTripleChild_TickActive(self, sub);
        break;
    case 2:
        switch (self->mode) {
        case 0:
            GabyouTripleChild_TickHitResolve(self, sub);
            break;
        case 3:
            GabyouTriple_TetherToKart(self, sub);
            break;
        case 4:
            GabyouTripleChild_TickHitResolve(self, sub);
            break;
        case 6:
            GabyouTriple_OrbitBack(self, sub);
            break;
        case 9:
            GabyouTripleChild_TickHitResolve(self, sub);
            break;
        case 5:
            GabyouTripleChild_TickHitResolve(self, sub);
            break;
        }
        break;
    case 3:
        DrawEffect_Free(sub->effect_4c);
        sub->effect_4c = 0;
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    if (sub->flag_00 != 0) {
        Matrix4_Identity(m44);
        Mtx44_Scale_Uniform(self->scale, m44, m44);
        Matrix4_PreMultiplyRotZ(self->rotation.z, m44, m44);
        Matrix4_PreMultiplyRotX(self->rotation.x, m44, m44);
        Matrix4_PreMultiplyRotY(self->rotation.y, m44, m44);
        pos = self->position;
        Mtx44_Translate(m44, m44, &pos);
        DbgScene_CopyMatrix3x4Transpose(self->sprite.matrix, m44);
    }
    if (sub->effect_4c != 0) {
        trail = sTrailEnd;
        Mtx_TransposeToMtx44(m44b, self->sprite.matrix);
        Mtx44_TransformVec3(&((DrawEffectPartial *)sub->effect_4c)->trailEnd_8c, m44b, trail);
        ((DrawEffectPartial *)sub->effect_4c)->scale_b0 = self->scale;
    }
    if (sub->timer_04 != 0) {
        sub->timer_04 = sub->timer_04 - 1;
    }
    if (sub->timer_08 != 0) {
        sub->timer_08 = sub->timer_08 - 1;
    }
    if (sub->timer_0c != 0) {
        sub->timer_0c = sub->timer_0c - 1;
    }
    if (sub->timer_10 != 0) {
        sub->timer_10 = sub->timer_10 - 1;
    }
}

/*
 * The empty `case 2: break;` in the state_ca switch gives the target's
 * second (dead) `b` after the compare tree. The hit callback is one call
 * with the args evaluated right to left (flag, remap, kart), which gives
 * hit/remap their target registers; `!!` makes the bool flag.
 */
void GabyouTripleChild_TickActive(ItemObject *self, GabyouTripleChildSub *sub)
{
    int hit;
    float groundY;
    float slope;
    double dpitch;
    double dpitchL;
    Vec wallNormal;
    Vec sum;
    Vec posCopy4;
    Vec velCopy;
    Vec bounce;
    Vec probe;
    Vec fxPos;
    Vec fxVel;
    Vec posCopy;
    Vec posCopy2;
    Vec posCopy3;
    float peak;
    float angle;
    float rise;
    float pitch;

    switch (self->step) {
    case 0:
        self->sprite.animated = 1;
        self->sprite.alpha = 1.0f;
        self->step = self->step + 1;
        self->subStep = 0;
        /* fall through */
    case 1:
    switch (self->subStep) {
    case 0:
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 1);
        self->hitState = 1;
        self->sprite.castShadow = 1;
        SpriteSlot_SetAnimFrameAndApplyScale(&self->sprite, 0, 0.0f);
        SpriteSlot_SetScale(&self->sprite, 1.0f);
        sub->timer_04 = 0x384;
        sub->timer_08 = 0;
        sub->timer_0c = 0;
        ItemHitRegistry_AddEntry(self, (unsigned char)self->subStep++);
        /* fall through */
    case 1:
        self->velocity.y += (-0.1f);
        Item_HomingScanAndSteer(self, &self->rotation.y, 1);
        break;
    case 2:
        break;
    }
    Item_DecayVelocityScalar(self, 1.5f);
    hit = ItemCollision_Check(self);
    switch (hit) {
    case 1:
        RaceVoice_OnItemHitKart(sub->f_98, ItemTracker_GetTargetKart(self), ItemAlias_HitRemapLookup(self->kind),
                    !!(self->subStep == 3 ? 1 : 0));
        /* fall through */
    case 2:
    case 3:
        if (self->subStep != 3 && hit == 3) {
            sub->f_7c = 0;
            velCopy = self->velocity;
            posCopy4 = self->position;
            Item_ComputeYawRelativeApproach(&self->velocity, ItemTracker_GetTargetKart(self),
                                            &posCopy4, &velCopy);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
            ItemTracker_SetTrackPhase(self, 0);
            sub->timer_0c = 5;
            break;
        }
        if (hit == 1) {
            ItemHit_Dispatch(self, 0, &self->position, 0);
        }
        sub->kart_9c = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        self->velocity.y = 2.0f;
        DrawEffect_Free(sub->effect_4c);
        sub->effect_4c = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 0;
        return;
    case 4:
        sub->kart_9c = ItemTracker_GetTargetKart(self);
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        DrawEffect_Free(sub->effect_4c);
        sub->effect_4c = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 3;
        return;
    case 5:
        ItemTracker_SetTrackPhase(self, 1);
        break;
    }
    if (sub->timer_0c == 0) {
        ItemTracker_SetTrackPhase(self, 1);
    }
    if (self->hitState == 2) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        DrawEffect_Free(sub->effect_4c);
        sub->effect_4c = 0;
        if (self->hitSource == 1) {
            Vec3_Add_DestFirst(&self->velocity, &self->velocity, &self->hitImpulse);
            self->velocity.y = 2.0f;
            self->velocity.x *= 0.2f;
            self->velocity.z *= 0.2f;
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
    if (self->subStep != 3) {
        if (Item_CheckWallCollision(self, &wallNormal, 0) != 0) {
            bounce = wallNormal;
            Item_BounceOffWall(0.2f, 0.0f, self, &bounce, 0, 1);
            self->rotation.y = Vec3_ToYaw(&self->velocity);
        }
    }
    Vec3_Add_DestFirst(&sum, &self->position, &self->velocity);
    probe = sum;
    if (ItemObject_GetGroundTypeAt(&probe, &groundY, 0) != 0) {
        switch (self->subStep) {
    case 1:
        self->rotation.x = BuildOrientationFromYaw(0.34906578f + self->rotation.x);
        if (sum.y < groundY) {
            self->position.y = groundY;
            self->velocity.y = 0.0f;
            Vec3_Scale(0.5f, &self->velocity, &self->velocity);
            self->subStep = self->subStep + 1;
        }
        break;
    case 2:
        if (sub->timer_08 == 0) {
            fxVel = self->velocity;
            fxPos = self->position;
            DrawEffect_ItemHitOriented_Spawn(&fxPos, &fxVel, 1);
            sub->timer_08 = 3;
        }
        slope = 1.6666666f;
        slope = (float)sin((float)atan(slope));
        peak = 3.0f * slope;
        angle = FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x));
        if (angle < 1.570796f) {
            rise = 3.0f * angle / 1.570796f;
        } else if (angle < 2.356194f) {
            rise = 3.0f + (angle - 1.570796f) * (peak - 3.0f) / 0.785398f;
        } else {
            rise = peak + (angle - 2.356194f) * (5.0f - peak) / 0.785398f;
        }
        rise = rise * self->scale;
        self->position.y = groundY + rise;
        posCopy = self->position;
        pitch = Item_ProbeForwardGroundPitch(&posCopy, self->rotation.y, 5.0f, rise);
        self->rotation.x = AngleStepForward_OrSnap(self->rotation.x, pitch, 0.17453289f);
        if (FAbs_FloatAsDouble(BuildOrientationFromYaw(self->rotation.x - pitch)) < 0.017453289f) {
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
            sub->effect_4c = DrawEffect_SpawnDirect(EffectVfx7F_PulseFan_Tick);
            self->subStep = self->subStep + 1;
        }
        break;
    case 3:
        self->position.y = groundY;
        posCopy2 = self->position;
        dpitch = Item_ProbeForwardGroundPitch(&posCopy2, self->rotation.y, 5.0f, 0.0f);
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, dpitch, 0.087266445f);
        posCopy3 = self->position;
        dpitchL = Item_ProbeLateralGroundPitch(&posCopy3, self->rotation.y, 5.0f, 0.0f);
        self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, dpitchL, 0.087266445f);
        break;
        }
    } else {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        DrawEffect_Free(sub->effect_4c);
        sub->effect_4c = 0;
        self->state = 2;
        self->step = 0;
        self->mode = 9;
        return;
    }
    if (ItemHitRegistry_RemoveEntry(self, sub->timer_04, 0) != 0) {
        ItemTracker_ReleaseLock(self);
        self->hitState = 0;
        DrawEffect_Free(sub->effect_4c);
        sub->effect_4c = 0;
        DrawEffect_Free(sub->effect_4c);
        sub->effect_4c = 0;
        if (self->variant == 0) {
            ItemObject_DecrementCategoryBudget(self);
        }
        SpriteSlot_Container_Free(self);
    }
    }
}

void GabyouTripleChild_TickHitResolve(ItemObject *self, GabyouTripleChildSub *sub)
{
    Vec kartPos;
    Vec kartPos2;
    Vec pos;
    Vec pos2;
    float groundY;

    switch (self->step) {
    case 0:
        pos = self->position;
        ItemObject_GetGroundTypeAt(&pos, &sub->f_14, 0);
        if (self->mode != 5) {
            sub->timer_04 = 10;
        } else {
            sub->timer_04 = 0;
        }
        if (sub->kart_9c != 0) {
            Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(sub->kart_9c));
            Vec3_Subtract_DestFirst(&sub->relPos_34, &self->position, &kartPos);
            Vec3_Copy(&sub->velCopy_40, &self->velocity);
            GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        }
        self->step = self->step + 1;
        break;
    case 1:
        break;
    }
    if (sub->timer_04 == 0) {
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(self, 1.5f);
    switch (self->mode) {
    case 0:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.087266445f);
        break;
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - 0.087266445f);
        break;
    case 5:
        break;
    case 9:
        self->rotation.x = BuildOrientationFromYaw(0.087266445f + self->rotation.x);
        break;
    }
    if ((unsigned char)FinalLapCoinJump_CheckActiveForObject(sub->kart_9c) != 0) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }
    if (sub->kart_9c == 0) {
        if (self->mode != 5) {
            self->velocity.y += (-0.1f);
        }
        pos2 = self->position;
        if (ItemObject_GetGroundTypeAt(&pos2, &groundY, 0) != 0) {
            self->position.y = self->position.y + (groundY - sub->f_14);
            sub->f_14 = groundY;
        }
    } else {
        sub->velCopy_40.y += (-0.1f);
        Vec3_Add_DestFirst(&sub->relPos_34, &sub->relPos_34, &sub->velCopy_40);
        Mtx44_GetTranslation_RowMajor(&kartPos2, KartDriver_GetKartRootMtx(sub->kart_9c));
        Vec3_Add_DestFirst(&self->position, &kartPos2, &sub->relPos_34);
    }
}

static void GabyouTriple_TetherToKart(ItemObject *self, GabyouTripleChildSub *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        sub->f_14 = 0.0f;
        sub->f_18 = self->scale;
        self->step = self->step + 1;
        break;
    case 1:
        break;
    }
    if (Item_AdvanceTetherToJoint13(sub->f_18, 0.087266445f, 0.087266445f, self, &sub->f_14) != 0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}

static void GabyouTriple_OrbitBack(ItemObject *self, GabyouTripleChildSub *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        Vec3_Subtract_DestFirst(&sub->relPos_34, &self->position,
                                (const Vec *)((char *)self->hitBy + 0xA0));
        sub->timer_04 = 0x1E;
        self->step = self->step + 1;
        break;
    case 1:
        break;
    }
    Item_DecayVelocityScalar(self, 1.5f);
    if (Item_OrbitAnchorKart(self, &sub->relPos_34, 0.26179934f, 0.26179934f,
                             sub->timer_04) != 0) {
        self->sprite.animated = 0;
        self->state = 3;
        self->step = 0;
    }
}
