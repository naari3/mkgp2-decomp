#include "game/DrawEffectAccess.h"
#include "game/types/CameraView.h"
#include "game/types/SmokeVec.h"
#include "game/types/RingVec.h"
#include "game/types/ChildOffsets.h"
#include "game/types/DustCurve.h"

/* 8-aligned in the original: probably the first object of a TU */
const SmokeVec Effect_SmokeRing3_Update_rodata_8032A730 __attribute__((aligned(8))) = { { 0.0f, 2.0943947f, 4.1887894f } };

const SmokeVec Effect_SmokeRing3_Update_rodata_8032A73C = { { -0.34906578f, 0.0f, 0.34906578f } };

const Vec Effect_KartWaveGlow_Update_rodata_8032A748 = { 0.0f, 10.0f, -10.0f };

const RingVec Effect_CompoundRing_PlaceChildren_rodata_8032A754 = { { 0.8f, 0.6f, 0.4f } };

const RingVec Effect_CompoundRing_PlaceChildren_rodata_8032A760 = { { 0.0f, 0.5235987f, 0.87266445f } };

const ChildOffsets DrawEffect_KartWheel_TripleChildUpdate_rodata_8032A76C = { { -1.0f, -1.0f, -1.0f } };

extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

extern CameraView lbl_805DF3D0;

extern int Rand_RangeIntMax(int max);

extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);

extern void Vec3_ScaleXZ(Vec *out, Vec *in, float s);

extern double sin(double x);

extern void DrawEffect_KartWheel_TripleChildSpawn(DrawEffect *self);

extern void DrawEffect_KartWheel_TripleChildUpdate(DrawEffect *child, Vec *pos, float scale, float alpha);

int Rand_RangeIntMax(int max);

static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }

extern void DrawEffect_NoopUpdate(DrawEffect *self);

extern void VfxSlot_SetAnimSpeed(void *slot, float speed);

extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);

extern float FAbs_FloatAsDouble(float x);

extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int a);

double sin(double);

extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);

extern void Matrix4_PreMultiplyRotZ(float angle, float dst[4][4], float src[4][4]);

extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);

#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec, float *, int);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec a0, float *a1, int a2) { return ItemObject_GetGroundTypeAt(&a0, a1, a2); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif

#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec a0, float a1, float a2, float a3) { return Item_ProbeForwardGroundPitch(&a0, a1, a2, a3); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif

#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec, float, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec a0, float a1, float a2, float a3) { return Item_ProbeLateralGroundPitch(&a0, a1, a2, a3); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);

extern void Matrix4_Identity(float m[4][4]);

extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

/* rear-wheel joint table {2, 3} */
extern const int lbl_806D51AC;

extern void VfxSlot_BindResource(void *slot, int res);

extern void VfxSlot_SetMatrixSourceEnabled(void *slot, int on);

#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#endif

#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#endif

#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#endif

extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);

extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);

extern void DrawEffect_Free(void *self);

DrawEffect *DrawEffect_SpawnDirect(void *callback);

void Vec3_Copy(Vec *, const Vec *);

int Rand_RangeIntMax(int);

float BuildOrientationFromYaw(float);

/* EffectVfx88_DustHelix_Tick (0x800C27D4): tumbling dust chunk (resource
 * 0x88) thrown out in a random direction; its horizontal speed decays,
 * it falls with a tumble-dependent rate and follows the kart's motion.
 * It fades after 10 frames, or 120 when spawned without a kart. */

extern const float lbl_806D53E8; /* 0.8 */

extern const float lbl_806D53EC; /* deg->rad */

extern const float lbl_806D53F0; /* -180.0 */

extern const float lbl_806D53F4; /* 180.0 */

extern const float lbl_806D53F8; /* -10.0 */

extern const float lbl_806D53FC; /* 10.0 */

extern const float lbl_806D5400; /* 0.0 */

extern const float lbl_806D5404; /* 4.0 */

extern const float lbl_806D5408; /* 1.2 */

extern const float lbl_806D540C; /* 0.5 */

extern const float lbl_806D5410; /* 1.5 */

extern const float lbl_806D5414; /* 0.05 */

extern const float lbl_806D5418; /* -0.05 */

extern const float lbl_806D541C; /* -0.2 */

extern double cos(double x);

