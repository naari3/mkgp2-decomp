#include "game/DrawEffectAccess.h"
#include "game/types/CameraView.h"
#include "game/types/PeriodTable.h"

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

extern float KartFxParam_GetConst1p5(void *driver);

extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);

extern float Mtx44_GetYawOfPosZ_Padded(void *mtx);

extern CameraView lbl_805DF3D0;

extern int Rand_RangeIntMax(int max);

extern void VfxSlot_ResolveJoint(void *slot, const char *name);

extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);

extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);

extern double sin(double x);

extern void Effect_ExplosionPiece_Update(DrawEffect *effect);

extern void VfxSlot_SetUVScroll(void *slot, float u, float v);

extern int Rand_RangeInt(int lo, int hi);

extern void Mtx44_Inverse_GaussJordan(float dst[4][4], float src[4][4]);

int Rand_RangeIntMax(int max);

static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

int Rand_RangeInt(int lo, int hi);

static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }

extern void DrawEffect_NoopUpdate(DrawEffect *self);

double atan2(double, double);

extern void VfxSlot_SetAnimSpeed(void *slot, float speed);

extern void Mtx44_Inverse_GaussJordan(float out[4][4], float m[4][4]);

extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);

extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);

extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int a);

extern void SoundMgr_PlaySE_WithChannel(int sound, Vec position, int channel);

void SoundMgr_StopSE_OrSpecial(int id, int handle);

extern void VfxSlot_SetAnimFrame(void *slot, float frame);

double sin(double);

extern float Mtx44_GetPitchOfPosZ_Padded(const void *);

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

extern void Mtx44_GetTranslation_ColMajor(Vec *, float m[4][4]);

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

extern float Vec3_ToPitch(const Vec *v);

extern float Vec3_ToYaw(const Vec *v);

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);

extern void Matrix4_Identity(float m[4][4]);

extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);

extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);

extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

/* rear-wheel joint table {2, 3} */
extern const int lbl_806D51AC;

extern void VfxSlot_BindResource(void *slot, int res);

extern void VfxSlot_SetMatrixSourceEnabled(void *slot, int on);

extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);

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

extern float Vec3_DistanceSqrt(const Vec *a, const void *b);

#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#endif

extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);

extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);

extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);

extern void DrawEffect_Free(void *self);

DrawEffect *DrawEffect_SpawnDirect(void *callback);

void Vec3_Copy(Vec *, const Vec *);

int Rand_RangeIntMax(int);

extern double atan2(double, double);

float BuildOrientationFromYaw(float);

int Rand_RangeInt(int, int);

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

/* The item a flash tracks. */
typedef struct HitItem { unsigned char pad[0xA0]; Vec position; } HitItem;

extern int Item_AdvanceTrackedHomingState(void *item, Vec *offset, float k);

float Rand_RangeFloat(float, float);

/* ---- Effect_KartJoint15_Res7B_Update (0x800C64A8): a column (resource
 * 0x7B) standing on the kart at the height of joint 15; it stretches
 * upwards and fades. ---- */
extern const float lbl_806D5550, lbl_806D5554, lbl_806D5558;

extern const float lbl_806D555C, lbl_806D5560, lbl_806D5564;

extern float KartFxParam_GetConst1p5(void *);

static inline void VfxSlot_SetRotationXYZFromVec_ByValue(void *slot, Vec rot) { VfxSlot_SetRotationXYZFromVec(slot, &rot); }

/* ---- Effect_KartAttach_Res59_Update (0x800C66BC): a sprite (resource
 * 0x59) that keeps its offset from the kart until its animation ends;
 * variant 1 appears four frames late. ---- */
extern const float lbl_806D5568, lbl_806D556C, lbl_806D555C;

extern const float lbl_806D555C, lbl_806D5560, lbl_806D5570, lbl_806D5574, lbl_806D5578;

float Rand_RangeFloatMax(float max);

extern double sin(double);

extern const float lbl_806D556C, lbl_806D558C, lbl_806D555C;

extern const float lbl_806D5590, lbl_806D5574, lbl_806D5594, lbl_806D5598;

extern const float lbl_806D559C, lbl_806D5584, lbl_806D55A0, lbl_806D55A4;

extern const float lbl_806D555C, lbl_806D556C, lbl_806D5584;

extern const float lbl_806D55A8, lbl_806D55AC, lbl_806D55B0, lbl_806D55B4, lbl_806D55B8;

extern const char *Effect_DriftExplosion_Res7A_JointChain_Update_data_8041A494[15];

extern const float lbl_806D555C, lbl_806D55A8, lbl_806D55AC;

extern const float lbl_806D55BC, lbl_806D55B4, lbl_806D556C;

extern const float lbl_806D555C, lbl_806D55C0, lbl_806D5584;

extern const float lbl_806D55B4, lbl_806D5560, lbl_806D55C4, lbl_806D556C;

extern const float lbl_806D555C, lbl_806D5584, lbl_806D55C8, lbl_806D558C;

extern const float lbl_806D5574, lbl_806D55CC, lbl_806D55D0, lbl_806D5570;

extern const float lbl_806D55B4, lbl_806D55D4;

extern void Effect_Res77or78_Variant_Update(DrawEffect *effect);

extern void Effect_DriftExplosion_Res79_Update(DrawEffect *effect);

extern void Effect_DriftExplosion_Res7A_JointChain_Update(DrawEffect *effect);

extern void Effect_Spark_Res72_Update(DrawEffect *effect);

/* per child: three times, three scales, three alphas */
float Effect_KartJoint12_3Stage_Update_data_8041A428[3][9] = { 0.0f, 2.0f, 4.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 2.0f, 3.0f, 4.0f, 0.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 4.0f, 5.5f, 7.0f, 1.0f, 1.5f, 2.0f, 1.0f, 0.5f, 0.0f };

/* joints of the shock ring (Effect_DriftExplosion_Res7A_JointChain_Update), in order */
extern const char lbl_8032A890[];

extern const char lbl_8032A8A8[];

extern const char lbl_8032A8C0[];

extern const char lbl_8032A8D8[];

extern const char lbl_8032A8F0[];

extern const char lbl_8032A908[];

extern const char lbl_8032A920[];

extern const char lbl_8032A938[];

extern const char lbl_8032A950[];

extern const char lbl_8032A968[];

extern const char lbl_8032A980[];

extern const char lbl_8032A998[];

extern const char lbl_8032A9B0[];

extern const char lbl_8032A9C8[];

extern const char lbl_8032A9E0[];

const char *Effect_DriftExplosion_Res7A_JointChain_Update_data_8041A494[15] = {
    lbl_8032A890,
    lbl_8032A8A8,
    lbl_8032A8C0,
    lbl_8032A8D8,
    lbl_8032A8F0,
    lbl_8032A908,
    lbl_8032A920,
    lbl_8032A938,
    lbl_8032A950,
    lbl_8032A968,
    lbl_8032A980,
    lbl_8032A998,
    lbl_8032A9B0,
    lbl_8032A9C8,
    lbl_8032A9E0
};

