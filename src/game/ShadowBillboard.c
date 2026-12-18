#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * playcamera.cpp of the original (the name in its own strings):
 * ShadowBillboard (matrix blend, setters, update/flash) and the play camera,
 * 0x8006178C..0x80064D28.
 * Tick uses native matrix and camera updates. PlayCamera_Init is the C++
 * constructor of clPlayCamera; its mangled name and the member dtors are
 * bridged to the C symbols via tools/extab_user_renames.json.
 * The TU owns .rodata 0x802EE320..0x802EE510 (camera table, lerp weights,
 * zero vectors, "playcamera.cpp"), addressed as one pooled base, and its
 * constants in .sdata2 0x806D2B68..0x806D2C18 (-rostr: "cobj.h" and "cobj"
 * lie among the floats).
 * Built with -sym on: Mtx34_Orthonormalize comes from a header, so it is
 * generated first (first extab entry) while its text goes to the header's
 * .text after this file's.
 */

/* .rodata 0x802EE320..0x802EE50B: play camera tables */
extern const float ShadowBillboard_rodata_802EE320[13][2][4] = {
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 57.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 60.0f, 10.0f}},
    {{18.0f, 25.0f, 50.0f, 10.0f}, {18.0f, 30.0f, 55.0f, 10.0f}},
};
extern const float lbl_802EE4C0[3] = {1.0f, 0.7f, 0.9f};
extern const float ShadowBillboard_LerpMtx4x4_rodata_802EE4CC[3] = {0.075f, 0.075f, 0.075f};
#define sCamTable ShadowBillboard_rodata_802EE320

#include "game/MathInline.h"

#include "game/types/ShadowBillboard.h"

/* The file's first functions, 0x8006178C..0x8006181C: the destructors of
 * the camera's shake and spin members, and the setter CarObject calls on
 * its camera (CoinJumpFlasher_Toggle). */
extern unsigned char g_finalLapCoinJumpEnabled;

#pragma cplusplus on
struct PCSpin {
    unsigned char on;
    float b0;
    float b4;
    PCSpin() : on(0), b0(0.0f), b4(0.0f) {}
    ~PCSpin();
};

struct PCShake {
    int timer;
    int fieldBC;
    Vec3f offset;
    PCShake() : timer(0), fieldBC(0) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    }
    ~PCShake();
};

#pragma exceptions on
PCShake::~PCShake() {}

PCSpin::~PCSpin() {}
#pragma exceptions reset
#pragma cplusplus reset

void FinalLapCoinJump_SetEnable(ShadowBillboard *sb, int enabled)
{
    sb->flag18 = enabled;
    sb->flag19 = 1;
    g_finalLapCoinJumpEnabled = sb->flag18;
}

/* Shake, spin and angle helpers. They are ordinary (not `inline`) functions:
 * the compiler expands them into their callers by itself and still generates
 * a copy of each one here, which the linker then drops because nobody calls
 * it. Those copies are what puts 0.5, 1.0, -1.0, 0.0, 0.1 and the
 * degree-to-radian factor at the head of the file's constants
 * (.sdata2 0x806D2B68..0x806D2B88), in front of the ones of
 * ShadowBillboard_LerpMtx4x4. */
void *GetCourseScene3D(void);
float *CObj_GetViewMatrix_Cached(void *scene);

unsigned char SBShake_IsActive(const SBShake *sh) {
    return sh->timer > 0;
}

void SBShake_SetFromView(SBShake *sh, float dir) {
    void *scene = GetCourseScene3D();
    if (scene != 0) {
        float *m = CObj_GetViewMatrix_Cached(scene);
        sh->offset.x = 0.5f * (m[0] * dir);
        sh->offset.y = 0.5f * (m[4] * dir);
        sh->offset.z = 0.5f * (m[8] * dir);
    }
}

void SBShake_Step(SBShake *sh) {
    sh->timer--;
    if ((sh->timer & 3) <= 1) {
        SBShake_SetFromView(sh, 1.0f);
    } else {
        SBShake_SetFromView(sh, -1.0f);
    }
    if (SBShake_IsActive(sh) == 1) {
        sh->timer = 0;
        sh->fieldBC = 0;
        sh->offset.x = 0.0f;
        sh->offset.y = 0.0f;
        sh->offset.z = 0.0f;
    }
}

void SBSpin_Start(ShadowBillboard *sb) {
    sb->spinFlash = 0;
    sb->spinB0 = 0.0f;
    sb->spinB4 = 0.0f;
    sb->spinFlash = 1;
    sb->spinB0 = 0.1f;
}

float SB_Radians(float degrees) {
    return 0.017453292519943295 * degrees;
}

/* Matrix blend toward a target, 0x8006181C..0x80061918. */

#include "game/MathInline.h"

#include "game/types/ShadowBillboard.h"


float Saturate_Double(float v, float lo, float hi);
void Mtx34_Orthonormalize(float (*m)[4]);