void EffectVfx88_DustHelix_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x88);
        self->scale = lbl_806D53E8;
        if (self->driver == 0) {
            self->timers[0] = 120;
        } else {
            self->timers[0] = 10;
        }
        self->rot.x = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4);
        self->rot.y = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4);
        self->param[0] = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F8, lbl_806D53FC);
        self->param[1] = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F8, lbl_806D53FC);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, lbl_806D5404 * Rand_RangeFloat(lbl_806D53E8, lbl_806D5408));
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4));
        if (self->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->offset, KartDriver_GetKartRootMtx(self->driver));
        }
        self->param[2] = Rand_RangeFloat(lbl_806D540C, lbl_806D5410);
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            self->slot.alpha -= lbl_806D5414;
            if (self->slot.alpha <= lbl_806D5400) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    self->rot.x = BuildOrientationFromYaw(self->rot.x + self->param[0]);
    self->rot.y = BuildOrientationFromYaw(self->rot.y + self->param[1]);
    self->vel.y = self->param[2] * (lbl_806D541C * FAbs_FloatAsDouble((float)cos(self->rot.x)) + lbl_806D5418);
    Vec3_ScaleXZ(&self->vel, &self->vel, lbl_806D53E8);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->driver != 0) {
        Vec kartPos;
        Vec delta;
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&delta, &kartPos, &self->offset);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &delta);
        Vec3_Copy(&self->offset, &kartPos);
    }
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    if (self->timers[0] != 0) {
        self->timers[0]--;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_KartWheel_TripleChildUpdate (0x800C2AAC): drives one wheel
 * effect and its three sub-children. The parent trails `pos` on a 0.1
 * leash, and each child sits on the parent-to-camera line, scaled per
 * resource type (self->variant = 0x5B..0x5D). Children 1 and 2 also cycle a
 * flicker phase. */

extern const ChildOffsets DrawEffect_KartWheel_TripleChildUpdate_rodata_8032A76C;

/* The wheel effect's view of itself from 0xCC on: three sub-effects. */
typedef struct WheelTrio {
    unsigned char pad00[0x10];
    DrawEffect *child[3];  /* 0xDC */
} WheelTrio;

#define CH (d->child[i])

/* Keep the offset and child-size products separate: each rounds to float. */
static inline float ChildLineScale(float inverseLength, float offset,
                                   float childScale, float factor)
{
    offset *= inverseLength;
    offset = childScale * offset;
    return factor * offset;
}

void DrawEffect_KartWheel_TripleChildUpdate(DrawEffect *self, Vec *pos, float scale, float alpha)
{
    Vec diff;
    Vec dir;
    ChildOffsets offs;
    Vec cpos;
    WheelTrio *d;
    float len;
    float s1;
    float s2;
    float s3;
    float k;
    float t;
    float sn;
    float inv;
    float m;
    int i;

    if (self != 0) {
        d = (WheelTrio *)&self->target;
        Vec3_Subtract_DestFirst(&diff, &self->pos, pos);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (0.1f < len) {
            Vec3_Scale(0.1f * (1.0f / len), &diff, &diff);
            Vec3_Add_DestFirst(&self->pos, pos, &diff);
        }
        s1 = 0.5f * scale;
        self->scale = scale;
        s2 = 0.6f * scale;
        s3 = 3.0f * scale;
        self->slot.alpha = alpha;
        for (i = 0; i < 3; i++) {
            if (CH != 0) {
                CH->slot.alpha = alpha;
                switch (self->variant) {
                case 0:
                    CH->scale = scale;
                    break;
                case 0x5B:
                    CH->scale = s1;
                    break;
                case 0x5C:
                    CH->scale = s2;
                    break;
                case 0x5D:
                    CH->scale = s2;
                    break;
                }
                switch (self->variant) {
                case 0x5B:
                    k = 3.0f;
                    break;
                case 0x5C:
                    k = 10.0f;
                    break;
                case 0x5D:
                    k = 10.0f;
                    break;
                }
                offs = DrawEffect_KartWheel_TripleChildUpdate_rodata_8032A76C;
                Vec3_Subtract_DestFirst(&dir, &self->pos, &lbl_805DF3D0.eye);
                len = Vec3_Magnitude_Wrapper(&dir);
                len = 1.0f / len;
                Vec3_Scale(ChildLineScale(len, offs.v[i], CH->scale, k), &dir, &dir);
                Vec3_Add_DestFirst(&CH->pos, &self->pos, &dir);
                if (i != 0) {
                    t = CH->param[0];
                    t += 0.008333334f;
                    if (1.0f < t) {
                        t = 0.0f;
                        CH->rot.z =
                            0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
                    }
                    CH->param[0] = t;
                    CH->pos.y += s3 * t + -1.0f;
                    CH->rot.z = BuildOrientationFromYaw(0.006544983f + CH->rot.z);
                    sn = sin(0.017453289f * (360.0f * t + 270.0f));
                    CH->slot.alpha = CH->slot.alpha * ((1.0f + sn) / 2.0f);
                }
                if (i != 0) {
                    CH->slot.alpha = 0.0f;
                }
                cpos = CH->pos;
                VfxSlot_SetPositionFromVec(&CH->slot, &cpos);
                VfxSlot_SetRotationZ(CH->rot.z, &CH->slot);
                VfxSlot_SetScaleUniform(CH->scale, &CH->slot);
                CH->slot.visible = 1;
            }
        }
    }
}

typedef struct WheelWork {
    unsigned char pad00[0x10];
    DrawEffect *children[3];  /* 0x0DC */
} WheelWork;

void DrawEffect_KartWheel_TripleChildSpawn(DrawEffect *self)
{
    WheelWork *work = (WheelWork *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->children[i] != 0) {
                if (i == 0) {
                    VfxSlot_BindResourceEx(&work->children[i]->slot, 0x55, 0);
                } else {
                    VfxSlot_BindResourceEx(&work->children[i]->slot, 0x54, 0);
                }
                work->children[i]->slot.visible = 0;
                if (i == 2) {
                    work->children[i]->param[0] = 0.5f;
                }
            }
        }
        self->state++;
    case 1:
        if (self->finished) {
            for (i = 0; i < 3; i++) {
                DrawEffect_Free(work->children[i]);
                work->children[i] = 0;
            }
            DrawEffect_Free(self);
        }
        break;
    }
}

