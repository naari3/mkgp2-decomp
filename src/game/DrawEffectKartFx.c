#include "game/types/DrawEffect.h"
#include "game/types/KartFxState.h"
#include "game/DrawEffectAccess.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/CameraView.h"
#include "game/DrawEffectWheelPairState.h"
#include "game/types/PhaseTable.h"
#include "game/types/KartState.h"
#include "game/types/ChargePlacement.h"


typedef struct DrawEffectParamView {
    unsigned char pad000[0xCC];
    int target;                 /* 0x0CC */
    unsigned char pad0d0[4];
    unsigned char fieldD4;       /* 0x0D4 */
    unsigned char fieldD5;       /* 0x0D5 */
    unsigned char pad0d6[0x104 - 0xD6];
    unsigned char field104;      /* 0x104 */
    unsigned char pad105[3];
    float field108;              /* 0x108 */
    unsigned char field10C;      /* 0x10C */
    unsigned char pad10d[3];
    float field110;              /* 0x110 */
} DrawEffectParamView;

extern const float lbl_806D51E8;  /* 0.5f */

void DrawEffect_SetFloat110(DrawEffectParamView *self, float value)
{
    if (self != 0) {
        self->field110 = value;
    }
}

void DrawEffect_SetByte10C(DrawEffectParamView *self, unsigned char value)
{
    if (self != 0) {
        self->field10C = value;
    }
}

void DrawEffect_SetByte104(DrawEffectParamView *self, unsigned char value)
{
    if (self != 0) {
        self->field104 = value;
    }
}

void DrawEffect_SetBytePairD4D5(DrawEffectParamView *self, unsigned char a, unsigned char b)
{
    if (self != 0) {
        self->fieldD4 = a;
        self->fieldD5 = b;
    }
}

void DrawEffect_SetFloat108Avg(DrawEffectParamView *self, float a, float b)
{
    if (self != 0) {
        a += b;
        self->field108 = a * lbl_806D51E8;
    }
}

DrawEffectParamView *DrawEffect_SetU32CC(DrawEffectParamView *self, int value)
{
    if (self != 0) {
        self->target = value;
    }
    return self;
}

/* DrawEffect_ReleaseCallbackResources (0x800B542C): flags every child
 * effect held by a kart effect controller as finished (1, or 2 for the
 * chain indicator slots) and frees the controller. */

#define RELEASE(m, v)                                  \
    do {                                               \
        if (fx->m != 0) {                              \
            fx->m->finished = (v);                     \
        }                                              \
        fx->m = 0;                                     \
    } while (0)

typedef struct TrailPair {
    DrawEffect *a;
    DrawEffect *pad;
    DrawEffect *b;
} TrailPair;

/* Releases the chain indicator slots as three pairs (chain[0][i] and the
 * word two slots on). The code addresses them from a view of the state one
 * word further on (fx + 4, kept in a register), so chain[0][-1..1] of that
 * view are fx->chain[0][0], [0][1] and [1][0]. */
static inline void ReleaseTrailGroup(KartFxState *view)
{
    int i;
    for (i = -1; i < 2; i++) {
        TrailPair *t = (TrailPair *)&view->chain[0][i];
        if (t->a != 0) {
            t->a->finished = 2;
        }
        if (t->b != 0) {
            t->b->finished = 2;
        }
        t->a = 0;
        t->b = 0;
    }
}

void DrawEffect_ReleaseCallbackResources(DrawEffect *self)
{
    KartFxState *fx;

    if (self == 0) {
        return;
    }
    fx = (KartFxState *)&self->target;
    RELEASE(horn, 1);
    RELEASE(drift, 1);
    RELEASE(streak, 1);
    RELEASE(spark, 1);
    RELEASE(wheel, 1);
    RELEASE(fire, 1);
    RELEASE(status, 1);
    RELEASE(matrix, 1);
    RELEASE(trail, 1);
    RELEASE(coinJump, 1);
    RELEASE(effect88, 1);
    RELEASE(burnoutA, 1);
    RELEASE(burnoutB, 1);
    ReleaseTrailGroup((KartFxState *)((unsigned char *)fx + 4));
    RELEASE(flamePair, 1);
    RELEASE(starAura, 1);
    RELEASE(chargeTrail, 1);
    DrawEffect_Free(self);
}

/* FinalLapCoinJump_Tick (0x800B5694): drives the coin-jump particle grid
 * on the kart's joint 13 while the kart's 0x400000000000 state bit is set,
 * fading it in/out with a looping SE 0x9F. */

extern const float lbl_806D51D8; /* 0.05 */
extern const float lbl_806D51EC; /* 0.6 */
extern void CoinJumpFx_SpawnSlots(unsigned char *e);
extern void SoundMgr_StopSE_OrSpecial(int se, int ch);
extern signed char SoundMgr_CountActiveSEInstances(int se);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
#ifdef __MWERKS__
extern void SoundMgr_PlaySE_WithChannel(int se, Vec pos, int ch);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SoundMgr_PlaySE_WithChannel(int, Vec *, int);
static inline void SoundMgr_PlaySE_WithChannel_ByValue(int se, Vec pos, int ch) { SoundMgr_PlaySE_WithChannel(se, &pos, ch); }
#define SoundMgr_PlaySE_WithChannel SoundMgr_PlaySE_WithChannel_ByValue
#endif
extern void KartDriver_GetJoint13_WorldPos(Vec *out, void *kart);
extern float KartFxParam_GetConst1p5(void *kart);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
#ifdef __MWERKS__
extern void CoinJumpFx_UpdateParticleGrid(void *fx, Vec pos, float scale, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void CoinJumpFx_UpdateParticleGrid(void *, Vec *, float, float);
static inline void CoinJumpFx_UpdateParticleGrid_ByValue(void *fx, Vec pos, float scale, float alpha) { CoinJumpFx_UpdateParticleGrid(fx, &pos, scale, alpha); }
#define CoinJumpFx_UpdateParticleGrid CoinJumpFx_UpdateParticleGrid_ByValue
#endif

void FinalLapCoinJump_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        self->children[0] = DrawEffect_SpawnDirect(CoinJumpFx_SpawnSlots);
        if (self->child != 0) {
            self->children[0]->variant = 1;
        }
        self->slot.alpha = 0.0f;
        self->flags[0] = -1;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        if (self->child != 0) {
            self->children[0]->finished = 1;
        }
        self->child = 0;
        if (self->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x9F, self->flags[0]);
            self->flags[0] = -1;
        }
        DrawEffect_Free(self);
        return;
    }

    if (self->driver->itemBus->mask & 0x400000000000ULL) {
        self->slot.alpha += lbl_806D51D8;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
        if (self->flags[0] < 0) {
            self->flags[0] = SoundMgr_CountActiveSEInstances(0x9F);
            if (self->flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0x9F, self->pos, self->flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x9F, self->pos, self->flags[0]);
        }
    } else {
        self->slot.alpha -= lbl_806D51D8;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
        if (self->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x9F, self->flags[0]);
            self->flags[0] = -1;
        }
    }

    KartDriver_GetJoint13_WorldPos(&self->pos, self->driver);
    self->scale = lbl_806D51EC * KartFxParam_GetConst1p5(self->driver);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->slot.visible) {
        CoinJumpFx_UpdateParticleGrid(self->child, self->pos, self->scale, self->slot.alpha);
    } else {
        CoinJumpFx_UpdateParticleGrid(self->child, self->pos, self->scale, 0.0f);
    }
}

/* DrawEffect_Cb_KartVfx_Bind6_YawZ (0x800B5930): one-shot kart ring
 * (resource 6) that grows, spins around the kart yaw and rises over 45
 * frames, fading in over the first 10% and out over the last 30%. */

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51C8; /* 0.1 */
extern const float lbl_806D51CC; /* 5.0 */
extern const float lbl_806D51E8; /* 0.5 */
extern const float lbl_806D51F0; /* 1/45 */
extern const float lbl_806D51F4; /* 0.7 */
extern const float lbl_806D51F8; /* 0.3 */
extern const float lbl_806D51FC; /* 16.755157 */
extern const float lbl_806D5200; /* 10.0 */
extern float KartFxParam_GetConst1p5(void *driver);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);

void DrawEffect_Cb_KartVfx_Bind6_YawZ(DrawEffect *self)
{
    float s;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 6);
        self->param[0] = 0.0f;
        self->state++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    self->param[0] += 0.022222223f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    if (self->param[0] < 0.1f) {
        self->slot.alpha = self->param[0] / 0.1f;
    } else if (0.7f < self->param[0]) {
        self->slot.alpha = (1.0f - self->param[0]) / 0.3f;
    } else {
        self->slot.alpha = 1.0f;
    }

    self->scale = 0.6f * KartFxParam_GetConst1p5(self->driver);
    s = self->scale * (0.5f * self->param[0] + 1.0f);
    VfxSlot_SetScaleVec3(&self->slot, s, self->scale, s);

    self->rot.y = BuildOrientationFromYaw(
        lbl_806D51FC * self->param[0] + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(self->driver)));
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }

    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(self->driver));
    self->pos.y = (10.0f * (1.0f - self->param[0]) + 5.0f) * self->scale + self->pos.y;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
}

/* DrawEffect_Cb_KartVfx_Bind4or5_Variant (0x800B5B00): short kart flash
 * (resource 4 or 5 by variant) that fades in/out over 21 frames and sits
 * slightly in front of the kart toward the camera. */

extern const float lbl_806D51D4; /* 0.2 */
extern const float lbl_806D5204; /* 1/21 */
extern const float lbl_806D5208; /* 0.8 */
extern const float lbl_806D520C; /* 1.6 */
extern const float lbl_806D5210; /* -10.0 */
extern const float lbl_806D5214; /* 4.0 */
extern CameraView lbl_805DF3D0;

void DrawEffect_Cb_KartVfx_Bind4or5_Variant(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        switch (self->variant) {
        case 0:
            VfxSlot_BindResourceEx(&self->slot, 4, 0);
            break;
        case 1:
            VfxSlot_BindResourceEx(&self->slot, 5, 0);
            break;
        }
        self->param[0] = lbl_806D51C0;
        self->state++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->param[0] += lbl_806D5204;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    if (self->param[0] < lbl_806D51C8) {
        self->slot.alpha = self->param[0] / lbl_806D51C8;
    } else if (lbl_806D51F4 < self->param[0]) {
        self->slot.alpha = (1.0f - self->param[0]) / lbl_806D51F8;
    } else {
        self->slot.alpha = 1.0f;
    }
    if (self->variant == 0) {
        self->slot.alpha *= lbl_806D51E8;
    }
    self->scale = lbl_806D5208 * KartFxParam_GetConst1p5(self->driver);
    if (self->variant == 0) {
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
    } else {
        VfxSlot_SetScaleVec3(&self->slot, self->scale * (1.0f - lbl_806D51E8 * self->param[0]),
                             self->scale * (lbl_806D520C * self->param[0] + lbl_806D51D4), self->scale);
    }
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(self->driver));
    {
        Vec d;
        Vec3_Subtract_DestFirst(&d, &self->pos, &lbl_805DF3D0.eye);
        Vec3_Scale(lbl_806D5210 * (self->scale * (1.0f / Vec3_Magnitude_Wrapper(&d))), &d, &d);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &d);
    }
    self->pos.y -= lbl_806D5214;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
}

void DrawEffect_Cb_BurstSpawner_Bind6Then4or5(DrawEffect *self)
{
    DrawEffect *child;
    int i;

    switch (self->state) {
    case 0:
        child = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind6_YawZ);
        if (child != 0) {
            child->driver = self->driver;
        }
        self->timers[0] = 0xE;
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            for (i = 0; i < 2; i++) {
                child = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind4or5_Variant);
                if (child != 0) {
                    child->variant = (unsigned char)i;
                    child->driver = self->driver;
                }
            }
            DrawEffect_Free(self);
            return;
        }
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_MutekiStar_VfxA (0x800B5E68): star-power sparkle (resource
 * 3) bound to one of three random joints. It rises from a lagging anchor
 * that chases the kart, spinning, and scales in and out over its life. */

extern const char *DrawEffect_Cb_MutekiStar_data_8041A334[3];
extern int Rand_RangeIntMax(int max);
extern void VfxSlot_ResolveJoint(void *slot, const char *name);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

void DrawEffect_Cb_MutekiStar_VfxA(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec follow;
    Vec diff;
    Vec pos;
    float t;
    float s;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 3, 0);
        VfxSlot_ResolveJoint(&self->slot, DrawEffect_Cb_MutekiStar_data_8041A334[Rand_RangeIntMax(0xF) % 3]);
        self->param[0] = 0.0f;
        GetSpawnPosition(&self->offset, 0.0f, Rand_RangeFloat(0.0f, 5.0f), Rand_RangeFloat(8.0f, 10.0f));
        Vec2_RotateY(&self->offset, &self->offset, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[1] = Rand_RangeFloat(0.5f, 1.2f);
        GetSpawnPosition(&self->origin, 0.0f, 0.0f, 0.0f);
        self->param[2] = 0.0f;
        self->state++;
    case 1:
        break;
    }

    self->param[0] += 0.05f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    self->offset.y += 1.0f;
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (0.0f == self->param[2]) {
        Vec3_Copy(&follow, &trans);
    } else {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->origin, &trans);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (self->param[2] < len) {
            Vec3_Scale(1.0f / len * self->param[2], &diff, &diff);
            Vec3_Add_DestFirst(&follow, &trans, &diff);
        } else {
            Vec3_Copy(&follow, &self->origin);
        }
    }
    Vec3_Copy(&self->origin, &follow);
    self->param[2] += 2.0f;
    Vec3_Add_DestFirst(&self->pos, &follow, &self->offset);
    self->rot.z = BuildOrientationFromYaw(0.034906577f + self->rot.z);
    t = self->param[0];
    if (t < 0.2f) {
        s = 0.8f * (t / 0.2f);
    } else if (t < 0.8f) {
        s = 0.8f;
    } else {
        s = 0.8f * ((1.0f - t) / 0.2f);
    }
    self->scale = 0.8f * (0.8f * (self->param[1] * s));
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
extern void Vec3_ScaleXZ(Vec *out, Vec *in, float s);
extern double sin(double x);