static inline void CopyPosition(Vec3f *dst, const Vec3f *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void LerpRow(ShadowBillboard *sb, const float *target, float t, float scale, int row)
{
    int j;
    for (j = 0; j < 3; j++) {
        int k = row + j;
        sb->camMtx[k] += t * (scale * (target[k] - sb->camMtx[k]));
    }
}

#pragma exceptions on

void ShadowBillboard_LerpMtx4x4(ShadowBillboard *sb, const float *target, float t)
{
    int i;

    t = Saturate_Double(70.0f * t, 0.6f, 1.0f);
    for (i = 0; i < 3; i++) {
        int row = i * 4;
        LerpRow(sb, target, t, ShadowBillboard_LerpMtx4x4_rodata_802EE4CC[i], row);
    }
    Mtx34_Orthonormalize((float (*)[4])sb->camMtx);
    CopyPosition((Vec3f *)(sb->camMtx + 12), (const Vec3f *)(target + 12));
}

#pragma exceptions reset

/* Small setters, 0x80061918..0x80061954. */

#include "game/types/ShadowBillboardSrc.h"

float Saturate_Double(float v, float lo, float hi);
void *GetCourseScene3D(void);
void CObj_GetEyePosition(void *scene, Vec3f *out);

void ShadowBillboard_SetField0xA4(ShadowBillboard *sb, float value)
{
    sb->heightA4 = value;
}

int ShadowBillboard_IsRenderReady(ShadowBillboard *sb)
{
    return sb->introFade > 0.0f;
}

void ShadowBillboard_SetVec3At0x70(ShadowBillboard *sb, const Vec3f *v)
{
    sb->vec70.x = v->x;
    sb->vec70.y = v->y;
    sb->vec70.z = v->z;
}


#include "game/ShadowBillboardPrivate.h"
#include "game/singleton.h"


typedef struct PlayCamera {
    unsigned char pad00[0x5C];
    void *buffer; /* 0x5C */
} PlayCamera;

extern void *g_screenEffect; /* camera effect singleton */

void *GetCourseScene3D(void);
void CObj_GetEyePosition(void *scene, Vec3f *out);
void CameraEffect_Apply(void *effect, float value, int kind);
void MemoryManager_TimedFree(void *p);

/* --- extern decls: branch callees (bl/b targets) --- */
/* Open prototype (`extern void Foo();`) accepts any call signature; */
/* refine if the real prototype matters for header consumers. */
void CObj_ApplyViewport(void *cobj, Vec3f *pos);
float *CObj_GetViewMatrix_Cached(void *scene);
void CObj_LinePath_Step(void *cobj, float (*m)[4], float a, float b, float c);
void CObj_LoadIntoGX(void *cobj, Vec3f *pos);
void CObj_SetWorldMatrix(void *cobj, float (*m)[4]);
float FAbs_FloatAsDouble(float x);
void *MemoryManager_AllocTagged(unsigned int size, const char *file, int line);
void Mtx4x4_TransposeTo4x3(const float *src, float (*dst)[4]);
unsigned int PSMTXInverse(float (*src)[4], float (*dst)[4]);
void PSMTXMultVec(float (*m)[4], Vec3f *src, Vec3f *dst);
void ShadowBillboard_LerpMtx4x4(struct ShadowBillboard *sb, const float *target, float t);
void ShadowBillboard_SetEffectParams(void *fx, int kind, float a, float b, float c, float d);
unsigned char Terrain_GetGroundHeightWithPenetration(Vec3f *pos, float *out, void *a, void *b, float range);
void Vec3_Copy(Vec3f *dst, const Vec3f *src);
void Vec3_Lerp(Vec3f *out, const Vec3f *a, const Vec3f *b, float t);
void __assert(const char *file, int line, const char *expr);
double cos(double x);
double sin(double x);

/* --- extern decls: sda21-referenced data --- */
extern unsigned int g_ccClass;
extern unsigned int g_cupId;
extern unsigned int g_gameMode;
extern unsigned int g_longRoundFlag;
extern unsigned int g_reverseRoundFlag;
extern unsigned int g_roundIndex;
unsigned int PlayCamera_Init_data_806CEEF0 = 0x42;

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */

/* --- function index (from 0x80061954; 14 fns in the unit) ---
 * [  0] 0x80061954 size:0x134   global ShadowBillboard_SetField0x6CAndComputeAxis
 * [  1] 0x80061A88 size:0x1E14  global ShadowBillboard_Tick
 * [  2] 0x8006389C size:0x5B4   global ShadowBillboard_StepSimple
 * [  3] 0x80063E50 size:0x8     global ShadowBillboard_SetTargetSaturation
 * [  4] 0x80063E58 size:0x88    global ShadowBillboard_TriggerSpinFlash
 * [  5] 0x80063EE0 size:0x28    global ShadowBillboard_BeginFadeCleanup
 * [  6] 0x80063F08 size:0x28    global ShadowBillboard_BeginBoostScale
 * [  7] 0x80063F30 size:0x380   global Camera_RotateByYaw
 * [  8] 0x800642B0 size:0x5C    global PlayCamera_Dtor
 * [  9] 0x8006430C size:0x614   global PlayCamera_Init
 * [ 10] 0x80064920 size:0x3B4   global Mtx34_Orthonormalize
 */

/* per-course play camera overrides (0x7C-byte entries) */
#include "game/types/PCCourseCamEntry.h"

static PCCourseCamEntry g_pcCourseCams[66] = {
    { 2, 7, -1, 1, { { { -566.798f, 1484.82f, -2448.51f }, { -528.91f, 1481.91f, -2458.75f }, { -490.68f, 1462.52f, -2208.69f } }, { { 159.4f, 1490.36f, -8958.8f }, { 122.48f, 1452.02f, -8984.71f }, { 137.563f, 1063.95f, -10186.7f } }, { { -6520.81f, 1588.26f, -12635.7f }, { -6571.2f, 1604.42f, -12609.2f }, { -6407.16f, 1540.56f, -11818.2f } } } },
    { -1, 1, -1, 0, { { { 17.491f, 10.5353f, 1150.77f }, { -6.038f, 10.5353f, 1166.6f }, { 3.9315f, 10.5353f, 1469.68f } }, { { 1588.11f, 185.98f, -1775.45f }, { 1554.35f, 185.978f, -1758.19f }, { 1497.1f, 61.2688f, -138.283f } }, { { 997.312f, 144.686f, 2199.95f }, { 966.273f, 152.854f, 2247.81f }, { 123.74f, 127.184f, 2104.31f } } } },
    { -1, 1, -1, 2, { { { 17.491f, 10.5353f, 1150.77f }, { -6.038f, 10.5353f, 1166.6f }, { 3.9315f, 10.5353f, 1469.68f } }, { { 1588.11f, 185.983f, -1775.45f }, { 1554.35f, 185.9783f, -1758.19f }, { 1497.1f, 61.2688f, -138.283f } }, { { 997.312f, 144.686f, 2199.95f }, { 966.273f, 152.854f, 2247.81f }, { 123.74f, 127.184f, 2104.31f } } } },
    { -1, 1, -1, 6, { { { 17.491f, 10.5353f, 1150.77f }, { -6.038f, 10.5353f, 1166.6f }, { 3.9315f, 10.5353f, 1469.68f } }, { { 1588.11f, 185.983f, -1775.45f }, { 1554.35f, 185.9783f, -1758.19f }, { 1497.1f, 61.2688f, -138.283f } }, { { 997.312f, 144.686f, 2199.95f }, { 966.273f, 152.854f, 2247.81f }, { 123.74f, 127.184f, 2104.31f } } } },
    { -1, 1, -1, 1, { { { 17.491f, 10.5353f, 1150.77f }, { -6.038f, 10.5353f, 1166.6f }, { 3.9315f, 10.5353f, 1469.68f } }, { { -299.45f, 278.187f, -2048.45f }, { -316.24f, 278.187f, -2066.52f }, { 777.236f, -159.48f, -3984.78f } }, { { 2613.23f, -204.12f, -3807.92f }, { 2631.74f, -186.81f, -3816.95f }, { 2813.73f, -233.43f, -2530.89f } } } },
    { -1, 1, -1, 3, { { { 17.491f, 10.5353f, 1150.77f }, { -6.038f, 10.5353f, 1166.6f }, { 3.9315f, 10.5353f, 1469.68f } }, { { -299.45f, 278.187f, -2048.45f }, { -316.24f, 278.187f, -2066.52f }, { 777.236f, -159.48f, -3984.78f } }, { { 2613.23f, -204.12f, -3807.92f }, { 2631.74f, -186.81f, -3816.95f }, { 2813.73f, -233.43f, -2530.89f } } } },
    { -1, 1, -1, 7, { { { 17.491f, 10.5353f, 1150.77f }, { -6.038f, 10.5353f, 1166.6f }, { 3.9315f, 10.5353f, 1469.68f } }, { { -299.45f, 278.187f, -2048.45f }, { -316.24f, 278.187f, -2066.52f }, { 777.236f, -159.48f, -3984.78f } }, { { 2613.23f, -204.12f, -3807.92f }, { 2631.74f, -186.81f, -3816.95f }, { 2813.73f, -233.43f, -2530.89f } } } },
    { -1, 1, -1, 4, { { { 14.468f, -4.2195f, 81.236f }, { 12.05f, -4.2195f, 70.7858f }, { -0.509f, -14.589f, -227.574f } }, { { 123.571f, 141.0f, 2175.79f }, { 140.372f, 153.73f, 2209.987f }, { 965.105f, 125.72f, 2101.984f } }, { { 7.9862f, 118.015f, -1599.21f }, { 43.6396f, 118.015f, -1601.14f }, { 181.419f, 133.361f, -594.53f } } } },
    { -1, 1, -1, 5, { { { 14.468f, -4.2195f, 81.236f }, { 12.05f, -4.2195f, 70.7858f }, { -0.509f, -14.589f, -227.574f } }, { { 2063.99f, -159.06f, -701.322f }, { 2095.46f, -159.06f, -703.244f }, { 2456.82f, -191.24f, -2375.3f } }, { { 1224.67f, -187.18f, -4057.41f }, { 1184.32f, -173.22f, -4047.32f }, { 105.989f, 66.2052f, -2450.31f } } } },
    { -1, 2, -1, 0, { { { -22.4675f, 17.4453f, 534.4074f }, { 0.4697f, 17.4453f, 523.4528f }, { -0.194f, 4.5379f, 799.1469f } }, { { 54.5883f, 59.7126f, -1968.1f }, { 76.9773f, 59.7126f, -1997.74f }, { 786.0294f, 31.7772f, -1836.37f } }, { { 947.0261f, 11.7997f, -382.648f }, { 921.9588f, 11.7997f, -366.966f }, { 774.892f, 15.4815f, 1003.109f } } } },
    { -1, 2, -1, 2, { { { -22.4675f, 17.4453f, 534.4074f }, { 0.4697f, 17.4453f, 523.4528f }, { -0.194f, 4.5379f, 799.1469f } }, { { 54.5883f, 59.7126f, -1968.1f }, { 76.9773f, 59.7126f, -1997.74f }, { 786.0294f, 31.7772f, -1836.37f } }, { { 947.0261f, 11.7997f, -382.648f }, { 921.9588f, 11.7997f, -366.966f }, { 774.892f, 15.4815f, 1003.109f } } } },
    { -1, 2, -1, 6, { { { -22.4675f, 17.4453f, 534.4074f }, { 0.4697f, 17.4453f, 523.4528f }, { -0.194f, 4.5379f, 799.1469f } }, { { 54.5883f, 59.7126f, -1968.1f }, { 76.9773f, 59.7126f, -1997.74f }, { 786.0294f, 31.7772f, -1836.37f } }, { { 947.0261f, 11.7997f, -382.648f }, { 921.9588f, 11.7997f, -366.966f }, { 774.892f, 15.4815f, 1003.109f } } } },
    { -1, 2, -1, 1, { { { -22.4675f, 17.4453f, 534.4074f }, { 0.4697f, 17.4453f, 523.4528f }, { -0.194f, 4.5379f, 799.1469f } }, { { -892.584f, 35.2766f, -1436.64f }, { -883.079f, 19.9332f, -1418.96f }, { -2415.33f, 178.5863f, -1829.02f } }, { { -3904.33f, 222.174f, -2893.48f }, { -3934.69f, 222.174f, -2935.23f }, { -4580.97f, 149.9458f, -2386.63f } } } },
    { -1, 2, -1, 3, { { { -22.4675f, 17.4453f, 534.4074f }, { 0.4697f, 17.4453f, 523.4528f }, { -0.194f, 4.5379f, 799.1469f } }, { { -892.584f, 35.2766f, -1436.64f }, { -883.079f, 19.9332f, -1418.96f }, { -2415.33f, 178.5863f, -1829.02f } }, { { -3904.33f, 222.174f, -2893.48f }, { -3934.69f, 222.174f, -2935.23f }, { -4580.97f, 149.9458f, -2386.63f } } } },
    { -1, 2, -1, 7, { { { -22.4675f, 17.4453f, 534.4074f }, { 0.4697f, 17.4453f, 523.4528f }, { -0.194f, 4.5379f, 799.1469f } }, { { -892.584f, 35.2766f, -1436.64f }, { -883.079f, 19.9332f, -1418.96f }, { -2415.33f, 178.5863f, -1829.02f } }, { { -3904.33f, 222.174f, -2893.48f }, { -3934.69f, 222.174f, -2935.23f }, { -4580.97f, 149.9458f, -2386.63f } } } },
    { -1, 2, -1, 4, { { { -7.0493f, 25.4656f, 67.1244f }, { 17.3911f, 25.4656f, 58.4025f }, { -6.6167f, 11.1427f, -239.272f } }, { { 757.686f, 46.1157f, 1648.07f }, { 780.111f, 46.1157f, 1651.824f }, { 984.018f, 46.1157f, 364.8784f } }, { { -106.22f, 47.9091f, -1633.43f }, { -76.555f, 47.9091f, -1634.72f }, { -17.171f, 47.9091f, 66.23411f } } } },
    { -1, 2, -1, 5, { { { -7.0493f, 25.4656f, 67.1244f }, { 17.3911f, 25.4656f, 58.4025f }, { -6.6167f, 11.1427f, -239.272f } }, { { 266.698f, -31.715f, 52.4145f }, { 281.931f, -31.715f, 16.52964f }, { -239.62f, -52.219f, -183.679f } }, { { -1286.3f, 202.165f, -464.175f }, { -1371.4f, 202.365f, -403.6f }, { -1933.6f, 224.165f, -1460.68f } } } },
    { -1, 3, -1, 0, { { { 16.62884f, 36.9294f, -387.69f }, { 7.537506f, 26.9294f, -387.53f }, { 16.62884f, 9.5497f, -127.13f } }, { { -279.83f, 85.008f, -1672.52f }, { -218.74f, 85.008f, -1644.03f }, { -45.67f, 232.62f, -2094.9f } }, { { 838.082f, 475.074f, -3209.12f }, { 586.434f, 503.196f, -3360.78f }, { 1011.26f, 484.11f, -3016.75f } } } },
    { -1, 3, -1, 2, { { { 16.62884f, 36.9294f, -387.69f }, { 7.537506f, 26.9294f, -387.53f }, { 16.62884f, 9.5497f, -127.13f } }, { { -279.83f, 85.008f, -1672.52f }, { -218.74f, 85.008f, -1644.03f }, { -45.67f, 232.62f, -2094.9f } }, { { 838.082f, 475.074f, -3209.12f }, { 586.434f, 503.196f, -3360.78f }, { 1011.26f, 484.11f, -3016.75f } } } },
    { -1, 3, -1, 6, { { { 16.62884f, 36.9294f, -387.69f }, { 7.537506f, 26.9294f, -387.53f }, { 16.62884f, 9.5497f, -127.13f } }, { { -279.83f, 85.008f, -1672.52f }, { -218.74f, 85.008f, -1644.03f }, { -45.67f, 232.62f, -2094.9f } }, { { 838.082f, 475.074f, -3209.12f }, { 586.434f, 503.196f, -3360.78f }, { 1011.26f, 484.11f, -3016.75f } } } },
    { -1, 3, -1, 1, { { { 16.62884f, 36.9294f, -387.69f }, { 7.537506f, 26.9294f, -387.53f }, { 16.62884f, 9.5497f, -127.13f } }, { { 288.277f, 464.661f, -3415.35f }, { 422.213f, 463.588f, -3308.71f }, { 609.807f, 477.048f, -3265.39f } }, { { 1890.75f, 489.321f, -3295.78f }, { 1890.75f, 489.321f, -3330.7f }, { 2390.54f, 419.056f, -3313.21f } } } },
    { -1, 3, -1, 3, { { { 16.62884f, 36.9294f, -387.69f }, { 7.537506f, 26.9294f, -387.53f }, { 16.62884f, 9.5497f, -127.13f } }, { { 288.277f, 464.661f, -3415.35f }, { 422.213f, 463.588f, -3308.71f }, { 609.807f, 477.048f, -3265.39f } }, { { 1890.75f, 489.321f, -3295.78f }, { 1890.75f, 489.321f, -3330.7f }, { 2390.54f, 419.056f, -3313.21f } } } },
    { -1, 3, -1, 7, { { { 16.62884f, 36.9294f, -387.69f }, { 7.537506f, 26.9294f, -387.53f }, { 16.62884f, 9.5497f, -127.13f } }, { { 288.277f, 464.661f, -3415.35f }, { 422.213f, 463.588f, -3308.71f }, { 609.807f, 477.048f, -3265.39f } }, { { 1890.75f, 489.321f, -3295.78f }, { 1890.75f, 489.321f, -3330.7f }, { 2390.54f, 419.056f, -3313.21f } } } },
    { -1, 3, -1, 4, { { { 6.45368f, 28.5772f, -545.443f }, { -12.033f, 27.9502f, -555.066f }, { 6.42743f, 9.46946f, -818.776f } }, { { 681.919f, 119.151f, 726.232f }, { 633.923f, 119.151f, 710.172f }, { 964.65f, 272.263f, -198.462f } }, { { -555.667f, 289.199f, -3907.598f }, { -664.203f, 289.199f, -3881.531f }, { -680.256f, 310.609f, -4187.36f } } } },
    { -1, 3, -1, 5, { { { 6.45368f, 28.5772f, -545.443f }, { -12.033f, 27.9502f, -555.066f }, { 6.42743f, 9.46946f, -818.776f } }, { { 746.991f, 164.391f, 1009.865f }, { 782.455f, 158.951f, 935.6263f }, { 1832.875f, 55.1102f, -114.59f } }, { { 2215.499f, 20.0f, -1463.36f }, { 2162.566f, 20.0f, -1493.31f }, { 2761.1f, 20.0f, -2489.3f } } } },
    { -1, 4, -1, 0, { { { 4.113615f, 24.3953f, -1106.86f }, { -11.148f, 24.3953f, -1106.99f }, { -6.06059f, 9.11681f, -815.439f } }, { { -1385.08f, 327.265f, -6984.42f }, { -1394.05f, 327.265f, -7009.76f }, { -2841.66f, 489.14f, -6482.85f } }, { { -3789.75f, 326.498f, -4778.09f }, { -3870.77f, 326.498f, -4770.35f }, { -3604.76f, 305.857f, -3609.83f } } } },
    { -1, 4, -1, 2, { { { 4.113615f, 24.3953f, -1106.86f }, { -11.148f, 24.3953f, -1106.99f }, { -6.06059f, 9.11681f, -815.439f } }, { { -1385.08f, 327.265f, -6984.42f }, { -1394.05f, 327.265f, -7009.76f }, { -2841.66f, 489.14f, -6482.85f } }, { { -3789.75f, 326.498f, -4778.09f }, { -3870.77f, 326.498f, -4770.35f }, { -3604.76f, 305.857f, -3609.83f } } } },
    { -1, 4, -1, 6, { { { 4.113615f, 24.3953f, -1106.86f }, { -11.148f, 24.3953f, -1106.99f }, { -6.06059f, 9.11681f, -815.439f } }, { { -1385.08f, 327.265f, -6984.42f }, { -1394.05f, 327.265f, -7009.76f }, { -2841.66f, 489.14f, -6482.85f } }, { { -3789.75f, 326.498f, -4778.09f }, { -3870.77f, 326.498f, -4770.35f }, { -3604.76f, 305.857f, -3609.83f } } } },
    { -1, 4, -1, 1, { { { -3870.57f, 334.408f, -4058.18f }, { -3828.36f, 320.353f, -4059.16f }, { -3863.51f, 313.322f, -4460.56f } }, { { -2357.68f, 128.068f, 0.107523f }, { -2488.98f, 132.673f, 67.01757f }, { -1169.59f, 86.5826f, 20.95463f } }, { { 10340.05f, 54.2131f, -1143.44f }, { 10364.55f, 85.7849f, -1234.92f }, { 8609.366f, 22.6322f, -1672.42f } } } },
    { -1, 4, -1, 3, { { { -3870.57f, 334.408f, -4058.18f }, { -3828.36f, 320.353f, -4059.16f }, { -3863.51f, 313.322f, -4460.56f } }, { { -2357.68f, 128.068f, 0.107523f }, { -2488.98f, 132.673f, 67.01757f }, { -1169.59f, 86.5826f, 20.95463f } }, { { 10340.05f, 54.2131f, -1143.44f }, { 10364.55f, 85.7849f, -1234.92f }, { 8609.366f, 22.6322f, -1672.42f } } } },
    { -1, 4, -1, 7, { { { -3870.57f, 334.408f, -4058.18f }, { -3828.36f, 320.353f, -4059.16f }, { -3863.51f, 313.322f, -4460.56f } }, { { -2357.68f, 128.068f, 0.107523f }, { -2488.98f, 132.673f, 67.01757f }, { -1169.59f, 86.5826f, 20.95463f } }, { { 10340.05f, 54.2131f, -1143.44f }, { 10364.55f, 85.7849f, -1234.92f }, { 8609.366f, 22.6322f, -1672.42f } } } },
    { -1, 4, -1, 4, { { { -21.3496f, 26.485f, -1762.43f }, { -0.00818f, 26.485f, -1759.01f }, { 5.364706f, 5.07585f, -2067.51f } }, { { 188.294f, 20.0f, -549.425f }, { 196.451f, 20.0f, -541.953f }, { -235.894f, 20.0f, -78.2371f } }, { { -1827.76f, 115.215f, -2241.51f }, { -1805.89f, 115.215f, -2291.88f }, { -3259.76f, 448.418f, -2879.12f } } } },
    { -1, 4, -1, 5, { { { -3711.04f, 308.271f, -3460.64f }, { -3716.5f, 306.809f, -3430.13f }, { -3616.5f, 277.811f, -3212.55f } }, { { -3906.8f, 326.76f, -4640.72f }, { -3921.0f, 324.98f, -4537.74f }, { -3872.43f, 331.069f, -4885.28f } }, { { 9961.784f, 35.332f, -8027.71f }, { 9907.119f, 51.998f, -7948.35f }, { 9474.782f, 247.999f, -6924.84f } } } },
    { -1, 5, -1, 0, { { { -1128.01f, 26.2787f, 939.438f }, { -1171.55f, 26.2787f, 941.719f }, { -1133.47f, 9.9016f, 1251.96f } }, { { -1182.11f, 20.0f, -953.542f }, { -1161.6f, 37.507f, -997.763f }, { -1055.21f, 90.9278f, -1754.45f } }, { { 1562.933f, 20.0f, -1598.48f }, { 1595.393f, 43.2722f, -1611.48f }, { 1834.223f, 20.0f, -989.149f } } } },
    { -1, 5, -1, 2, { { { -1128.01f, 26.2787f, 939.438f }, { -1171.55f, 26.2787f, 941.719f }, { -1133.47f, 9.9016f, 1251.96f } }, { { -1182.11f, 20.0f, -953.542f }, { -1161.6f, 37.507f, -997.763f }, { -1055.21f, 90.9278f, -1754.45f } }, { { 1562.933f, 20.0f, -1598.48f }, { 1595.393f, 43.2722f, -1611.48f }, { 1834.223f, 20.0f, -989.149f } } } },
    { -1, 5, -1, 6, { { { -1128.01f, 26.2787f, 939.438f }, { -1171.55f, 26.2787f, 941.719f }, { -1133.47f, 9.9016f, 1251.96f } }, { { -1182.11f, 20.0f, -953.542f }, { -1161.6f, 37.507f, -997.763f }, { -1055.21f, 90.9278f, -1754.45f } }, { { 1562.933f, 20.0f, -1598.48f }, { 1595.393f, 43.2722f, -1611.48f }, { 1834.223f, 20.0f, -989.149f } } } },
    { -1, 5, -1, 1, { { { -1128.01f, 26.2787f, 939.438f }, { -1171.55f, 26.2787f, 941.719f }, { -1133.47f, 9.9016f, 1251.96f } }, { { 699.783f, 86.884f, -2092.96f }, { 816.878f, 32.685f, -2085.43f }, { 852.333f, 50.4105f, -2591.89f } }, { { 2647.142f, 151.644f, -2505.2f }, { 2603.683f, 129.957f, -2505.49f }, { 2668.711f, 151.644f, -1262.38f } } } },
    { -1, 5, -1, 3, { { { -1128.01f, 26.2787f, 939.438f }, { -1171.55f, 26.2787f, 941.719f }, { -1133.47f, 9.9016f, 1251.96f } }, { { 699.783f, 86.884f, -2092.96f }, { 816.878f, 32.685f, -2085.43f }, { 852.333f, 50.4105f, -2591.89f } }, { { 2647.142f, 151.644f, -2505.2f }, { 2603.683f, 129.957f, -2505.49f }, { 2668.711f, 151.644f, -1262.38f } } } },
    { -1, 5, -1, 7, { { { -1128.01f, 26.2787f, 939.438f }, { -1171.55f, 26.2787f, 941.719f }, { -1133.47f, 9.9016f, 1251.96f } }, { { 699.783f, 86.884f, -2092.96f }, { 816.878f, 32.685f, -2085.43f }, { 852.333f, 50.4105f, -2591.89f } }, { { 2647.142f, 151.644f, -2505.2f }, { 2603.683f, 129.957f, -2505.49f }, { 2668.711f, 151.644f, -1262.38f } } } },
    { -1, 5, -1, 4, { { { -1170.31f, 25.294f, 797.51f }, { -1130.51f, 25.294f, 797.51f }, { -1150.41f, 15.34f, 590.251f } }, { { 69.844f, 74.212f, 1734.393f }, { 44.025f, 105.26f, 1863.824f }, { 616.772f, 43.0807f, 1966.61f } }, { { 1180.9f, 240.242f, 532.31f }, { 1175.78f, 240.242f, 574.085f }, { 580.06f, 101.031f, 479.755f } } } },
    { -1, 5, -1, 5, { { { -1170.31f, 25.294f, 797.51f }, { -1130.51f, 25.294f, 797.51f }, { -1150.41f, 15.34f, 590.251f } }, { { -217.597f, 150.112f, 1938.24f }, { -93.342f, 116.782f, 1885.939f }, { 386.741f, 150.112f, 2273.284f } }, { { -327.49f, 211.842f, -1498.14f }, { -235.31f, 102.474f, -1558.01f }, { -783.34f, 61.139f, -2125.51f } } } },
    { -1, 6, -1, 0, { { { 5015.838f, 30.0322f, 1234.38f }, { 4992.103f, 25.329f, 1278.485f }, { 4996.21f, 0.457f, 1515.151f } }, { { -6019.13f, 616.5f, -2462.53f }, { -6154.3f, 562.51f, -2422.2f }, { -5840.87f, 394.58f, -1879.28f } }, { { -3966.05f, 89.863f, 48.188f }, { -3874.35f, 112.801f, 50.39f }, { -3943.11f, 66.919f, 1362.789f } } } },
    { -1, 6, -1, 2, { { { 5015.838f, 30.0322f, 1234.38f }, { 4992.103f, 25.329f, 1278.485f }, { 4996.21f, 0.457f, 1515.151f } }, { { -5838.93f, 76.228f, -1973.47f }, { -5838.41f, 136.418f, -1973.5f }, { -4690.68f, 96.293f, -2033.63f } }, { { -3966.05f, 89.863f, 48.188f }, { -3874.35f, 112.801f, 50.39f }, { -3943.11f, 66.919f, 1362.789f } } } },
    { -1, 6, -1, 6, { { { 5015.838f, 30.0322f, 1234.38f }, { 4992.103f, 25.329f, 1278.485f }, { 4996.21f, 0.457f, 1515.151f } }, { { -5383.2f, 75.226f, -2190.03f }, { -5415.39f, 130.845f, -2112.95f }, { -4651.75f, 158.799f, -1879.55f } }, { { -3966.05f, 89.863f, 48.188f }, { -3874.35f, 112.801f, 50.39f }, { -3943.11f, 66.919f, 1362.789f } } } },
    { -1, 6, -1, 1, { { { 5015.838f, 30.0322f, 1234.38f }, { 4992.103f, 25.329f, 1278.485f }, { 4996.21f, 0.457f, 1515.151f } }, { { -3386.2f, 329.06f, -1601.13f }, { -3292.3f, 472.3f, -1534.3f }, { -3415.77f, 70.089f, -754.343f } }, { { -5264.88f, -881.437f, 231.253f }, { -5277.72f, -881.437f, 297.283f }, { -4957.1f, -926.65f, 325.356f } } } },
    { -1, 6, -1, 3, { { { 5015.838f, 30.0322f, 1234.38f }, { 4992.103f, 25.329f, 1278.485f }, { 4996.21f, 0.457f, 1515.151f } }, { { -5264.88f, -881.437f, 231.253f }, { -5277.72f, -881.437f, 297.283f }, { -4957.1f, -926.65f, 325.356f } }, { { -7260.43f, -1294.5f, 5712.901f }, { -7335.25f, -884.77f, 5746.33f }, { -6605.07f, -868.81f, 4577.94f } } } },
    { -1, 6, -1, 7, { { { 5015.838f, 30.0322f, 1234.38f }, { 4992.103f, 25.329f, 1278.485f }, { 4996.21f, 0.457f, 1515.151f } }, { { -5264.88f, -881.437f, 231.253f }, { -5277.72f, -881.437f, 297.283f }, { -4957.1f, -926.65f, 325.356f } }, { { -5084.16f, -2030.3f, 1846.22f }, { -5017.16f, -1898.9f, 1784.82f }, { -4767.13f, -2330.5f, 2374.0f } } } },
    { -1, 6, -1, 4, { { { 4964.883f, 24.238f, 735.935f }, { 4980.032f, 22.04f, 695.165f }, { 5001.65f, 5.8204f, 386.345f } }, { { -5172.45f, -45.175f, 5026.41f }, { -5194.55f, -113.37f, 5138.04f }, { -3923.7f, 46.1125f, 5408.22f } }, { { -3906.91f, 99.355f, 4398.28f }, { -3899.59f, 75.234f, 4258.77f }, { -3838.8f, 258.844f, 3100.81f } } } },
    { -1, 6, -1, 5, { { { 4964.883f, 24.238f, 735.935f }, { 4980.032f, 22.04f, 695.165f }, { 5001.65f, 5.8204f, 386.345f } }, { { -6158.6f, -358.56f, 4839.2f }, { -5816.73f, -249.98f, 4870.5f }, { -4910.23f, -413.13f, 3898.61f } }, { { -6055.84f, -1291.4f, 1310.311f }, { -6282.96f, -1213.4f, 1411.642f }, { -4747.86f, -1268.0f, 1357.15f } } } },
    { -1, 7, -1, 0, { { { -566.798f, 1484.82f, -2448.51f }, { -528.91f, 1481.91f, -2458.75f }, { -490.68f, 1462.52f, -2208.69f } }, { { -1495.24f, 1527.74f, -9206.62f }, { -1473.54f, 1477.48f, -9243.78f }, { -1800.39f, 1317.8f, -10035.3f } }, { { -3705.97f, 1320.03f, -12515.0f }, { -3777.74f, 1320.03f, -12509.4f }, { -3537.49f, 1379.19f, -16160.0f } } } },
    { -1, 7, -1, 1, { { { -566.798f, 1484.82f, -2448.51f }, { -528.91f, 1481.91f, -2458.75f }, { -490.68f, 1462.52f, -2208.69f } }, { { 159.4f, 1490.36f, -8958.8f }, { 122.48f, 1452.02f, -8984.71f }, { 137.563f, 1063.95f, -10186.7f } }, { { -6295.08f, 1583.77f, -12878.2f }, { -6355.97f, 1626.18f, -12747.6f }, { -6424.62f, 1545.86f, -11818.2f } } } },
    { -1, 7, -1, 2, { { { -566.798f, 1484.82f, -2448.51f }, { -528.91f, 1481.91f, -2458.75f }, { -490.68f, 1462.52f, -2208.69f } }, { { -1495.24f, 1527.74f, -9206.62f }, { -1473.54f, 1477.48f, -9243.78f }, { -1800.39f, 1317.8f, -10035.3f } }, { { -3705.97f, 1320.03f, -12515.0f }, { -3777.74f, 1320.03f, -12509.4f }, { -3537.49f, 1379.19f, -16160.0f } } } },
    { -1, 7, -1, 3, { { { -566.798f, 1484.82f, -2448.51f }, { -528.91f, 1481.91f, -2458.75f }, { -490.68f, 1462.52f, -2208.69f } }, { { 159.4f, 1490.36f, -8958.8f }, { 122.48f, 1452.02f, -8984.71f }, { 137.563f, 1063.95f, -10186.7f } }, { { -6295.08f, 1583.77f, -12878.2f }, { -6355.97f, 1626.18f, -12747.6f }, { -6424.62f, 1545.86f, -11818.2f } } } },
    { -1, 7, -1, 4, { { { -399.44f, 1493.91f, -3128.29f }, { -438.78f, 1493.91f, -3117.16f }, { -503.15f, 1486.8f, -3378.6f } }, { { -1369.77f, 660.776f, -19543.9f }, { -1295.05f, 660.77f, -19520.5f }, { -2095.09f, 969.32f, -18811.0f } }, { { -3882.36f, 1264.91f, -14991.5f }, { -3937.21f, 1264.91f, -14975.4f }, { -3522.09f, 1380.87f, -12700.2f } } } },
    { -1, 7, -1, 5, { { { -399.44f, 1493.91f, -3128.29f }, { -438.78f, 1493.91f, -3117.16f }, { -503.15f, 1486.8f, -3378.6f } }, { { -1918.12f, 492.47f, -6420.1f }, { -1839.39f, 492.47f, -6428.89f }, { -1873.67f, 716.64f, -8396.25f } }, { { -564.87f, 1060.89f, -12312.4f }, { -612.23f, 1058.91f, -12284.2f }, { 236.22f, 1311.9f, -9489.24f } } } },
    { -1, 7, -1, 6, { { { -566.798f, 1484.82f, -2448.51f }, { -528.91f, 1481.91f, -2458.75f }, { -490.68f, 1462.52f, -2208.69f } }, { { -1495.24f, 1527.74f, -9206.62f }, { -1473.54f, 1477.48f, -9243.78f }, { -1800.39f, 1317.8f, -10035.3f } }, { { -3705.97f, 1320.03f, -12515.0f }, { -3777.74f, 1320.03f, -12509.4f }, { -3537.49f, 1379.19f, -16160.0f } } } },
    { -1, 7, -1, 7, { { { -566.798f, 1484.82f, -2448.51f }, { -528.91f, 1481.91f, -2458.75f }, { -490.68f, 1462.52f, -2208.69f } }, { { 159.4f, 1490.36f, -8958.8f }, { 122.48f, 1452.02f, -8984.71f }, { 137.563f, 1063.95f, -10186.7f } }, { { -6295.08f, 1583.77f, -12878.2f }, { -6355.97f, 1626.18f, -12747.6f }, { -6424.62f, 1545.86f, -11818.2f } } } },
    { -1, 8, -1, 0, { { { 642.62f, 41.5309f, -4109.6f }, { 605.48f, 41.5309f, -4110.02f }, { 602.54f, 27.0382f, -3829.05f } }, { { 585.02f, 37.0529f, -4124.37f }, { 620.62f, 55.8609f, -4124.46f }, { 496.49f, 241.854f, -5301.35f } }, { { 2659.1f, 28.488f, -7692.63f }, { 2474.38f, 120.655f, -7670.35f }, { 4502.63f, 571.376f, -7536.18f } } } },
    { -1, 8, -1, 2, { { { 642.62f, 41.5309f, -4109.6f }, { 605.48f, 41.5309f, -4110.02f }, { 602.54f, 27.0382f, -3829.05f } }, { { 585.02f, 37.0529f, -4124.37f }, { 620.62f, 55.8609f, -4124.46f }, { 496.49f, 241.854f, -5301.35f } }, { { 2659.1f, 28.488f, -7692.63f }, { 2474.38f, 120.655f, -7670.35f }, { 4502.63f, 571.376f, -7536.18f } } } },
    { -1, 8, -1, 6, { { { 642.62f, 41.5309f, -4109.6f }, { 605.48f, 41.5309f, -4110.02f }, { 602.54f, 27.0382f, -3829.05f } }, { { 585.02f, 37.0529f, -4124.37f }, { 620.62f, 55.8609f, -4124.46f }, { 496.49f, 241.854f, -5301.35f } }, { { 2659.1f, 28.488f, -7692.63f }, { 2474.38f, 120.655f, -7670.35f }, { 4502.63f, 571.376f, -7536.18f } } } },
    { -1, 8, -1, 1, { { { 642.62f, 41.5309f, -4109.6f }, { 605.48f, 41.5309f, -4110.02f }, { 602.54f, 27.0382f, -3829.05f } }, { { 2493.8f, 40.9219f, -6279.2f }, { 2454.85f, 86.2339f, -6253.11f }, { 2313.08f, 109.475f, -5165.56f } }, { { 2950.71f, 69.3906f, -3817.53f }, { 2989.76f, 22.1876f, -3842.92f }, { 5681.49f, 1020.12f, -1471.51f } } } },
    { -1, 8, -1, 3, { { { 642.62f, 41.5309f, -4109.6f }, { 605.48f, 41.5309f, -4110.02f }, { 602.54f, 27.0382f, -3829.05f } }, { { 2493.8f, 40.9219f, -6279.2f }, { 2454.85f, 86.2339f, -6253.11f }, { 2313.08f, 109.475f, -5165.56f } }, { { 2950.71f, 69.3906f, -3817.53f }, { 2989.76f, 22.1876f, -3842.92f }, { 5681.49f, 1020.12f, -1471.51f } } } },
    { -1, 8, -1, 7, { { { 642.62f, 41.5309f, -4109.6f }, { 605.48f, 41.5309f, -4110.02f }, { 602.54f, 27.0382f, -3829.05f } }, { { 2493.8f, 40.9219f, -6279.2f }, { 2454.85f, 86.2339f, -6253.11f }, { 2313.08f, 109.475f, -5165.56f } }, { { 2950.71f, 69.3906f, -3817.53f }, { 2989.76f, 22.1876f, -3842.92f }, { 5681.49f, 1020.12f, -1471.51f } } } },
    { -1, 8, -1, 4, { { { 569.75f, 41.5309f, -4988.93f }, { 603.76f, 41.5309f, -4988.93f }, { 607.4f, 27.0382f, -5257.27f } }, { { 1453.86f, 82.4f, -889.06f }, { 1474.35f, 123.68f, -815.905f }, { 2564.23f, 234.98f, -1191.08f } }, { { 4436.96f, 214.774f, -3340.92f }, { 4517.48f, 174.392f, -3586.0f }, { 4595.97f, 170.042f, -4548.14f } } } },
    { -1, 8, -1, 5, { { { 569.75f, 41.5309f, -4988.93f }, { 603.76f, 41.5309f, -4988.93f }, { 607.4f, 27.0382f, -5257.27f } }, { { 2164.85f, 463.54f, -253.975f }, { 2287.64f, 549.51f, -302.058f }, { 3810.54f, 319.153f, -1337.46f } }, { { 3106.31f, 393.879f, -4324.92f }, { 3049.12f, 276.54f, -4258.4f }, { 2312.85f, -102.72f, -5721.82f } } } },
    { -1, -1, -1, -1, { { { 0.0f, 1000.0f, 0.0f }, { 1000.0f, 1000.0f, 0.0f }, { 500.0f, 0.0f, 500.0f } }, { { 0.0f, 1000.0f, 0.0f }, { 1000.0f, 1000.0f, 0.0f }, { 500.0f, 0.0f, 500.0f } }, { { 0.0f, 1000.0f, 0.0f }, { 1000.0f, 1000.0f, 0.0f }, { 500.0f, 0.0f, 500.0f } } } }
};

/* --- forward decls --- */
struct LineCam;
void ShadowBillboard_Tick(struct ShadowBillboard *sb, struct LineCam *lineCam, void *worldObj);
void ShadowBillboard_StepSimple(struct ShadowBillboard *sb, void *lineCam, void *worldObj);
void Camera_RotateByYaw(PlayCamera *cam, float yaw);
void Mtx34_Orthonormalize(float (*m)[4]);
#include "game/types/Mtx34Orthonormalize.h"

/* --- function bodies --- */
static inline void Vec3f_Set(Vec3f *v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

#pragma exceptions on

void ShadowBillboard_SetField0x6CAndComputeAxis(ShadowBillboard *sb, int value) {
    Vec3f cam;
    float len;
    float inv;

    sb->holdMode = value;
    CObj_GetEyePosition(GetCourseScene3D(), &cam);
    Vec3f_Set(&sb->camPos, cam.x, cam.y, cam.z);
    Vec3f_Set(&sb->axis, sb->src->mtx[8], 0.0f, sb->src->mtx[10]);
    len = MathInline_sqrtf(sb->axis.x * sb->axis.x + sb->axis.y * sb->axis.y + sb->axis.z * sb->axis.z);
    if (len <= 0.0f) {
        sb->axis.z = 0.0f;
        sb->axis.y = 0.0f;
        sb->axis.x = 0.0f;
    } else {
        inv = 1.0f / len;
        sb->axis.x *= inv;
        sb->axis.y *= inv;
        sb->axis.z *= inv;
    }
    sb->field94 = 0.0f;
}

#pragma exceptions reset

static inline float cosf(float x) {
    return (float)cos(x);
}

static inline float sinf(float x) {
    return (float)sin(x);
}

static inline void Mtx44_SetTrans(float *m, float x, float y, float z) {
    m[12] = x;
    m[13] = y;
    m[14] = z;
}


static inline void Vec3f_Zero(Vec3f *v) {
    Vec3f zero = {0.0f, 0.0f, 0.0f};
    *v = zero;
}

static const Vec3f lbl_802EE4E4 = {0.0f, 0.0f, 0.0f}; /* used by ShadowBillboard_Tick */
static const Vec3f lbl_802EE4F0 = {0.0f, 0.0f, 0.0f};

static inline Vec3f SBShake_GetOffset(SBShake *sh) {
    if (SBShake_IsActive(sh) == 1) {
        return sh->offset;
    }
    return lbl_802EE4F0;
}

#include "game/types/Mtx44S.h"

/* Alias-safe 4x4 product (out may be a or b), result through a scratch buffer. */
static inline void Mtx44S_Mul(Mtx44S *out, const Mtx44S *a, const Mtx44S *b) {
    float tmp[16];
    float *m;
    int k;
    int i;
    int j;

    if (out == a || out == b) {
        m = tmp;
    } else {
        m = out->v;
    }
    k = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            float sum = a->v[k + 0] * b->v[0 * 4 + j];
            sum += a->v[k + 1] * b->v[1 * 4 + j];
            sum += a->v[k + 2] * b->v[2 * 4 + j];
            sum += a->v[k + 3] * b->v[3 * 4 + j];
            m[k + j] = sum;
        }
        k += 4;
    }
    if (out == a || out == b) {
        for (i = 0; i < 16; i++) {
            out->v[i] = tmp[i];
        }
    }
}