extern const float lbl_806D555C, lbl_806D5570, lbl_806D55D8, lbl_806D5584;

extern void Mtx_TransposeToMtx44(float (*)[4], const void *);

static inline float stageFraction(float start, float end, float age) {
    return (age - start) * (lbl_806D5584 / (end - start));
}

static inline float stageValue(float start, float end, float fraction) {
    return start + fraction * (end - start);
}

static inline void interpolate(DrawEffect **child, float *row, float age) {
    if (row[0] <= age && age < row[1]) {
        float t = stageFraction(row[0], row[1], age);
        (*child)->scale = stageValue(row[3], row[4], t);
        (*child)->slot.alpha = stageValue(row[6], row[7], t);
    }
}

static inline void updateChild(float *row, DrawEffectLinks *group, DrawEffect *effect, int i) {
    if (group->children[i]) {
        Vec3_Copy(&group->children[i]->pos, &effect->pos);
        if (row[0] <= group->param[0] && group->param[0] < row[2]) {
            { int stage; for (stage = 0; stage < 2; ++stage) {
                interpolate(&group->children[i], row + stage, group->param[0]);
            } }
        } else {
            group->children[i]->scale = lbl_806D555C;
            group->children[i]->slot.alpha = lbl_806D555C;
        }
        VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
        VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
    }
}

/* ---- VfxEffect_UpdateChildPosScaleAlpha_Helper (0x800C7C0C): per-frame
 * update of a child sprite: restart its animation when scale and fade it. ---- */
extern const float lbl_806D55DC;

extern const float lbl_806D55E4, lbl_806D5584, lbl_806D555C;

void VfxSlot_SetAnimSpeed(void *slot, float speed);

extern void Mtx44_Scale_Uniform(float scale, float dst[4][4], float src[4][4]);

extern void Mtx44_GetTranslation_ColMajor(Vec *dst, float src[4][4]);

extern double sin(double angle);

extern const float lbl_806D555C, lbl_806D5584;

typedef struct { Vec v[4]; } DirTable;

typedef struct { const char *name[4]; } JointTable;

extern void KartDriver_GetJoint13_WorldPos(Vec *out, void *driver);



extern const float lbl_806D555C; /* 0.0 */

extern const float lbl_806D5624; /* 0.0001 */

extern float BuildOrientationFromYaw(float yaw);

extern void Mtx_Copy(void *dst, const void *src);

extern const float lbl_806D5560; /* 0.2 */

extern const float lbl_806D5574; /* deg->rad */

extern const float lbl_806D5584; /* 1.0 */

extern const float lbl_806D5594; /* -180.0 */

extern const float lbl_806D5598; /* 180.0 */

extern const float lbl_806D55A0; /* 0.05 */

extern const float lbl_806D55A8; /* 10.0 */

extern const float lbl_806D55B4; /* 0.1 */

extern const float lbl_806D55DC; /* 0.7 */

extern const float lbl_806D55F8; /* 0.8 */

extern const float lbl_806D5608; /* 1.3 */

extern const float lbl_806D560C; /* -10.0 */

extern const float lbl_806D5628; /* 0.6 */


typedef struct KartVfx4BEffect {
    unsigned char pad000[0x14];
    unsigned char slot[0x14];
    unsigned char visible;       /* 0x028 */
    unsigned char pad029[0xB4 - 0x29];
    signed char state;           /* 0x0B4 */
    unsigned char pad0b5[0x150 - 0xB5];
    float param[1];             /* 0x150 */
} KartVfx4BEffect;

extern const float lbl_806D5588; /* pi/2 */

extern const float lbl_806D55AC; /* 2.0 */

extern const float lbl_806D5630; /* 1.5 */

extern void VfxSlot_SetScaleUniform(float scale, void *slot);

static inline int Flash_AnimDone(DrawEffect *self)
{
    return self->slot.animDone;
}

extern float BuildOrientationFromYaw(float angle);

typedef struct UVScrollEffect {
    unsigned char pad000[0x14];
    unsigned char slot[0x14];
    unsigned char visible;       /* 0x028 */
    unsigned char pad029[0xB4 - 0x29];
    signed char state;           /* 0x0B4 */
    unsigned char pad0b5[0x150 - 0xB5];
    float param[1];             /* 0x150 */
    unsigned char pad154[0x180 - 0x154];
    unsigned int timers[4];      /* 0x180 */
} UVScrollEffect;

#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeForwardGroundPitch(&pos, a, b, c); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif

#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float a, float b, float c);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float a, float b, float c) { return Item_ProbeLateralGroundPitch(&pos, a, b, c); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif


extern float Rand_RangeFloat(float lo, float hi);


extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *y, int flag);

void Effect_KartJoint15_Res7B_Update(DrawEffect *effect);
void Effect_KartAttach_Res59_Update(DrawEffect *effect);
void Effect_Burst_Res8F_Update(DrawEffect *effect);
void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *self, const Vec *position, float scale, float alpha);
void Effect_TwoChild_Res8F_Update(DrawEffect *effect);
void Effect_Spark_Res72_Update(DrawEffect *effect);
void Effect_DriftExplosion_Res7A_JointChain_Update(DrawEffect *effect);
void Effect_DriftExplosion_Res79_Update(DrawEffect *effect);
void Effect_Res77or78_Variant_Update(DrawEffect *effect);
void Effect_Explosion_Compound_Update(DrawEffect *effect);
void Effect_KartJoint12_3Stage_Update(DrawEffect *effect);
void VfxEffect_UpdateChildPosScaleAlpha_Helper(DrawEffect *self, const Vec *pos, float scale, float alpha);
void Effect_Res5F_Init(DrawEffect *effect);
void VfxEffect_UpdateChildVisScale_Helper(DrawEffect *self, const Vec *position, float scale, float alpha);
void Effect_Res7Eor62_Variant_Init(DrawEffect *effect);
void VfxEffect_UpdateChildSpinMatrix_Helper(DrawEffect *self, const void *matrix);
void Effect_Res76_MatrixSource_Init(DrawEffect *effect);
void DrawEffect_Cb_RalySmokeVariant_Tick(DrawEffect *self);
void DrawEffect_Cb_RalySmokeSpawner_4Wheel(DrawEffect *self);
void DrawEffect_Cb_KartItemTrail_4Phase(DrawEffect *self);
void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(DrawEffect *self);
void DrawEffect_KartItemTrail_ExplodeAndPropagate(DrawEffect *self, const void *mtx, float alpha);
void DrawEffect_Cb_KartShadow_TwoSlot(DrawEffect *self);
void DrawEffect_Cb_KartImpactRing_Tick(DrawEffect *self);
void DrawEffect_KartImpactRing_SpawnFromVfx(DrawEffect *self, void *mtx);
void DrawEffect_Cb_KartVfx4B_StubInit(KartVfx4BEffect *self);
void DrawEffect_Cb_CircleFlare_Tick(DrawEffect *self);
void DrawEffect_Cb_ItemBoxBurstFlash_Tick(DrawEffect *self);
void DrawEffect_Cb_ItemBoxBurstSpawner(DrawEffect *self);
void DrawEffect_Cb_KartWheelSmokeOrbital_Tick(DrawEffect *self);
void DrawEffect_KartImpactRing_AdvanceByVfxDelta(DrawEffect *self, const Vec *origin, float speed, float alpha);
void DrawEffect_Cb_UVScroll_Tick(UVScrollEffect *self);