/* EffectVfx82_FieldItemDropPuff_Tick (0x800C2F48): resource 0x82 puff left
 * where a field item drops. Grows to 2x while drifting down, holds for 120
 * frames, then fades out. */

extern const float lbl_806D5424; /* 1.0 */

extern const float lbl_806D5444; /* 0.99 */

extern const float lbl_806D5448; /* 0.2 */

void EffectVfx82_FieldItemDropPuff_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x82);
        self->slot.visible = 1;
        self->slot.alpha = lbl_806D5424;
        self->scale = lbl_806D5400;
        self->state++;
    case 1:
        self->vel.y += lbl_806D5418;
        self->vel.x *= lbl_806D5444;
        self->vel.z *= lbl_806D5444;
        self->scale += lbl_806D5448;
        if (2.0f < self->scale) {
            self->scale = 2.0f;
            self->timers[0] = 0x78;
            self->state++;
        }
        break;
    case 2:
        if (self->timers[0] == 0) {
            self->state++;
        }
        break;
    case 3:
        self->slot.alpha -= lbl_806D5414;
        if (self->slot.alpha < lbl_806D5400) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* EffectVfx4E_TextSplash_Tick (0x800C3124): ground-aligned text splash
 * (resource 0x4E). It pops in with a sine overshoot, re-aligns to the
 * ground slope whenever it moves, and shrinks or fades on finish. */

extern const float lbl_806D5464; /* pi / 2 */

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#endif

#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeForwardGroundPitch(&pos, a, b, c); }
#endif

#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeLateralGroundPitch(&pos, a, b, c); }
#endif