/* DrawEffect_Cb_MutekiStar_VfxB (0x800B61D4): companion sparkle that orbits
 * the kart in a random direction while rising, breathing in and out. */
void DrawEffect_Cb_MutekiStar_VfxB(DrawEffect *self)
{
    float root[4][4];
    Vec r;
    Vec local;
    Vec pos;
    float t;
    float s;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 3, 0);
        VfxSlot_ResolveJoint(&self->slot, DrawEffect_Cb_MutekiStar_data_8041A334[Rand_RangeIntMax(0xF) % 3]);
        self->param[0] = 0.0f;
        GetSpawnPosition(&self->offset, 0.0f, Rand_RangeFloat(0.0f, 5.0f), Rand_RangeFloat(8.0f, 10.0f));
        Vec2_RotateY(&self->offset, &self->offset, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[1] = Rand_RangeFloat(0.5f, 1.2f);
        self->flags[0] = Rand_RangeIntMax(0xF) % 2;
        self->state++;
    case 1:
        break;
    }

    self->param[0] += 0.05f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    if (self->flags[0]) {
        Vec2_RotateY(&r, &self->offset, 0.017453289f * (180.0f * self->param[0]));
    } else {
        Vec2_RotateY(&r, &self->offset, 0.017453289f * (-1.0f * (180.0f * self->param[0])));
    }
    s = sin(0.017453289f * (180.0f * self->param[0]));
    Vec3_ScaleXZ(&r, &r, 0.5f * s + 0.5f);
    r.y = 10.0f * self->param[0] + r.y;
    local = r;
    Mtx44_TransformVec3(&self->pos, root, &local);
    self->rot.z = BuildOrientationFromYaw(0.034906577f + self->rot.z);
    t = self->param[0];
    if (t < 0.2f) {
        s = t / 0.2f;
    } else if (t < 0.8f) {
        s = 1.0f;
    } else {
        s = (1.0f - t) / 0.2f;
    }
    self->scale = 0.8f * (self->param[1] * s);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartVfx_Bind1_Damage (0x800B6534): kart-attached damage
 * billboard (resource 1) floated 5 units above the kart root and pulled
 * 2.5*scale towards the camera. */

extern const float lbl_806D5234; /* -2.5 */

void DrawEffect_Cb_KartVfx_Bind1_Damage(DrawEffect *self)
{
    float m[4][4];
    Vec off;
    Vec world;
    Vec tmp;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 1, 0);
        self->slot.visible = 1;
        self->slot.alpha = lbl_806D51C4;
        self->state++;
    case 1:
        break;
    }

    if ((int)self->slot.animDone == 1) {
        self->slot.visible = 0;
        DrawEffect_Free(self);
        return;
    }

    self->scale = lbl_806D5214 * KartFxParam_GetConst1p5(self->driver);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
    GetSpawnPosition(&off, lbl_806D51C0, lbl_806D51CC, lbl_806D51C0);
    tmp = off;
    Mtx44_TransformVec3(&world, m, &tmp);
    Vec3_Subtract_DestFirst(&off, &world, &lbl_805DF3D0.eye);
    Vec3_Scale(self->scale * (lbl_806D5234 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&off))), &off, &off);
    Vec3_Add_DestFirst(&self->pos, &world, &off);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* KartFx_DispatchByStateBits (0x800B6700): spawns the per-kart state
 * effects (damage, star, burst, coin jump, burnout charges) for the state
 * bits set in the kart's 64-bit flag word. */

extern void KartFx_BurnoutChargeTick(DrawEffect *effect);

static inline unsigned char KartState_IsDamaged(ItemEffectBus *bus)
{
    if ((bus->mask & 0x4000ULL) == 0) {
        return 0;
    }
    return 1;
}

void KartFx_DispatchByStateBits(DrawEffect *owner, KartFxState *fx, ItemEffectBus *bus, int active)
{
    DrawEffect *e;

    if (active) {
        if (KartState_IsDamaged(bus) || (bus->mask & 0x8000ULL)) {
            e = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind1_Damage);
            if (e != 0) {
                e->driver = fx->kart;
            }
        }
    }
    if (active && (bus->mask & 0x20000000ULL) && fx->mutekiCooldown == 0) {
        int i;
        for (i = 0; i < 2; i++) {
            if (i != 0) {
                e = DrawEffect_SpawnDirect(DrawEffect_Cb_MutekiStar_VfxA);
            } else {
                e = DrawEffect_SpawnDirect(DrawEffect_Cb_MutekiStar_VfxB);
            }
            if (e != 0) {
                e->driver = fx->kart;
            }
        }
        fx->mutekiCooldown = 5;
    }
    if (fx->mutekiCooldown != 0) {
        fx->mutekiCooldown--;
    }
    if (active && (bus->mask & 0x100ULL)) {
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_BurstSpawner_Bind6Then4or5);
        if (e != 0) {
            e->driver = fx->kart;
        }
    }
    if ((bus->mask & 0x400000000000ULL) && fx->coinJump == 0) {
        fx->coinJump = DrawEffect_SpawnDirect(FinalLapCoinJump_Tick);
        if (fx->coinJump != 0) {
            fx->coinJump->driver = fx->kart;
        }
    }
    if ((bus->mask & 0x40ULL) && fx->burnoutA == 0) {
        fx->burnoutA = DrawEffect_SpawnDirect(KartFx_BurnoutChargeTick);
        if (fx->burnoutA != 0) {
            fx->burnoutA->driver = fx->kart;
            fx->burnoutA->child = (unsigned char *)owner;
        }
    }
    if ((bus->mask & 0x400ULL) && fx->burnoutB == 0) {
        fx->burnoutB = DrawEffect_SpawnDirect(KartFx_BurnoutChargeTick);
        if (fx->burnoutB != 0) {
            fx->burnoutB->variant = 1;
            fx->burnoutB->driver = fx->kart;
            fx->burnoutB->child = (unsigned char *)owner;
        }
    }
}

/* DrawEffect_Cb_BurstSpawner_30Frame (0x800B69C4): over 30 frames, spawns
 * a burst of explosion pieces at the kart's joint 15 every 5 frames (four
 * on the first wave, one afterwards), coloured by variant. */

extern const float lbl_806D521C; /* deg->rad */
extern const float lbl_806D5220; /* -180.0 */
extern const float lbl_806D5224; /* 180.0 */
extern const float lbl_806D5230; /* -1.0 */
extern const float KartFxExhaustRay_rodata_80329E20[255];
extern void Effect_ExplosionPiece_Update(unsigned char *e);

void DrawEffect_Cb_BurstSpawner_30Frame(DrawEffect *self)
{
    unsigned char *tbl = (unsigned char *)KartFxExhaustRay_rodata_80329E20;

    switch (self->state) {
    case 0:
        self->timers[0] = 30;
        self->timers[1] = 0;
        self->flags[0] = 0;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[1] == 0) {
        int n = 4;
        int i;

        if (self->flags[0]) {
            n = 1;
        }
        for (i = 0; i < n; i++) {
            DrawEffect *e = (DrawEffect *)DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e == 0) {
                continue;
            }
            Mtx44_GetTranslation_RowMajor(&e->pos, KartDriver_GetJointByIdx(self->driver, 0xF));
            e->pos.x += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            e->pos.y += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            e->pos.z += Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f, lbl_806D51E8);
            Vec2_RotateX(&e->vel, &e->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224));
            Vec2_RotateY(&e->vel, &e->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224));
            e->flags[0] = 0;
            e->flags[1] = 2;
            e->flags[2] = 0;
            e->flags[3] = 1;
            e->driver = self->driver;
            switch (self->variant) {
            case 0:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x664));
                break;
            case 1:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x670));
                break;
            case 2:
                Vec3_Copy(&e->offset, (Vec *)(tbl + 0x67C));
                break;
            }
        }
        self->flags[0] = 1;
        self->timers[1] = 5;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartTrail_Bind3E (0x800B6C24): scrolling trail (resource
 * 0x3E) on kart joint 15. It fades in while the driver's item-effect flag
 * 0x02000000 is set and fades out otherwise. It is pulled 10 units towards
 * the camera. */

extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D5238; /* -1/30 */
extern void VfxSlot_SetUVScroll(void *slot, float u, float v);
extern float KartCharacterParam_GetFxSizeFactor(void *driver);

void DrawEffect_Cb_KartTrail_Bind3E(DrawEffect *self)
{
    Vec d;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x3E, 0);
        VfxSlot_SetUVScroll(&self->slot, lbl_806D51C0, lbl_806D5238);
        self->scale = lbl_806D51C4;
        self->slot.alpha = lbl_806D51C0;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }

    if (self->driver->itemBus->mask & 0x02000000ULL) {
        self->slot.alpha += lbl_806D51D8;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= lbl_806D51D8;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }

    self->scale = lbl_806D51BC * KartCharacterParam_GetFxSizeFactor(self->driver);
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 0xF));
    Vec3_Subtract_DestFirst(&d, &lbl_805DF3D0.eye, &self->pos);
    Vec3_Scale(lbl_806D5200 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&d)), &d, &d);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &d);

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
}

void DrawEffect_Cb_MatrixSourced_Bind63(DrawEffect *self)
{
    float root[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x63);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->driver->itemBus->mask & 0x40000000ULL) {
        self->slot.alpha += 0.1f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= 0.1f;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }
    if (self->slot.alpha != lbl_806D51C0) {
        self->slot.visible = 1;
    } else {
        self->slot.visible = 0;
    }
    if (self->slot.visible) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_KartItemStatus_Bind0C (0x800B6FA0): per-character item
 * status overlay (resource 0xC) on the kart's root matrix. It scrolls its
 * UVs in bursts with random pauses and fades in while the driver's 0x400000
 * status flag is set. */

extern Vec DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[11];
extern int Rand_RangeInt(int lo, int hi);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float x, float y, float z);

void DrawEffect_Cb_KartItemStatus_Bind0C(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0xC);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = 0.0f;
        switch ((unsigned int)self->driver->chara) {
        case 0: self->variant = 0; break;
        case 1: self->variant = 1; break;
        case 5: self->variant = 2; break;
        case 4: self->variant = 3; break;
        case 2: self->variant = 4; break;
        case 3: self->variant = 5; break;
        case 7: self->variant = 6; break;
        case 6: self->variant = 7; break;
        case 8: self->variant = 8; break;
        case 9: self->variant = 9; break;
        case 10: self->variant = 10; break;
        }
        self->param[0] = 0.0f;
        self->timers[0] = 0;
        self->flags[0] = -1;
        self->flags[1] = -1;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->timers[0] == 0) {
        if (1.0f <= self->param[0]) {
            VfxSlot_SetUVScroll(&self->slot, 0.0f, 0.0f);
            self->param[0] = 0.0f;
            self->timers[0] = Rand_RangeInt(1, 5) * 60;
        } else {
            self->param[0] += 0.06666667f;
            VfxSlot_SetUVScroll(&self->slot, -0.06666667f, -0.06666667f);
        }
        {
            float s = sin(0.017453289f * (180.0f * self->param[0]));
            float k = 0.6f * s + 1.0f;
            GetSpawnPosition(&self->slot.color, k, k, k);
        }
    }
    if (self->driver->itemBus->mask & 0x400000ULL) {
        self->slot.alpha += 0.05f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
    }
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Matrix4_Identity(scale);
    Mtx44_Scale_PerAxis(scale, scale, DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].x, DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].y,
                        DrawEffect_Cb_KartItemStatus_Bind0C_data_8041A2B0[self->variant].z);
    Matrix4_Multiply(root, scale, root);
    DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    self->scale = 1.0f;
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_KartFire_WithSE99 (0x800B72FC): kart fire effect. It keeps
 * a two-child flame on the kart's joint 15, pulled toward the camera, and
 * loops SE 0x99 while the kart's 0x1000000000000000 state bit is set. */

extern void Effect_TwoChild_Res3C_3D_Init(unsigned char *e);
#ifdef __MWERKS__
extern void Effect_TwoChildRotate_FromPhase150(void *fx, Vec pos, float size, float alpha);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_TwoChildRotate_FromPhase150(void *, Vec *, float, float);
static inline void Effect_TwoChildRotate_FromPhase150_ByValue(void *fx, Vec pos, float size, float alpha) { Effect_TwoChildRotate_FromPhase150(fx, &pos, size, alpha); }
#define Effect_TwoChildRotate_FromPhase150 Effect_TwoChildRotate_FromPhase150_ByValue
#endif
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
#endif