static inline void LineCamCObj_ClearFlag2(LineCamCObj *cobj) {
    if (cobj == 0) {
        __assert("cobj.h", 0x1AE, "cobj");
    }
    cobj->flags &= ~2;
}

static inline void PCPath_Lerp(Vec3f *out, Vec3f to, Vec3f from, float t) {
    Vec3_Lerp(out, &to, &from, t);
}

static inline double SB_fabsd(double x) {
    return __fabs(x);
}

static inline void *CamFx_Get(void) {
    return SINGLETON_INSTANCE(g_screenEffect);
}

static inline void Mtx44S_RotY(Mtx44S *dst, float deg) {
    Mtx44S rot;
    float c;
    float s;
    int i;

    for (i = 0; i < 16; i++) {
        rot.v[i] = 0.0f;
    }
    rot.v[0] = rot.v[5] = rot.v[10] = rot.v[15] = 1.0f;
    c = cosf(0.017453292519943295 * deg);
    s = sinf(0.017453292519943295 * deg);
    rot.v[0] = c;
    rot.v[8] = s;
    rot.v[10] = c;
    rot.v[2] = -s;
    Mtx44S_Mul(&rot, &rot, dst);
    *dst = rot;
}

/* Four more functions that only leave their constants behind, between the
 * ones of ShadowBillboard_SetField0x6CAndComputeAxis and of
 * ShadowBillboard_Tick (.sdata2 0x806D2BA0..0x806D2BB8: 180.0f, pi, 15.0f,
 * 90.0f). Mtx44S_RotY180 and SB_FadeAngle are used below.
 * ASSUMED: SB_YawFlipped and SB_Zoom. The constants 180.0f and 15.0f are
 * generated at these two places, but the functions that did it are gone from
 * the binary; using these two in the constructor and in Tick changes the
 * code there, so the originals looked different. */