void EffectVfx4E_TextSplash_Tick(DrawEffect *self)
{
    float m[4][4];
    int dirty = 0;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x4E);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->scale = 0.0f;
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->param[0] = 0.0f;
        SoundMgr_PlaySE_Positional(0x8F, self->pos, 0);
        self->state++;
        dirty = 1;
    case 1:
        if (self->pos.x != self->offset.x || self->pos.y != self->offset.y || self->pos.z != self->offset.z) {
            ItemObject_GetGroundTypeAt(self->pos, &self->pos.y, 0);
            self->rot.x = Item_ProbeForwardGroundPitch(self->pos, 0.0f, 5.0f, 0.0f);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, 0.0f, 5.0f, 0.0f);
            self->pos.y += 1.0f;
            Vec3_Copy(&self->offset, &self->pos);
            dirty = 1;
        }
        if (lbl_806D5424 != self->param[0]) {
            self->param[0] += 0.01f;
            if (lbl_806D5424 < self->param[0]) {
                self->param[0] = lbl_806D5424;
            }
            self->scale = 4.5f * (float)sin(0.017453289f * (90.0f * self->param[0]));
            dirty = 1;
        }
        switch (self->finished) {
        case 1:
            self->state = 2;
            self->step = 0;
            break;
        case 2:
            self->state = 3;
            self->step = 0;
            break;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->param[0] = 0.0f;
            self->param[1] = self->scale;
            self->step++;
        case 1:
            break;
        }
        self->param[0] += 0.06f;
        if (1.0f < self->param[0]) {
            DrawEffect_Free(self);
            return;
        }
        {
            float s = sin(lbl_806D5464 * self->param[0]);
            self->scale = self->param[1] * (1.0f - s);
        }
        dirty = 1;
        break;
    case 3:
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (dirty) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotZ(self->rot.z, m, m);
        Matrix4_PreMultiplyRotX(self->rot.x, m, m);
        Mtx44_Translate(m, m, self->pos);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, m);
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* EffectVfx7F_PulseFan_Tick (0x800C34F8): pulsing fan sprite (resource
 * 0x7F). It waits a random 0..119 frames hidden, then plays one 36-frame
 * pulse (scale 1 + sin over a full turn) while spinning in a random
 * direction, and goes back to waiting. */

extern const float lbl_806D5434; /* -1.0 */

extern const float lbl_806D543C; /* 270.0 */

extern const float lbl_806D544C; /* 2.0 */

extern const float lbl_806D5458; /* 90.0 */

extern const float lbl_806D5468; /* 1/36 */

void EffectVfx7F_PulseFan_Tick(DrawEffect *self)
{
    float s;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x7F, 0);
        self->state++;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            self->slot.visible = 0;
            self->timers[0] = Rand_RangeIntMax(120);
            self->step++;
        case 1:
            break;
        }
        if (self->timers[0] == 0) {
            self->state++;
            self->step = 0;
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->slot.visible = 1;
            self->param[0] = lbl_806D5400;
            self->rot.z = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4);
            if (Rand_RangeIntMax(15) % 2) {
                self->param[1] = lbl_806D5424;
            } else {
                self->param[1] = lbl_806D5434;
            }
            self->param[2] = lbl_806D544C * Rand_RangeFloat(lbl_806D53E8, lbl_806D5408);
            self->step++;
        case 1:
            break;
        }
        {
            Vec pos = self->pos;
            VfxSlot_SetPositionFromVec(&self->slot, &pos);
        }
        self->rot.z = BuildOrientationFromYaw(lbl_806D53EC * (lbl_806D544C * self->param[1]) + self->rot.z);
        VfxSlot_SetRotationZ(self->rot.z, &self->slot);
        if (self->param[0] < lbl_806D540C) {
            s = lbl_806D5424 + (float)sin(lbl_806D53EC * (lbl_806D5458 * (lbl_806D544C * self->param[0]) + lbl_806D543C));
        } else {
            s = lbl_806D5424 + (float)sin(lbl_806D53EC * (lbl_806D5458 * (lbl_806D544C * (self->param[0] - lbl_806D540C)) + lbl_806D53F4));
        }
        VfxSlot_SetScaleUniform(s * (self->scale * self->param[2]), &self->slot);
        self->param[0] += lbl_806D5468;
        if (lbl_806D5424 < self->param[0]) {
            self->state = 1;
            self->step = 0;
        }
        break;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D53E8, lbl_806D53EC, lbl_806D53F0, lbl_806D53F4, lbl_806D540C;

extern const float lbl_806D5424, lbl_806D5428, lbl_806D5434, lbl_806D5454;

extern const float lbl_806D5470, lbl_806D5474, lbl_806D5478;