void DrawEffect_Cb_KartFire_WithSE99(DrawEffect *self)
{
    int on;

    switch (self->state) {
    case 0:
        self->children[0] = DrawEffect_SpawnDirect(Effect_TwoChild_Res3C_3D_Init);
        if (self->child != 0) {
            Effect_TwoChild_Res3C_3D_Init(self->child);
        }
        self->flags[0] = -1;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        if (self->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x99, self->flags[0]);
            self->flags[0] = -1;
        }
        if (self->child != 0) {
            self->children[0]->finished = 1;
        }
        self->child = 0;
        DrawEffect_Free(self);
        return;
    }

    on = 0;
    if (self->driver->itemBus->mask & 0x1000000000000000ULL) {
        on = 1;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->child != 0) {
        Vec pos;
        Vec d;
        float size;

        self->children[0]->flags[0] = on;
        Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(self->driver, 0xF));
        Vec3_Subtract_DestFirst(&d, &lbl_805DF3D0.eye, &pos);
        Vec3_Scale(lbl_806D5200 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&d)), &d, &d);
        Vec3_Add_DestFirst(&pos, &pos, &d);
        size = KartCharacterParam_GetFxSizeFactor(self->driver);
        if (self->slot.visible) {
            Effect_TwoChildRotate_FromPhase150(self->child, pos, size, lbl_806D51C4);
        } else {
            Effect_TwoChildRotate_FromPhase150(self->child, pos, size, lbl_806D51C0);
        }
        Vec3_Copy(&self->pos, &pos);
    }
    if (on) {
        if (self->flags[0] < 0) {
            self->flags[0] = SoundMgr_CountActiveSEInstances(0x99);
            if (self->flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0x99, self->pos, self->flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x99, self->pos, self->flags[0]);
        }
    } else if (self->flags[0] >= 0) {
        SoundMgr_StopSE_OrSpecial(0x99, self->flags[0]);
        self->flags[0] = -1;
    }
}

/* DrawEffect_Cb_WheelSpark_Bind4D (0x800B75B8): wheel spark (resource 0x4D)
 * shot out behind a rear wheel joint (2 or 3 by variant) in kart space,
 * with a little random drift; it sinks and fades out after 10 frames.
 *
 * The local `joints` initializer is the TU's own .sdata2 at 0x806D51B4
 * (4 mod 8: SDATA2_ALIGN4_TUS), and the 0.0f literal is redirected to the
 * shared pool's lbl_806D51C0 by postprocess_sdata2.py, with its stray 4 bytes
 * trimmed by postprocess_sdata2_trim.py. */

extern const float lbl_806D5228; /* 1.2 */
extern const float lbl_806D5244; /* 0.25 */
extern const float lbl_806D5248; /* 1.5 */
extern const float lbl_806D524C; /* -50.0 */
extern const float lbl_806D5250; /* -45.0 */
extern const float lbl_806D5254; /* -2.0 */
extern const float lbl_806D5258; /* 0.07 */

static inline void SetPosV(void *slot, Vec v) { VfxSlot_SetPositionFromVec(slot, &v); }

void DrawEffect_Cb_WheelSpark_Bind4D(DrawEffect *self)
{
    float m[4][4];
    Vec origin;
    Vec wheel;
    Vec dir;

    switch (self->state) {
    case 0: {

        VfxSlot_BindResourceEx(&self->slot, 0x4D, 0);
        self->param[0] = lbl_806D51C4;
        self->param[1] = lbl_806D5244 * Rand_RangeFloat(lbl_806D51E8, lbl_806D5248);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, lbl_806D51EC * Rand_RangeFloat(lbl_806D5208, lbl_806D5228));
        Vec2_RotateX(&self->vel, &self->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D524C, lbl_806D5250));
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D521C * (lbl_806D5224 + Rand_RangeFloat(lbl_806D5210, lbl_806D5200)));
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
        dir = self->vel;
        Mtx44_TransformVec3(&self->vel, m, &dir);
        Mtx44_GetTranslation_ColMajor(&origin, m);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->offset.x = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->offset.y = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->offset.z = Rand_RangeFloat(lbl_806D5254, lbl_806D51BC);
        self->timers[0] = 10;
        self->state++;
    }
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[0] -= lbl_806D51D4;
        if (self->param[0] < lbl_806D51C0) {
            DrawEffect_Free(self);
            return;
        }
    }
    self->vel.y -= lbl_806D5258;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    {
        int joints[2] = {2, 3};
        Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(self->driver, joints[self->variant]));
        Vec3_Add_DestFirst(&self->pos, &wheel, &self->offset);
    }
    self->scale = self->param[0] * self->param[1];
    SetPosV(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* DrawEffect_Cb_KartItem_Bind6E_3Phase (0x800B7864): puff (resource 0x6E)
 * thrown off one rear wheel (self->variant picks the side), drifting in the
 * kart's local frame. Phase 1 fades it in, phase 2 fades it out. */

extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);

void DrawEffect_Cb_KartItem_Bind6E_3Phase(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    float m[4][4];
    Vec trans;
    Vec local;
    Vec cur;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6E, 0);
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 2));
        } else {
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->driver, 3));
        }
        self->param[0] = 1.0f;
        self->param[1] = 0.2f * Rand_RangeFloat(0.5f, 1.5f);
        self->param[2] = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[3] = 0.017453289f * Rand_RangeFloat(-2.0f, 2.0f);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 0.2f * Rand_RangeFloat(0.5f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-90.0f, 0.0f));
        Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(90.0f, 180.0f));
        if (self->variant != 0) {
            self->vel.x *= -1.0f;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv, inv);
        local = self->pos;
        Mtx44_TransformVec3(&self->offset, inv, &local);
        self->offset.z = self->offset.z - 3.0f;
        self->state++;
        break;
    case 1:
        self->param[0] += 0.3f;
        if (1.0f <= self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->param[2] += 0.3f;
        if (1.0f <= self->param[2]) {
            self->param[2] = 1.0f;
        }
        if (1.0f <= self->param[0] && 1.0f <= self->param[2]) {
            self->state++;
        }
        break;
    case 2:
        self->param[0] += 0.005f;
        self->param[2] -= 0.05f;
        if (self->param[2] < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    Vec3_Scale(0.95f, &self->vel, &self->vel);
    self->vel.y += 0.003f;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
    cur = self->offset;
    Mtx44_TransformVec3(&self->pos, m, &cur);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[3]);
    self->scale = 3.0f * (self->param[0] * self->param[1]);
    self->slot.alpha = self->param[2];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void DrawEffect_Cb_DualBurstSpawner_2x4(DrawEffect *self)
{
    int side;
    int i;

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 4; i++) {
            DrawEffect *e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartItem_Bind6E_3Phase);
            if (e != 0) {
                e->variant = (unsigned char)side;
                e->driver = self->driver;
            }
        }
    }
    DrawEffect_Free(self);
}

/* DrawEffect_Cb_KartWheel_DualSpawn (0x800B7C9C): parent of two wheel
 * children (DrawEffect_KartWheel_TripleChildSpawn), one per rear wheel.
 * It fades in while the driver has status flag 8 or 0x10 set, spins at a
 * random rate and drives both children each frame. */

extern const PhaseTable DrawEffect_Cb_KartWheel_DualSpawn_rodata_8032A6D4;
extern void DrawEffect_KartWheel_TripleChildSpawn(unsigned char *self);
extern void DrawEffect_KartWheel_TripleChildUpdate(DrawEffect *child, Vec *pos, float scale, float alpha);

static inline float sinf(float x)
{
    return sin(x);
}

static inline unsigned char has_flag(ItemEffectBus *st, unsigned long long mask)
{
    unsigned char result;

    if ((st->mask & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

void DrawEffect_Cb_KartWheel_DualSpawn(DrawEffect *self)
{
    WheelPairState *d = (WheelPairState *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        d->children[0] = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        d->children[1] = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        self->slot.alpha = 0.0f;
        d->angle = 0.0f;
        d->speed = 0.0f;
        d->timers[0] = 0;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        if (d->children[0] != 0) {
            d->children[0]->finished = 1;
        }
        if (d->children[1] != 0) {
            d->children[1]->finished = 1;
        }
        d->children[0] = 0;
        d->children[1] = 0;
        DrawEffect_Free(self);
        return;
    }
    {
        ItemEffectBus *st = *(ItemEffectBus **)(d->driver + 0x304);
        int active = 0;
        if (has_flag(st, 8ULL)) {
            active = 1;
        }
        if (st->mask & 0x10ULL) {
            active = 1;
        }
        if (active != 0) {
            self->slot.alpha += 0.1f;
            if (1.0f < self->slot.alpha) {
                self->slot.alpha = 1.0f;
            }
        } else {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
                self->slot.alpha = 0.0f;
            }
        }
    }
    if (d->timers[0] == 0) {
        d->speed = 0.017453289f * Rand_RangeFloat(1.0f, 6.0f);
        d->timers[0] = Rand_RangeInt(30, 60);
    }
    d->angle = BuildOrientationFromYaw(d->angle + d->speed);
    if (FinalLapCoinJump_CheckActiveForObject(d->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    for (i = 0; i < 2; i++) {
        if (d->children[i] != 0) {
            Vec wheel;
            PhaseTable offs;
            Vec local;
            Vec local2;
            float k;
            if (i == 0) {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 2));
            } else {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 3));
            }
            offs = DrawEffect_Cb_KartWheel_DualSpawn_rodata_8032A6D4;
            k = 0.8f * ((1.0f + sinf(BuildOrientationFromYaw(d->angle + offs.v[i]))) / 2.0f) + 0.2f;
            if (self->slot.visible) {
                local = wheel;
                DrawEffect_KartWheel_TripleChildUpdate(d->children[i], &local, 0.9f, self->slot.alpha * k);
            } else {
                local2 = wheel;
                DrawEffect_KartWheel_TripleChildUpdate(d->children[i], &local2, 0.9f, 0.0f);
            }
            d->children[i]->param[0] += 0.007142857f;
            if (1.0f < d->children[i]->param[0]) {
                d->children[i]->param[0] -= 1.0f;
            }
        }
    }
    DrawEffect_TickTimer(&d->timers[0]);
    DrawEffect_TickTimer(&d->timers[1]);
    DrawEffect_TickTimer(&d->timers[2]);
    DrawEffect_TickTimer(&d->timers[3]);
}

/* Sparks thrown back from the kart while it accelerates (resource 2). */

extern const float lbl_806D51C0, lbl_806D51C4, lbl_806D51C8, lbl_806D51D0;
extern const float lbl_806D51D4, lbl_806D51D8, lbl_806D51F8, lbl_806D521C;
extern const float lbl_806D5220, lbl_806D5224, lbl_806D5248, lbl_806D525C;
extern const float lbl_806D5260, lbl_806D5268, lbl_806D526C, lbl_806D527C;
extern const float lbl_806D5280, lbl_806D5284, lbl_806D5288;
typedef struct AuxMotion { unsigned char pad00[0x10]; unsigned long long flags; } AuxMotion;
typedef struct AuxKart { unsigned char pad00[0x304]; AuxMotion *motion; } AuxKart;
int Rand_RangeIntMax(int max);
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

void KartFx_Slot4C_AuxAccelBurstTick(DrawEffect *effect) {
    Vec root, joint, displacement, currentRoot;
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 2, 0);
        effect->slot.alpha = lbl_806D51F8;
        effect->flags[0] = Rand_RangeIntMax(15) % 2;
        GetSpawnPosition(&effect->vel, lbl_806D51C0, lbl_806D51C0, 1.0f);
        Vec2_RotateX(&effect->vel, &effect->vel, lbl_806D527C);
        if ((((AuxKart *)effect->driver)->motion->flags & 2) != 0) {
            Vec2_RotateY(&effect->vel, &effect->vel,
                lbl_806D521C * Rand_RangeFloat(lbl_806D525C, lbl_806D5260));
            effect->flags[0] = 0;
        } else if (effect->flags[0] == 0) {
            Vec2_RotateY(&effect->vel, &effect->vel,
                lbl_806D521C * Rand_RangeFloat(lbl_806D525C, lbl_806D5260));
        } else {
            if (Rand_RangeIntMax(15) % 2 != 0) {
                Vec2_RotateY(&effect->vel, &effect->vel,
                    lbl_806D521C * Rand_RangeFloat(lbl_806D5260, lbl_806D5224));
            } else {
                Vec2_RotateY(&effect->vel, &effect->vel,
                    lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D525C));
            }
        }
        Vec3_Scale(lbl_806D51D0, &effect->offset, &effect->vel);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->driver));
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(effect->driver, 15));
        Vec3_Subtract_DestFirst(&displacement, &joint, &root);
        Vec3_Add_DestFirst(&effect->offset, &effect->offset, &displacement);
        Vec3_Scale(lbl_806D51D4, &effect->vel, &effect->vel);
        effect->rot.z = lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224);
        if (effect->flags[0] == 0)
            effect->param[0] = Rand_RangeFloat(lbl_806D51C8, lbl_806D51D4);
        else
            effect->param[0] = Rand_RangeFloat(lbl_806D51D4, lbl_806D5280);
        effect->param[1] = lbl_806D51D4;
        effect->scale = effect->param[0] * effect->param[1];
        effect->timers[0] = 60;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->timers[0] == 0) {
        effect->slot.alpha -= lbl_806D51D8;
        if (effect->slot.alpha < 0.0f) {
            effect->slot.visible = 0;
            DrawEffect_Free(effect);
            return;
        }
    } else {
        if (effect->flags[0] == 0) effect->slot.alpha += lbl_806D5284;
        else effect->slot.alpha += lbl_806D51D8;
        if (1.0f < effect->slot.alpha) effect->slot.alpha = 1.0f;
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z - lbl_806D5288);
    effect->param[1] += lbl_806D51D8;
    if (1.0f < effect->param[1]) effect->param[1] = 1.0f;
    Vec3_Scale(lbl_806D5268, &effect->vel, &effect->vel);
    effect->vel.y += lbl_806D526C;
    Vec3_Add_DestFirst(&effect->offset, &effect->offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&currentRoot, KartDriver_GetKartRootMtx(effect->driver));
    Vec3_Add_DestFirst(&effect->pos, &currentRoot, &effect->offset);
    effect->scale = lbl_806D5248 * (effect->param[0] * effect->param[1]);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* Colour of the kart's shadow while drift sparks fly: fades towards red,
 * green or blue by the spark level and back. */