void DrawEffect_Cb_UVScroll_Tick(UVScrollEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(self->slot, 0x3E, 0);
        VfxSlot_SetUVScroll(self->slot, 0.0f, 0.033333335f);
        self->visible = 0;
        self->param[0] = 0.0f;
        self->timers[0] = 0;
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->timers[0] != 0) {
        self->timers[0]--;
    }
    if (self->timers[1] != 0) {
        self->timers[1]--;
    }
    if (self->timers[2] != 0) {
        self->timers[2]--;
    }
    if (self->timers[3] != 0) {
        self->timers[3]--;
    }
}

void DrawEffect_KartImpactRing_AdvanceByVfxDelta(DrawEffect *self, const Vec *origin, float speed, float alpha)
{
    Vec delta;
    Vec pos;

    if (self != 0) {
        Vec3_Subtract_DestFirst(&delta, origin, &lbl_805DF3D0.eye);
        Vec3_Scale(speed * (2.0f * (1.0f / Vec3_Magnitude_Wrapper(&delta))), &delta, &delta);
        Vec3_Add_DestFirst(&self->pos, origin, &delta);
        self->scale = 1.5f * speed;
        self->param[0] += 0.02f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->slot.alpha = alpha * self->param[0];
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_KartWheelSmokeOrbital_Tick (0x800C968C): smoke puff (one
 * of resources 0x37..0x39) thrown in the kart's local frame toward joint
 * 0xF, with +-15 degree jitter. It grows and fades over 20 frames. */

void DrawEffect_Cb_KartWheelSmokeOrbital_Tick(DrawEffect *self)
{
    float inv[4][4];
    float inv2[4][4];
    float root[4][4];
    Vec joint;
    Vec local;
    Vec local2;
    Vec local3;
    Vec pos;
    float pitch;
    float yaw;

    switch (self->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        switch (Rand_RangeIntMax(0xF) % 3) {
        case 0:
            VfxSlot_BindResourceEx(&self->slot, 0x37, 0);
            break;
        case 1:
            VfxSlot_BindResourceEx(&self->slot, 0x38, 0);
            break;
        case 2:
            VfxSlot_BindResourceEx(&self->slot, 0x39, 0);
            break;
        }
        Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv, inv);
        local = self->pos;
        Mtx44_TransformVec3(&self->offset, inv, &local);
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 0xF));
        Mtx_TransposeToMtx44(inv2, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_Inverse_GaussJordan(inv2, inv2);
        local2 = joint;
        Mtx44_TransformVec3(&joint, inv2, &local2);
        Vec3_Subtract_DestFirst(&self->vel, &joint, &self->offset);
        pitch = BuildOrientationFromYaw(Vec3_ToPitch(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        yaw = BuildOrientationFromYaw(Vec3_ToYaw(&self->vel) + 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 1.5f * Rand_RangeFloat(0.7f, 1.3f));
        Vec2_RotateX(&self->vel, &self->vel, pitch);
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        self->param[0] = 0.0f;
        self->param[1] = Rand_RangeFloat(0.8f, 1.2f);
        self->state++;
        break;
    }

    self->param[0] += 0.05f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    local3 = self->offset;
    Mtx44_TransformVec3(&self->pos, root, &local3);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    self->slot.alpha = 2.0f * (1.0f - self->param[0]);
    if (1.0f < self->slot.alpha) {
        self->slot.alpha = 1.0f;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void DrawEffect_Cb_ItemBoxBurstSpawner(DrawEffect *self)
{
    DrawEffect *e;
    float yaw;
    float step;
    int i;

    e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_ItemBoxBurstFlash_Tick);
    if (e != 0) {
        Vec3_Copy(&e->pos, &self->pos);
    }
    yaw = 0.0f;
    step = 0.785398f;
    for (i = 0; i < 8; i++) {
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_CircleFlare_Tick);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->pos);
            e->rot.y = yaw;
        }
        yaw = BuildOrientationFromYaw(step + yaw);
    }
    DrawEffect_Free(self);
}

void DrawEffect_Cb_ItemBoxBurstFlash_Tick(DrawEffect *self)
{
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x8D);
        VfxSlot_SetAnimSpeed(&self->slot, 1.0f);
        self->scale = 2.0f;
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->state++;
        break;
    case 1:
        break;
    }
    if (Flash_AnimDone(self) == 1) {
        DrawEffect_Free(self);
    }
}

void DrawEffect_Cb_CircleFlare_Tick(DrawEffect *self)
{
    Vec rot;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x8E);
        GetSpawnPosition(&self->vel, lbl_806D555C, lbl_806D555C, lbl_806D5630);
        Vec2_RotateY(&self->vel, &self->vel, self->rot.y);
        self->rot.y = BuildOrientationFromYaw(self->rot.y - lbl_806D5588);
        rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
        self->scale = lbl_806D55AC;
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->timers[0] = 5;
        self->state++;
        break;
    case 1:
        break;
    }
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
    if (self->timers[0] == 0) {
        self->slot.alpha -= lbl_806D55A0;
        if (self->slot.alpha < lbl_806D555C) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

void DrawEffect_Cb_KartVfx4B_StubInit(KartVfx4BEffect *self)
{
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(self->slot, 0x4B);
        self->visible = 0;
        self->param[0] = 0.0f;
        self->state = 1;
        break;
    case 1:
        break;
    }
}

void DrawEffect_KartImpactRing_SpawnFromVfx(DrawEffect *self, void *mtx)
{
    Vec pos;
    DrawEffect *e;

    if (self != 0) {
        Mtx44_GetTranslation_RowMajor(&self->pos, mtx);
        self->rot.x = Mtx44_GetPitchOfPosZ_Padded(mtx);
        self->rot.y = Mtx44_GetYawOfPosZ_Padded(mtx);
        self->param[0] += 0.05f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->scale = self->param[0];
        self->slot.alpha = 0.2f * self->param[0];
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetRotationXYZ(&self->slot, BuildOrientationFromYaw(3.141592f + self->rot.x), self->rot.y, 0.0f);
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->slot.visible = 1;
        e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartImpactRing_Tick);
        if (e != 0) {
            e->driver = self->driver;
            Vec3_Copy(&e->pos, &self->pos);
            GetSpawnPosition(&e->vel, 0.0f, 0.0f,
                             0.8f * Rand_RangeFloat(0.8f, 1.2f));
            Vec2_RotateX(&e->vel, &e->vel,
                         BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.x));
            Vec2_RotateY(&e->vel, &e->vel,
                         BuildOrientationFromYaw(0.017453289f * (10.0f * Rand_RangeFloat(-1.0f, 1.0f)) + self->rot.y));
        }
    }
}