void Effect_SmokeCloud_DriveSubslots(DrawEffect *e, Vec pos, Vec dir, float alpha)
{
    Vec anchor;
    Vec d;
    DrawEffect *p;
    DrawEffectLinks *set;
    int i;

    if (e == 0) {
        return;
    }
    Vec3_Copy(&e->pos, &pos);
    Vec3_Copy(&e->vel, &dir);
    set = (DrawEffectLinks *)&e->target;
    for (i = 0; i < 8; i++) {
        p = set->children[i];
        if (p == 0 || !p->flags[0]) {
            continue;
        }
        p->slot.visible = 1;
        p->vel.x *= 0.9f;
        p->vel.z *= 0.9f;
        p->vel.y += 0.01f;
        Vec3_Add_DestFirst(&p->pos, &p->pos, &p->vel);
        p->param[0] += 0.5f;
        Vec3_Add_DestFirst(&anchor, &pos, &p->offset);
        Vec3_Subtract_DestFirst(&d, &p->pos, &anchor);
        {
            float mag = Vec3_Magnitude_Wrapper(&d);
            if (p->param[0] < mag) {
                Vec3_Scale(1.0f / mag * p->param[0], &d, &d);
                Vec3_Add_DestFirst(&p->pos, &anchor, &d);
            }
        }
        p->scale += 0.05f;
        if (p->timers[0] == 0) {
            p->param[1] -= 0.1f;
            if (p->param[1] < 0.0f) {
                p->slot.visible = 0;
                p->flags[0] = 0;
                p->finished = 1;
            }
        }
        p->slot.alpha = p->param[1] * alpha;
        VfxSlot_SetPositionFromVec_ByValue(&p->slot, p->pos);
        VfxSlot_SetScaleUniform(p->scale, &p->slot);
        if (p->timers[0]) {
            p->timers[0]--;
        }
        if (p->timers[1]) {
            p->timers[1]--;
        }
        if (p->timers[2]) {
            p->timers[2]--;
        }
        if (p->timers[3]) {
            p->timers[3]--;
        }
    }
}

/* Frees finished sub-puffs, spawns a new one every ten frames, and ticks
 * the timers. */
void Effect_SmokeCloud_Update(DrawEffect *e)
{
    DrawEffectLinks *set = (DrawEffectLinks *)&e->target;
    DrawEffect *p;
    int i;

    switch (e->state) {
    case 0:
        set->timers[0] = 0;
        e->state++;
        break;
    case 1:
        break;
    }
    for (i = 0; i < 8; i++) {
        p = set->children[i];
        if (p != 0 && p->finished) {
            DrawEffect_Free(p);
            set->children[i] = 0;
        }
    }
    if (set->timers[0] == 0) {
        for (i = 0; i < 8; i++) {
            if (set->children[i] == 0) {
                set->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
                p = set->children[i];
                if (p != 0) {
                    VfxSlot_BindResourceEx(&p->slot, 0x6D, 0);
                    Vec3_Copy(&p->pos, &e->pos);
                    p->rot.z = lbl_806D53EC * Rand_RangeFloat(lbl_806D53F0, lbl_806D53F4);
                    VfxSlot_SetRotationZ(p->rot.z, &p->slot);
                    p->scale = Rand_RangeFloat(lbl_806D5428, lbl_806D53E8);
                    Vec3_Scale(lbl_806D5470, &p->vel, &e->vel);
                    p->vel.x = lbl_806D5474 * Rand_RangeFloat(lbl_806D5434, lbl_806D5424) + p->vel.x;
                    p->vel.y = lbl_806D5474 * Rand_RangeFloat(lbl_806D5434, lbl_806D5424) + p->vel.y;
                    p->vel.z = lbl_806D5474 * Rand_RangeFloat(lbl_806D5434, lbl_806D5424) + p->vel.z;
                    p->slot.visible = 0;
                    p->slot.alpha = lbl_806D5424;
                    GetSpawnPosition(&p->slot.color, lbl_806D5424, lbl_806D5478, lbl_806D540C);
                    p->offset.x = lbl_806D540C * Rand_RangeFloat(lbl_806D5434, lbl_806D5424);
                    p->offset.y = lbl_806D540C * Rand_RangeFloat(lbl_806D5434, lbl_806D5424);
                    p->offset.z = lbl_806D540C * Rand_RangeFloat(lbl_806D5434, lbl_806D5424);
                    p->param[0] = lbl_806D5454;
                    p->timers[0] = 10;
                    p->flags[0] = 1;
                    p->param[1] = lbl_806D5424;
                }
                set->timers[0] = 10;
                break;
            }
        }
    }
    if (e->finished) {
        for (i = 0; i < 8; i++) {
            DrawEffect_Free(set->children[i]);
            set->children[i] = 0;
        }
        DrawEffect_Free(e);
    } else {
        if (set->timers[0]) {
            set->timers[0]--;
        }
        if (set->timers[1]) {
            set->timers[1]--;
        }
        if (set->timers[2]) {
            set->timers[2]--;
        }
        if (set->timers[3]) {
            set->timers[3]--;
        }
    }
}