float SB_YawFlipped(float yaw) {
    return 180.0f + yaw;
}

void Mtx44S_RotY180(Mtx44S *m) {
    Mtx44S_RotY(m, 180.0f);
}


static inline void Mtx44S_RotX(Mtx44S *dst, float deg) {
    Mtx44S rot;
    float rad;
    float c;
    float s;
    int i;

    rad = SB_Radians(deg);
    for (i = 0; i < 16; i++) {
        rot.v[i] = 0.0f;
    }
    rot.v[0] = rot.v[5] = rot.v[10] = rot.v[15] = 1.0f;
    c = cosf(rad);
    s = sinf(rad);
    rot.v[10] = c;
    rot.v[6] = s;
    rot.v[5] = c;
    rot.v[9] = -s;
    Mtx44S_Mul(&rot, &rot, dst);
    *dst = rot;
}

float SB_Zoom(float sat) {
    return 15.0f * sat;
}

float SB_FadeAngle(float t) {
    return 90.0f * t;
}

#pragma exceptions on
#pragma push
#pragma use_lmw_stmw on

void ShadowBillboard_Tick(ShadowBillboard *sb, LineCam *lineCam, void *worldObj) {
    float d;

    if (sb->spinFlash != 0) {
        sb->spinB4 += sb->spinB0;
        if (sb->spinB0 > 0.0f) {
            if (sb->spinB4 > 1.0f) {
                sb->spinB0 = -sb->spinB0;
            }
        } else if (sb->spinB4 < 0.0f) {
            sb->spinFlash = 0;
            sb->spinB0 = 0.0f;
            sb->spinB4 = 0.0f;
        }
    }

    if (SBShake_IsActive(&sb->shake) != 0) {
        SBShake_Step(&sb->shake);
    }

    d = 0.05f * (float)SB_fabsd(sb->targetSaturation - sb->saturation);
    if (sb->targetSaturation > sb->saturation) {
        sb->saturation += d;
        if (sb->targetSaturation < sb->saturation) {
            sb->saturation = sb->targetSaturation;
        }
    } else {
        sb->saturation -= d;
        if (sb->targetSaturation > sb->saturation) {
            sb->saturation = sb->targetSaturation;
        }
    }

    if (lineCam != 0) {
        if (sb->introFade > 0.0f) {
            int t;
            int idx;
            int rem;
            sb->introFade -= 0.0027777778f;
            if (sb->introFade < 0.0f) {
                sb->introFade = 0.0f;
            }
            t = (int)(360.0f - 360.0f * sb->introFade);
            idx = (int)((float)t / 120.0f);
            if (idx < 0) {
                idx = 0;
            }
            if (idx > 2) {
                idx = 2;
            }
            rem = (int)((float)t - 120.0f * (float)idx);
            {
                Vec3f out;
                Vec3f at;
                PCPath_Lerp(&out, g_pcCourseCams[sb->courseCam].seg[idx].b,
                            g_pcCourseCams[sb->courseCam].seg[idx].a, (float)rem / 120.0f);
                CObj_LoadIntoGX(lineCam, &out);
                Vec3_Copy(&at, &g_pcCourseCams[sb->courseCam].seg[idx].c);
                CObj_ApplyViewport(lineCam, &at);
            }
            if (rem < 20) {
                sb->fxD0 -= 0.05f;
                if (sb->fxD0 < 0.0f) {
                    sb->fxD0 = 0.0f;
                }
                ShadowBillboard_SetEffectParams(CamFx_Get(), 5, 0.0f, 0.0f, 0.0f, sb->fxD0);
            } else if (100.0f < (float)rem) {
                sb->fxD0 += 0.05f;
                if (1.0f < sb->fxD0) {
                    sb->fxD0 = 1.0f;
                }
                ShadowBillboard_SetEffectParams(CamFx_Get(), 5, 0.0f, 0.0f, 0.0f, sb->fxD0);
            }
        } else if (sb->flag18 == 0) {
            float x;
            float y;
            float lo;
            float hi;
            float v;
            if (sb->fxD0) {
                ShadowBillboard_SetEffectParams(CamFx_Get(), 5, 0.0f, 0.0f, 0.0f, 0.0f);
                sb->fxD0 = 0.0f;
            }
            {
                LineCamCObj *cobj = lineCam->cobj;
                if (cobj != 0) {
                    LineCamCObj_ClearFlag2(cobj);
                }
            }
            if (sb->bumpA8 > 0.0f) {
                sb->bumpA8 *= 0.8f;
            }
            x = 0.8333333f * sCamTable[sb->mode][sb->level][0];
            y = 0.8333333f * sCamTable[sb->mode][sb->level][1] - sb->heightA4;
            lo = 0.8333333f * sCamTable[sb->mode][sb->level][2] + 0.8333333f * (15.0f * sb->saturation);
            hi = 0.8333333f * sCamTable[sb->mode][sb->level][3] + lo;
            if (sb->fadeMode == 0) {
                hi = lo;
            } else {
                sb->fade60 -= sb->fade64;
                if (sb->fade60 < 0.0f) {
                    sb->fade60 = 0.0f;
                }
                if (sb->fadeMode == 1) {
                    v = 1.0f - (float)sin((float)(0.017453292519943295 * SB_FadeAngle(sb->fade60)));
                    if (sb->fade60 <= 0.0f) {
                        sb->fadeMode = 0;
                    }
                } else {
                    v = (float)sin((float)(0.017453292519943295 * SB_FadeAngle(sb->fade60)));
                }
                hi = lo * v + hi * (1.0f - v);
            }
            {
                Mtx44S m;
                float out[3][4];
                int i;
                for (i = 0; i < 16; i++) {
                    m.v[i] = sb->src->mtx[i];
                }
                Mtx44S_RotY180(&m);
                Mtx44S_RotX(&m, 70.0f * -sb->spinB4);
                ShadowBillboard_LerpMtx4x4(sb, m.v, sb->src->lerpT);
                Mtx4x4_TransposeTo4x3(sb->camMtx, out);
                {
                    Vec3f sh = SBShake_GetOffset(&sb->shake);
                    out[0][3] += sh.x;
                    out[1][3] += sh.y;
                    out[2][3] += sh.z;
                }
                {
                Vec3f p;
                float ground;
                ground = 0.0f;
                p = lbl_802EE4E4;
                p.y = y + sb->bumpA8;
                p.z = hi - sb->bumpA8;
                PSMTXMultVec(out, &p, &p);
                if (Terrain_GetGroundHeightWithPenetration(&p, &ground, 0, 0, 10.0f) == 1 && p.y < ground) {
                    if (FAbs_FloatAsDouble(ground - p.y) >= 2.0f) {
                        sb->bumpA8 = 2.0f;
                    } else {
                        sb->bumpA8 += 1.2f * (ground - p.y);
                    }
                }
                }
                y += sb->bumpA8;
                CObj_LinePath_Step(lineCam, out, x, y, hi - sb->bumpA8);
            }
        } else {
            float x;
            float y;
            float lo;
            float hi;
            float v;
            if (sb->fxD0) {
                ShadowBillboard_SetEffectParams(CamFx_Get(), 5, 0.0f, 0.0f, 0.0f, 0.0f);
                sb->fxD0 = 0.0f;
            }
            {
                Mtx44S m;
                Mtx44S m2;
                float out[3][4];
                float dx;
                float dz;
                int i;
                for (i = 0; i < 16; i++) {
                    m.v[i] = sb->src->mtx[i];
                }
                Mtx44S_RotY180(&m);
                Mtx44S_RotX(&m, 70.0f * -sb->spinB4);
                ShadowBillboard_LerpMtx4x4(sb, m.v, sb->src->lerpT);
                for (i = 0; i < 16; i++) {
                    m2.v[i] = sb->src->mtx58[i];
                }
                Mtx44S_RotY(&m2, 180.0f);
                m2.v[13] += 8.0f;
                dx = m2.v[12] - sb->mtx1C[12];
                dz = m2.v[14] - sb->mtx1C[14];
                if (dx * dx + dz * dz >= 3000.0f) {
                    sb->flag19 = 1;
                }
                if (sb->flag19 == 0) {
                    for (i = 0; i < 16; i++) {
                        m2.v[i] = sb->mtx1C[i] + (m2.v[i] - sb->mtx1C[i]) / 3.0f;
                    }
                } else {
                    sb->flag19 = 0;
                }
                for (i = 0; i < 16; i++) {
                    sb->mtx1C[i] = m2.v[i];
                }
                Mtx4x4_TransposeTo4x3(m2.v, out);
                {
                    Vec3f sh = SBShake_GetOffset(&sb->shake);
                    out[0][0] += sh.x;
                    out[1][0] += sh.y;
                    out[2][0] += sh.z;
                }
                x = 0.8333333f * sCamTable[sb->mode][sb->level][0];
                y = 0.8333333f * sCamTable[sb->mode][sb->level][1] - sb->heightA4;
                lo = 0.8333333f * sCamTable[sb->mode][sb->level][2] + 0.8333333f * (15.0f * sb->saturation);
                hi = 0.8333333f * sCamTable[sb->mode][sb->level][3] + lo;
                if (sb->fadeMode == 0) {
                    hi = lo;
                } else {
                    sb->fade60 -= sb->fade64;
                    if (sb->fade60 < 0.0f) {
                        sb->fade60 = 0.0f;
                    }
                    if (sb->fadeMode == 1) {
                        v = 1.0f - (float)sin((float)(0.017453292519943295 * SB_FadeAngle(sb->fade60)));
                        if (sb->fade60 <= 0.0f) {
                            sb->fadeMode = 0;
                        }
                    } else {
                        v = (float)sin((float)(0.017453292519943295 * SB_FadeAngle(sb->fade60)));
                    }
                    hi = lo * v + hi * (1.0f - v);
                }
                CObj_LinePath_Step(lineCam, out, x, y, hi);
                PSMTXInverse(out, out);
                CObj_SetWorldMatrix(lineCam, out);
            }
        }
    }

    if (worldObj != 0) {
        float m[16];
        float out[3][4];
        int i;
        ShadowBillboardSrc *src = sb->src;
        for (i = 0; i < 16; i++) {
            m[i] = src->mtx[i];
        }
        m[13] += 4.0f;
        Mtx4x4_TransposeTo4x3(m, out);
        PSMTXInverse(out, out);
        CObj_SetWorldMatrix(worldObj, out);
    }
}