/* DrawEffect_Cb_KartImpactRing_Tick (0x800C8F3C): impact ring (resource
 * 0x4A) that follows the kart at a fixed offset, spins, grows and fades out
 * once its 20-frame timer runs down. */

void DrawEffect_Cb_KartImpactRing_Tick(DrawEffect *self)
{
    Vec kartPos;

    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(self->driver));
    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x4A, 0);
        Vec3_Subtract_DestFirst(&self->offset, &self->pos, &kartPos);
        self->param[0] = lbl_806D5560;
        self->param[1] = lbl_806D55F8 * Rand_RangeFloat(lbl_806D55DC, lbl_806D5608);
        self->param[2] = lbl_806D5584;
        self->param[3] = lbl_806D5628 * Rand_RangeFloat(lbl_806D5628, lbl_806D5584);
        self->rot.z = lbl_806D5574 * Rand_RangeFloat(lbl_806D5594, lbl_806D5598);
        self->param[4] = lbl_806D5574 * Rand_RangeFloat(lbl_806D560C, lbl_806D55A8);
        self->timers[0] = 20;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[2] -= lbl_806D55B4;
        if (self->param[2] < lbl_806D555C) {
            DrawEffect_Free(self);
            return;
        }
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &kartPos, &self->offset);
    self->param[0] += lbl_806D55A0;
    self->scale = self->param[0] * self->param[1];
    self->slot.alpha = self->param[2] * self->param[3];
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[4]);
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

void DrawEffect_Cb_KartShadow_TwoSlot(DrawEffect *self)
{
    DrawEffectLinks *work = (DrawEffectLinks *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (work->children[i] != 0) {
                if (i == 0) {
                    VfxSlot_BindResource(&work->children[i]->slot, 0x29);
                } else {
                    VfxSlot_BindResource(&work->children[i]->slot, 0x28);
                }
                VfxSlot_SetMatrixSourceEnabled(&work->children[i]->slot, 1);
                work->children[i]->scale = 1.0f;
                work->children[i]->slot.visible = 0;
            }
        }
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(work->children[0]);
        DrawEffect_Free(work->children[1]);
        work->children[0] = 0;
        work->children[1] = 0;
        DrawEffect_Free(self);
    }
}

void DrawEffect_KartItemTrail_ExplodeAndPropagate(DrawEffect *self, const void *mtx, float alpha)
{
    float m[4][4];
    float inv[4][4];
    Vec local;
    Vec eye;
    DrawEffectLinks *work;
    int i;

    if (self != 0) {
        Mtx_TransposeToMtx44(m, mtx);
        Mtx44_Inverse_GaussJordan(inv, m);
        eye = lbl_805DF3D0.eye;
        Mtx44_TransformVec3(&local, inv, &eye);
        Matrix4_Identity(inv);
        Matrix4_PreMultiplyTranslation(lbl_806D555C, lbl_806D555C, lbl_806D5624, inv, inv);
        Matrix4_PreMultiplyRotY(BuildOrientationFromYaw(atan2(local.x, local.z)), inv, inv);
        Matrix4_Multiply(m, inv, m);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
        self->slot.alpha = alpha;
        work = (DrawEffectLinks *)(&self->target);
        for (i = 0; i < 2; i++) {
            if (work->children[i] != 0) {
                Mtx_Copy(work->children[i]->slot.mtx, self->slot.mtx);
                Vec3_Copy(&work->children[i]->pos, &self->pos);
                work->children[i]->slot.alpha = self->slot.alpha;
                work->children[i]->slot.visible = 1;
            }
        }
    }
}

void DrawEffect_Cb_KartItemTrail_SpawnerSwarm(DrawEffect *self)
{
    DrawEffectLinks *work = (DrawEffectLinks *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 12; i++) {
            work->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_KartItemTrail_4Phase);
            if (work->children[i] != 0) {
                work->children[i]->variant = self->variant;
                Vec3_Copy(&work->children[i]->offset, &self->pos);
                work->children[i]->flags[0] = i % 4;
            }
        }
        self->state++;
        break;
    case 1:
        break;
    }
    for (i = 0; i < 16; i++) {
        if (work->children[i] != 0) {
            Vec3_Copy(&work->children[i]->offset, &self->pos);
        }
    }
    if (self->finished) {
        for (i = 0; i < 16; i++) {
            if (work->children[i] != 0) {
                work->children[i]->driver = work->driver;
                work->children[i]->target = work->target;
                Vec3_Copy(&work->children[i]->vel, &self->vel);
                work->children[i]->finished = (unsigned char)self->finished;
                work->children[i] = 0;
            }
        }
        DrawEffect_Free(self);
    }
}

/* DrawEffect_Cb_KartItemTrail_4Phase (0x800C8490): item trail sparkle
 * (resource 0x6D) with a colour per item type (self->variant = 0x65..0x67).
 * Phase 1 pulses outward, 2 scatters and fades, 3 is pulled into the
 * kart's joint 13 and 4 homes onto the tracked item at self->target. self->finished
 * picks the next phase. With self->flags[1] set, it also fades by distance from
 * the camera. */