typedef struct KartFxKart { unsigned char pad00[0x238]; int enabled; unsigned char pad23C[0xC8]; KartState *state; } KartFxKart;
typedef struct Slot60Colors { unsigned char pad00[0x890]; Vec colors[3]; } Slot60Colors;
extern void *lbl_806D109C;
extern const float lbl_806D51C0, lbl_806D51C4, lbl_806D51D4, lbl_806D51D8;
extern const float lbl_806D528C, lbl_806D5274;
int ShadowBillboard_SetEffectParams(void *, int, float, float, float, float);
extern void Vec3_Lerp(Vec *, Vec, Vec, float);

static inline void *PresentOrNull(void *p) { if (!p) p = 0; return p; }
static inline unsigned char SparkFlag(KartState *s) {
    unsigned char b;
    if ((s->flags & 0x800ULL) == 0) b = 0; else b = 1;
    return b;
}
static inline void ResetShadow(DrawEffect *e) {
    if (e->flags[1]) ShadowBillboard_SetEffectParams(PresentOrNull(lbl_806D109C), 5,
        lbl_806D51C0, lbl_806D51C0, lbl_806D51C0, lbl_806D51C0);
    e->flags[1] = 0;
}
static inline int DecayTo(float *value, float step, float minimum) {
    *value -= step;
    if (*value < minimum) return 1;
    return 0;
}
void KartFx_Slot60_DriftSparkTick(DrawEffect *e) {
    const Slot60Colors *resources = (const Slot60Colors *)KartFxExhaustRay_rodata_80329E20;
    KartState *s = ((KartFxKart *)e->driver)->state;
    int red = 0;
    int green;
    int blue;
    int interrupt;
    if (SparkFlag(s)) red = 1;
    green = 0;
    if ((s->flags & 0x200000000ULL) != 0) green = 1;
    blue = 0;
    if ((s->flags & 0x4000000000ULL) != 0) blue = 1;
    interrupt = 0;
    if ((s->flags & 0x10000ULL) != 0) interrupt = 1;
    if (e->finished) { ResetShadow(e); DrawEffect_Free(e); return; }
    switch (e->state) {
    case 0:
        e->param[0] = lbl_806D51C0;
        e->param[1] = lbl_806D51C0; e->param[2] = lbl_806D51C0; e->param[3] = lbl_806D51C0;
        if (red) e->param[1] = 1.0f;
        if (green) e->param[2] = 1.0f;
        if (blue) e->param[3] = 1.0f;
        if (red) e->flags[0] = 1;
        if (green) e->flags[0] = 2;
        if (blue) e->flags[0] = 3;
        e->flags[1] = 0; ++e->state; e->step = 0;
    case 1:
        if (red || green || blue) {
            e->param[1] = lbl_806D51C0; e->param[2] = lbl_806D51C0; e->param[3] = lbl_806D51C0;
            if (red) e->param[1] = 1.0f;
            if (green) e->param[2] = 1.0f;
            if (blue) e->param[3] = 1.0f;
            if (red) e->flags[0] = 1;
            if (green) e->flags[0] = 2;
            if (blue) e->flags[0] = 3;
            e->timers[3] = 0; ++e->state; e->step = 0;
        }
        break;
    case 2:
        if (e->timers[3] == 0 && (red || green || blue)) {
            if (red) e->flags[0] = 1;
            if (green) e->flags[0] = 2;
            if (blue) e->flags[0] = 3;
            e->step = 0; e->timers[3] = 60;
        }
        switch (e->step) {
        case 0:
            if (e->flags[0] == 0) e->timers[0] = 120;
            else e->timers[0] = 60;
            e->timers[1] = 10; e->timers[2] = 3; e->flags[1] = 1; ++e->step;
        case 1:
            if (e->timers[1] != 0) {
                e->param[0] += lbl_806D51D4;
                if (1.0f < e->param[0]) e->param[0] = 1.0f;
            } else {
                float minimum = 0.9f;
                if (DecayTo(&e->param[0], lbl_806D528C, minimum)) e->param[0] = minimum;
            }
            if (e->timers[2] == 0 && interrupt) e->timers[0] = 0;
            if (e->timers[0] == 0) ++e->step;
            break;
        case 2:
            if (DecayTo(&e->param[0], lbl_806D528C, 0.0f)) {
                e->param[0] = 0.0f; ResetShadow(e);
                e->state = 1; e->step = 0; return;
            }
            break;
        }
        switch (e->flags[0]) {
        case 1: e->param[1] += lbl_806D51D8; e->param[2] -= lbl_806D51D8; e->param[3] -= lbl_806D51D8; break;
        case 2: e->param[1] -= lbl_806D51D8; e->param[2] += lbl_806D51D8; e->param[3] -= lbl_806D51D8; break;
        case 3: e->param[1] -= lbl_806D51D8; e->param[2] -= lbl_806D51D8; e->param[3] += lbl_806D51D8; break;
        }
        if (e->param[1] < 0.0f) e->param[1] = 0.0f;
        if (e->param[2] < 0.0f) e->param[2] = 0.0f;
        if (e->param[3] < 0.0f) e->param[3] = 0.0f;
        if (1.0f < e->param[1]) e->param[1] = 1.0f;
        if (1.0f < e->param[2]) e->param[2] = 1.0f;
        if (1.0f < e->param[3]) e->param[3] = 1.0f;
        {
            Vec a = resources->colors[0], b = resources->colors[1], c = resources->colors[2];
            GetSpawnPosition(&e->slot.color, lbl_806D51C0, lbl_806D51C0, lbl_806D51C0);
            Vec3_Lerp(&e->slot.color, a, e->slot.color, e->param[1]);
            Vec3_Lerp(&e->slot.color, b, e->slot.color, e->param[2]);
            Vec3_Lerp(&e->slot.color, c, e->slot.color, e->param[3]);
        }
        e->slot.alpha = e->param[0];
        if (((KartFxKart *)e->driver)->enabled == 0) ResetShadow(e);
        else {
            ShadowBillboard_SetEffectParams(PresentOrNull(lbl_806D109C), 5, e->slot.color.x, e->slot.color.y, e->slot.color.z, e->slot.alpha);
            e->flags[1] = 1;
        }
        break;
    }
    if (e->timers[0]) --e->timers[0];
    if (e->timers[1]) --e->timers[1];
    if (e->timers[2]) --e->timers[2];
    if (e->timers[3]) --e->timers[3];
}

/* One piece of a dust streamer (resource 0x73 for the first, 0x74 for the
 * other six): grows, hangs behind the kart in camera space, then falls. */

typedef struct DustPositions { Vec entries[7]; } DustPositions;
extern DustPositions KartFx_DustStreamerPieceTick_rodata_8032A65C;
extern const float lbl_806D51C0, lbl_806D51C4, lbl_806D51C8, lbl_806D51D4;
extern const float lbl_806D51EC, lbl_806D51F8, lbl_806D521C, lbl_806D5220;
extern const float lbl_806D5224, lbl_806D5228;
extern const float lbl_806D5290, lbl_806D5294, lbl_806D5298, lbl_806D529C;
extern const float lbl_806D52A0, lbl_806D52A4, lbl_806D52A8;
int Rand_RangeInt(int lo, int hi);
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }

static inline int Expired(DrawEffect *effect, float decay)
{
    float minimum = 0.0f;
    effect->slot.alpha -= decay;
    if (effect->slot.alpha < minimum) return 1;
    return 0;
}

void KartFx_DustStreamerPieceTick(DrawEffect *effect)
{
    DustPositions positions = KartFx_DustStreamerPieceTick_rodata_8032A65C;
    Vec transformed;
    float scale;
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) VfxSlot_BindResourceEx(&effect->slot, 0x73, 0);
        else VfxSlot_BindResourceEx(&effect->slot, 0x74, 0);
        effect->slot.active = 1;
        Vec3_Copy(&effect->pos, &positions.entries[effect->variant]);
        if (effect->variant != 0)
            VfxSlot_SetRotationZ(lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224), &effect->slot);
        effect->scale = 1.0f;
        if (effect->variant == 0) effect->scale *= lbl_806D5228;
        else effect->scale *= Rand_RangeFloat(lbl_806D51EC, 1.0f);
        effect->param[0] = lbl_806D51C0;
        effect->param[1] = 1.0f;
        effect->slot.alpha = 1.0f;
        effect->state = 1;
        effect->step = 0;
        /* Initialization continues immediately into the growth state. */
    case 1:
        switch (effect->step) {
        case 0:
            effect->timers[0] = 0;
            if (effect->variant != 0) effect->timers[0] = Rand_RangeInt(5, 10);
            effect->timers[1] = 3;
            ++effect->step;
        case 1:
            if (effect->timers[0] == 0) {
                effect->param[0] += lbl_806D51F8;
                if (1.0f < effect->param[0]) {
                    effect->param[0] = 1.0f;
                    effect->timers[0] = 10;
                    ++effect->step;
                }
            }
            break;
        case 2:
            if (effect->timers[0] == 0) {
                effect->timers[0] = 0;
                if (effect->variant != 0) effect->timers[0] = Rand_RangeInt(10, 30);
                ++effect->step;
            }
            break;
        case 3:
            if (effect->timers[0] == 0) {
                if (effect->variant == 0) effect->vel.y -= lbl_806D5290;
                else effect->vel.y -= lbl_806D5294;
                if (effect->variant == 0) effect->param[1] += lbl_806D5298;
                if (effect->pos.y < lbl_806D529C) {
                    DrawEffect_Free(effect);
                    return;
                }
            }
            break;
        }
        {
            KartState *state = ((KartFxKart *)effect->driver)->state;
            if (effect->timers[1] == 0 && (state->flags & 0x10000ULL) != 0) {
                effect->state = 2;
                effect->step = 0;
            }
        }
        break;
    case 2:
        switch (effect->step) {
        case 0:
            GetSpawnPosition(&effect->vel, lbl_806D51C0, lbl_806D51C0, lbl_806D51C0);
            ++effect->step;
        case 1:
            effect->param[0] += lbl_806D51D4;
            if (Expired(effect, lbl_806D51C8)) {
                DrawEffect_Free(effect);
                return;
            }
            break;
        }
        break;
    }
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    transformed.x = lbl_806D52A0 * effect->pos.x;
    transformed.y = lbl_806D52A4 * effect->pos.y;
    transformed.z = lbl_806D52A8 + effect->pos.z;
    Mtx44_TransformVec3_ByValue(&transformed, (float (*)[4])&lbl_805DF3D0, transformed);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, transformed);
    scale = effect->scale * effect->param[0];
    if (effect->variant == 0)
        VfxSlot_SetScaleVec3(&effect->slot, scale, scale * effect->param[1], scale);
    else VfxSlot_SetScaleUniform(scale, &effect->slot);
    if (((KartFxKart *)effect->driver)->enabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    if (effect->timers[0] != 0) --effect->timers[0];
    if (effect->timers[1] != 0) --effect->timers[1];
    if (effect->timers[2] != 0) --effect->timers[2];
    if (effect->timers[3] != 0) --effect->timers[3];
}

/* Spawns the seven pieces of a dust streamer. */

extern void KartFx_DustStreamerPieceTick(DrawEffect *effect);

void KartFx_DustStreamerSpawnerTick(DrawEffect *effect)
{
    { int i; for (i = 0; i < 7; ++i) {
        DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_DustStreamerPieceTick);
        if (piece) {
            piece->variant = (unsigned char)i;
            piece->driver = effect->driver;
        }
    } }
    DrawEffect_Free(effect);
}

/* Jump effects: the ring glow (resource 0x3B) and the dust puffs (0x37..0x39),
 * both placed in camera space. */

extern const float lbl_806D521C, lbl_806D5230, lbl_806D5250;
extern const float lbl_806D52A0, lbl_806D52A4, lbl_806D52A8, lbl_806D52AC, lbl_806D52B0;
int Rand_RangeIntMax(int max);

static inline int Decay(float *value, float step) {
    float minimum = 0.0f;
    *value -= step;
    if (*value < minimum) return 1;
    return 0;
}