/* Effect_KartGlow_Update (0x800C3CC8): glow (resource 0x49) orbiting the
 * kart at radius 8. It fades in while its timer runs and fades out after. */

extern const float lbl_806D547C; /* 6 deg */

extern const float lbl_806D5480; /* 8.0 */

/* Only referenced through a hard-coded address in HeartCompoundItem.c, so
 * keep the linker from dead-stripping it. */
void Effect_KartGlow_Update(DrawEffect *self)
{
    float m[4][4];
    Vec tmp;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x49, 0);
        self->slot.alpha = lbl_806D5400;
        self->scale = lbl_806D5410;
        self->state++;
    case 1:
        break;
    }

    self->param[0] = BuildOrientationFromYaw(lbl_806D547C + self->param[0]);
    if (self->timers[0] != 0) {
        self->slot.alpha += lbl_806D5448;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
    } else {
        self->slot.alpha -= lbl_806D5414;
        if (self->slot.alpha < lbl_806D5400) {
            DrawEffect_Free(self);
            return;
        }
    }

    if (self->driver != 0) {
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->driver));
        GetSpawnPosition(&self->pos, lbl_806D5400, lbl_806D5480, lbl_806D5480);
        Vec2_RotateY(&self->pos, &self->pos, self->param[0]);
        tmp = self->pos;
        Mtx44_TransformVec3(&self->pos, m, &tmp);
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

typedef struct RingPair { float value[2]; } RingPair;

extern const RingVec Effect_CompoundRing_PlaceChildren_rodata_8032A754, Effect_CompoundRing_PlaceChildren_rodata_8032A760;

extern const RingPair lbl_806D53E0;

extern const float lbl_806D5484, lbl_806D544C, lbl_806D5488;

extern const float lbl_806D5464, lbl_806D5410, lbl_806D5400, lbl_806D5404;

extern const float lbl_806D548C, lbl_806D5490;

void Effect_CompoundRing_PlaceChildren(DrawEffect *effect, void *source,
                                     float angle, float scale, float opacity)
{
    Vec translation;
    Vec temp;
    RingVec scales;
    RingVec offsets;
    Vec slotPosition;
    RingPair signs;
    float orientation;
    float tilt;
    DrawEffectLinks *ring;
    int i;
    DrawEffect *child;

    Mtx44_GetTranslation_RowMajor(&translation, source);
    scales = Effect_CompoundRing_PlaceChildren_rodata_8032A754;
    offsets = Effect_CompoundRing_PlaceChildren_rodata_8032A760;
    signs = lbl_806D53E0;
    ring = (DrawEffectLinks *)&effect->target;
    Vec3_Copy(&effect->pos, &translation);
    effect->rot.y = angle;
    effect->scale = scale;
    effect->slot.alpha = opacity;
    ring->param[0] = BuildOrientationFromYaw(lbl_806D5484 + ring->param[0]);
    for (i = 0; i < 6; ++i) {
        if (ring->children[i]) {
            switch (ring->flags[0]) {
            case 0:
                orientation = BuildOrientationFromYaw((ring->param[0] - offsets.value[i % 3]) * (tilt = signs.value[i / 3]) + effect->rot.y);
                tilt *= lbl_806D5488 * (float)sin(lbl_806D544C * orientation);
                break;
            case 1:
                orientation = BuildOrientationFromYaw((lbl_806D5464 * (tilt = signs.value[i / 3]) + effect->rot.y) - lbl_806D5410 * offsets.value[i % 3]);
                tilt *= lbl_806D5488 * (float)sin(lbl_806D544C * orientation);
                break;
            }
            child = ring->children[i];
            GetSpawnPosition(&temp, lbl_806D5400, lbl_806D5400, lbl_806D5404);
            Vec3_Scale(effect->scale, &temp, &temp);
            Vec2_RotateX(&temp, &temp, tilt);
            Vec2_RotateY(&temp, &temp, orientation);
            temp.y += lbl_806D548C * effect->scale;
            Vec3_Copy(&child->offset, &child->origin);
            Vec3_Copy(&child->origin, &temp);
            Vec3_Add_DestFirst(&temp, &effect->pos, &temp);
            Vec3_Copy(&ring->children[i]->pos, &temp);
            ring->children[i]->scale = lbl_806D5490 * (effect->scale * scales.value[i % 3]);
            ring->children[i]->slot.alpha = effect->slot.alpha;
            slotPosition = ring->children[i]->pos;
            VfxSlot_SetPositionFromVec(&ring->children[i]->slot, &slotPosition);
            VfxSlot_SetScaleUniform(ring->children[i]->scale, &ring->children[i]->slot);
            ring->children[i]->slot.visible = 1;
        }
    }
}