#pragma pop
#pragma exceptions reset

#pragma exceptions on

void ShadowBillboard_StepSimple(ShadowBillboard *sb, void *lineCam, void *worldObj) {
    float y;
    float x;
    float lo;
    float hi;
    float v;
    ShadowBillboardSrc *src;

    if (SBShake_IsActive(&sb->shake) != 0) {
        SBShake_Step(&sb->shake);
    }

    if (lineCam != 0) {
        y = 0.8333333f * sCamTable[sb->mode][sb->level][0] + sb->heightA4;
        x = 0.8333333f * sCamTable[sb->mode][sb->level][1];
        lo = 0.8333333f * sCamTable[sb->mode][sb->level][2];
        hi = 0.8333333f * sCamTable[sb->mode][sb->level][3] + lo;
        src = sb->src;
        if (sb->holdMode == 0) {
            Vec3f sh = SBShake_GetOffset(&sb->shake);
            Mtx44_SetTrans(sb->camMtx, sh.x + src->mtx[12], sh.y + src->mtx[13], sh.z + src->mtx[14]);
            if (sb->fadeMode == 0) {
                hi = lo;
            } else {
                sb->fade60 -= sb->fade64;
                if (sb->fade60 < 0.0f) {
                    sb->fade60 = 0.0f;
                }
                if (sb->fadeMode == 1) {
                    v = 1.0f - (float)sin((float)(0.017453292519943295 * SB_FadeAngle(sb->fade60)));
                    if (sb->fade60 <= 0.0f) {
                        sb->fadeMode = 0;
                    }
                } else {
                    v = (float)sin((float)(0.017453292519943295 * SB_FadeAngle(sb->fade60)));
                }
                hi = lo * v + hi * (1.0f - v);
            }
            {
                float out[3][4];
                Mtx4x4_TransposeTo4x3(sb->camMtx, out);
                CObj_LinePath_Step(lineCam, out, y, x, hi);
            }
        } else {
            Vec3f sh = SBShake_GetOffset(&sb->shake);
            Vec3f pos;
            int mode = sb->holdMode;
            if (mode == 1) {
                pos.x = src->mtx[12];
                pos.y = y + src->mtx[13];
                pos.z = src->mtx[14];
            } else if (mode == 3) {
                pos.x = src->mtx[12];
                pos.y = y + src->mtx[13];
                pos.z = src->mtx[14];
                sb->camPos.y = 20.0f + pos.y;
                {
                    Vec3f at;
                    Vec3f_Zero(&at);
                    at.x = sb->camPos.x;
                    at.y = sb->camPos.y;
                    at.z = sb->camPos.z;
                    CObj_LoadIntoGX(lineCam, &at);
                }
            } else if (mode == 4) {
                pos.x = sb->vec70.x;
                pos.y = sb->vec70.y + y;
                pos.z = sb->vec70.z;
            } else {
                pos.x = sb->vec70.x;
                pos.y = y + src->mtx[13];
                pos.z = sb->vec70.z;
            }
            pos.x += sh.x;
            pos.y += sh.y;
            pos.z += sh.z;
            CObj_ApplyViewport(lineCam, &pos);
        }
    }

    if (worldObj != 0) {
        float m[16];
        float out[3][4];
        int i;
        src = sb->src;
        for (i = 0; i < 16; i++) {
            m[i] = src->mtx[i];
        }
        m[13] += 8.0f;
        Mtx4x4_TransposeTo4x3(m, out);
        PSMTXInverse(out, out);
        CObj_SetWorldMatrix(worldObj, out);
    }
}