void KartFx_JumpRingGlowTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x3B, 0);
        effect->slot.active = 1;
        effect->slot.alpha = lbl_806D51C4;
        effect->scale = lbl_806D51C0;
        effect->state = 1;
        effect->step = 0;
        break;
    case 1: break;
    }
    if (Decay(&effect->slot.alpha, lbl_806D51C8)) {
        DrawEffect_Free(effect);
        return;
    }
    {
        Vec transformed;
        float step, maximum, current;
        Mtx44_TransformVec3_ByValue(&transformed, (float (*)[4])&lbl_805DF3D0, effect->pos);
        VfxSlot_SetPositionFromVec_ByValue(&effect->slot, transformed);
        current = effect->scale;
        step = lbl_806D51C8;
        maximum = 1.0f;
        effect->scale = current + step;
        if (maximum < effect->scale) effect->scale = maximum;
    }
    VfxSlot_SetScaleUniform(lbl_806D51D0 * effect->scale, &effect->slot);
    if (((KartFxKart *)effect->driver)->enabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

void KartFx_JumpDustSmokeTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        switch (Rand_RangeIntMax(15) % 3) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x37, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x38, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x39, 0); break;
        }
        effect->slot.active = 1;
        VfxSlot_SetRotationZ(lbl_806D521C * Rand_RangeFloat(lbl_806D5250, lbl_806D52AC), &effect->slot);
        effect->slot.alpha = lbl_806D51C4;
        effect->scale = lbl_806D51C0;
        ++effect->state;
    case 1: {
        float step, maximum, current;
        current = effect->scale;
        step = lbl_806D51C8;
        maximum = 1.0f;
        effect->scale = current + step;
        if (maximum < effect->scale) {
            effect->scale = maximum;
            ++effect->state;
        }
        break;
    }
    case 2: {
        float minimum = 0.0f;
        effect->scale -= lbl_806D52B0;
        if (effect->scale < minimum) {
            DrawEffect_Free(effect);
            return;
        }
        effect->slot.alpha = effect->scale;
        break;
    }
    }
    {
        Vec transformed;
        Mtx44_TransformVec3_ByValue(&transformed, (float (*)[4])&lbl_805DF3D0, effect->pos);
        VfxSlot_SetPositionFromVec_ByValue(&effect->slot, transformed);
    }
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (((KartFxKart *)effect->driver)->enabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

/* Spawns the dust puff and the ring glow of a jump at a jittered point. */

extern void KartFx_JumpRingGlowTick(DrawEffect *effect);
extern void KartFx_JumpDustSmokeTick(DrawEffect *effect);

void KartFx_Slot68_JumpDustSpawner(DrawEffect *effect) {
    Vec position;
    DrawEffect *child;
    position.x = lbl_806D52A0 * Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
    position.y = lbl_806D52A4 * Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
    position.z = lbl_806D52A8;
    child = DrawEffect_SpawnDirect(KartFx_JumpDustSmokeTick);
    if (child) {
        child->driver = effect->driver;
        Vec3_Copy(&child->pos, &position);
    }
    child = DrawEffect_SpawnDirect(KartFx_JumpRingGlowTick);
    if (child) {
        child->driver = effect->driver;
        Vec3_Copy(&child->pos, &position);
    }
    DrawEffect_Free(effect);
}

/* The flash (resource 0x3B) left where a ring burst, held towards the camera. */

extern const float lbl_806D51C0, lbl_806D51C4, lbl_806D51C8;
extern const float lbl_806D51D0, lbl_806D51D4, lbl_806D51DC, lbl_806D51E8;
extern const float lbl_806D51F8, lbl_806D5200, lbl_806D5214, lbl_806D521C;
extern const float lbl_806D5250, lbl_806D527C, lbl_806D5280;
extern const float lbl_806D52AC, lbl_806D52B4, lbl_806D52B8;

static inline void GrowToLimit(float *value, float step, float limit) {
    float maximum = limit;
    float current = *value;
    *value = current + step;
    if (maximum < *value) *value = maximum;
}
static inline void AdvanceTimers(DrawEffect *effect) {
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}
void KartFx_RingExplodeRayTick(DrawEffect *effect) {
    Vec towardCamera;
    float magnitude;
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x3B, 0);
        effect->slot.alpha = lbl_806D51C4;
        effect->param[0] = lbl_806D51C0;
        effect->state = 1;
        effect->step = 0;
        break;
    case 1: break;
    }
    GrowToLimit(&effect->param[0], lbl_806D51F8, 1.0f);
    if (Decay(&effect->slot.alpha, lbl_806D51C8)) {
        effect->slot.visible = 0;
        DrawEffect_Free(effect);
        return;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->driver, 15));
    Vec3_Subtract_DestFirst(&towardCamera, &lbl_805DF3D0.eye, &effect->pos);
    magnitude = Vec3_Magnitude_Wrapper(&towardCamera);
    magnitude = lbl_806D51C4 / magnitude;
    Vec3_Scale(lbl_806D5200 * magnitude, &towardCamera, &towardCamera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &towardCamera);
    effect->scale = lbl_806D51D0 * effect->param[0];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    AdvanceTimers(effect);
}

/* A ring bursting on the kart (resource 0x3A): four sparks (0x37..0x39)
 * thrown outwards and a flash. */

int Rand_RangeIntMax(int max);
extern void KartFx_RingExplodeRayTick(DrawEffect *effect);

void KartFx_RingExplodeSparkTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        switch (Rand_RangeIntMax(15) % 3) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x37, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x38, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x39, 0); break;
        }
        GetSpawnPosition(&effect->offset, lbl_806D51C0, lbl_806D51C0, lbl_806D51C0);
        GetSpawnPosition(&effect->vel, lbl_806D51C0, lbl_806D51C0, lbl_806D51D0);
        Vec2_RotateX(&effect->vel, &effect->vel, lbl_806D527C);
        Vec2_RotateY(&effect->vel, &effect->vel, effect->rot.y);
        effect->timers[0] = 5;
        effect->rot.z = lbl_806D521C * Rand_RangeFloat(lbl_806D5250, lbl_806D52AC);
        effect->scale = lbl_806D51E8;
        effect->slot.visible = 1;
        effect->slot.alpha = lbl_806D51C4;
        effect->state = 1;
        effect->step = 0;
    case 1:
        if (effect->timers[0] == 0) { effect->state = 2; effect->step = 0; }
        break;
    case 2:
        if (Decay(&effect->slot.alpha, lbl_806D51D4)) {
            effect->slot.visible = 0; effect->state = 3; effect->step = 0;
        }
        break;
    case 3:
        DrawEffect_Free(effect);
        return;
    }
    effect->vel.y -= lbl_806D5280;
    Vec3_Add_DestFirst(&effect->offset, &effect->offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->driver, 15));
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->offset);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    AdvanceTimers(effect);
}
void KartFx_Slot50_RingExplodeTick(DrawEffect *effect) {
    Vec towardCamera;
    float magnitude;
    DrawEffect *ray;
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x3A, 0);
        effect->slot.alpha = lbl_806D51C4;
        effect->param[0] = lbl_806D51C4;
        effect->state = 1;
        effect->step = 0;
        break;
    case 1: break;
    }
    if (Decay(&effect->param[0], lbl_806D51D4)) {
        effect->slot.visible = 0;
        if (((KartFxKart *)effect->driver)->enabled == 0) {
            float yaw;
            yaw = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(effect->driver));
            { int i; for (i = 0; i < 4; ++i) {
                DrawEffect *spark = DrawEffect_SpawnDirect(KartFx_RingExplodeSparkTick);
                if (spark) {
                    spark->driver = effect->driver;
                    spark->rot.y = BuildOrientationFromYaw(lbl_806D521C * Rand_RangeFloat(lbl_806D52B4, lbl_806D51DC) + yaw);
                }
                yaw = BuildOrientationFromYaw(lbl_806D52B8 + yaw);
            } }
        }
        ray = DrawEffect_SpawnDirect(KartFx_RingExplodeRayTick);
        if (ray) ray->driver = effect->driver;
        DrawEffect_Free(effect);
        return;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->driver, 15));
    Vec3_Subtract_DestFirst(&towardCamera, &lbl_805DF3D0.eye, &effect->pos);
    magnitude = Vec3_Magnitude_Wrapper(&towardCamera);
    magnitude = lbl_806D51C4 / magnitude;
    Vec3_Scale(lbl_806D5200 * magnitude, &towardCamera, &towardCamera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &towardCamera);
    effect->scale = lbl_806D5214 * effect->param[0];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    AdvanceTimers(effect);
}

/* Three streaks (resource 0x11) circling the kart while the boost flag is set. */

typedef struct BoostResources { unsigned char pad00[0x7A0]; Vec yaw; Vec pitch; Vec offsets[11]; } BoostResources;
typedef struct BoostOffsets { Vec entries[11]; } BoostOffsets;
extern const float lbl_806D51BC, lbl_806D51C4, lbl_806D51C8;
extern const float lbl_806D51D8, lbl_806D527C, lbl_806D52BC, lbl_806D52C0;
extern const float lbl_806D52C4, lbl_806D52C8;
extern const float lbl_806D51C0;
extern float KartCharacterParam_GetBoostFxSizeFactor(void *driver);
extern void DrawEffect_NoopUpdate(DrawEffect *self);
extern int KartCharacterParam_GetIdentityIndex(void *driver);

static inline void FreeBoostChildren(DrawEffectLinks *payload) {
    int i;
    DrawEffectLinks *walker = payload;
    for (i = 0; i < 3; ++i) {
        DrawEffect_Free(walker->children[0]);
        walker->children[0] = 0;
        walker = (DrawEffectLinks *)((unsigned char *)walker + 4);
    }
}

void KartFx_Slot5C_TripleStreakTick(DrawEffect *effect) {
    const BoostResources *resources = (const BoostResources *)KartFxExhaustRay_rodata_80329E20;
    int childIndex;
    DrawEffectLinks *payload = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0: {
        float zero;
        { int i; for (i = 0; i < 3; ++i) {
            payload->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (payload->children[i])
                VfxSlot_BindResourceEx(&payload->children[i]->slot, 0x11, 0);
        } }
        zero = lbl_806D51C0;
        payload->param[0] = zero;
        effect->slot.alpha = zero;
        effect->slot.visible = 0;
        payload->timers[0] = 0;
        ++effect->state;
        break;
    }
    case 1: break;
    }
    if (effect->finished) {
        FreeBoostChildren(payload);
        DrawEffect_Free(effect);
        return;
    }
    if ((((KartFxKart *)payload->driver)->state->flags & 0x0200000000000000ULL) != 0)
        payload->timers[0] = 120;
    if (payload->timers[0]) effect->slot.alpha = lbl_806D51C4;
    else {
        float current = effect->slot.alpha;
        float decrement = lbl_806D51D8;
        float minimum = 0.0f;
        float faded = current - decrement;
        effect->slot.alpha = faded;
        if (effect->slot.alpha < minimum) effect->slot.alpha = minimum;
    }
    if (effect->slot.alpha != lbl_806D51C0) {
        if (FinalLapCoinJump_CheckActiveForObject(payload->driver)) effect->slot.visible = 0;
        else effect->slot.visible = 1;
    } else effect->slot.visible = 0;
    effect->scale = KartCharacterParam_GetBoostFxSizeFactor(payload->driver);
    effect->rot.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(payload->driver));
    payload->param[0] = BuildOrientationFromYaw(lbl_806D52BC + payload->param[0]);
    for (childIndex = 0; childIndex < 3; ++childIndex) {
        Vec yaw = resources->yaw;
        Vec pitch = resources->pitch;
        BoostOffsets offsets = *(const BoostOffsets *)resources->offsets;
        Vec offset;
        Vec position;
        float matrix[4][4];
        Vec3_Copy(&offset, &offsets.entries[KartCharacterParam_GetIdentityIndex(payload->driver)]);
        GetSpawnPosition(&position, 0.0f, 0.0f, offset.z);
        Vec3_Scale(effect->scale, &position, &position);
        Vec2_RotateY(&position, &position,
            BuildOrientationFromYaw(payload->param[0] + effect->rot.y + (&yaw.x)[childIndex]));
        Vec2_RotateX(&position, &position, (&pitch.x)[childIndex]);
        position.y += offset.y;
        Mtx_TransposeToMtx44(matrix, KartDriver_GetJointByIdx(payload->driver, 15));
        Mtx44_TransformVec3_ByValue(&payload->children[childIndex]->pos, matrix, position);
        payload->children[childIndex]->scale = lbl_806D52C0;
        payload->children[childIndex]->slot.alpha = effect->slot.alpha;
        payload->children[childIndex]->slot.visible = effect->slot.visible;
        VfxSlot_SetPositionFromVec_ByValue(&payload->children[childIndex]->slot, payload->children[childIndex]->pos);
        VfxSlot_SetScaleUniform(payload->children[childIndex]->scale, &payload->children[childIndex]->slot);
    }
    if (payload->timers[0]) --payload->timers[0];
    if (payload->timers[1]) --payload->timers[1];
    if (payload->timers[2]) --payload->timers[2];
    if (payload->timers[3]) --payload->timers[3];
}

/* Flame on one of the two exhausts (resource 0xD), nudged away from the camera. */

void KartFx_Slot57_BoostFlameTick(DrawEffect *effect) {
    Vec position;
    Vec direction;
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0xD, 0);
        effect->param[0] = lbl_806D51C0;
        if (effect->variant == 0) effect->rot.z = lbl_806D527C;
        else effect->rot.z = lbl_806D52C4;
        ++effect->state;
        break;
    case 1: break;
    }
    effect->param[0] += lbl_806D51C8;
    if (lbl_806D51C4 < effect->param[0]) {
        DrawEffect_Free(effect);
        return;
    }
    if (effect->variant == 0)
        Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetJointByIdx(effect->driver, 6));
    else Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetJointByIdx(effect->driver, 7));
    Vec3_Subtract_DestFirst(&direction, &position, &lbl_805DF3D0.eye);
    Vec3_Scale(lbl_806D52C8 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&direction)), &direction, &direction);
    Vec3_Add_DestFirst(&position, &position, &direction);
    Vec3_Copy(&effect->pos, &position);
    effect->scale = effect->param[0] * KartCharacterParam_GetBoostFxSizeFactor(effect->driver);
    effect->slot.alpha = lbl_806D51BC * (lbl_806D51C4 - effect->param[0]);
    if (lbl_806D51C4 < effect->slot.alpha) effect->slot.alpha = lbl_806D51C4;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

/* Landing dust: a spawner that releases five puffs (resource 0x6D), three
 * frames apart, which drift up from where the kart came down. */

extern const float lbl_806D51C0, lbl_806D51CC, lbl_806D51D4, lbl_806D51D8;
extern const float lbl_806D51DC, lbl_806D51E8, lbl_806D51F8, lbl_806D5208;
extern const float lbl_806D521C, lbl_806D5220, lbl_806D5224, lbl_806D5228;
extern const float lbl_806D525C, lbl_806D5260, lbl_806D5270, lbl_806D5284;
extern const float lbl_806D52B4, lbl_806D52CC, lbl_806D52D0;
int Rand_RangeIntMax(int max);