void DrawEffect_Cb_KartItemTrail_4Phase(DrawEffect *self)
{
    float d;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        self->slot.active = 1;
        switch (self->variant) {
        case 0x66:
            GetSpawnPosition(&self->slot.color, 0.7f, 0.3f, 1.0f);
            break;
        case 0x65:
            GetSpawnPosition(&self->slot.color, 1.0f, 0.3f, 0.5f);
            break;
        case 0x67:
            GetSpawnPosition(&self->slot.color, 1.0f, 0.8f, 0.0f);
            break;
        }
        self->param[0] = 0.0f;
        self->flags[1] = 1;
        self->flags[2] = 0;
        self->state++;
        self->step = 0;
    case 1:
        switch (self->step) {
        case 0:
            GetSpawnPosition(&self->origin, Rand_RangeFloat(-1.0f, 1.0f), Rand_RangeFloat(-1.0f, 1.0f),
                             Rand_RangeFloat(-1.0f, 1.0f));
            Vec3_Scale(16.0f, &self->origin, &self->origin);
            self->param[0] = 0.0f;
            self->param[1] = 8.0f * Rand_RangeFloat(0.7f, 1.3f);
            self->param[2] = 0.3f;
            {
                PeriodTable periods = { { 30.0f, 45.0f, 60.0f, 75.0f } };
                if (self->flags[2] == 0) {
                    self->param[3] = 1.0f / (periods.v[self->flags[0]] + Rand_RangeFloat(-10.0f, 10.0f));
                } else {
                    self->param[3] = 1.0f / Rand_RangeFloat(70.0f, 80.0f);
                }
            }
            self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
            self->timers[0] = 90;
            self->flags[2] = 1;
            self->step++;
        case 1:
            break;
        }
        switch (self->finished) {
        case 1:
            DrawEffect_Free(self);
            return;
        case 2:
            self->state = 3;
            self->step = 0;
            break;
        case 3:
            self->state = 4;
            self->step = 0;
            break;
        }
        Vec3_Add_DestFirst(&self->pos, &self->offset, &self->origin);
        self->param[2] = self->param[2] + self->param[3];
        self->scale = self->param[1] * self->param[2];
        if (self->param[2] < 1.0f) {
            self->param[0] += 0.05f;
            if (1.0f < self->param[0]) {
                self->param[0] = 1.0f;
            }
        } else {
            self->param[0] = self->param[0] - 2.0f * self->param[3];
            if (self->param[0] < 0.0f) {
                self->param[0] = 0.0f;
                self->step = 0;
            }
        }
        break;
    case 2:
        switch (self->step) {
        case 0:
            self->step++;
        case 1:
            break;
        }
        self->param[0] -= 0.05f;
        if (self->param[0] < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        Vec3_Scale(0.9f, &self->vel, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->param[2] = 3.0f * self->param[3] + self->param[2];
        self->scale = self->param[1] * self->param[2];
        break;
    case 3:
        switch (self->step) {
        case 0:
            GetSpawnPosition(&self->vel, 0.0f, 0.0f, 0.0f);
            self->param[1] = 0.0f;
            self->param[2] = self->scale;
            self->param[3] = 0.017453289f * Rand_RangeFloat(-5.0f, 5.0f);
            if (self->flags[0] == 0) {
                self->flags[1] = 0;
            }
            self->step++;
        case 1:
            break;
        }
        self->param[1] += 0.04f;
        if (1.0f < self->param[1]) {
            DrawEffect_Free(self);
            return;
        }
        {
            Vec joint;
            KartDriver_GetJoint13_WorldPos(&joint, self->driver);
            Vec3_Subtract_DestFirst(&self->vel, &joint, &self->pos);
        }
        Vec3_Scale(self->param[1], &self->vel, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &self->vel);
        self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[3]);
        self->scale = self->param[2] * (1.0f - self->param[1]);
        self->param[0] += 0.03f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        break;
    case 4:
        switch (self->step) {
        case 0:
            Vec3_Subtract_DestFirst(&self->offset, &self->pos, V_(self->target, 0xA0));
            self->timers[0] = 30;
            self->step++;
        case 1:
            break;
        }
        if (Item_AdvanceTrackedHomingState(self->target, &self->offset, 1.0f) == 1 || self->timers[0] == 0) {
            self->param[0] -= 0.05f;
            if (self->param[0] < 0.0f) {
                self->slot.visible = 0;
                DrawEffect_Free(self);
                return;
            }
        }
        Vec3_Add_DestFirst(&self->pos, V_(self->target, 0xA0), &self->offset);
        break;
    }

    if (self->flags[1]) {
        d = (Vec3_DistanceSqrt(&self->pos, &lbl_805DF3D0.eye) - 40.0f) / 20.0f;
        if (1.0f < d) {
            d = 1.0f;
        }
        if (d < 0.0f) {
            d = 0.0f;
        }
        self->slot.alpha = self->param[0] * d;
    } else {
        self->slot.alpha = self->param[0];
    }
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

void DrawEffect_Cb_RalySmokeSpawner_4Wheel(DrawEffect *self)
{
    int i;

    for (i = 0; i < 4; i++) {
        DrawEffect *e = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_Cb_RalySmokeVariant_Tick);
        if (e != 0) {
            e->variant = (signed char)i;
            Vec3_Copy(&e->pos, &self->pos);
            e->scale = self->scale;
            e->driver = self->driver;
        }
    }
    DrawEffect_Free(self);
}

/* DrawEffect_Cb_RalySmokeVariant_Tick (0x800C80C0): smoke puff (resource
 * 0x70) on one of four joints (self->variant). It drifts along that joint's
 * direction in camera space, rides along with the kart's motion, and
 * shrinks away once its 10-frame hold runs out. */

void DrawEffect_Cb_RalySmokeVariant_Tick(DrawEffect *self)
{
    float inv[4][4];
    /* Local aggregate initializers supply the copied direction and joint tables. */
    DirTable dirs = {{
        {0.126f, 0.20099998f, 0.0f},
        {-0.182f, 0.20099998f, 0.0f},
        {-0.168f, -0.20100003f, 0.0f},
        {0.196f, -0.20100003f, 0.0f},
    }};
    Vec v;
    static const char lbl_8032A810[0x1C] = "raly_x_smoke__T_T_2_1_joint";
    static const char lbl_8032A82C[0x1C] = "raly_x_smoke__T_T_1_1_joint";
    static const char lbl_8032A848[0x1A] = "raly_x_smoke__T_T_4_joint";
    static const char lbl_8032A864[0x1A] = "raly_x_smoke__T_T_3_joint";

    JointTable joints = {{lbl_8032A810, lbl_8032A82C, lbl_8032A848, lbl_8032A864}};
    Vec cur;
    Vec delta;
    Vec local;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x70, 0);
        VfxSlot_ResolveJoint(&self->slot, joints.name[self->variant]);
        Vec3_Scale(self->scale, &self->offset, &dirs.v[self->variant]);
        Vec3_Copy(&self->origin, &self->pos);
        Vec3_Scale(10.0f, &self->vel, &dirs.v[self->variant]);
        self->slot.alpha = 1.0f;
        self->timers[0] = 10;
        self->param[0] = self->scale / 20.0f;
        if (self->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->kartPos, KartDriver_GetKartRootMtx(self->driver));
        }
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->scale = self->scale - self->param[0];
        if (self->scale < 0.0f) {
            self->slot.visible = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Vec3_Scale(0.8f, &self->vel, &self->vel);
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    if (self->driver != 0) {
        Mtx44_GetTranslation_RowMajor(&cur, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&delta, &cur, &self->kartPos);
        Vec3_Add_DestFirst(&self->origin, &self->origin, &delta);
        Vec3_Copy(&self->kartPos, &cur);
    }
    Mtx44_Inverse_GaussJordan(inv, lbl_805DF3D0.world);
    local = self->offset;
    Mtx44_TransformVec3(&v, lbl_805DF3D0.world, &local);
    Vec3_Subtract_DestFirst(&v, &v, &lbl_805DF3D0.eye);
    Vec3_Add_DestFirst(&self->pos, &self->origin, &v);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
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

/* ---- Effect_Res76_MatrixSource_Init (0x800C8038) ---- */
/* Binds resource 0x76 with its own matrix and hides it; the owner drives it. */

void Effect_Res76_MatrixSource_Init(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResource(&effect->slot, 0x76);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        effect->rot.z = lbl_806D555C;
        effect->param[0] = lbl_806D555C;
        effect->scale = lbl_806D5584;
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case 1:
        break;
    }
}