#pragma exceptions reset

/* rest of the play camera .rodata: Tick's zero vector, file name */
extern const char lbl_802EE4FC[15] = "playcamera.cpp";

void ShadowBillboard_SetTargetSaturation(ShadowBillboard *sb, float value) {
    sb->targetSaturation = value;
}

#pragma exceptions on

int ShadowBillboard_TriggerSpinFlash(ShadowBillboard *sb) {
    if (sb->spinFlash == 1) {
        return 0;
    }
    SBSpin_Start(sb);
    if (sb->active == 1) {
        CameraEffect_Apply(g_screenEffect == 0 ? 0 : g_screenEffect, 0.15f, 2);
    }
    return 1;
}

#pragma exceptions reset

void ShadowBillboard_BeginFadeCleanup(ShadowBillboard *sb) {
    if (sb->fadeMode == 1) {
        return;
    }
    sb->fade60 = 1.0f;
    sb->fade64 = 0.016666668f;
    sb->fadeMode = 1;
}

void ShadowBillboard_BeginBoostScale(ShadowBillboard *sb) {
    if (sb->fadeMode == 2) {
        return;
    }
    sb->fade60 = 1.0f;
    sb->fade64 = 0.033333335f;
    sb->fadeMode = 2;
}

#pragma exceptions on