extern const float lbl_806D5494, lbl_806D5400, lbl_806D546C, lbl_806D5420, lbl_806D5454;

void Effect_KartAuraChild_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x49, 0);
        effect->slot.visible = 0;
        ++effect->state;
    case 1:
        if (effect->finished) {
            Vec3_Subtract_DestFirst(&effect->vel, &effect->origin, &effect->offset);
            if (effect->driver)
                Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
            ++effect->state;
        }
        break;
    case 2:
        effect->slot.alpha -= lbl_806D5494;
        if (effect->slot.alpha < lbl_806D5400) {
            DrawEffect_Free(effect);
            break;
        }
        Vec3_Scale(lbl_806D546C, &effect->vel, &effect->vel);
        effect->vel.y = lbl_806D5420;
        effect->scale += lbl_806D5454;
        if (effect->driver) {
            Vec translation;
            Vec delta;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
            Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
            Vec3_Copy(&effect->offset, &translation);
        }
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
        {
            Vec position = effect->pos;
            VfxSlot_SetPositionFromVec(&effect->slot, &position);
        }
        VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
        break;
    }
}

void Effect_KartAuraCompound_Update(DrawEffect *effect) {
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 6; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_KartAuraChild_Update);
            if (group->children[i])
                Vec3_Copy(&group->children[i]->pos, &effect->pos);
        }
        group->flags[0] = 0;
        group->param[0] = lbl_806D5400;
        ++effect->state;
    case 1:
        switch (effect->finished) {
        case 1:
            for (i = 0; i < 6; ++i) {
                if (group->children[i]) {
                    group->children[i]->driver = group->driver;
                    group->children[i]->finished = 1;
                    group->children[i] = 0;
                }
            }
            DrawEffect_Free(effect);
            break;
        case 2:
            for (i = 0; i < 6; ++i) {
                DrawEffect_Free(group->children[i]);
                group->children[i] = 0;
            }
            DrawEffect_Free(effect);
            break;
        }
        break;
    }
}

extern const float lbl_806D540C, lbl_806D5424;

void Effect_KartWaveGlow_Update(DrawEffect *effect) {
    float matrix[4][4];
    switch (effect->state) {
    case 0:
        if (effect->driver == 0) {
            DrawEffect_Free(effect);
            return;
        }
        VfxSlot_BindResourceEx(&effect->slot, 0x64, 0);
        VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D540C);
        effect->scale = lbl_806D5424;
        VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
        ++effect->state;
        break;
    case 1:
        break;
    }
    if ((signed char)effect->slot.animDone == 1) {
        DrawEffect_Free(effect);
        return;
    }
    Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(effect->driver));
    Mtx44_TransformVec3_ByValue(&effect->pos, matrix, Effect_KartWaveGlow_Update_rodata_8032A748);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

extern const SmokeVec Effect_SmokeRing3_Update_rodata_8032A730, Effect_SmokeRing3_Update_rodata_8032A73C;

extern const float lbl_806D5478, lbl_806D5400, lbl_806D5498;

extern const float lbl_806D5450, lbl_806D5480;

void Effect_SmokeRing3_Update(DrawEffect *effect) {
    SmokeVec angles;
    SmokeVec tilts;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    int i;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 3; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                VfxSlot_BindResourceEx(&group->children[i]->slot, 0x11, 0);
                group->children[i]->scale = lbl_806D5478;
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
            }
        }
        group->param[0] = 0.0f;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        for (i = 0; i < 3; ++i) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
        }
        DrawEffect_Free(effect);
        return;
    }
    group->param[0] = BuildOrientationFromYaw(lbl_806D5498 + group->param[0]);
    for (i = 0; i < 3; ++i) {
        DrawEffect *child = group->children[i];
        if (child) {
            angles = Effect_SmokeRing3_Update_rodata_8032A730;
            tilts = Effect_SmokeRing3_Update_rodata_8032A73C;
            GetSpawnPosition(&child->pos, 0.0f, 0.0f, lbl_806D5450);
            Vec2_RotateY(&group->children[i]->pos, &group->children[i]->pos, group->param[0] + angles.v[i]);
            Vec2_RotateX(&group->children[i]->pos, &group->children[i]->pos, tilts.v[i]);
            Vec3_Add_DestFirst(&group->children[i]->pos, &effect->pos, &group->children[i]->pos);
            group->children[i]->pos.y += lbl_806D5480;
            VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
        }
    }
}