/* ---- VfxEffect_UpdateChildSpinMatrix_Helper (0x800C7F38) ---- */

void VfxEffect_UpdateChildSpinMatrix_Helper(DrawEffect *self, const void *matrix)
{
    float world[4][4];
    float spin[4][4];
    float pulse;

    if (self != 0) {
        self->rot.z = BuildOrientationFromYaw(0.17453289031982422f + self->rot.z);
        self->param[0] = BuildOrientationFromYaw(0.5235986709594727f + self->param[0]);
        pulse = (float)sin(self->param[0]);
        Mtx_TransposeToMtx44(world, matrix);
        Matrix4_Identity(spin);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, -3.2f, spin, spin);
        Matrix4_PreMultiplyRotZ(self->rot.z, spin, spin);
        Mtx44_Scale_Uniform(0.05f * pulse + 1.0f, spin, spin);
        Matrix4_Multiply(world, spin, world);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, world);
        Mtx44_GetTranslation_ColMajor(&self->pos, world);
        self->slot.visible = 1;
    }
}

/* ---- Effect_Res7Eor62_Variant_Init (0x800C7E8C) ---- */
/* Binds resource 0x7E or 0x62 by variant and hides it; the owner drives it. */

void Effect_Res7Eor62_Variant_Init(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) {
            VfxSlot_BindResourceEx(&effect->slot, 0x7E, 0);
            VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D55E4);
        } else {
            VfxSlot_BindResourceEx(&effect->slot, 0x62, 0);
            VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D5584);
        }
        effect->slot.visible = 0;
        effect->param[0] = lbl_806D555C;
        ++effect->state;
        break;
    case 1:
        break;
    }
}

/* ---- VfxEffect_UpdateChildVisScale_Helper (0x800C7D80) ---- */
/* Update the child effect fade, position, scale and visibility. */

void VfxEffect_UpdateChildVisScale_Helper(DrawEffect *self, const Vec *position,
                                        float scale, float alpha)
{
    if (self != 0) {
        if (self->flags[0] != 0) {
            self->param[0] += 0.05f;
            if (1.0f < self->param[0]) {
                self->param[0] = 1.0f;
            }
        } else {
            self->param[0] -= 0.1f;
            if (self->param[0] < 0.0f) {
                self->param[0] = 0.0f;
            }
        }
        Vec3_Copy(&self->pos, position);
        VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
        self->scale = scale;
        VfxSlot_SetScaleVec3(&self->slot, 2.0f * self->scale,
                            2.2f * self->scale, self->scale);
        self->slot.alpha = self->param[0] * alpha;
        self->slot.visible = 1;
    }
}

/* ---- Effect_Res5F_Init (0x800C7D14) ---- */
/* Binds resource 0x5F and hides it; the owner drives it. */

void Effect_Res5F_Init(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x5F, 0);
        effect->slot.visible = 0;
        ++effect->state;
        break;
    case 1:
        break;
    }
}

void VfxEffect_UpdateChildPosScaleAlpha_Helper(DrawEffect *self, const Vec *pos, float scale, float alpha)
{
    if (self != 0) {
        if (self->flags[1] && !self->flags[0]) {
            VfxSlot_SetAnimFrame(&self->slot, lbl_806D555C);
            self->slot.visible = 1;
            self->flags[1] = 0;
        }
        if ((signed char)self->slot.animDone == 1) {
            self->slot.visible = 0;
        }
        if (self->flags[0]) {
            self->slot.visible = 0;
        }
        Vec3_Copy(&self->pos, pos);
        VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
        self->scale = lbl_806D55DC * scale;
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
        self->slot.alpha = alpha;
    }
}

/* ---- Effect_KartJoint12_3Stage_Update (0x800C7918) ---- */
/* Three sprites (resources 0x5C..0x5E) following a point on the kart; each
 * runs its own two-stage scale and alpha curve over the effect's age. */

void Effect_KartJoint12_3Stage_Update(DrawEffect *effect) {
    int i;
    float matrix[4][4];
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 3; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                switch (i) {
                case 0: VfxSlot_BindResourceEx(&group->children[i]->slot, 0x5C, 0); break;
                case 1: VfxSlot_BindResourceEx(&group->children[i]->slot, 0x5D, 0); break;
                case 2: VfxSlot_BindResourceEx(&group->children[i]->slot, 0x5E, 0); break;
                }
            }
        }
        group->param[0] = lbl_806D555C;
        ++effect->state;
        break;
    case 1: break;
    }
    group->param[0] += lbl_806D5570;
    if (lbl_806D55D8 < group->param[0]) {
        DrawEffect_Free(group->children[0]); DrawEffect_Free(group->children[1]); DrawEffect_Free(group->children[2]);
        group->children[0] = 0; group->children[1] = 0; group->children[2] = 0;
        DrawEffect_Free(effect); return;
    }
    Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(group->driver));
    Mtx44_TransformVec3_ByValue(&effect->pos, matrix, group->offset);
    for (i = 0; i < 3; ++i) {
        updateChild(Effect_KartJoint12_3Stage_Update_data_8041A428[i], group, effect, i);
    }
}

/* ---- Effect_Explosion_Compound_Update (0x800C7658) ---- */
/* An explosion: spawns the two fireballs, the scorch, the shock ring and
 * the sparks; when the owner ends it, throws six pieces outwards. */

void Effect_Explosion_Compound_Update(DrawEffect *effect) {
    DrawEffect *child;
    int i;
    float angle;
    DrawEffect *piece;
    switch (effect->state) {
    case 0:
        for (i = 0; i < 2; ++i) {
            child = DrawEffect_SpawnDirect(Effect_Res77or78_Variant_Update);
            if (child) {
                child->variant = (unsigned char)i;
                Vec3_Copy(&child->pos, &effect->pos);
                child->scale = effect->scale;
                child->flags[0] = effect->flags[0];
            }
            if (i == 0) effect->children[0] = child;
        }
        child = DrawEffect_SpawnDirect(Effect_DriftExplosion_Res79_Update);
        if (child) {
            Vec3_Copy(&child->pos, &effect->pos);
            child->scale = effect->scale;
            child->flags[0] = effect->flags[0];
        }
        child = DrawEffect_SpawnDirect(Effect_DriftExplosion_Res7A_JointChain_Update);
        if (child) {
            Vec3_Copy(&child->pos, &effect->pos);
            child->scale = effect->scale;
            child->flags[0] = effect->flags[0];
        }
        if (!effect->flags[0]) {
            for (i = 0; i < 10; ++i) {
                child = DrawEffect_SpawnDirect(Effect_Spark_Res72_Update);
                if (child) {
                    Vec3_Copy(&child->pos, &effect->pos);
                    child->scale = effect->scale;
                    child->flags[0] = effect->flags[0];
                }
            }
        }
        ++effect->state;
    case 1:
        if (effect->finished) {
            if (effect->children[0]) effect->children[0]->finished = 1;
            effect->children[0] = 0;
            angle = lbl_806D555C;
            for (i = 0; i < 6; ++i) {
                piece = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
                if (piece) {
                    Vec offset;
                    GetSpawnPosition(&piece->vel, lbl_806D555C, lbl_806D555C, lbl_806D5584);
                    Vec2_RotateY(&piece->vel, &piece->vel,
                        BuildOrientationFromYaw(angle + lbl_806D5574 * Rand_RangeFloat(lbl_806D55C8, lbl_806D558C)));
                    Vec3_Scale(effect->scale * Rand_RangeFloat(lbl_806D55CC, lbl_806D55D0), &offset, &piece->vel);
                    Vec3_Add_DestFirst(&piece->pos, &effect->pos, &offset);
                    Vec3_Scale(effect->scale * Rand_RangeFloat(lbl_806D5570, lbl_806D5584), &piece->vel, &piece->vel);
                    if (!effect->flags[0]) piece->flags[1] = 4;
                    else piece->flags[1] = 2;
                    piece->flags[3] = 1;
                    GetSpawnPosition(&piece->offset, lbl_806D55B4, lbl_806D55B4, lbl_806D55B4);
                }
                angle = BuildOrientationFromYaw(lbl_806D55D4 + angle);
            }
            DrawEffect_Free(effect);
        }
        break;
    }
}