void Camera_RotateByYaw(PlayCamera *cam, float yaw) {
    Mtx44S rot;
    Mtx44S *dst = (Mtx44S *)cam->buffer;
    float c;
    float s;
    int i;

    for (i = 0; i < 16; i++) {
        rot.v[i] = 0.0f;
    }
    rot.v[0] = rot.v[5] = rot.v[10] = rot.v[15] = 1.0f;
    c = cosf(0.017453292519943295 * yaw);
    s = sinf(0.017453292519943295 * yaw);
    rot.v[0] = c;
    rot.v[8] = s;
    rot.v[10] = c;
    rot.v[2] = -s;
    Mtx44S_Mul(&rot, &rot, dst);
    *dst = rot;
}

#pragma exceptions reset

#pragma exceptions on

PlayCamera *PlayCamera_Dtor(PlayCamera *cam, short flags) {
    if (cam != 0) {
        if (&cam->buffer != 0) {
            MemoryManager_TimedFree(cam->buffer);
        }
        if (flags > 0) {
            MemoryManager_TimedFree(cam);
        }
    }
    return cam;
}

#pragma exceptions reset

#pragma exceptions on
C_REGION_END
#pragma cplusplus on

static inline void Mtx44_Identity(float *m) {
    int i;

    for (i = 0; i < 16; i++) {
        m[i] = 0.0f;
    }
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

struct PCVec3 {
    float x, y, z;
    PCVec3() {}
    ~PCVec3();
};

#include "game/types/PCMtxBuf.h"


struct clPlayCamera {
    unsigned char active;
    void *owner;
    int viewIndex;
    int multiView;
    void *scene;
    void *src;
    unsigned char flag18;
    unsigned char flag19;
    float mtx[16];
    PCMtxBuf view;
    float fade60;
    float fade64;
    int fadeMode;
    int holdMode;
    PCVec3 vec70;
    PCVec3 camPos;
    PCVec3 axis;
    float field94;
    float targetSaturation;
    float saturation;
    float introFade;
    float heightA4;
    float fieldA8;
    PCSpin spin;
    PCShake shake;
    int courseCam;
    float courseCamWeight;

    clPlayCamera(void *owner, int viewIndex, void *scene, void *src, unsigned char active,
                 unsigned char isPlayer, unsigned char flag18, float yaw);
    void RotateByYaw(float yaw) {
        Mtx44S rot;
        Mtx44S *dst = (Mtx44S *)view.m;
        float c;
        float s;
        int i;

        for (i = 0; i < 16; i++) {
            rot.v[i] = 0.0f;
        }
        rot.v[0] = rot.v[5] = rot.v[10] = rot.v[15] = 1.0f;
        c = cosf(0.017453292519943295 * yaw);
        s = sinf(0.017453292519943295 * yaw);
        rot.v[0] = c;
        rot.v[8] = s;
        rot.v[10] = c;
        rot.v[2] = -s;
        Mtx44S_Mul(&rot, &rot, dst);
        *dst = rot;
    }
};

clPlayCamera::clPlayCamera(void *owner_, int viewIndex_, void *scene_, void *src_, unsigned char active_,
                           unsigned char isPlayer, unsigned char flag18_, float yaw)
    : active(active_), owner(owner_), viewIndex(viewIndex_), multiView(viewIndex_ > 1), scene(scene_),
      src(src_), flag18(flag18_), flag19(1),
      view((float *)MemoryManager_AllocTagged(0x40, lbl_802EE4FC, 0x8E)),
      fade60(0.0f), fade64(0.0f), fadeMode(0), holdMode(0),
      targetSaturation(0.0f), saturation(0.0f), introFade(0.0f), heightA4(0.0f), fieldA8(0.0f) {
    if (isPlayer == 1) {
        introFade = 1.0f;
    }
    Mtx44_Identity(view.m);
    RotateByYaw(180.0f + yaw);
    Mtx44_Identity(mtx);
    courseCamWeight = 0.0f;
    courseCam = -1;
    if (isPlayer == 1) {
        int mode = (int)g_gameMode;
        int round;
        int cup;
        int cc;
        int i;
        PCCourseCamEntry *e;

        if (mode == 0) {
            round = (int)g_roundIndex;
        } else if ((int)g_reverseRoundFlag == 0) {
            if ((int)g_longRoundFlag == 0) {
                round = 0;
            } else {
                round = 1;
            }
        } else if ((int)g_longRoundFlag == 0) {
            round = 4;
        } else {
            round = 5;
        }
        cup = (int)g_cupId;
        cc = (int)g_ccClass;
        for (i = 0; i < (int)PlayCamera_Init_data_806CEEF0; i++) {
            e = &g_pcCourseCams[i];
            if ((e->gameMode == -1 || mode == e->gameMode) && (e->cupId == -1 || cup == e->cupId) &&
                (e->ccClass == -1 || cc == e->ccClass) && (e->roundType == -1 || round == e->roundType)) {
                courseCam = i;
                courseCamWeight = 1.0f;
                break;
            }
        }
        if (courseCam == -1) {
            introFade = 0.0f;
        }
    }
}

#pragma cplusplus reset
C_REGION_BEGIN
C_REGION_END
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