void KartFx_JumpLandPuffPieceTick(DrawEffect *effect) {
    float matrix[4][4];
    Vec root, translation;
    switch (effect->state) {
    case 0: {
        VfxSlot_BindResourceEx(&effect->slot, 0x6D, 0);
        GetSpawnPosition(&effect->slot.color, lbl_806D51E8, lbl_806D51E8, lbl_806D51E8);
        effect->rot.z = lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224);
        Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(effect->driver));
        Mtx44_TransformVec3_ByValue(&effect->pos, matrix, effect->offset);
        Mtx44_GetTranslation_ColMajor(&translation, matrix);
        Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &translation);
        GetSpawnPosition(&effect->vel, lbl_806D51C0, lbl_806D51E8, lbl_806D51C0);
        effect->param[0] = lbl_806D51D4;
        effect->param[1] = Rand_RangeFloat(lbl_806D5208, lbl_806D5228);
        effect->slot.alpha = lbl_806D51F8;
        effect->timers[0] = 10;
        ++effect->state;
        break;
    }
    case 1: break;
    }
    if (effect->timers[0] == 0) {
        float minimum = 0.0f;
        effect->slot.alpha -= lbl_806D52CC;
        if (effect->slot.alpha <= minimum) {
            DrawEffect_Free(effect);
            return;
        }
    }
    Vec3_Add_DestFirst(&effect->offset, &effect->offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->driver));
    Vec3_Add_DestFirst(&effect->pos, &root, &effect->offset);
    if (effect->timers[0]) effect->param[0] += lbl_806D51D8;
    else effect->param[0] -= lbl_806D5284;
    effect->scale = effect->param[0] * effect->param[1];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

void KartFx_JumpLandPuffTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        GetSpawnPosition(&effect->offset, lbl_806D51C0, lbl_806D51CC, lbl_806D5270);
        Vec2_RotateX(&effect->offset, &effect->offset,
            lbl_806D521C * Rand_RangeFloat(lbl_806D52D0, lbl_806D51C0));
        if (Rand_RangeIntMax(16) % 2) {
            Vec2_RotateY(&effect->offset, &effect->offset,
                lbl_806D521C * (lbl_806D5224 + Rand_RangeFloat(lbl_806D525C, lbl_806D52B4)));
        } else {
            Vec2_RotateY(&effect->offset, &effect->offset,
                lbl_806D521C * (lbl_806D5224 + Rand_RangeFloat(lbl_806D51DC, lbl_806D5260)));
        }
        effect->timers[0] = 0;
        effect->flags[0] = 0;
        ++effect->state;
    case 1:
        if (effect->timers[0] == 0) {
            DrawEffect *child = DrawEffect_SpawnDirect(KartFx_JumpLandPuffPieceTick);
            if (child) {
                Vec3_Copy(&child->offset, &effect->offset);
                child->driver = effect->driver;
            }
            ++effect->flags[0];
            if (effect->flags[0] >= 5) {
                DrawEffect_Free(effect);
                return;
            }
            effect->timers[0] = 3;
        }
        break;
    }
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* A flash (resource 0x4C) rising beside the kart, placed in camera space;
 * its side offset comes from a per-character table. */

extern const float KartFx_FlashOrbitTick_rodata_8032A5B0[43];
extern const float lbl_806D51BC, lbl_806D51C0, lbl_806D51C4, lbl_806D51C8;
extern const float lbl_806D51D0, lbl_806D51EC, lbl_806D5230, lbl_806D5244, lbl_806D5248;
extern const float lbl_806D52D4, lbl_806D52D8, lbl_806D52DC, lbl_806D52F8, lbl_806D52FC, lbl_806D5300;
extern const double lbl_806D52E0, lbl_806D52E8, lbl_806D52F0;

void KartFx_FlashOrbitTick(DrawEffect *effect) {
    Vec displacement;
    Vec *camera;
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x4C, 0);
        effect->param[0] = lbl_806D51C0;
        effect->offset.x = lbl_806D51BC * KartFx_FlashOrbitTick_rodata_8032A5B0[effect->variant]
            + Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
        effect->offset.y = Rand_RangeFloat(lbl_806D5230, lbl_806D51C4) - lbl_806D51D0;
        effect->offset.z = lbl_806D51C8 * Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
        ++effect->state;
        break;
    case 1: break;
    }
    effect->param[0] += lbl_806D52D4;
    if (lbl_806D51C4 < effect->param[0]) {
        DrawEffect_Free(effect);
        return;
    }
    effect->offset.y += lbl_806D52D8;
    if (effect->param[0] < lbl_806D52DC)
        effect->slot.alpha = effect->param[0] / lbl_806D52E0;
    else
        effect->slot.alpha = lbl_806D52E8 - (effect->param[0] - lbl_806D52E0) / lbl_806D52F0;
    effect->slot.alpha *= lbl_806D51EC;
    effect->scale = KartCharacterParam_GetFxSizeFactor(effect->driver);
    VfxSlot_SetScaleVec3(&effect->slot,
        effect->scale * (lbl_806D51BC * (lbl_806D5244 * effect->param[0] + lbl_806D52DC)),
        effect->scale * (lbl_806D5248 * (lbl_806D52FC * effect->param[0] + lbl_806D52F8)),
        effect->scale);
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetKartRootMtx(effect->driver));
    camera = &lbl_805DF3D0.eye;
    Vec3_Subtract_DestFirst(&displacement, &effect->pos, camera);
    Vec3_Scale(effect->scale * (lbl_806D5300 * (lbl_806D51C4 / Vec3_Magnitude_Wrapper(&displacement))), &displacement, &displacement);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &displacement);
    Vec3_Scale(effect->scale, &displacement, &effect->offset);
    Mtx44_TransformVec3_ByValue(&displacement, (float (*)[4])&lbl_805DF3D0, displacement);
    Vec3_Subtract_DestFirst(&displacement, &displacement, camera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &displacement);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

/* One puff of drift smoke (resource 0x71) beside the kart. */

extern const float lbl_806D51C0, lbl_806D51C4, lbl_806D51CC, lbl_806D51DC;
extern const float lbl_806D51E8, lbl_806D5200, lbl_806D5218, lbl_806D521C;
extern const float lbl_806D5220, lbl_806D5224, lbl_806D5280, lbl_806D5304, lbl_806D5308;
static inline void Timers(DrawEffect *effect) {
    if (effect->timers[0] != 0) --effect->timers[0];
    if (effect->timers[1] != 0) --effect->timers[1];
    if (effect->timers[2] != 0) --effect->timers[2];
    if (effect->timers[3] != 0) --effect->timers[3];
}

void KartFx_DriftPuffParticleTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0: {
        VfxSlot_BindResourceEx(&effect->slot, 0x71, 0);
        effect->slot.alpha = lbl_806D51C4;
        GetSpawnPosition(&effect->offset, lbl_806D51C0,
            Rand_RangeFloat(lbl_806D51CC, lbl_806D51DC),
            Rand_RangeFloat(lbl_806D5200, lbl_806D51DC));
        Vec2_RotateY(&effect->offset, &effect->offset, lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224));
        effect->rot.z = lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224);
        effect->param[0] = Rand_RangeFloat(lbl_806D51E8, lbl_806D51C4);
        effect->param[1] = lbl_806D51C0;
        ++effect->state;
        break;
    }
    case 1: {
        float maximum, step, current;
        current = effect->param[1];
        step = lbl_806D5280;
        maximum = 1.0f;
        effect->param[1] = current + step;
        if (maximum < effect->param[1]) { effect->param[1] = maximum; ++effect->state; }
        break;
    }
    case 2:
        effect->param[1] -= lbl_806D5280;
        if (effect->param[1] < 0.0f) {
            effect->slot.visible = 1;
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetKartRootMtx(effect->driver));
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->offset);
    effect->scale = effect->param[0] * effect->param[1];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    Timers(effect);
}

/* Drift smoke under the kart (resource 0x7D, turned towards the camera)
 * and the spawner of its puffs while the drift flags are set. */

extern void KartFx_DriftPuffParticleTick(DrawEffect *effect);
int Rand_RangeInt(int lo, int hi);
double atan2(double, double);
extern void VfxSlot_SetAnimSpeed(void *slot, float speed);
extern void Mtx44_Inverse_GaussJordan(float out[4][4], float m[4][4]);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
static inline unsigned char DriftFlag(KartState *state) {
    unsigned char result;
    if ((state->flags & 0x20000ULL) == 0) result = 0;
    else result = 1;
    return result;
}

void KartFx_DriftPuffTick(DrawEffect *effect) {
    KartState *kartState = ((KartFxKart *)effect->driver)->state;
    float transform[4][4], base[4][4];
    switch (effect->state) {
    case 0:
        VfxSlot_BindResource(&effect->slot, 0x7D);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D51E8);
        effect->slot.visible = 0;
        effect->flags[0] = 0;
        effect->scale = lbl_806D51C4;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) { DrawEffect_Free(effect); return; }
    if (effect->flags[0]) {
        if (effect->timers[0] == 0) {
            DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_DriftPuffParticleTick);
            if (piece) piece->driver = effect->driver;
            effect->timers[0] = Rand_RangeInt(10, 30);
        }
        if ((int)effect->slot.animDone == 2) {
            if (DriftFlag(kartState) == 0 && (kartState->flags & 0x4000000000000000ULL) == 0) effect->flags[0] = 0;
        }
    } else {
        if (DriftFlag(kartState) != 0 || (kartState->flags & 0x4000000000000000ULL) != 0) effect->flags[0] = 1;
    }
    if (effect->flags[0]) {
        if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
        else effect->slot.visible = 1;
    } else effect->slot.visible = 0;
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(effect->driver));
    Matrix4_Identity(transform);
    Matrix4_PreMultiplyTranslation(lbl_806D51C0, lbl_806D5218, lbl_806D51C0, transform, transform);
    Matrix4_Multiply(base, transform, base);
    Mtx44_Inverse_GaussJordan(transform, base);
    {
        Vec camera;
        Mtx44_TransformVec3_ByValue(&camera, transform, lbl_805DF3D0.eye);
    Matrix4_Identity(transform);
    Mtx44_Scale_Uniform(lbl_806D5304, transform, transform);
    Matrix4_PreMultiplyTranslation(lbl_806D51C0, lbl_806D51C0, lbl_806D5308, transform, transform);
    Matrix4_PreMultiplyRotY(BuildOrientationFromYaw((float)atan2(camera.x, camera.z)), transform, transform);
    Matrix4_Multiply(base, transform, base);
    }
    DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
    Timers(effect);
}

/* Ring spinning around the kart while it turns on the spot (resource
 * 0x7C), with its looping sound 0x61. */

typedef struct HornMotion { unsigned char pad00[0x28]; float yawStep; } HornMotion;
typedef struct HornKart { unsigned char pad00[0x304]; HornMotion *motion; } HornKart;
extern const float lbl_806D51C0, lbl_806D51C4, lbl_806D51C8, lbl_806D51D4, lbl_806D530C;
extern float FAbs_FloatAsDouble(float x);
extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int a);
extern void SoundMgr_PlaySE_WithChannel(int sound, Vec position, int channel);
void SoundMgr_StopSE_OrSpecial(int id, int handle);

void KartFx_HornBlastTick(DrawEffect *effect) {
    float base[4][4], rotation[4][4];
    switch (effect->state) {
    case 0:
        VfxSlot_BindResource(&effect->slot, 0x7C);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        effect->slot.visible = 1;
        effect->slot.alpha = lbl_806D51C0;
        effect->scale = 1.0f;
        effect->param[1] = lbl_806D51C0;
        effect->timers[0] = 0;
        effect->flags[0] = -1;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        if (effect->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x61, effect->flags[0]);
            effect->flags[0] = -1;
        }
        DrawEffect_Free(effect);
        return;
    }
    effect->param[0] = ((HornKart *)effect->driver)->motion->yawStep;
    if (lbl_806D530C < FAbs_FloatAsDouble(effect->param[0])) {
        effect->slot.alpha += lbl_806D51D4;
        if (1.0f < effect->slot.alpha) effect->slot.alpha = 1.0f;
        effect->param[1] = effect->param[0];
        if (effect->flags[0] < 0) {
            effect->flags[0] = SoundMgr_CountActiveSEInstances(0x61);
            if (effect->flags[0] >= 0) SoundMgr_PlaySE_Positional(0x61, effect->pos, effect->flags[0]);
        }
        effect->timers[0] = 10;
    } else {
        if (effect->timers[0] == 0) {
            effect->slot.alpha -= lbl_806D51C8;
            if (effect->slot.alpha < 0.0f) {
                effect->slot.alpha = 0.0f;
                if (effect->flags[0] >= 0) {
                    SoundMgr_StopSE_OrSpecial(0x61, effect->flags[0]);
                    effect->flags[0] = -1;
                }
            }
        }
        effect->rot.y = BuildOrientationFromYaw(effect->rot.y + effect->param[1]);
    }
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(effect->driver));
    Matrix4_Identity(rotation);
    Matrix4_PreMultiplyRotY(effect->rot.y, rotation, rotation);
    Matrix4_Multiply(base, rotation, base);
    DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
    if (effect->flags[0] >= 0) SoundMgr_PlaySE_WithChannel(0x61, effect->pos, effect->flags[0]);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* KartFx_DispatchGroupA: the kart effect controller (KartFxState) spawns
 * the effects for the kart's item effect bus flags. The flags and latches are independent: callbacks
 * can mutate kart state, so later dispatches deliberately reload their flags.
 */

typedef struct DispatchFlames { unsigned char side[2]; } DispatchFlames;
extern const DispatchFlames lbl_806DCF30;
extern const float lbl_806D51C0, lbl_806D51BC;
extern void KartFx_HornBlastTick(DrawEffect *effect);
extern void KartFx_DriftPuffTick(DrawEffect *effect);
extern void KartFx_FlashOrbitTick(DrawEffect *effect);
extern void KartFx_JumpLandPuffTick(DrawEffect *effect);
extern void KartFx_Slot57_BoostFlameTick(DrawEffect *effect);
extern void KartFx_Slot5C_TripleStreakTick(DrawEffect *effect);
extern void KartFx_Slot50_RingExplodeTick(DrawEffect *effect);
extern void KartFx_Slot68_JumpDustSpawner(DrawEffect *effect);
extern void KartFx_DustStreamerSpawnerTick(DrawEffect *effect);
extern void KartFx_Slot60_DriftSparkTick(DrawEffect *effect);
extern void KartFx_Slot4C_AuxAccelBurstTick(DrawEffect *effect);
extern void DrawEffect_Cb_KartWheel_DualSpawn(DrawEffect *effect);
extern void DrawEffect_Cb_DualBurstSpawner_2x4(DrawEffect *effect);
extern void DrawEffect_Cb_WheelSpark_Bind4D(DrawEffect *effect);
extern void DrawEffect_Cb_KartFire_WithSE99(DrawEffect *effect);
extern void DrawEffect_Cb_KartItemStatus_Bind0C(DrawEffect *effect);
extern void DrawEffect_Cb_MatrixSourced_Bind63(DrawEffect *effect);
extern void DrawEffect_Cb_KartTrail_Bind3E(DrawEffect *effect);
extern void DrawEffect_Cb_BurstSpawner_30Frame(DrawEffect *effect);