/* ---- Effect_Res77or78_Variant_Update (0x800C746C) ---- */
/* Fireball of an explosion: resource 0x77 (variant 0, waits for its owner)
 * or 0x78 (variant 1, nudged towards the camera). */

void Effect_Res77or78_Variant_Update(DrawEffect *effect) {
    Vec direction;
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) VfxSlot_BindResource(&effect->slot, 0x77);
        else VfxSlot_BindResource(&effect->slot, 0x78);
        VfxSlot_SetUVScroll(&effect->slot, lbl_806D555C, lbl_806D55C0);
        effect->param[0] = effect->scale;
        effect->param[1] = lbl_806D555C;
        effect->slot.alpha = 1.0f;
        if (effect->variant != 0) {
            Vec3_Subtract_DestFirst(&direction, &lbl_805DF3D0.eye, &effect->pos);
            Vec3_Scale(lbl_806D55B4 * (1.0f / Vec3_Magnitude_Wrapper(&direction)), &direction, &direction);
            Vec3_Add_DestFirst(&effect->pos, &effect->pos, &direction);
        }
        ++effect->state;
        /* fall through: the first growth step runs in the same update */
    case 1:
        effect->param[1] += lbl_806D5560;
        if (1.0f < effect->param[1]) {
            effect->param[1] = 1.0f;
            if (effect->finished != 0 || effect->variant != 0) ++effect->state;
        }
        break;
    case 2:
        if (effect->variant == 0) effect->slot.alpha -= lbl_806D55C4;
        else effect->slot.alpha -= lbl_806D55B4;
        if (effect->slot.alpha <= lbl_806D555C) {
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    effect->scale = lbl_806D556C * (effect->param[0] * effect->param[1]);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
}

/* ---- Effect_DriftExplosion_Res79_Update (0x800C7230) ---- */
/* Ground scorch of an explosion (resource 0x79): grows on the ground and fades. */

void Effect_DriftExplosion_Res79_Update(DrawEffect *effect) {
    float matrix[4][4];
    switch (effect->state) {
    case 0:
        VfxSlot_BindResource(&effect->slot, 0x79);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        ItemObject_GetGroundTypeAt(effect->pos, &effect->pos.y, 0);
        effect->rot.x = Item_ProbeForwardGroundPitch(effect->pos, lbl_806D555C, lbl_806D55A8, lbl_806D555C);
        effect->rot.z = Item_ProbeLateralGroundPitch(effect->pos, lbl_806D555C, lbl_806D55A8, lbl_806D555C);
        effect->pos.y += lbl_806D55AC;
        effect->param[0] = effect->scale;
        effect->param[1] = lbl_806D555C;
        effect->timers[0] = 5;
        ++effect->state;
        break;
    case 1: break;
    }
    if (!effect->timers[0]) {
        effect->slot.alpha -= lbl_806D55BC;
        if (effect->slot.alpha <= lbl_806D555C) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->param[1] += lbl_806D55B4;
    effect->scale = lbl_806D556C * (effect->param[0] * effect->param[1]);
    Matrix4_Identity(matrix);
    Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
    Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
    Mtx44_Translate(matrix, matrix, effect->pos);
    DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, matrix);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* ---- Effect_DriftExplosion_Res7A_JointChain_Update (0x800C6F94) ---- */
/* Ground shock ring of an explosion (resource 0x7A); it steps through a
 * chain of 15 joints while it grows, then fades. */

void Effect_DriftExplosion_Res7A_JointChain_Update(DrawEffect *effect) {
    float maximum;
    signed char oldJoint;
    switch (effect->state) {
    case 0: {
        float matrix[4][4];
        VfxSlot_BindResource(&effect->slot, 0x7A);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        ItemObject_GetGroundTypeAt(effect->pos, &effect->pos.y, 0);
        effect->rot.x = Item_ProbeForwardGroundPitch(effect->pos, lbl_806D555C, lbl_806D55A8, lbl_806D555C);
        effect->rot.z = Item_ProbeLateralGroundPitch(effect->pos, lbl_806D555C, lbl_806D55A8, lbl_806D555C);
        effect->pos.y += lbl_806D55AC;
        effect->scale = lbl_806D556C * effect->scale;
        Matrix4_Identity(matrix);
        Mtx44_Scale_Uniform(effect->scale, matrix, matrix);
        Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
        Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
        Mtx44_Translate(matrix, matrix, effect->pos);
        DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, matrix);
        effect->param[0] = lbl_806D555C;
        effect->flags[0] = -1;
        ++effect->state;
        break;
    }
    case 1: break;
    }
    maximum = 1.0f;
    effect->param[0] += lbl_806D55B0;
    if (maximum <= effect->param[0]) {
        effect->param[0] = maximum;
        effect->slot.alpha -= lbl_806D55B4;
        if (effect->slot.alpha <= lbl_806D555C) {
            DrawEffect_Free(effect);
            return;
        }
    }
    oldJoint = effect->flags[0];
    effect->flags[0] = (signed char)(lbl_806D55B8 * effect->param[0]);
    if ((unsigned int)effect->flags[0] >= 15U) effect->flags[0] = 14;
    if (oldJoint != effect->flags[0]) VfxSlot_ResolveJoint(&effect->slot, Effect_DriftExplosion_Res7A_JointChain_Update_data_8041A494[effect->flags[0]]);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* ---- Effect_Spark_Res72_Update (0x800C6DB4) ---- */
/* A spark (resource 0x72) thrown up by an explosion; it falls and fades. */

void Effect_Spark_Res72_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x72, 0);
        GetSpawnPosition(&effect->vel, lbl_806D555C,
            Rand_RangeFloat(lbl_806D556C, lbl_806D558C), lbl_806D555C);
        Vec2_RotateX(&effect->vel, &effect->vel,
            lbl_806D5574 * Rand_RangeFloat(lbl_806D555C, lbl_806D5590));
        Vec2_RotateY(&effect->vel, &effect->vel,
            lbl_806D5574 * Rand_RangeFloat(lbl_806D5594, lbl_806D5598));
        Vec3_Scale(effect->scale, &effect->vel, &effect->vel);
        effect->scale *= Rand_RangeFloat(lbl_806D556C, lbl_806D559C);
        VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
        effect->timers[0] = (signed char)Rand_RangeInt(30, 60);
        effect->slot.alpha = lbl_806D5584;
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (!effect->timers[0]) {
        effect->slot.alpha -= lbl_806D55A0;
        if (effect->slot.alpha < lbl_806D555C) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->vel.y -= lbl_806D55A4;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* ---- Effect_TwoChild_Res8F_Update (0x800C6CB0) ---- */
/* Parent of two sparks (resource 0x8F) and their looping sound. */

void Effect_TwoChild_Res8F_Update(DrawEffect *effect) {
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0:
        { int i; for (i = 0; i < 2; ++i) {
            group->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (group->children[i]) {
                VfxSlot_BindResourceEx(&group->children[i]->slot, 0x8F, 0);
                group->children[i]->slot.visible = 0;
            }
        } }
        group->flags[0] = -1;
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->finished) {
        DrawEffect_Free(group->children[0]);
        DrawEffect_Free(group->children[1]);
        group->children[0] = 0;
        group->children[1] = 0;
        if (group->flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0xBA, group->flags[0]);
            group->flags[0] = -1;
        }
        DrawEffect_Free(effect);
    }
}