/* per child: three times, three scales, three alphas (as Effect_KartJoint12) */
DustCurve Effect_DustBurst4_Update_data_8041A398[4] = {
    { { 0.0f, 2.0f, 5.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f } },
    { { 2.0f, 7.0f, 11.0f, 0.0f, 1.0f, 2.0f, 0.0f, 1.0f, 0.0f } },
    { { 5.0f, 7.0f, 11.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f } },
    { { 2.0f, 7.0f, 11.0f, 0.0f, 1.0f, 2.0f, 0.0f, 0.6f, 0.0f } }
};

extern const float lbl_806D5400, lbl_806D540C, lbl_806D5424, lbl_806D549C, lbl_806D54A0;

static inline void ApplyDustStage(DrawEffect **slot, const float *row, float phase) {
    if (row[0] <= phase && phase < row[1]) {
        float ratio = phase - row[0];
        ratio *= lbl_806D5424 / (row[1] - row[0]);
        (*slot)->scale = ratio * (row[4] - row[3]) + row[3];
        (*slot)->slot.alpha = ratio * (row[7] - row[6]) + row[6];
        (*slot)->scale *= lbl_806D54A0;
    }
}

static inline void UpdateChild(DrawEffect *self, DrawEffectLinks *group, Vec *delta, int i,
                               const DustCurve *curve, const Vec *globalPosition) {
    if (group->children[i]) {
        if (curve->values[0] <= group->param[0] && group->param[0] < curve->values[2]) {
            int stage;
            for (stage = 0; stage < 2; ++stage) {
                ApplyDustStage(&group->children[i], curve->values + stage, group->param[0]);
            }
        } else {
            group->children[i]->scale = lbl_806D5400;
            group->children[i]->slot.alpha = lbl_806D5400;
        }
        if (i == 3) {
            float magnitude;
            Vec3_Subtract_DestFirst(delta, globalPosition, &self->pos);
            magnitude = Vec3_Magnitude_Wrapper(delta);
            if (magnitude != lbl_806D5400) {
                Vec3_Scale(lbl_806D5424 / magnitude, delta, delta);
                Vec3_Add_DestFirst(&group->children[i]->pos, &self->pos, delta);
            }
        }
        VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
        VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
    }
}

void Effect_DustBurst4_Update(DrawEffect *self) {
    Vec delta;
    int i;
    DrawEffectLinks *group = (DrawEffectLinks *)&self->target;
    switch (self->state) {
    case 0: {
        for (i=0; i<4; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                switch (i) {
                case 0: VfxSlot_BindResourceEx(&group->children[i]->slot,0x69,0); break;
                case 1: VfxSlot_BindResourceEx(&group->children[i]->slot,0x6B,0); break;
                case 2: VfxSlot_BindResourceEx(&group->children[i]->slot,0x6A,0); break;
                case 3: VfxSlot_BindResourceEx(&group->children[i]->slot,0x6C,0); break;
                }
                Vec3_Copy(&group->children[i]->pos, &self->pos);
            }
        }
        group->param[0]=lbl_806D5400;
        ++self->state;
        break;
    }
    case 1: break;
    }
    group->param[0] += lbl_806D540C;
    if (lbl_806D549C <= group->param[0]) {
        i=0;
        for (; i<4; ++i) {
            DrawEffect_Free(group->children[i]);
            group->children[i]=0;
        }
        DrawEffect_Free(self);
        return;
    }
    for (i = 0; i < 4; ++i) {
        UpdateChild(self, group, &delta, i, &Effect_DustBurst4_Update_data_8041A398[i],
                    &lbl_805DF3D0.eye);
    }
}

float Rand_RangeFloat(float, float);

float FAbs_FloatAsDouble(float);

extern double sin(double);

/* joints of the shock ring (Effect_DriftExplosion_Res7A_JointChain_Update), in order */
extern const char lbl_8032A890[];

extern void Mtx_TransposeToMtx44(float (*)[4], const void *);

void VfxSlot_SetAnimSpeed(void *slot, float speed);

extern void Mtx44_Scale_Uniform(float scale, float dst[4][4], float src[4][4]);

extern double sin(double angle);