static inline unsigned char Flag(ItemEffectBus *motion, unsigned long long mask) {
    unsigned char result;
    if ((motion->mask & mask) == 0) result = 0;
    else result = 1;
    return result;
}

void KartFx_DispatchGroupA(void *owner, KartFxState *payload, ItemEffectBus *motion, int enabled) {
    if (enabled) {
        /* Keep the double result named: this also preserves compare direction. */
        double magnitude = FAbs_FloatAsDouble(motion->timer28);
        if (magnitude != lbl_806D51C0 && !payload->horn) {
            payload->horn = DrawEffect_SpawnDirect(KartFx_HornBlastTick);
            if (payload->horn) payload->horn->driver = payload->kart;
        }
    }
    if (enabled && (Flag(motion, 0x20000ULL) ||
                    (motion->mask & 0x4000000000000000ULL) != 0) && !payload->drift) {
        payload->drift = DrawEffect_SpawnDirect(KartFx_DriftPuffTick);
        if (payload->drift) payload->drift->driver = payload->kart;
    }
    if (enabled && (motion->mask & 0x80000ULL) != 0 && payload->flashDelay == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_FlashOrbitTick);
        if (effect) {
            effect->driver = payload->kart;
            effect->variant = payload->flashIndex;
            payload->flashIndex = (payload->flashIndex + 1) % 4;
        }
        payload->flashDelay = 10;
    }
    if (payload->flashDelay) --payload->flashDelay;
    if ((motion->mask & 0x80000ULL) != 0) payload->landDelay = 30;
    else if (payload->landDelay && enabled && payload->kart->visible_238) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_JumpLandPuffTick);
        if (effect) effect->driver = payload->kart;
    }
    if (payload->landDelay) --payload->landDelay;
    if (enabled) {
        DispatchFlames flames = lbl_806DCF30;
        if ((motion->mask & 0x20ULL) != 0) {
            switch (motion->actionMode) {
            case 0: flames.side[0] = 1; flames.side[1] = 1; break;
            case 1: flames.side[0] = 1; break;
            case 2: flames.side[1] = 1; break;
            }
        }
        { int i; for (i = 0; i < 2; ++i) {
            if (payload->boostPrevious[i] == 0 && flames.side[i] != 0) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot57_BoostFlameTick);
                if (effect) {
                    effect->driver = payload->kart;
                    effect->variant = i;
                }
            }
        } }
        payload->boostPrevious[0] = flames.side[0];
        payload->boostPrevious[1] = flames.side[1];
    }
    if (enabled && (motion->mask & 0x0200000000000000ULL) != 0 && !payload->streak) {
        payload->streak = DrawEffect_SpawnDirect(KartFx_Slot5C_TripleStreakTick);
        if (payload->streak) payload->streak->driver = payload->kart;
    }
    if (enabled && (motion->mask & 0x2000ULL) != 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot50_RingExplodeTick);
        if (effect) effect->driver = payload->kart;
    }
    if ((motion->mask & 0x2000ULL) != 0 && payload->kart->visible_238) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot68_JumpDustSpawner);
        if (effect) effect->driver = payload->kart;
    }
    if ((motion->mask & 0x200ULL) != 0 && payload->kart->visible_238) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_DustStreamerSpawnerTick);
        if (effect) effect->driver = payload->kart;
    }
    if ((Flag(motion, 0x800ULL) || (motion->mask & 0x200000000ULL) != 0 ||
         (motion->mask & 0x4000000000ULL) != 0) && payload->kart->visible_238 && !payload->spark) {
        payload->spark = DrawEffect_SpawnDirect(KartFx_Slot60_DriftSparkTick);
        if (payload->spark) {
            payload->spark->driver = payload->kart;
            KartFx_Slot60_DriftSparkTick(payload->spark);
        }
    }
    if (enabled && payload->auxAccel && payload->auxDelay == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot4C_AuxAccelBurstTick);
        if (effect) effect->driver = payload->kart;
        payload->auxDelay = 15;
    }
    if (payload->auxDelay) --payload->auxDelay;
    if (enabled && (Flag(motion, 8ULL) || (motion->mask & 0x10ULL) != 0) && !payload->wheel) {
        payload->wheel = DrawEffect_SpawnDirect(DrawEffect_Cb_KartWheel_DualSpawn);
        if (payload->wheel) payload->wheel->driver = payload->kart;
    }
    if (enabled) {
        signed char edge = 0;
        if (Flag(motion, 8ULL) || (motion->mask & 0x10ULL) != 0) edge = 1;
        if (payload->wheelPrevious == 0 && edge) {
            DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_DualBurstSpawner_2x4);
            if (effect) effect->driver = payload->kart;
        }
        payload->wheelPrevious = edge;
    }
    if (enabled && (motion->mask & 0x40000ULL) != 0 &&
        lbl_806D51BC <= payload->speed && payload->wheelDelay == 0) {
        { int i; for (i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_WheelSpark_Bind4D);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->driver = payload->kart;
            }
            payload->wheelDelay = 3;
        } }
    }
    if (payload->wheelDelay) --payload->wheelDelay;
    if ((motion->mask & 0x1000000000000000ULL) != 0 && !payload->fire) {
        payload->fire = DrawEffect_SpawnDirect(DrawEffect_Cb_KartFire_WithSE99);
        if (payload->fire) payload->fire->driver = payload->kart;
    }
    if ((motion->mask & 0x400000ULL) != 0 && !payload->status) {
        payload->status = DrawEffect_SpawnDirect(DrawEffect_Cb_KartItemStatus_Bind0C);
        if (payload->status) payload->status->driver = payload->kart;
    }
    if (enabled && (motion->mask & 0x40000000ULL) != 0 && !payload->matrix) {
        payload->matrix = DrawEffect_SpawnDirect(DrawEffect_Cb_MatrixSourced_Bind63);
        if (payload->matrix) payload->matrix->driver = payload->kart;
    }
    if ((motion->mask & 0x2000000ULL) != 0 && !payload->trail) {
        payload->trail = DrawEffect_SpawnDirect(DrawEffect_Cb_KartTrail_Bind3E);
        if (payload->trail) payload->trail->driver = payload->kart;
    }
    if ((Flag(motion, 0x800ULL) || (motion->mask & 0x200000000ULL) != 0 ||
         (motion->mask & 0x2000000000ULL) != 0) && payload->kart->visible_238 == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_BurstSpawner_30Frame);
        if (effect) {
            effect->driver = payload->kart;
            if (Flag(motion, 0x800ULL)) effect->variant = 0;
            else if ((motion->mask & 0x200000000ULL) != 0) effect->variant = 1;
            else effect->variant = 2;
        }
    }
}

/* A spark of the drift (resource 0x8C) flying across the screen: its
 * position is kept in screen space and put back in front of the camera. */

extern const Vec KartFx_DriftSparkParticleTick_rodata_8032A430[10];  /* colours; seven are used */
extern const float lbl_806D51C0, lbl_806D51C4, lbl_806D51D4;
extern const float lbl_806D5208, lbl_806D521C, lbl_806D5220, lbl_806D5224;
extern const float lbl_806D5228, lbl_806D5230, lbl_806D5244, lbl_806D5280;
extern const float lbl_806D5310, lbl_806D5314, lbl_806D5318, lbl_806D531C, lbl_806D5320;
int Rand_RangeIntMax(int max);

void KartFx_DriftSparkParticleTick(DrawEffect *effect) {
    float matrix[4][4];
    Vec screen, cameraOffset, kartOffset;
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x8c, 0);
        effect->slot.active = 1;
        GetSpawnPosition(&cameraOffset, lbl_806D51C0, lbl_806D51C0, lbl_806D5310);
        Mtx44_TransformVec3_ByValue(&cameraOffset, (float (*)[4])&lbl_805DF3D0, cameraOffset);
        Vec3_Subtract_DestFirst(&cameraOffset, &cameraOffset, &lbl_805DF3D0.eye);
        GetSpawnPosition(&kartOffset, lbl_806D51C0, lbl_806D52A8, lbl_806D51C0);
        Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(effect->driver));
        Mtx44_TransformVec3_ByValue(&kartOffset, matrix, kartOffset);
        Vec3_Add_DestFirst(&effect->pos, &kartOffset, &cameraOffset);
        Mtx44_TransformVec3_ByValue(&screen, lbl_805DF3D0.view, effect->pos);
        Vec3_Scale(lbl_806D51C4 / screen.z, &screen, &screen);
        effect->pos.x = lbl_806D5314 * screen.x;
        effect->pos.y = lbl_806D5314 * screen.y;
        effect->pos.z = lbl_806D51C0;
        effect->rot.z = lbl_806D521C * Rand_RangeFloat(lbl_806D5220, lbl_806D5224);
        GetSpawnPosition(&effect->vel, 0.0f, -0.1f, 0.0f);
        Vec2_RotateZ(&effect->vel, &effect->vel, effect->rot.z);
        effect->vel.y *= lbl_806D5230;
        effect->slot.alpha = lbl_806D51C0;
        effect->param[0] = Rand_RangeFloat(lbl_806D5280, lbl_806D5208);
        VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
        effect->scale = lbl_806D51C4;
        if (Rand_RangeIntMax(15) < 12) {
            VfxSlot_SetScaleVec3(&effect->slot,
                (lbl_806D5244 * effect->scale) * Rand_RangeFloat(lbl_806D5208, lbl_806D5228),
                effect->scale, effect->scale);
        } else {
            VfxSlot_SetScaleVec3(&effect->slot,
                effect->scale * Rand_RangeFloat(lbl_806D5208, lbl_806D5228),
                effect->scale, effect->scale);
        }
        Vec3_Copy(&effect->slot.color, &KartFx_DriftSparkParticleTick_rodata_8032A430[Rand_RangeIntMax(31) % 7]);
        ++effect->state;
    case 1:
        effect->slot.alpha += lbl_806D51D4 * effect->param[0];
        if (effect->param[0] < effect->slot.alpha) {
            effect->slot.alpha = effect->param[0];
            ++effect->state;
        }
        break;
    case 2:
        effect->slot.alpha -= lbl_806D51D4 * effect->param[0];
        if (effect->slot.alpha < lbl_806D51C0) {
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    if (effect->pos.x < -1.1f || 1.1f < effect->pos.x ||
        effect->pos.y < -1.1f || 1.1f < effect->pos.y) {
        DrawEffect_Free(effect);
        return;
    }
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    screen.x = lbl_806D52A0 * effect->pos.x;
    screen.y = lbl_806D52A4 * effect->pos.y;
    screen.z = lbl_806D52A8;
    Mtx44_TransformVec3_ByValue(&screen, (float (*)[4])&lbl_805DF3D0, screen);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, screen);
    if (((KartFxKart *)effect->driver)->enabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* The boost charge icon over the kart (resource 0x0E), placed and sized
 * per character. */

extern const ChargePlacement KartFx_BoostChargeIconTick_rodata_8032A4A8[11];
extern const float lbl_806D51C0, lbl_806D51C4;
extern void VfxSlot_SetAnimFrame(void *slot, float frame);
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float sx, float sy, float sz);

void KartFx_BoostChargeIconTick(DrawEffect *effect) {
    float base[4][4], local[4][4];
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x0E, 0);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        VfxSlot_SetAnimFrame(&effect->slot, lbl_806D51C0);
        VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D51C4);
        effect->scale = lbl_806D51C4;
        switch ((unsigned int)effect->driver->chara) {
        case 0: effect->flags[0] = 0; break;
        case 1: effect->flags[0] = 1; break;
        case 2: effect->flags[0] = 2; break;
        case 3: effect->flags[0] = 3; break;
        case 4: effect->flags[0] = 4; break;
        case 5: effect->flags[0] = 5; break;
        case 6: effect->flags[0] = 6; break;
        case 7: effect->flags[0] = 7; break;
        case 8: effect->flags[0] = 8; break;
        case 9: effect->flags[0] = 9; break;
        case 10: effect->flags[0] = 10; break;
        }
        Vec3_Copy(&effect->offset, &KartFx_BoostChargeIconTick_rodata_8032A4A8[effect->flags[0]].offset);
        Vec3_Copy(&effect->origin, &KartFx_BoostChargeIconTick_rodata_8032A4A8[effect->flags[0]].scale);
        ++effect->state;
        break;
    case 1: break;
    }
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    if ((int)effect->slot.animDone == 1) {
        DrawEffect_Free(effect);
        return;
    }
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(effect->driver));
    Matrix4_Identity(local);
    Matrix4_PreMultiplyTranslation(effect->offset.x, effect->offset.y, effect->offset.z, local, local);
    Matrix4_Multiply(base, local, base);
    Matrix4_Identity(local);
    Mtx44_Scale_PerAxis(local, local, effect->origin.x, effect->origin.y, effect->origin.z);
    Matrix4_Multiply(base, local, base);
    DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
}