/* ---- VfxEffect_UpdateTwoChildSpinAndSound_Helper (0x800C6A40) ---- */
/* Update two orbiting children and maintain their positional sound. */

void VfxEffect_UpdateTwoChildSpinAndSound_Helper(DrawEffect *self, const Vec *position, float scale, float alpha)
{
    if (self != 0) {
        DrawEffectLinks *group = (DrawEffectLinks *)&self->target;
        int i;
        float childScale;
        Vec3_Copy(&self->pos, position);
        group->param[0] = BuildOrientationFromYaw(0.26179933547973633f + group->param[0]);
        childScale = 0.2f * scale;
        for (i = 0; i < 2; i++) {
            if (group->children[i] != 0) {
                Vec3_Copy(&group->children[i]->pos, position);
                group->children[i]->pos.x += Rand_RangeFloat(-0.5f, 0.5f);
                group->children[i]->pos.y += Rand_RangeFloat(-0.5f, 0.5f);
                group->children[i]->pos.z += Rand_RangeFloat(-0.5f, 0.5f);
                if (i != 0) {
                    group->children[i]->rot.z = group->param[0];
                } else {
                    group->children[i]->rot.z = -group->param[0];
                }
                group->children[i]->scale = childScale;
                if (i != 0) {
                    float pulse = (float)sin(group->param[0]);
                    group->children[i]->scale *= 0.2f * pulse + 1.0f;
                } else {
                    float pulse = (float)sin(BuildOrientationFromYaw(1.570796012878418f + group->param[0]));
                    group->children[i]->scale *= 0.2f * pulse + 1.0f;
                }
                group->children[i]->slot.alpha = alpha;
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot, group->children[i]->pos);
                VfxSlot_SetRotationZ(group->children[i]->rot.z, &group->children[i]->slot);
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                group->children[i]->slot.visible = 1;
            }
        }
        if (group->flags[0] < 0) {
            group->flags[0] = SoundMgr_CountActiveSEInstances(0xBA);
            if (group->flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0xBA, self->pos, group->flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0xBA, self->pos, group->flags[0]);
        }
    }
}

/* ---- Effect_Burst_Res8F_Update (0x800C68A8) ---- */
/* A short-lived spark (resource 0x8F) flying off in a random direction. */

void Effect_Burst_Res8F_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x8F, 0);
        effect->timers[0] = Rand_RangeInt(2, 6);
        GetSpawnPosition(&effect->vel, lbl_806D555C, lbl_806D555C, lbl_806D5570);
        Vec2_RotateX(&effect->vel, &effect->vel, lbl_806D5574 * Rand_RangeFloatMax(lbl_806D5578));
        Vec2_RotateY(&effect->vel, &effect->vel, lbl_806D5574 * Rand_RangeFloatMax(lbl_806D5578));
        ++effect->state;
        break;
    case 1:
        break;
    }
    if (!effect->timers[0]) {
        DrawEffect_Free(effect);
        return;
    }
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    effect->rot.z = lbl_806D5574 * Rand_RangeFloatMax(lbl_806D5578);
    effect->scale = Rand_RangeFloat(lbl_806D5560, lbl_806D5570);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

void Effect_KartAttach_Res59_Update(DrawEffect *effect) {
    Vec position;
    if (effect->driver) Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetKartRootMtx(effect->driver));
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x59, 0);
        VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D5568);
        if (effect->driver) Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &position);
        effect->scale = lbl_806D556C;
        if (effect->variant) effect->timers[0] = 4;
        else effect->timers[0] = 0;
        effect->slot.visible = 0;
        ++effect->state;
    case 1:
        if (effect->timers[0] == 0) {
            effect->slot.visible = 1;
            VfxSlot_SetAnimFrame(&effect->slot, lbl_806D555C);
            ++effect->state;
        }
        break;
    case 2:
        if ((signed char)effect->slot.animDone == 1) {
            DrawEffect_Free(effect);
            break;
        }
        if (effect->driver) Vec3_Add_DestFirst(&effect->pos, &position, &effect->offset);
        VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
        VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
        break;
    }
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

void Effect_KartJoint15_Res7B_Update(DrawEffect *effect) {
    Vec root;
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->driver));
    switch (effect->state) {
    case 0: {
        Vec joint;
        VfxSlot_BindResource(&effect->slot, 0x7B);
        VfxSlot_SetAnimSpeed(&effect->slot, lbl_806D5550);
        effect->rot.x = lbl_806D5554;
        effect->scale *= lbl_806D5558;
        effect->param[0] = lbl_806D555C;
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(effect->driver, 15));
        effect->pos.y = lbl_806D5550 * KartFxParam_GetConst1p5(effect->driver) + joint.y;
        Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &root);
        effect->timers[0] = 5;
        ++effect->state;
        break;
    }
    case 1: break;
    }
    if (!effect->timers[0]) {
        effect->slot.alpha -= lbl_806D5560;
        if (effect->slot.alpha < lbl_806D555C) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->param[0] += lbl_806D5564;
    Vec3_Add_DestFirst(&effect->pos, &root, &effect->offset);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationXYZFromVec_ByValue(&effect->slot, effect->rot);
    VfxSlot_SetScaleVec3(&effect->slot, effect->scale, effect->scale * effect->param[0], effect->scale);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}