/* The burnout / rocket start charge mark over the kart: the mark itself
 * (resource 0x2F, variant 0) or its release flash (0x32, variant 1), with
 * up to four children (0x2D, 0x2E, 0x33 and the arrow 0x30) and the charge
 * sound 0xA3. children[0] is the kart effect controller that spawned it. */

typedef struct BurnOwner { unsigned char pad00[0xE4]; Vec velocity; unsigned char padF0[0x18]; float speed; } BurnOwner;
typedef struct BurnChildCursor { unsigned char preceding[0x10]; DrawEffect *child; } BurnChildCursor;
extern float KartFx_BurnoutChargeTick_rodata_8032A30C[15];
extern int g_gameMode, g_kartVariant, g_cupId;
double sin(double);
extern unsigned char *PcbSlot_GetByIndex(int pcbIdx);
extern float Mtx44_GetPitchOfPosZ_Padded(const void *);
extern float Mtx44_GetPitchOfNegX(const void *);
extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float angle, float dst[4][4], float src[4][4]);
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);

static inline int BurnCharacter(KartDriver *kart) {
    int c;
    if (!kart) return -1;
    if (kart->slot < 0 || kart->slot > 3) return -1;
    if (g_gameMode == 2) {
        if ((((unsigned int)PcbSlot_GetByIndex(kart->slot)[6] >> 1)&3U)<2U) return -1;
    } else {
        if (g_kartVariant < 2) return -1;
        if (g_cupId >= 9) return -1;
    }
    c=kart->chara;
    if (c<0 || c>=15) return -1;
    return c;
}

void KartFx_BurnoutChargeTick(DrawEffect *e) {
    float root[4][4], matrix[4][4];
    Vec rotated, offset, world;
    BurnOwner *owner=(BurnOwner *)e->children[0];
    int charging=0;
    Vec *camera;
    BurnChildCursor *cursor;
    int i;
    int released;
    float distance;
    int character;
    float factor;
    float scale;
    KartState *motion=((KartFxKart *)e->driver)->state;
    if (e->variant==0 && (motion->flags & 0x40ULL)!=0) charging=1;
    if (e->variant==0 && (motion->flags & 0x400ULL)!=0) charging=0;
    if (e->variant!=0 && (motion->flags & 0x400ULL)!=0) charging=1;
    released=0;
    if ((motion->flags & 0x8000000000000000ULL)!=0) released=1;
    switch(e->state) {
    case 0:
        if (e->variant==0) VfxSlot_BindResourceEx(&e->slot,0x2F,0);
        else VfxSlot_BindResourceEx(&e->slot,0x32,0);
        e->slot.visible=0;
        if (e->variant==0) {
            e->children[1]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->children[1]) { VfxSlot_BindResourceEx(&e->children[1]->slot,0x2D,0); e->children[1]->slot.visible=0; }
        }
        if (e->variant==0) {
            e->children[2]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->children[2]) { VfxSlot_BindResourceEx(&e->children[2]->slot,0x2E,0); e->children[2]->slot.visible=0; }
        }
        if (e->variant!=0) {
            e->children[3]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->children[3]) { VfxSlot_BindResourceEx(&e->children[3]->slot,0x33,0); e->children[3]->slot.visible=0; }
        }
        if (e->variant==0) {
            e->children[4]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->children[4]) { VfxSlot_BindResource(&e->children[4]->slot,0x30); e->children[4]->slot.visible=0; VfxSlot_SetMatrixSourceEnabled(&e->children[4]->slot,1); }
        }
        e->param[0]=1.0f; e->flags[0]=0; e->flags[1]=-1; e->state=2; e->step=0;
        break;
    case 1:
        switch(e->step) {
        case 0:
            e->slot.visible=1; e->slot.alpha=1.0f; e->rot.z=0.0f;
            if(e->children[1]) { e->children[1]->slot.visible=1; e->children[1]->slot.alpha=1.0f; }
            if(e->children[2]) e->children[2]->slot.visible=0;
            if(e->children[3]) { e->children[3]->slot.visible=1; e->children[3]->slot.alpha=1.0f; }
            if(e->children[4]) e->children[4]->slot.visible=0;
            e->param[0]=1.0f; e->param[1]=0.0f; ++e->step;
            break;
        case 1: break;
        }
        if(e->variant==0) {
            float f=3.0f*e->param[1]-1.0f;
            if(f<0.0f) f=0.0f;
            if(1.0f<f) f=1.0f;
            e->rot.z=BuildOrientationFromYaw(6.283184f * -f);
        }
        if(e->children[1]) e->children[1]->rot.z=BuildOrientationFromYaw(6.283184f*e->param[1]+-0.785398f);
        if(e->children[3]) e->children[3]->rot.z=BuildOrientationFromYaw(6.283184f*e->param[1]+-0.785398f);
        e->param[1]+=0.033333335f;
        if(1.0f<e->param[1]) { e->state=2; e->step=0; }
        else if(e->flags[0] && released) { e->state=3; e->step=0; }
        break;
    case 2:
        switch(e->step) {
        case 0:
            e->slot.visible=1;
            if(charging) e->slot.alpha=1.0f; else e->slot.alpha=0.0f;
            e->rot.z=0.0f;
            if(e->children[1]) {
                e->children[1]->slot.visible=1;
                if(charging) e->children[1]->slot.alpha=1.0f; else e->children[1]->slot.alpha=0.0f;
                e->children[1]->rot.z=-0.785398f;
            }
            if(e->children[2]) e->children[2]->slot.visible=0;
            if(e->children[3]) {
                e->children[3]->slot.visible=1;
                if(charging) e->children[3]->slot.alpha=1.0f; else e->children[3]->slot.alpha=0.0f;
                e->children[3]->rot.z=-0.785398f;
            }
            if(e->children[4]) { e->children[4]->slot.visible=1; e->children[4]->slot.alpha=0.0f; }
            e->param[0]=1.0f; e->param[1]=0.0f; ++e->step;
            break;
        case 1: break;
        }
        if(charging) {
            if(!e->flags[0]) { e->slot.alpha=1.0f; e->flags[0]=1; e->state=1; e->step=0; break; }
        } else {
            if(e->variant==0 && e->flags[1]>=0) e->flags[1]=-1;
            e->slot.alpha-=0.05f;
            if(e->slot.alpha<0.0f) e->slot.alpha=0.0f;
            e->flags[0]=0;
        }
        e->param[1]=BuildOrientationFromYaw(0.087266445f+e->param[1]);
        if(e->variant==0) e->param[0]=0.02f*(float)sin(e->param[1])+1.0f;
        if(e->variant==0) {
            if(0.5f<=owner->speed) {
                float f;
                Vec2_RotateY(&rotated,&owner->velocity,-Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(e->driver)));
                f=rotated.x/10.0f;
                if(f<-1.0f) f=-1.0f;
                if(1.0f<f) f=1.0f;
                e->rot.z=1.570796f*f;
                if(e->children[4]) {
                    float yaw;
                    if(0.0f<f) yaw=1.570796f; else yaw=-1.570796f;
                    if(yaw!=e->children[4]->rot.y) e->children[4]->slot.alpha=0.0f;
                    e->children[4]->rot.y=yaw;
                }
            } else e->rot.z*=0.95f;
        }
        if(e->children[1]) { e->children[1]->slot.alpha-=0.1f; if(e->children[1]->slot.alpha<0.0f) e->children[1]->slot.alpha=0.0f; }
        if(e->children[3]) { e->children[3]->slot.alpha-=0.1f; if(e->children[3]->slot.alpha<0.0f) e->children[3]->slot.alpha=0.0f; }
        if(e->children[4]) {
            if(charging && 0.5f<=owner->speed) {
                e->children[4]->slot.alpha+=0.1f;
                if(1.0f<e->children[4]->slot.alpha) e->children[4]->slot.alpha=1.0f;
            } else {
                e->children[4]->slot.alpha-=0.05f;
                if(e->children[4]->slot.alpha<0.0f) e->children[4]->slot.alpha=0.0f;
            }
        }
        if(e->flags[0] && released) { e->state=3; e->step=0; }
        break;
    case 3:
        switch(e->step) {
        case 0:
            if(e->variant==0) e->slot.visible=0;
            else { e->slot.visible=1; e->slot.alpha=1.0f; e->rot.z=0.0f; }
            if(e->children[1]) e->children[1]->slot.visible=0;
            if(e->children[2]) { e->children[2]->slot.visible=1; e->children[2]->slot.alpha=1.0f; }
            if(e->children[3]) { e->children[3]->slot.visible=1; e->children[3]->slot.alpha=1.0f; e->children[3]->rot.z=0.0f; }
            if(e->children[4]) e->children[4]->slot.visible=0;
            e->param[0]=1.0f; e->param[1]=0.0f;
            if(e->variant!=0) SoundMgr_PlaySE_Positional(0xA4,e->pos,0);
            ++e->step;
            break;
        case 1: break;
        }
        if(e->variant==0) e->param[0]=0.2f*FAbs_FloatAsDouble((float)sin(4.712388f*e->param[1]))+1.0f;
        if(e->children[3]) e->children[3]->rot.z=BuildOrientationFromYaw(6.283184f*e->param[1]+-0.785398f);
        e->param[1]+=0.125f;
        if(1.0f<e->param[1]) { e->state=1; e->step=0; }
        else if(e->flags[0] && released) { e->state=3; e->step=0; }
        break;
    }
    if(e->finished) {
        DrawEffect_Free(e->children[1]); DrawEffect_Free(e->children[2]); DrawEffect_Free(e->children[3]); DrawEffect_Free(e->children[4]);
        e->children[1]=0; e->children[2]=0; e->children[3]=0; e->children[4]=0;
        if(e->flags[1]>=0) e->flags[1]=-1;
        DrawEffect_Free(e); return;
    }
    Mtx_TransposeToMtx44(root,KartDriver_GetKartRootMtx(e->driver));
    GetSpawnPosition(&offset,0.0f,7.0f,0.0f);
    Vec3_Scale(KartCharacterParam_GetFxSizeFactor(e->driver), &offset, &offset);
    Mtx44_TransformVec3_ByValue(&world,root,offset);
    camera=&lbl_805DF3D0.eye;
    Vec3_Subtract_DestFirst(&offset,&world,camera);
    distance=Vec3_Magnitude_Wrapper(&offset);
    distance=1.0f/distance;
    distance=-8.0f*distance;
    distance=e->scale*distance;
    Vec3_Scale(distance, &offset, &offset);
    Vec3_Add_DestFirst(&e->pos,&world,&offset);
    character=BurnCharacter(e->driver);
    factor=character<0 ? 1.0f : KartFx_BurnoutChargeTick_rodata_8032A30C[character];
    scale=1.3f*KartCharacterParam_GetFxSizeFactor(e->driver);
    scale=e->param[0]*scale;
    scale=scale*factor;
    e->scale=scale;
    if(e->variant!=0) {
        float f=Vec3_Magnitude_Wrapper(&owner->velocity)/100.0f;
        if(0.033333335f<f) f=0.033333335f;
        if(f<0.001f) f=0.001f;
        VfxSlot_SetUVScroll(&e->slot,f,0.0f);
    }
    VfxSlot_SetPositionFromVec_ByValue(&e->slot,e->pos);
    VfxSlot_SetRotationZ(e->rot.z, &e->slot);
    VfxSlot_SetScaleUniform(e->scale, &e->slot);
    if(FinalLapCoinJump_CheckActiveForObject(e->driver)) e->slot.active|=2;
    else e->slot.active&=~2;
    cursor=(BurnChildCursor *)((unsigned char *)e+0xD0);
    for(i=1;i<5;++i,cursor=(BurnChildCursor *)((unsigned char *)cursor+4)) {
        if(cursor->child) {
            if(FinalLapCoinJump_CheckActiveForObject(e->driver)) cursor->child->slot.active|=2;
            else cursor->child->slot.active&=~2;
            Vec3_Copy(&cursor->child->pos,&e->pos);
            cursor->child->scale=e->scale;
            if(i==4) cursor->child->scale*=0.9f;
            if(i!=4) {
                VfxSlot_SetPositionFromVec_ByValue(&cursor->child->slot,cursor->child->pos);
                VfxSlot_SetRotationZ(cursor->child->rot.z, &cursor->child->slot);
                VfxSlot_SetScaleUniform(cursor->child->scale, &cursor->child->slot);
            } else {
                float pitch=Mtx44_GetPitchOfPosZ_Padded(KartDriver_GetKartRootMtx(e->driver));
                float yaw=Vec3_HorizontalYawTo(camera,&cursor->child->pos);
                float roll=Mtx44_GetPitchOfNegX(KartDriver_GetKartRootMtx(e->driver));
                Matrix4_Identity(matrix);
                Mtx44_Scale_Uniform(e->children[4]->scale, matrix, matrix);
                Matrix4_PreMultiplyRotY(cursor->child->rot.y, matrix, matrix);
                Matrix4_PreMultiplyRotX(pitch, matrix, matrix);
                Matrix4_PreMultiplyRotZ(roll, matrix, matrix);
                Matrix4_PreMultiplyRotY(yaw, matrix, matrix);
                Mtx44_Translate(matrix,matrix,e->children[4]->pos);
                DbgScene_CopyMatrix3x4Transpose(e->children[4]->slot.mtx,matrix);
            }
        }
    }
    if(e->variant==0) {
        if(e->flags[1]<0) {
            if(e->flags[0]) {
                e->flags[1]=SoundMgr_CountActiveSEInstances(0xA3);
                if(e->flags[1]>=0) SoundMgr_PlaySE_Positional(0xA3,e->pos,e->flags[1]);
            }
        } else SoundMgr_PlaySE_WithChannel(0xA3,e->pos,e->flags[1]);
    }
    if(e->timers[0]) --e->timers[0];
    if(e->timers[1]) --e->timers[1];
    if(e->timers[2]) --e->timers[2];
    if(e->timers[3]) --e->timers[3];
}

