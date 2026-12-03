#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/RayColors.h"
#include "game/types/FlameCurve.h"
#include "game/types/Vec.h"
#include "game/types/KartFxState.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/StatePair.h"
#include "game/types/HornBlastCurve.h"
#include "game/types/CameraView.h"
#include "game/types/SparkVec3.h"
#include "game/types/ChargeVec3.h"
#include "game/types/ChargePlacement.h"
#include "game/types/PhaseTable.h"
#include "game/types/SmokeVec.h"
#include "game/types/WaveGlowVec3.h"
#include "game/types/RingVec.h"
#include "game/types/ChildOffsets.h"
#include "game/types/PeriodTable.h"
#include "game/types/VfxSlot.h"
#include "game/singleton.h"
#include "game/types/ChildOffsets.h"
#include "game/types/RingVec.h"
#include "game/types/SmokeVec.h"
#include "game/types/DustCurve.h"


/* KartFxExhaustRay + EffectVfx10_KartTrail_Tick (0x800BD1BC..0x800BDD74).
 * One TU: both functions address the shared parameter pool (.rodata
 * 0x80329E20..) through one section anchor (regalloc_patterns 13). */

extern int g_kartVariant;
extern int g_gameMode;
extern int g_cupId;
extern const float lbl_806D5348; /* pi */
/* Shared effect parameter pool, addressed from one section base. */
const float KartFxExhaustRay_rodata_80329E20[255] = {
    1.0f, 0.699999988f, 0.899999976f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f,
    1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f,
    1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f,
};
const float EffectVfx72_ItemStarAura_Tick_rodata_8032A21C[15] = { 1.79999995f, 1.5f, 1.0f, 1.10000002f, 1.0f, 1.10000002f, 1.29999995f, 1.0f, 1.79999995f, 1.0f, 1.0f, 1.79999995f, 1.79999995f, 0.0f, 0.0f };
const float lbl_8032A258[15] = { 1.5f, 1.10000002f, 1.0f, 1.0f, 1.04999995f, 1.0f, 1.12f, 0.949999988f, 1.0f, 1.10000002f, 1.0f, 2.79999995f, 1.20000005f, 0.0f, 0.0f };
const float lbl_8032A294[15] = { 1.39999998f, 1.10000002f, 1.10000002f, 1.10000002f, 1.10000002f, 1.0f, 1.5f, 1.0f, 1.20000005f, 1.39999998f, 0.200000003f, 1.39999998f, 0.800000012f, 0.0f, 0.0f };
const float lbl_8032A2D0[15] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.29999995f, 1.0f, 0.0f, 0.0f };
const float KartFx_BurnoutChargeTick_rodata_8032A30C[15] = {
    1.05999994f, 1.10000002f, 1.0f, 1.01999998f, 1.0f, 1.04999995f, 1.0f, 1.0f, 1.01999998f, 1.0f, 1.0f, 1.08000004f, 1.0f, 0.0f, 0.0f,
};
const Vec EffectVfx9_DriftSpark_Tick_rodata_8032A348 = { 1.0f, 0.200000003f, 0.200000003f };
const RayColors lbl_8032A354 = { {
    { 1.20000005f, 0.400000006f, 0.400000006f },
    { 0.800000012f, 0.600000024f, 0.0f },
} };
const struct { float scales[26]; unsigned int flags[2]; float values[6]; } EffectItemChainIndicator_Tick_rodata_8032A36C = {
    { 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 1.0f, 1.60000002f },
    { 1, 1 },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }
};
const Vec EffectVfx6D_KartSmokeSpark_Tick_rodata_8032A3F4 = { 0.0f, 0.0f, -10.0f };
const Vec lbl_8032A400 = { -2.0f, 0.0f, 0.0f };
const Vec lbl_8032A40C = { 2.0f, 0.0f, 0.0f };
const Vec lbl_8032A418 = { 0.0f, 0.0f, 0.0f };
const Vec lbl_8032A424 = { 0.0f, 0.0f, -7.0f };

/* Constants of the callbacks before and after this part of the file
 * (0x800B53BC..0x800CC130 share this block). */
const SparkVec3 KartFx_DriftSparkParticleTick_rodata_8032A430[10] = {
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.8f, 0.8f },
    { 0.8f, 1.0f, 0.8f },
    { 0.8f, 0.8f, 1.0f },
    { 0.8f, 1.0f, 1.0f },
    { 1.0f, 0.8f, 1.0f },
    { 1.0f, 1.0f, 0.8f },
    { 1.0f, 0.3f, 0.5f },
    { 1.0f, 0.8f, 0.0f },
    { 0.7f, 0.3f, 1.0f }
};
const ChargePlacement KartFx_BoostChargeIconTick_rodata_8032A4A8[11] = {
    { { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { -1.5f, 2.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 3.5f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 1.5f, -1.5f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { -2.0f, 5.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 1.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { -1.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { -1.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.5f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } }
};
const float KartFx_FlashOrbitTick_rodata_8032A5B0[43] = {
    0.3f, -0.3f, -1.0f, 1.0f, 0.0f, 2.0943947f, 4.1887894f, -0.17453289f,
    0.0f, 0.17453289f, 0.0f, 5.0f, 4.0f, 0.0f, 5.0f, 4.0f,
    0.0f, 3.0f, 5.0f, 0.0f, 4.0f, 4.0f, 0.0f, 3.0f,
    3.5f, 0.0f, 3.0f, 5.0f, 0.0f, 3.0f, 3.0f, 0.0f,
    4.0f, 3.5f, 0.0f, 5.0f, 4.0f, 0.0f, 5.0f, 4.0f,
    0.0f, 3.0f, 4.0f
};
/* decl: DustPositions */
const float KartFx_DustStreamerPieceTick_rodata_8032A65C[30] = {
    0.0f, 0.83f, 0.0f, -0.65f, -0.46f, 0.01f, -0.71f, 0.2f,
    0.02f, -0.63f, 0.57f, 0.03f, 0.42f, 0.43f, 0.04f, 0.64f,
    -0.09f, 0.05f, 0.63f, -0.55f, 0.06f, 1.0f, 0.3f, 0.5f,
    1.0f, 0.8f, 0.0f, 1.0f, 1.0f, 1.0f
};
const PhaseTable DrawEffect_Cb_KartWheel_DualSpawn_rodata_8032A6D4 = { { 0.0f, 4.712388f, 1.570796f, 3.141592f } };
const char lbl_8032A6E4[] = "muteki_muteki_b_joint";
const char lbl_8032A6FC[] = "muteki_muteki_p_joint";
const char lbl_8032A714[] = "muteki_muteki_y_joint";
/* 8-aligned in the original: probably the first object of a TU */
const SmokeVec Effect_SmokeRing3_Update_rodata_8032A730 __attribute__((aligned(8))) = { { 0.0f, 2.0943947f, 4.1887894f } };
const SmokeVec Effect_SmokeRing3_Update_rodata_8032A73C = { { -0.34906578f, 0.0f, 0.34906578f } };
const Vec Effect_KartWaveGlow_Update_rodata_8032A748 = { 0.0f, 10.0f, -10.0f };
const RingVec Effect_CompoundRing_PlaceChildren_rodata_8032A754 = { { 0.8f, 0.6f, 0.4f } };
const RingVec Effect_CompoundRing_PlaceChildren_rodata_8032A760 = { { 0.0f, 0.5235987f, 0.87266445f } };
const ChildOffsets DrawEffect_KartWheel_TripleChildUpdate_rodata_8032A76C = { { -1.0f, -1.0f, -1.0f } };
const char lbl_8032A778[] = "muteki_muteki_b_joint";
const char lbl_8032A790[] = "muteki_muteki_p_joint";
const char lbl_8032A7A8[] = "muteki_muteki_y_joint";
typedef struct { const char *joints[3]; } StarJoints;
const StarJoints Effect_StarBurst_Update_rodata_8032A7C0 = { { lbl_8032A778, lbl_8032A790, lbl_8032A7A8 } };
const PeriodTable DrawEffect_Cb_KartItemTrail_4Phase_rodata_8032A7D0 __attribute__((aligned(8))) = { { 30.0f, 45.0f, 60.0f, 75.0f } };

extern const Vec EffectVfx10_KartTrail_Tick_data_8041A274;
extern unsigned char *PcbSlot_GetByIndex(int pcbIdx);
extern float Mtx44_GetYawOfPosZ(float m[4][4]);
extern void VfxSlot_SetUVScroll(void *slot, float u, float v);
extern void Matrix4_Copy(float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float angle, float dst[4][4], float src[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void Mtx44_TransformVec3(Vec *out, float m[4][4], Vec *in);
/* The callers pass the vector by value (the callee gets the address of the
 * copy); most of this file spells the copy out as a named local. */
static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }
extern void Mtx44_Scale_PerAxis(float dst[4][4], float src[4][4], float sx, float sy, float sz);

/* ---- KartFx_BoostExhaustRayTick (0x800BD1BC): boost exhaust ray ---- */
struct RayKart { unsigned char pad00[0x1F4]; int player, character; };
extern RayColors KartFx_BoostExhaustRayTick_data_8041A280[2];
extern signed char KartFx_BoostExhaustRayTick_bss_806D14B8;
extern const float lbl_806D51D4, lbl_806D52B8;
extern void Mtx44_GetTranslation_ColMajor(Vec *, float m[4][4]);
extern float Mtx44_GetPitchOfPosZ(float m[4][4]);
extern float Mtx44_GetPitchOfNegX_Lean(float m[4][4]);
#ifdef __MWERKS__
extern void Vec3_Lerp(Vec *, Vec, Vec, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Vec3_Lerp(Vec *, Vec *, Vec *, float);
static inline void Vec3_Lerp_ByValue(Vec *a0, Vec a1, Vec a2, float a3) { Vec3_Lerp(a0, &a1, &a2, a3); }
#define Vec3_Lerp Vec3_Lerp_ByValue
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
extern void Matrix4_PreMultiplyRotX(float angle, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float angle, float dst[4][4], float src[4][4]);

static inline int CharacterIndex(struct RayKart *kart) {
    int index;
    if (!kart) return -1;
    if (kart->player < 0 || kart->player > 3) return -1;
    if (g_gameMode == 2) {
        if ((((unsigned int)PcbSlot_GetByIndex(kart->player)[6] >> 1) & 3U) < 2U) return -1;
    } else {
        if (g_kartVariant < 2) return -1;
        if (g_cupId >= 9) return -1;
    }
    index = kart->character;
    if (index < 0 || index >= 15) return -1;
    return index;
}

void KartFx_BoostExhaustRayTick(DrawEffect *effect) {
    float offsetMatrix[4][4], root[4][4], matrix[4][4];
    Vec second, first, center, translation;
    Vec offset;
    float ground;
    float speed;
    Vec delta;
    float distance;
    float opacity;
    RayColors *colors;
    if (effect->variant == 0) {
        Mtx44_GetTranslation_RowMajor(&first, KartDriver_GetJointByIdx(effect->driver, 0));
        Mtx44_GetTranslation_RowMajor(&second, KartDriver_GetJointByIdx(effect->driver, 1));
    } else {
        Mtx44_GetTranslation_RowMajor(&first, KartDriver_GetJointByIdx(effect->driver, 2));
        Mtx44_GetTranslation_RowMajor(&second, KartDriver_GetJointByIdx(effect->driver, 3));
    }
    Vec3_Lerp(&center, first, second, 0.5f);
    center.y -= 2.0f;
    if (effect->variant != 0) {
        Mtx_TransposeToMtx44(offsetMatrix, KartDriver_GetKartRootMtx(effect->driver));
        Mtx44_GetTranslation_ColMajor(&translation, offsetMatrix);
        offset = lbl_8032A424;
        Mtx44_TransformVec3_ByValue(&offset, offsetMatrix, offset);
        Vec3_Subtract_DestFirst(&offset, &offset, &translation);
        Vec3_Add_DestFirst(&center, &center, &offset);
    }
    if (effect->state == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(effect->driver));
        effect->rot.x = Mtx44_GetPitchOfPosZ(root);
        effect->rot.y = Mtx44_GetYawOfPosZ(root);
        effect->rot.z = Mtx44_GetPitchOfNegX_Lean(root);
    }
    switch (effect->state) {
    case 0: {
        int character;
        VfxSlot_BindResource(&effect->slot, 11);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        Vec3_Copy(&effect->pos, &center);
        effect->param[1] = 0.0f;
        character = CharacterIndex((struct RayKart *)effect->driver);
        effect->param[2] = character < 0 ? 1.0f : lbl_8032A2D0[character];
        Vec3_Copy(&effect->offset, &center);
        if (CharacterIndex((struct RayKart *)effect->driver) >= 0) effect->flags[0] = 1;
        else effect->flags[0] = 0;
        ++effect->state;
        break;
    }
    case 1: break;
    }
    if (effect->variant != 0) speed = 5.0f * (4.0f * effect->param[1]);
    else speed = 5.0f * (4.0f * effect->param[1]);
    Vec3_Subtract_DestFirst(&delta, &effect->offset, &center);
    distance = Vec3_Magnitude_Wrapper(&delta);
    if (speed < distance) {
        Vec3_Scale((1.0f / distance) * speed, &delta, &delta);
        Vec3_Add_DestFirst(&effect->offset, &center, &delta);
    }
    if (ItemObject_GetGroundTypeAt(effect->offset, &ground, 0) != 0) {
        ground += 1.0f;
        if (effect->offset.y < ground) {
            effect->offset.y = ground;
            effect->rot.x = Item_ProbeForwardGroundPitch(effect->offset, effect->rot.y, 5.0f, 1.0f);
            effect->rot.z = Item_ProbeLateralGroundPitch(effect->offset, effect->rot.y, 5.0f, 1.0f);
        }
    }
    Vec3_Copy(&effect->pos, &effect->offset);
    effect->scale = effect->param[2];
    opacity = 2.0f * (1.0f - effect->param[1]);
    if (1.0f < opacity) opacity = 1.0f;
    if (effect->variant == 0) effect->slot.alpha = opacity;
    else effect->slot.alpha = opacity;
    effect->slot.alpha *= effect->param[0];
    if (!KartFx_BoostExhaustRayTick_bss_806D14B8) {
        KartFx_BoostExhaustRayTick_data_8041A280[1].entries[0] = lbl_8032A354.entries[0];
        KartFx_BoostExhaustRayTick_data_8041A280[1].entries[1] = lbl_8032A354.entries[1];
        KartFx_BoostExhaustRayTick_bss_806D14B8 = 1;
    }
    colors = &KartFx_BoostExhaustRayTick_data_8041A280[effect->flags[0]];
    Vec3_Lerp(&effect->slot.color, colors->entries[1], colors->entries[0], effect->param[1]);
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    if (effect->variant == 0) effect->param[1] += lbl_806D51D4;
    else effect->param[1] += lbl_806D51D4;
    if (1.0f < effect->param[1]) { DrawEffect_Free(effect); return; }
    Matrix4_Identity(matrix);
    Mtx44_Scale_PerAxis(matrix, matrix, 2.0f * effect->scale, 2.0f * effect->scale, effect->scale);
    Matrix4_PreMultiplyRotY(lbl_806D5348, matrix, matrix);
    Matrix4_PreMultiplyRotX(lbl_806D52B8, matrix, matrix);
    Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
    Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotY(effect->rot.y, matrix, matrix);
    Mtx44_Translate(matrix, matrix, effect->pos);
    DbgScene_CopyMatrix3x4Transpose(effect->slot.mtx, matrix);
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
}

/* ---- EffectVfx10_KartTrail_Tick (0x800BD900) ---- */
/* KartFx_MasterTick passes the owner's payload to the Group E dispatcher. */
typedef struct KartTrailPayload {
    unsigned char pad00[0x18];
    Vec offset;
    unsigned char pad24[0x18];
    float charge;
} KartTrailPayload;

static inline int KartTrail_GetCharacter(KartDriver *driver)
{
    int slot;
    int character;

    if (driver == 0) {
        return -1;
    }
    slot = driver->slot;
    if (slot < 0 || slot > 3) {
        return -1;
    }
    if (g_gameMode == 2) {
        if (((unsigned int)PcbSlot_GetByIndex(slot)[6] >> 1 & 3) < 2) {
            return -1;
        }
    } else {
        if (g_kartVariant < 2) {
            return -1;
        }
        if (g_cupId >= 9) {
            return -1;
        }
    }
    character = driver->chara;
    if (character < 0 || character >= 15) {
        return -1;
    }
    return character;
}

void EffectVfx10_KartTrail_Tick(DrawEffect *self)
{
    float root[4][4];
    float m[4][4];
    float t[4][4];
    Vec slide;
    Vec off;
    KartTrailPayload *payload;

    payload = (KartTrailPayload *)&self->children[0]->target;

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));

    switch (self->state) {
    case 0: {
        int character;

        VfxSlot_BindResource(&self->slot, 0xA);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->param[0] = 0.0f;
        self->param[1] = 0.0f;
        if (KartTrail_GetCharacter(self->driver) >= 0) {
            const Vec *color = &EffectVfx9_DriftSpark_Tick_rodata_8032A348;
            self->slot.color.x = color->x;
            self->slot.color.y = color->y;
            self->slot.color.z = color->z;
        }
        self->state++;
        self->flags[0] = 0;
        character = KartTrail_GetCharacter(self->driver);
        self->param[2] = character < 0 ? 1.0f : lbl_8032A294[character];
    }
    case 1:
        break;
    }

    if (0.1f <= payload->charge) {
        self->param[0] += 0.1f;
        if (1.0f < self->param[0]) {
            self->param[0] = 1.0f;
        }
        self->flags[0] = 1;
    } else {
        self->param[0] -= 0.05f;
        if (self->param[0] < 0.0f) {
            self->param[0] = 0.0f;
            self->flags[0] = 0;
        }
    }
    self->slot.alpha = self->param[0];
    if (self->flags[0]) {
        if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    } else {
        self->slot.visible = 0;
    }

    if (self->slot.visible) {
        Vec2_RotateY(&slide, &payload->offset, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            self->param[1] += 0.05f;
            if (1.0f < self->param[1]) {
                self->param[1] = 1.0f;
            }
        } else {
            self->param[1] -= 0.05f;
            if (self->param[1] < -1.0f) {
                self->param[1] = -1.0f;
            }
        }
        VfxSlot_SetUVScroll(&self->slot, 0.05f * self->param[1], 0.0f);
    }

    self->scale = 1.5f * self->param[2];
    if (self->slot.visible) {
        off = lbl_8032A418;
        off.z = -8.0f * self->param[2];
        Matrix4_Copy(m, root);
        Matrix4_Identity(t);
        Matrix4_PreMultiplyRotY(lbl_806D5348, t, t);
        Mtx44_Translate(t, t, off);
        Matrix4_Multiply(m, t, m);
        Matrix4_Identity(t);
        Mtx44_Scale_PerAxis(t, t, self->scale * EffectVfx10_KartTrail_Tick_data_8041A274.x, self->scale * EffectVfx10_KartTrail_Tick_data_8041A274.y, self->scale * EffectVfx10_KartTrail_Tick_data_8041A274.z);
        Matrix4_Multiply(m, t, m);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

/* EffectVfx9_DriftSpark_Tick (0x800BDD74): drift spark flare (resource 9)
 * at a rear wheel joint on the outer side of the slide. It pulses with a
 * sine over its short life and is aimed outward from the kart. */

extern const float lbl_806D5354; /* 30 degrees in radians */
extern const Vec EffectVfx9_DriftSpark_Tick_rodata_8032A348;
extern float KartCharacterParam_GetBoostFxSizeFactor(void *driver);
extern void VfxSlot_SetScaleVec3(void *slot, float x, float y, float z);
extern void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
extern float Vec3_ToPitch(const Vec *v);
extern float Vec3_ToYaw(const Vec *v);
extern double sin(double x);

static inline int DriftSpark_GetCharacter(KartDriver *driver)
{
    int slot;
    int character;

    if (driver == 0) {
        return -1;
    }
    slot = driver->slot;
    if (slot < 0 || slot > 3) {
        return -1;
    }
    if (g_gameMode == 2) {
        if (((unsigned int)PcbSlot_GetByIndex(slot)[6] >> 1 & 3) < 2) {
            return -1;
        }
    } else {
        if (g_kartVariant < 2) {
            return -1;
        }
        if (g_cupId >= 9) {
            return -1;
        }
    }
    character = driver->chara;
    if (character < 0 || character >= 15) {
        return -1;
    }
    return character;
}

void EffectVfx9_DriftSpark_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec slide;
    Vec trans;
    Vec joint;
    Vec pos;
    Vec dir;
    Vec rot;
    Vec c1;
    Vec c2;
    Vec c3;
    Vec c4;
    float sx;
    float yaw;
    float size;

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 9);
        Vec2_RotateY(&slide, &self->vel, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            self->flags[0] = 1;
        } else {
            self->flags[0] = 0;
        }
        if (DriftSpark_GetCharacter(self->driver) >= 0) {
            self->slot.color.x = EffectVfx9_DriftSpark_Tick_rodata_8032A348.x;
            self->slot.color.y = EffectVfx9_DriftSpark_Tick_rodata_8032A348.y;
            self->slot.color.z = EffectVfx9_DriftSpark_Tick_rodata_8032A348.z;
        }
        self->param[0] = 0.0f;
        self->param[1] = 0.5f * self->scale + 0.5f;
        self->state++;
    case 1:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->param[0] += 0.1f;
    if (1.0f < self->param[0]) {
        DrawEffect_Free(self);
        return;
    }

    self->scale = 0.4f * KartCharacterParam_GetBoostFxSizeFactor(self->driver);
    sx = self->scale;
    {
        float s = sin(lbl_806D5348 * self->param[0]);
        float sy = self->param[1] * (4.0f * (self->scale * ((1.0f + s) / 2.0f)));
        if (self->variant != 0) {
            sy *= 0.5f;
        }
        VfxSlot_SetScaleVec3(&self->slot, sx, sy, self->scale);
    }
    yaw = 0.017453289f * (45.0f * self->param[0] + 135.0f);
    if (self->flags[0]) {
        yaw *= -1.0f;
    }
    size = 2.2f * KartCharacterParam_GetBoostFxSizeFactor(self->driver);
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (!self->flags[0]) {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 6));
    } else {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 7));
    }
    GetSpawnPosition(&pos, 0.0f, 0.0f, 1.5f * size);
    Vec2_RotateY(&pos, &pos, yaw);
    c1 = pos;
    Mtx44_TransformVec3(&pos, root, &c1);
    Vec3_Subtract_DestFirst(&pos, &pos, &trans);
    Vec3_Add_DestFirst(&pos, &pos, &joint);
    GetSpawnPosition(&dir, 0.0f, 0.0f, 1.0f);
    Vec2_RotateX(&dir, &dir, lbl_806D5354);
    Vec2_RotateY(&dir, &dir, yaw);
    c2 = dir;
    Mtx44_TransformVec3(&dir, root, &c2);
    Vec3_Subtract_DestFirst(&dir, &dir, &trans);
    rot.x = Vec3_ToPitch(&dir);
    rot.y = Vec3_ToYaw(&dir);
    rot.z = 0.0f;
    Vec3_Copy(&self->pos, &pos);
    Vec3_Copy(&self->rot, &rot);
    c3 = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &c3);
    c4 = self->rot;
    VfxSlot_SetRotationXYZFromVec(&self->slot, &c4);
    self->slot.alpha = 1.0f;
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

extern const float lbl_806D51C0; /* 0.0 */
extern const float lbl_806D51C4; /* 1.0 */
extern const float lbl_806D51CC; /* 5.0 */
extern const float lbl_806D5230; /* -1.0 */
extern const float lbl_806D5308; /* 12.0 */

extern void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyTranslation(float x, float y, float z, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float out[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *driver);

static inline int VfxSlot_GetDoneFlag(DrawEffect *self)
{
    return self->slot.animDone;
}

void EffectVfx16_StarItemBurst_Tick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x10);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 1;
        self->slot.alpha = lbl_806D51C4;
        self->scale = lbl_806D51C4;
        self->offset.x = Rand_RangeFloat(lbl_806D5230, lbl_806D51C4);
        self->offset.y = lbl_806D51C0;
        self->offset.z = lbl_806D51C0;
        self->state++;
        break;
    case 1:
        break;
    }
    if (VfxSlot_GetDoneFlag(self) == 1) {
        DrawEffect_Free(self);
        return;
    }
    if (self->driver != 0) {
        float x;
        float y;
        float z;

        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        x = lbl_806D51CC * self->offset.x;
        y = self->offset.y;
        z = self->offset.z - lbl_806D5308;
        Matrix4_Identity(local);
        Matrix4_PreMultiplyTranslation(x, y, z, local, local);
        Matrix4_Multiply(root, local, root);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx15_StarItemAura_Tick (0x800BE3A0): star-item aura (resource 0xF)
 * on the kart root, turned 180 degrees about Y. It fades in while the
 * linked item is in state 6 and plays faster with the item's speed. */

extern const float lbl_806D51C8; /* 0.1 */
extern const float lbl_806D51D0; /* 3.0 */
extern void VfxSlot_SetAnimSpeed(void *slot, float speed);

void EffectVfx15_StarItemAura_Tick(DrawEffect *self)
{
    float root[4][4];
    float rot[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0xF);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = lbl_806D51C4;
        self->state++;
    case 1:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }

    if (self->child != 0) {
        float speed;
        if ((int)self->child[0xD4] == 6 || (int)self->child[0xD5] == 6) {
            self->slot.alpha += lbl_806D51C8;
            if (1.0f < self->slot.alpha) {
                self->slot.alpha = 1.0f;
            }
            self->slot.visible = 1;
        } else {
            self->slot.alpha -= lbl_806D51C8;
            if (self->slot.alpha < 0.0f) {
                self->slot.alpha = 0.0f;
                self->slot.visible = 0;
            }
        }
        speed = Vec3_Magnitude_Wrapper((Vec *)(self->child + 0xE4)) / 3.0f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        if (3.0f < speed) {
            speed = 3.0f;
        }
        VfxSlot_SetAnimSpeed(&self->slot, speed);
    }

    if (self->slot.alpha < 0.0f) {
        self->slot.visible = 0;
    } else if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    if (self->slot.visible && self->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Matrix4_Identity(rot);
        Matrix4_PreMultiplyRotY(lbl_806D5348, rot, rot);
        Matrix4_Multiply(root, rot, root);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

/* EffectVfx13or14_MushroomDust_Tick (0x800BE5A0): mushroom boost dust puff
 * (resource 0x13 or 0x14) spinning around one of the kart's rear joints. */

/* rear-wheel joint table {2, 3} */
extern const int lbl_806D51AC;
extern const int lbl_806D51B0;
extern int Rand_RangeIntMax(int max);

void EffectVfx13or14_MushroomDust_Tick(DrawEffect *self)
{
    Vec trans;
    Vec joint;
    Vec local;
    Vec pos;
    float root[4][4];

    switch (self->state) {
    case 0:
        if (Rand_RangeIntMax(0x10) % 16 != 0) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        self->slot.alpha = 0.0f;
        self->param[0] = Rand_RangeFloat(0.8f, 1.2f);
        self->param[1] = 0.0f;
        self->offset.x = Rand_RangeFloat(-1.0f, 1.0f);
        self->offset.y = 0.0f;
        self->offset.z = 0.0f;
        self->timers[0] = 5;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[2] = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->slot.alpha -= 0.060000002f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
    } else {
        self->slot.alpha += 0.1f;
        if (0.6f < self->slot.alpha) {
            self->slot.alpha = 0.6f;
        }
    }

    self->param[1] = BuildOrientationFromYaw(0.13962631f + self->param[1]);
    GetSpawnPosition(&self->pos, 0.0f, -2.5f, 0.0f);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->offset);
    Vec3_Scale(KartCharacterParam_GetBoostFxSizeFactor(self->driver), &self->pos, &self->pos);
    Vec2_RotateX(&self->pos, &self->pos, self->param[1]);
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    local = self->pos;
    Mtx44_TransformVec3(&self->pos, root, &local);
    Mtx44_GetTranslation_ColMajor(&trans, root);
    Vec3_Subtract_DestFirst(&self->pos, &self->pos, &trans);
    {
        int joints[2];
        joints[0] = lbl_806D51AC;
        joints[1] = lbl_806D51B0;
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, joints[self->variant]));
    }
    Vec3_Add_DestFirst(&self->pos, &joint, &self->pos);
    self->pos.y += 0.5f;
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[2]);
    self->scale = 0.4f * self->param[0];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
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

/* EffectVfx13_14_84_85_BoostSpark_Tick (0x800BE8E4): boost spark (resources
 * 0x13/0x14, or 0x84/0x85 for the type-4 variant) thrown from a wheel
 * joint. Sparks burst out, slow down, drop and fade. */

void EffectVfx13_14_84_85_BoostSpark_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec joint;
    Vec trans;
    Vec dir;
    Vec local;
    Vec pos;

    if (!self->flags[1]) {
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 6));
        } else {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 7));
        }
    } else {
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 2));
        } else {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->driver, 3));
        }
    }

    switch (self->state) {
    case 0: {
        float yaw;

        if ((int)(unsigned char)self->flags[0] == 4) {
            if (Rand_RangeIntMax(0x10) % 2 != 0) {
                VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
            }
        } else {
            if (Rand_RangeIntMax(0x10) % 2 != 0) {
                VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
            } else {
                VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
            }
        }
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.8f;
        }
        self->param[0] = Rand_RangeFloat(0.6f, 1.4f);
        self->param[1] = 1.0f;
        switch ((int)(unsigned char)self->slot.resource) {
        case 0x84:
            self->param[0] *= 0.4f;
            break;
        case 0x85:
            self->param[0] *= 0.4f;
            break;
        case 0x14:
            self->param[0] *= 0.4f;
            break;
        case 0x13:
            self->param[0] *= 0.1f;
            break;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        yaw = Mtx44_GetYawOfPosZ(root);
        if ((int)(unsigned char)self->flags[0] == 4) {
            if (!self->flags[1]) {
                GetSpawnPosition(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
                Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-60.0f, -45.0f));
                Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
            } else {
                GetSpawnPosition(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 2.0f));
                Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-45.0f, -20.0f));
                Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
            }
        } else {
            float rel = BuildOrientationFromYaw(Vec3_ToYaw(&self->vel) - yaw);
            GetSpawnPosition(&dir, 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-50.0f, -45.0f));
            Vec2_RotateY(&dir, &dir, rel);
            Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
        }
        local = dir;
        Mtx44_TransformVec3(&dir, root, &local);
        Vec3_Subtract_DestFirst(&self->vel, &dir, &trans);
        self->offset.x = Rand_RangeFloat(-2.0f, 2.0f);
        self->offset.y = Rand_RangeFloat(-2.0f, 2.0f);
        self->offset.z = Rand_RangeFloat(-2.0f, 2.0f);
        self->timers[0] = 0;
        Vec3_Scale(0.2f, &self->vel, &self->vel);
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->param[2] = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->state++;
    }
    case 1:
        if (self->timers[0] == 0) {
            Vec3_Scale(5.0f, &self->vel, &self->vel);
            self->timers[0] = 5;
            self->state++;
        }
        break;
    case 2:
        if ((int)(unsigned char)self->flags[0] == 4) {
            self->vel.y -= 0.07f;
        } else {
            self->vel.y -= 0.11f;
        }
        if (self->timers[0] == 0) {
            self->param[1] -= 0.34f;
            if (self->param[1] < 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &joint, &self->offset);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[2]);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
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

/* EffectVfx134_KartHitBurst_Tick (0x800BEF18): smoke burst (resource 0x86)
 * thrown backward in kart space; it grows by a random rate while it fades
 * and is drawn through an explicit model matrix offset 5 units up. */

extern const float lbl_806D5304; /* 1.6 */
extern const float lbl_806D5368; /* 1.8 */
extern const float lbl_806D536C; /* 0.12 */
extern void VfxSlot_BindResource(void *slot, int res);
extern void VfxSlot_SetMatrixSourceEnabled(void *slot, int on);
extern void Mtx44_Scale_Uniform(float s, float dst[4][4], float src[4][4]);
extern void Matrix4_Multiply(float dst[4][4], float a[4][4], float b[4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void Mtx44_Translate_ByValue(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#endif
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);

void EffectVfx134_KartHitBurst_Tick(DrawEffect *self)
{
    float m[4][4];
    float t[4][4];
    float kart[4][4];
    Vec origin;
    Vec local;

    Mtx_TransposeToMtx44(kart, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        GetSpawnPosition(&self->vel, lbl_806D51C0, lbl_806D51C0, lbl_806D51C4);
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D5348);
        local = self->vel;
        Mtx44_TransformVec3(&self->vel, kart, &local);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->slot.alpha = lbl_806D51C4;
        self->param[0] = Rand_RangeFloat(lbl_806D5304, lbl_806D5368);
        self->param[1] = lbl_806D51C4;
        self->scale = self->param[0] * self->param[1];
        self->param[2] = Rand_RangeFloat(lbl_806D51C8, lbl_806D536C);
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->state++;
    case 1:
        self->slot.alpha -= lbl_806D51C8;
        if (self->slot.alpha < lbl_806D51C0) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
        self->param[1] += self->param[2];
        self->scale = self->param[0] * self->param[1];
        Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyTranslation(lbl_806D51C0, lbl_806D51C0, lbl_806D51CC, m, m);
        Matrix4_Multiply(m, m, kart);
        Matrix4_Identity(t);
        Mtx44_Translate(t, t, self->offset);
        Matrix4_Multiply(m, m, t);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx29_30_Item4SubFlame_Tick (0x800BF174): flame jet (resource 0x1D
 * or 0x1E) on the kart root while the linked item is in state 4. Its height
 * follows a 5-key piecewise-linear curve over the frame counter.
 * The segment loop is unrolled by the compiler and the curve is passed as an
 * expression (regalloc_patterns 62). */

extern FlameCurve EffectVfx29_30_Item4SubFlame_Tick_data_8041A224[];
extern const float lbl_806D51BC; /* 2.0 */
extern const float lbl_806D5344; /* 100.0 */

/* A two-row window: the value row is five floats after the key row. */
static inline void FlameCurve_Segment(float (*k)[5], float t, float *out)
{
    float k0 = k[0][0];
    if (k0 <= t && t < k[0][1]) {
        *out = (t - k0) * ((k[1][1] - k[1][0]) / (k[0][1] - k0)) + k[1][0];
    }
}

static inline float FlameCurve_Evaluate(FlameCurve *curve, float t)
{
    float height;

    if (curve->keys[4] <= t) {
        height = curve->values[4];
    } else {
        int i;

        for (i = 0; i < 4; i++) {
            FlameCurve_Segment((float (*)[5])((char *)curve + i * sizeof(float)), t, &height);
        }
    }
    return height;
}

void EffectVfx29_30_Item4SubFlame_Tick(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];
    unsigned char *item;
    int active;

    switch (self->state) {
    case 0:
        if (self->variant == 0) {
            VfxSlot_BindResource(&self->slot, 0x1D);
        } else {
            VfxSlot_BindResource(&self->slot, 0x1E);
        }
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = 1.0f;
        self->scale = 1.0f;
        self->flags[0] = 0;
        self->param[0] = 0.0f;
        self->param[1] = 0.0f;
        self->state++;
    case 1:
        break;
    }

    item = self->child;
    active = 0;
    if (item != 0 && (int)item[0xD4] == 4 && (int)item[0xD5] == 4 && lbl_806D51BC <= *(float *)(item + 0xF0)) {
        active = 1;
    }
    if (active && !self->flags[0]) {
        self->param[0] = 0.0f;
    }
    self->flags[0] = active;
    self->param[0] += 1.0f;
    if (60.0f < self->param[0]) {
        self->param[0] = 60.0f;
    }
    if (active) {
        self->param[1] = 1.0f;
    }
    self->param[1] -= 0.3f;
    if (self->param[1] < 0.0f) {
        self->param[1] = 0.0f;
    }
    if (self->param[1] != lbl_806D51C0) {
        self->slot.visible = 1;
        if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    } else {
        self->slot.visible = 0;
    }

    if (self->slot.visible) {
        float height;
        int idx = self->variant;

        height = FlameCurve_Evaluate(EffectVfx29_30_Item4SubFlame_Tick_data_8041A224 + idx, self->param[0]);

        height /= lbl_806D5344;
        if (height == lbl_806D51C0) {
            self->slot.visible = 0;
            return;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        Matrix4_Identity(scale);
        Mtx44_Scale_PerAxis(scale, scale, lbl_806D51C4, height * self->param[1], lbl_806D51C4);
        Matrix4_Multiply(root, scale, root);
        DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

/* children[0] is the effect both flames follow; [1] and [2] are the flames. */
void EffectItem4SpawnSubFlamePair_Tick(DrawEffect *self)
{
    DrawEffectLinks *work = (DrawEffectLinks *)(&self->target);
    int i;

    switch (self->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            work->children[i + 1] = DrawEffect_SpawnDirect(EffectVfx29_30_Item4SubFlame_Tick);
            if (work->children[i + 1] != 0) {
                work->children[i + 1]->driver = work->driver;
                work->children[i + 1]->children[0] = work->children[0];
                work->children[i + 1]->variant = i;
            }
        }
        self->state++;
        break;
    case 1:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(work->children[1]);
        DrawEffect_Free(work->children[2]);
        work->children[1] = 0;
        work->children[2] = 0;
        DrawEffect_Free(self);
    }
}

/* EffectItemChainIndicator_Tick (0x800BF5B0): a chain of six ribbon
 * segments that trails a kart joint. The head effect (index 0) follows
 * the joint, spawns five child segments and, whenever it has moved far
 * enough, shifts every segment's pose one link down the chain; each
 * segment rebuilds its billboard matrix and the two end points the
 * ribbon renderer joins. Command 1 detaches the children, command 2
 * fades the chain out.
 */

extern const float lbl_806D5208; /* 0.8 */
extern const float lbl_806D5270; /* 6.0 */
extern const float lbl_806D5284; /* 0.02 */
extern const float lbl_806D528C; /* 0.01 */
extern const float lbl_806D5374; /* 0.85 */

extern void TireSprite_Queue(void);
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern char ItemObject_GetGroundTypeAt(Vec *, float *, void *);
static inline char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *y, void *n) { return ItemObject_GetGroundTypeAt(&pos, y, n); }
#endif
extern unsigned char *PcbSlot_GetByIndex(int idx);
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
extern void PSMTXMultVec(void *m, const Vec *src, Vec *dst);
extern void DrawEffect_Free(void *self);

void EffectItemChainIndicator_Tick(DrawEffect *self);

/* The chain's own view of the effect from 0xCC on (child = 0xDC,
 * kart = driver, type..color = flags[0..3]). */
typedef struct ChainData {
    unsigned char pad0[0x10];
    DrawEffect *child[5];    /* 0x10 */
    unsigned char pad24[0x2C];
    KartDriver *kart;        /* 0x50 */
    Vec prevPos;             /* 0x54 */
    unsigned char pad60[0x64];
    signed char type;        /* 0xC4 */
    signed char variant;     /* 0xC5 */
    signed char visCheck;    /* 0xC6 */
    unsigned char color;     /* 0xC7 */
} ChainData;

#define CHILD(c, i) ((c)->child[i])
#define KART(c) ((c)->kart)

static inline int Chain_GetColorIndex(KartDriver *kart)
{
    int ch;
    int v;

    if (kart == 0) {
        return -1;
    }
    ch = kart->slot;
    if (ch < 0 || ch > 3) {
        return -1;
    }
    if (g_gameMode == 2) {
        if ((unsigned int)((PcbSlot_GetByIndex(ch)[6] >> 1) & 3) < 2) {
            return -1;
        }
    } else if (g_kartVariant < 2) {
        return -1;
    } else if (g_cupId >= 9) {
        return -1;
    }
    v = kart->chara;
    if (v < 0 || v >= 15) {
        return -1;
    }
    return v;
}

static inline void Chain_BuildMatrix(DrawEffect *e, float m[4][4])
{
    if (e != 0) {
        Matrix4_Identity(m);
        Matrix4_PreMultiplyTranslation(lbl_806D51C0, lbl_806D51C0, lbl_806D5230, m, m);
        Matrix4_PreMultiplyRotZ(e->rot.z, m, m);
        Matrix4_PreMultiplyRotX(e->rot.x, m, m);
        Matrix4_PreMultiplyRotY(e->rot.y, m, m);
        Mtx44_Translate(m, m, e->pos);
        DbgScene_CopyMatrix3x4Transpose(e->slot.mtx, m);
    }
}

static inline void Chain_UpdateEnds(DrawEffect *e, Vec *ends, Vec *right)
{
    Vec v;

    if (e != 0) {
        v.z = lbl_806D51C0;
        v.y = lbl_806D51C0;
        v.x = -e->flags[3];
        PSMTXMultVec(e->slot.mtx, &v, &ends[0]);
        v.x = e->flags[3];
        PSMTXMultVec(e->slot.mtx, &v, right);
        e->slot.mtx[0][2] = ends[0].x;
        e->slot.mtx[1][2] = ends[0].y;
        e->slot.mtx[2][2] = ends[0].z;
        e->slot.mtx[0][3] = ends[1].x;
        e->slot.mtx[1][3] = ends[1].y;
        e->slot.mtx[2][3] = ends[1].z;
    }
}

static inline void Chain_Link(DrawEffect *cur, DrawEffect *prev)
{
    if (cur != 0 && prev != 0) {
        cur->slot.mtx[0][0] = prev->slot.mtx[0][3];
        cur->slot.mtx[1][0] = prev->slot.mtx[1][3];
        cur->slot.mtx[2][0] = prev->slot.mtx[2][3];
        cur->slot.mtx[0][1] = prev->slot.mtx[0][2];
        cur->slot.mtx[1][1] = prev->slot.mtx[1][2];
        cur->slot.mtx[2][1] = prev->slot.mtx[2][2];
    }
}

/* fakematch (permuter): sharing the caller's index keeps it in r29 while
 * the saved output pointer is initialized before the child cursor.
 * natural: a loop-local index with &ends[1] computed in Chain_UpdateEnds. */
static inline void Chain_UpdateChildren(ChainData *c, const Vec *pos, float matrix[4][4],
                                        Vec ends[2], int *index)
{
    Vec *right = &ends[1];
    for (*index = 0; *index < 5; ++*index) {
        if (CHILD(c, *index) != 0) {
            Vec3_Copy(&CHILD(c, *index)->slot.fixedPos, pos);
        }
        Chain_BuildMatrix(CHILD(c, *index), matrix);
        Chain_UpdateEnds(CHILD(c, *index), ends, right);
    }
}

static inline void Chain_RebuildHead(DrawEffect *self, float matrix[4][4], Vec ends[2])
{
    Chain_BuildMatrix(self, matrix);
    Chain_UpdateEnds(self, ends, &ends[1]);
}

void EffectItemChainIndicator_Tick(DrawEffect *self)
{
    ChainData *c = (ChainData *)&self->target;
    float m[4][4];
    float mc[4][4];
    float ms[4][4];
    Vec ec[2];
    Vec es[2];
    Vec pos;
    Vec d;
    int i;

    if (self->flags[0] == 0) {
        switch (self->variant) {
        case 0:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 6));
            break;
        case 1:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 7));
            break;
        case 2:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 4));
            break;
        case 3:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(KART(c), 5));
            break;
        }
        {
            float groundY;

            Mtx44_GetTranslation_ColMajor(&pos, m);
            if (ItemObject_GetGroundTypeAt(pos, &groundY, 0)) {
                pos.y = lbl_806D5374 + groundY;
            }
        }
    }

    switch (self->state) {
    case 0: {
        int idx;

        switch (c->variant) {
        case 1:
            self->slot.active = 0;
            break;
        case 3:
            self->slot.active = 2;
            break;
        case 2:
            self->slot.active = 4;
            break;
        default:
            self->slot.active = 0;
            break;
        }
        if (c->type == 5) {
            self->slot.active++;
        }
        self->slot.draw = (void (*)(VfxSlot *))TireSprite_Queue;
        self->slot.alpha = lbl_806D5208;
        self->slot.visible = 0;
        c->visCheck = 0;
        if (c->type == 0) {
            Vec3_Copy(&c->prevPos, &pos);
            for (i = 0; i < 5; i++) {
                CHILD(c, i) = (DrawEffect *)DrawEffect_SpawnDirect(EffectItemChainIndicator_Tick);
                if (CHILD(c, i) != 0) {
                    CHILD(c, i)->flags[0] = i + 1;
                    CHILD(c, i)->flags[1] = c->variant;
                    CHILD(c, i)->driver = KART(c);
                }
            }
        }
        idx = Chain_GetColorIndex(KART(c));
        if (idx < 0) {
            c->color = 2;
        } else {
            c->color = (int)EffectItemChainIndicator_Tick_rodata_8032A36C.scales[idx];
        }
        self->state++;
    }
    case 1:
        if (c->type == 0) {
            if (lbl_806D5270 < Vec3_DistanceSqrt(&pos, &c->prevPos)) {
                for (i = 4; i >= 1; i--) {
                    DrawEffect *cur = CHILD(c, i);
                    if (cur != 0 && CHILD(c, i - 1) != 0) {
                        Vec3_Copy(&cur->pos, &CHILD(c, i - 1)->pos);
                        Vec3_Copy(&CHILD(c, i)->rot, &CHILD(c, i - 1)->rot);
                        CHILD(c, i)->scale = CHILD(c, i - 1)->scale;
                        CHILD(c, i)->flags[2] = CHILD(c, i - 1)->flags[2];
                    }
                }
                if (CHILD(c, 0) != 0) {
                    Vec3_Subtract_DestFirst(&d, &pos, &c->prevPos);
                    Vec3_Copy(&CHILD(c, 0)->pos, &pos);
                    CHILD(c, 0)->rot.x = Vec3_ToPitch(&d);
                    CHILD(c, 0)->rot.y = Vec3_ToYaw(&d);
                    CHILD(c, 0)->rot.z = Item_ProbeLateralGroundPitch(CHILD(c, 0)->pos,
                                                                         CHILD(c, 0)->rot.y, lbl_806D51BC,
                                                                         lbl_806D51C4);
                    CHILD(c, 0)->scale = Vec3_Magnitude_Wrapper(&d);
                    CHILD(c, 0)->flags[2] = 1;
                }
                Chain_UpdateChildren(c, &pos, mc, ec, &i);
                for (i = 4; i > 0; i--) {
                    Chain_Link(CHILD(c, i), CHILD(c, i - 1));
                    if (CHILD(c, i) != 0 && CHILD(c, i - 1) != 0) {
                        if (CHILD(c, i)->flags[2] == 0) {
                            CHILD(c, i - 1)->slot.active |= 1;
                        } else {
                            *(signed char *)&CHILD(c, i - 1)->slot.active &= ~1;  /* read as signed here (clrrwi) */
                        }
                    }
                }
                Vec3_Copy(&c->prevPos, &pos);
            }
            Vec3_Copy(&self->pos, &pos);
            Vec3_Subtract_DestFirst(&self->vel, &self->pos, &c->prevPos);
            self->scale = Vec3_Magnitude_Wrapper(&self->vel);
            self->rot.x = Vec3_ToPitch(&self->vel);
            self->rot.y = Vec3_ToYaw(&self->vel);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, self->rot.y, lbl_806D51BC,
                                                         lbl_806D51C4);
            Chain_RebuildHead(self, ms, es);
            Chain_Link(CHILD(c, 0), self);
            Vec3_Copy(&self->slot.fixedPos, &pos);
        }
        if (self->finished == 1) {
            if (c->type == 0) {
                for (i = 0; i < 5; i++) {
                    if (CHILD(c, i) != 0) {
                        CHILD(c, i)->finished = 1;
                    }
                    CHILD(c, i) = 0;
                }
            }
            self->state++;
            return;
        }
        if (self->finished == 2) {
            self->slot.alpha -= lbl_806D5284;
            for (i = 0; i < 5; i++) {
                if (CHILD(c, i) != 0) {
                    CHILD(c, i)->slot.alpha = self->slot.alpha;
                }
            }
            if (self->slot.alpha < lbl_806D51C0) {
                for (i = 0; i < 5; i++) {
                    if (CHILD(c, i) != 0) {
                        DrawEffect_Free(CHILD(c, i));
                    }
                    CHILD(c, i) = 0;
                }
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    case 2:
        self->slot.alpha -= lbl_806D528C;
        if (self->slot.alpha < lbl_806D51C0) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (c->visCheck) {
        if (KART(c)->visible_238 == 0) {
            self->slot.visible = 0;
        } else if (FinalLapCoinJump_CheckActiveForObject(KART(c))) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
}

/* EffectVfx6D_KartSmokeSpark_Tick (0x800C0004): smoke spark (resource 0x6D)
 * spawned at a jittered point behind the kart; it fades in, follows the
 * kart with growing slack, then grows and fades out. */

extern const Vec EffectVfx6D_KartSmokeSpark_Tick_rodata_8032A3F4; /* {0, 0, -10} */

void EffectVfx6D_KartSmokeSpark_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec kartPos;
    Vec diff;
    Vec off;
    Vec pos;

    if (self->driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
        off = EffectVfx6D_KartSmokeSpark_Tick_rodata_8032A3F4;
        Mtx44_TransformVec3(&kartPos, root, &off);
    }

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        switch (self->flags[0]) {
        case 1:
            GetSpawnPosition(&self->slot.color, 1.0f, 1.0f, 1.0f);
            break;
        case 2:
            GetSpawnPosition(&self->slot.color, 1.0f, 1.0f, 0.9f);
            break;
        case 3:
            GetSpawnPosition(&self->slot.color, 0.7f, 0.6f, 0.3f);
            break;
        }
        self->param[0] = 1.0f;
        self->param[1] = 3.0f * Rand_RangeFloat(0.5f, 1.5f);
        self->param[2] = 0.0f;
        if (self->driver != 0) {
            Vec3_Copy(&self->pos, &kartPos);
        }
        self->pos.x += Rand_RangeFloat(-2.0f, 2.0f);
        self->pos.y += Rand_RangeFloat(-2.0f, 2.0f);
        self->pos.z += Rand_RangeFloat(-2.0f, 2.0f);
        if (self->driver != 0) {
            Vec3_Copy(&self->offset, &kartPos);
            Vec3_Subtract_DestFirst(&self->origin, &self->pos, &kartPos);
            self->param[3] = 0.0f;
        }
        self->state++;
    case 1:
        self->param[2] += 0.25f;
        if (1.0f <= self->param[2]) {
            self->param[2] = 1.0f;
            self->state++;
        }
        break;
    case 2:
        self->param[0] += 0.015f;
        self->param[2] -= 0.05f;
        if (self->param[2] <= 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (self->driver != 0) {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->offset, &kartPos);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (len != lbl_806D51C0 && self->param[3] < len) {
            Vec3_Scale(1.0f / len * self->param[3], &diff, &diff);
            Vec3_Add_DestFirst(&self->offset, &kartPos, &diff);
        }
        Vec3_Add_DestFirst(&self->pos, &self->offset, &self->origin);
        self->param[3] += 1.0f;
    }

    self->scale = self->param[0] * self->param[1];
    if ((int)(unsigned char)self->flags[0] != 3) {
        self->slot.alpha = 0.5f * self->param[2];
    } else if (self->driver == 0) {
        self->slot.alpha = 0.8f * self->param[2];
    } else {
        self->slot.alpha = 0.8f * self->param[2];
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
}

/* KartFx_DispatchGroupE_StateByte: the kart effect controller (KartFxState)
 * spawns the smoke, chain indicator, boost spark, star and drift effects for
 * the kart's state bytes. Aggregate resources remain external and are copied
 * once per loop iteration.
 */
typedef union StateTriple {
    struct { StatePair pair; signed char last; } parts;
    signed char value[3];
} StateTriple;
extern StatePair lbl_806D51A0, lbl_806D51A8;
/* These adjacent symbols are copied into a three-byte local aggregate. */
extern StatePair lbl_806D51A4;
extern signed char lbl_806D51A6;
extern const float lbl_806D51BC, lbl_806D51C0, lbl_806D51C4;
extern const float lbl_806D51C8, lbl_806D51D8, lbl_806D51E8;
extern const double lbl_806D5380;
void EffectVfx6D_KartSmokeSpark_Tick(DrawEffect *);
void EffectItemChainIndicator_Tick(DrawEffect *);
void EffectItem4SpawnSubFlamePair_Tick(DrawEffect *);
void EffectVfx134_KartHitBurst_Tick(DrawEffect *);
void EffectVfx13_14_84_85_BoostSpark_Tick(DrawEffect *);
void EffectVfx13or14_MushroomDust_Tick(DrawEffect *);
void EffectVfx15_StarItemAura_Tick(DrawEffect *);
void EffectVfx16_StarItemBurst_Tick(DrawEffect *);
void EffectVfx9_DriftSpark_Tick(DrawEffect *);
void EffectVfx10_KartTrail_Tick(DrawEffect *);
void KartFx_BoostExhaustRayTick(DrawEffect *);
DrawEffect *DrawEffect_SpawnDirect(void *callback);
void Vec3_Copy(Vec *, const Vec *);
int Rand_RangeIntMax(int);

void KartFx_DispatchGroupE_StateByte(void *owner, KartFxState *payload,
                                    ItemEffectBus *motion, int enabled) {
    if (enabled) {
        { int i; for (i = 0; i < 2; ++i) {
            StatePair kinds = lbl_806D51A0;
            if (payload->state[0] == kinds.value[i] &&
                payload->state[1] == kinds.value[i] &&
                payload->charge < lbl_806D51E8 &&
                lbl_806D51BC <= payload->speed && !payload->smokeCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx6D_KartSmokeSpark_Tick);
                if (effect) {
                    Mtx44_GetTranslation_RowMajor(&effect->pos,
                        KartDriver_GetKartRootMtx(payload->kart));
                    effect->flags[0] = kinds.value[i];
                    if (payload->kart->visible_238) effect->driver = payload->kart;
                }
                payload->smokeCooldown = 6;
            }
        } }
    }
    if (payload->smokeCooldown) --payload->smokeCooldown;
    { int kind; for (kind = 0; kind < 3; ++kind) {
        { int side; for (side = 0; side < 2; ++side) {
            StateTriple kinds;
            kinds.parts.pair = lbl_806D51A4;
            kinds.parts.last = lbl_806D51A6;
            if (payload->state[side] == kinds.value[kind] &&
                payload->kart->visible_238 &&
                (kind != 0 || lbl_806D51C8 <= payload->charge) &&
                payload->charge < lbl_806D51E8) {
                if (!payload->chain[kind][side]) {
                    payload->chain[kind][side] = DrawEffect_SpawnDirect(EffectItemChainIndicator_Tick);
                    if (payload->chain[kind][side]) {
                        payload->chain[kind][side]->driver = payload->kart;
                        Vec3_Copy(&payload->chain[kind][side]->vel, &payload->travel);
                        payload->chain[kind][side]->variant = (unsigned char)side;
                        payload->chain[kind][side]->flags[1] = payload->state[side];
                    }
                }
            } else if (payload->chain[kind][side]) {
                if (payload->state[side] != kinds.value[kind])
                    payload->chain[kind][side]->finished = 1;
                else payload->chain[kind][side]->finished = 2;
                payload->chain[kind][side] = 0;
            }
        } }
    } }
    if (enabled && payload->state[0] == 4 && payload->state[1] == 4 && !payload->flamePair) {
        payload->flamePair = DrawEffect_SpawnDirect(EffectItem4SpawnSubFlamePair_Tick);
        if (payload->flamePair) {
            payload->flamePair->driver = payload->kart;
            payload->flamePair->child = (unsigned char *)owner;
        }
    }
    if (enabled && (motion->mask & 0x100000ULL) != 0 &&
        lbl_806D51BC <= payload->speed && !payload->hitCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx134_KartHitBurst_Tick);
        if (effect) effect->driver = payload->kart;
        payload->hitCooldown = 5;
    }
    if (payload->hitCooldown) --payload->hitCooldown;
    if (enabled) {
        StatePair state;
        state.value[0] = payload->state[0];
        state.value[1] = payload->state[1];
        if ((motion->mask & 0x100000ULL) != 0) {
            state.value[0] = 4;
            state.value[1] = 4;
        }
        { int kind; for (kind = 0; kind < 2; ++kind) {
            { int side; for (side = 0; side < 2; ++side) {
                StatePair kinds = lbl_806D51A8;
                if (state.value[side] == kinds.value[kind] && lbl_806D51BC <= payload->speed) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx13_14_84_85_BoostSpark_Tick);
                    if (effect) {
                        effect->driver = payload->kart;
                        Vec3_Copy(&effect->vel, &payload->travel);
                        effect->variant = (unsigned char)side;
                        effect->flags[0] = state.value[side];
                        if (kind == 0 && Rand_RangeIntMax(15) % 2 != 0) effect->flags[1] = 1;
                    }
                }
            } }
        } }
    }
    if (enabled) {
        { int side; for (side = 0; side < 2; ++side) {
            if (payload->state[side] == 5 && lbl_806D51BC <= payload->speed && !payload->mushroomCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx13or14_MushroomDust_Tick);
                if (effect) {
                    effect->variant = (unsigned char)side;
                    effect->driver = payload->kart;
                }
                payload->mushroomCooldown = 3;
            }
        } }
    }
    if (payload->mushroomCooldown) --payload->mushroomCooldown;
    if (enabled && payload->state[0] == 6 && payload->state[1] == 6 && !payload->starAura) {
        payload->starAura = DrawEffect_SpawnDirect(EffectVfx15_StarItemAura_Tick);
        if (payload->starAura) {
            payload->starAura->driver = payload->kart;
            payload->starAura->child = (unsigned char *)owner;
        }
    }
    if (enabled && payload->state[0] == 6 && payload->state[1] == 6 &&
        lbl_806D51BC < payload->speed && !payload->starCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx16_StarItemBurst_Tick);
        if (effect) effect->driver = payload->kart;
        payload->starCooldown = 15;
    }
    if (payload->starCooldown) --payload->starCooldown;
    if (lbl_806D51C8 <= payload->charge) {
        float limit = 1.0f;
        payload->driftGrowth += lbl_806D51D8;
        if (limit < payload->driftGrowth) payload->driftGrowth = limit;
    } else payload->driftGrowth = lbl_806D51C0;
    if (enabled && lbl_806D51C8 <= payload->charge && !payload->driftCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx9_DriftSpark_Tick);
        if (effect) {
            effect->variant = payload->driftSide;
            effect->driver = payload->kart;
            Vec3_Copy(&effect->vel, &payload->travel);
            effect->scale = payload->driftGrowth;
        }
        payload->driftSide ^= 1;
        payload->driftCooldown = 5;
    }
    if (payload->driftCooldown) --payload->driftCooldown;
    if (enabled && lbl_806D51C8 <= payload->charge && !payload->chargeTrail) {
        payload->chargeTrail = DrawEffect_SpawnDirect(EffectVfx10_KartTrail_Tick);
        if (payload->chargeTrail) {
            payload->chargeTrail->driver = payload->kart;
            payload->chargeTrail->child = (unsigned char *)owner;
        }
    }
    if (lbl_806D51E8 <= payload->charge) {
        float limit = 1.0f;
        payload->exhaustGrowth += lbl_806D51D8;
        if (limit < payload->exhaustGrowth) payload->exhaustGrowth = limit;
    } else {
        payload->exhaustGrowth -= lbl_806D51D8;
        if (payload->exhaustGrowth < lbl_806D5380) payload->exhaustGrowth = lbl_806D51C0;
    }
    if (enabled && payload->exhaustGrowth != lbl_806D51C0) {
        { int side; for (side = 0; side < 2; ++side) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_BoostExhaustRayTick);
            if (effect) {
                effect->variant = (unsigned char)side;
                effect->driver = payload->kart;
                effect->param[0] = payload->exhaustGrowth;
            }
        } }
    }
}

void EffectVfx86_BoostRingCenter_Tick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case 0:
        VfxSlot_BindResource(&self->slot, 0x86);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = lbl_806D51C4;
        self->param[0] = Rand_RangeFloat(lbl_806D5304, lbl_806D5368);
        self->param[1] = lbl_806D51C4;
        self->param[2] = Rand_RangeFloat(lbl_806D51C8, lbl_806D536C);
        self->state++;
        break;
    case 1:
        break;
    }
    self->slot.alpha -= lbl_806D51C8;
    if (self->slot.alpha < lbl_806D51C0) {
        DrawEffect_Free(self);
        return;
    }
    self->param[1] += self->param[2];
    self->scale = self->param[0] * self->param[1];
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Matrix4_Identity(local);
    Mtx44_Scale_Uniform(self->scale, local, local);
    Matrix4_PreMultiplyTranslation(lbl_806D51C0, lbl_806D51BC, lbl_806D51C0, local, local);
    Matrix4_Multiply(root, local, root);
    DbgScene_CopyMatrix3x4Transpose(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx84_85_BoostChargeRing_Tick (0x800C0C7C): boost-charge spark
 * (resource 0x84/0x85) placed behind the kart around yaw +0x150, thrown
 * upward/backward in kart space; it rides with the kart, sinks and fades
 * after 10 frames. */

extern const float lbl_806D51D4; /* 0.2 */
extern const float lbl_806D51E4; /* -20.0 */
extern const float lbl_806D51EC; /* 0.6 */
extern const float lbl_806D521C; /* deg->rad */
extern const float lbl_806D5248; /* 1.5 */
extern const float lbl_806D5250; /* -45.0 */
extern const float lbl_806D5280; /* 0.4 */
extern const float lbl_806D5338; /* 7.0 */
extern const float lbl_806D5388; /* -5.0 */
extern const float lbl_806D538C; /* 9.0 */
extern const float lbl_806D5390; /* 0.09 */

static inline void SetPosition(void *slot, Vec pos)
{
    VfxSlot_SetPositionFromVec(slot, &pos);
}

void EffectVfx84_85_BoostChargeRing_Tick(DrawEffect *self)
{
    float kart[4][4];
    Vec origin;
    float yaw;

    Mtx_TransposeToMtx44(kart, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case 0:
        if (Rand_RangeIntMax(16) % 2) {
            VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
        }
        yaw = BuildOrientationFromYaw(lbl_806D521C * Rand_RangeFloat(lbl_806D5388, lbl_806D51CC) + self->param[0]);
        GetSpawnPosition(&self->offset, lbl_806D51C0, lbl_806D51BC, Rand_RangeFloat(lbl_806D5338, lbl_806D538C));
        Vec2_RotateY(&self->offset, &self->offset, yaw);
        Mtx44_TransformVec3_ByValue(&self->offset, kart, self->offset);
        Vec3_Subtract_DestFirst(&self->offset, &self->offset, &origin);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(lbl_806D51C4, lbl_806D5248));
        Vec2_RotateX(&self->vel, &self->vel, lbl_806D521C * Rand_RangeFloat(lbl_806D5250, lbl_806D51E4));
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        Mtx44_TransformVec3_ByValue(&self->vel, kart, self->vel);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->scale = Rand_RangeFloat(lbl_806D5280, lbl_806D51EC);
        self->slot.alpha = lbl_806D51C4;
        self->timers[0] = 10;
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->slot.alpha -= lbl_806D51D4;
        if (self->slot.alpha < lbl_806D51C0) {
            DrawEffect_Free(self);
            return;
        }
    }
    self->vel.y -= lbl_806D5390;
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &origin, &self->offset);
    SetPosition(&self->slot, self->pos);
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

/* EffectVfx1C_DriftSparkRing_Tick (0x800C0F80): drift spark (resource
 * 0x1C) thrown out from the kart at a jittered yaw. The sprite faces its
 * screen-space velocity and spins while it flies and fades. */

extern CameraView lbl_805DF3D0;
extern const float lbl_806D52B8; /* pi / 2 */
extern int Rand_RangeInt(int lo, int hi);
extern float LUT_Cosine(float angle);
extern double atan2(double, double);

void EffectVfx1C_DriftSparkRing_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec dir;
    Vec a;
    Vec b;
    Vec d;
    Vec side;
    Vec c1;
    Vec c2;
    Vec c3;
    Vec c4;
    Vec pos;

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->driver));
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0: {
        float yaw;
        float (*view)[4];

        VfxSlot_BindResourceEx(&self->slot, 0x1C, 0);
        switch (self->variant) {
        case 1:
            GetSpawnPosition(&self->slot.color, 1.0f, 1.0f, 1.0f);
            break;
        case 2:
            GetSpawnPosition(&self->slot.color, 1.0f, 1.0f, 0.9f);
            break;
        case 3:
            GetSpawnPosition(&self->slot.color, 0.7f, 0.6f, 0.3f);
            break;
        }
        yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-5.0f, 5.0f) + self->param[0]);
        GetSpawnPosition(&dir, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&dir, &dir, yaw);
        c1 = dir;
        Mtx44_TransformVec3(&dir, root, &c1);
        Vec3_Subtract_DestFirst(&dir, &dir, &trans);
        Vec3_Scale(!self->flags[0] ? Rand_RangeFloat(4.0f, 5.5f) : Rand_RangeFloat(5.5f, 7.5f), &self->offset, &dir);
        Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
        Vec3_Scale(Rand_RangeFloat(0.9f, 1.1f), &self->vel, &dir);
        view = lbl_805DF3D0.view;
        c2 = self->pos;
        Mtx44_TransformVec3(&a, view, &c2);
        Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
        c3 = b;
        Mtx44_TransformVec3(&b, view, &c3);
        Vec3_Subtract_DestFirst(&d, &b, &a);
        self->rot.z = BuildOrientationFromYaw(atan2(d.x, d.y));
        if (0.0f < self->rot.z) {
            self->rot.z = BuildOrientationFromYaw(self->rot.z - lbl_806D52B8);
        } else {
            self->rot.z = BuildOrientationFromYaw(lbl_806D52B8 + self->rot.z);
        }
        self->scale = (float)(unsigned char)!self->flags[0] * (self->param[2] * Rand_RangeFloat(0.7f, 0.9f))
                      ? 0.4f
                      : 0.45f;
        self->slot.alpha = 3.0f * self->param[1];
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
        self->param[3] = Rand_RangeFloat(0.05f, 0.07f);
        GetSpawnPosition(&side, 0.0f, 0.0f, 1.0f);
        c4 = side;
        Mtx44_TransformVec3(&side, root, &c4);
        Vec3_Subtract_DestFirst(&side, &side, &trans);
        self->param[4] = side.x * self->vel.z - side.z * self->vel.x > 0.0f ? 0.02f : -0.02f;
        self->param[5] = __fabs(LUT_Cosine(self->param[4]));
        self->timers[1] = Rand_RangeInt(0, 5);
        self->timers[0] = self->timers[1] + 4;
        self->state++;
    }
    case 1:
        break;
    }

    if (self->timers[1] == 0) {
        self->slot.alpha -= self->param[3];
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        if (self->timers[0] == 1) {
            self->vel.x *= 0.35f;
            self->vel.z *= 0.35f;
            self->vel.y *= 2.0f;
        }
        self->scale += 0.1f;
        self->rot.z = BuildOrientationFromYaw(self->rot.z + self->param[4]);
        self->vel.x *= 0.9f * (1.0f + self->param[5]);
        self->vel.z *= 0.9f * (1.0f + self->param[5]);
        self->vel.y *= 0.9f * (1.0f - self->param[5]);
        Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
        pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
        VfxSlot_SetRotationZ(self->rot.z, &self->slot);
        VfxSlot_SetScaleVec3(&self->slot, self->scale, self->scale, self->scale);
        if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    } else {
        self->slot.visible = 0;
    }
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
}

/* KartFx_DispatchGroupD_RingBurst: the kart effect controller (KartFxState)
 * bursts a ring of drift sparks or boost charge rings. Local declaration order preserves the target stack layout. Native EH is
 * compiler-generated; no resource is owned here.
 */

typedef struct RingAngles { float value[8]; } RingAngles;
typedef struct RingColor { float value[3]; } RingColor;
typedef struct RingOrder { int value[8]; } RingOrder;
typedef struct RingColors { RingColor color; RingOrder order; } RingColors;
typedef struct RingResources {
    unsigned char before[0x588];
    RingAngles angles;
    RingColors colors;
} RingResources;
extern const float lbl_806D51E8, lbl_806D51C0, lbl_806D51C8;
extern const float lbl_806D53B0, lbl_806D53B4, lbl_806D52C4;
extern const float lbl_806D53B8, lbl_806D53BC, lbl_806D53C0;
extern const float lbl_806D53C4, lbl_806D53C8, lbl_806D53CC;
float BuildOrientationFromYaw(float);
int Rand_RangeInt(int, int);
void EffectVfx1C_DriftSparkRing_Tick(DrawEffect *);
void EffectVfx84_85_BoostChargeRing_Tick(DrawEffect *);
void EffectVfx86_BoostRingCenter_Tick(DrawEffect *);
DrawEffect *DrawEffect_SpawnDirect(void *callback);

void KartFx_DispatchGroupD_RingBurst(void *owner, KartFxState *payload, void *motion, int enabled) {
    const RingResources *resources = (const RingResources *)KartFxExhaustRay_rodata_80329E20;
    Vec position;
    RingColor color;
    RingAngles angles;
    RingOrder order;
    float base[4][4];
    signed char kind;
    float strength = payload->strength;
    strength *= lbl_806D51E8;
    payload->strength = lbl_806D51C0;
    if (strength < lbl_806D51C8) return;
    kind = 0;
    if (payload->state[0] == payload->state[1]) kind = payload->state[0];
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(payload->kart));
    Mtx44_GetTranslation_ColMajor(&position, base);
    switch (kind) {
    case 1: case 2: case 3:
        if (enabled) {
            angles = resources->angles;
            angles.value[0] = BuildOrientationFromYaw(lbl_806D53B0);
            angles.value[1] = BuildOrientationFromYaw(lbl_806D53B4);
            angles.value[2] = BuildOrientationFromYaw(lbl_806D52C4);
            angles.value[3] = BuildOrientationFromYaw(lbl_806D53B8);
            angles.value[4] = BuildOrientationFromYaw(lbl_806D53BC);
            angles.value[5] = BuildOrientationFromYaw(lbl_806D53C0);
            angles.value[6] = BuildOrientationFromYaw(lbl_806D53C4);
            angles.value[7] = BuildOrientationFromYaw(lbl_806D53C8);
            color = resources->colors.color;
            order = resources->colors.order;
            { int i; for (i = 0; i < 2; ++i) {
                int a = Rand_RangeInt(0, 2);
                int b = a + Rand_RangeInt(1, 2);
                if (b >= 3) b -= 3;
                order.value[i*3+2] = a;
                order.value[i*3+3] = b;
                order.value[i*3+4] = 3 - a - b;
            } }
            { int i; for (i = 0; i < 8; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx1C_DriftSparkRing_Tick);
                if (effect) {
                    effect->variant = (unsigned char)kind;
                    effect->driver = payload->kart;
                    effect->param[0] = angles.value[i];
                    effect->param[1] = strength;
                    effect->param[2] = color.value[order.value[i]];
                    effect->flags[0] = i >= 2 ? 1 : 0;
                }
            } }
        }
        break;
    case 4:
        if (enabled) {
            float angle = lbl_806D51C0;
            { int i; for (i = 0; i < 24; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx84_85_BoostChargeRing_Tick);
                if (effect) {
                    effect->driver = payload->kart;
                    effect->param[0] = angle;
                }
                angle = BuildOrientationFromYaw(lbl_806D53CC + angle);
            } }
        }
        if (g_cupId != 8 && enabled) {
            DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx86_BoostRingCenter_Tick);
            if (effect) effect->driver = payload->kart;
        }
        break;
    }
}

/* EffectVfx55_HornBlastTrio_Tick (0x800C1860): horn blast made of three
 * child effects (resources 0x5C-0x5E) pinned to a kart hand joint; each
 * child's scale/alpha follow a 3-key curve over the timer. */

typedef struct HornBlastExt {
    unsigned char pad0[0x10];
    DrawEffect *children[3];
    unsigned char pad1C[0x50 - 0x1C];
    unsigned char *driver;
    unsigned char pad54[0x84 - 0x54];
    float timer;
} HornBlastExt;

extern HornBlastCurve EffectVfx55_HornBlastTrio_Tick_data_8041A1B8[3];
extern void DrawEffect_NoopUpdate(unsigned char *self);
extern void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self);

void EffectVfx55_HornBlastTrio_Tick(DrawEffect *self)
{
    HornBlastExt *ext;
    HornBlastCurve *curve;
    unsigned char **child;
    int i;
    int j;

    ext = (HornBlastExt *)(&self->target);
    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            ext->children[i] = (DrawEffect *)DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
            if (ext->children[i] != 0) {
                switch (i) {
                case 0:
                    VfxSlot_BindResourceEx(&ext->children[i]->slot, 0x5C, 0);
                    break;
                case 1:
                    VfxSlot_BindResourceEx(&ext->children[i]->slot, 0x5D, 0);
                    break;
                case 2:
                    VfxSlot_BindResourceEx(&ext->children[i]->slot, 0x5E, 0);
                    break;
                }
                GetSpawnPosition(&ext->children[i]->slot.color, 1.0f, 0.5f, 0.0f);
            }
        }
        ext->timer = 0.0f;
        self->state++;
    case 1:
        break;
    }

    ext->timer += 0.5f;
    if (7.0f < ext->timer) {
        DrawEffect_Free(ext->children[0]);
        DrawEffect_Free(ext->children[1]);
        DrawEffect_Free(ext->children[2]);
        ext->children[0] = 0;
        ext->children[1] = 0;
        ext->children[2] = 0;
        DrawEffect_Free(self);
        return;
    }

    if (self->variant == 0) {
        Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(ext->driver, 0xA));
    } else {
        Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(ext->driver, 0xB));
    }
    if (FinalLapCoinJump_CheckActiveForObject(ext->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    for (i = 0; i < 3; i++) {
        if (ext->children[i] != 0) {
            Vec pos;

            Vec3_Copy(&ext->children[i]->pos, &self->pos);
            curve = &EffectVfx55_HornBlastTrio_Tick_data_8041A1B8[i];
            if (curve->keys[0] <= ext->timer && ext->timer < curve->keys[2]) {
                for (j = 0; j < 2; j++) {
                    if (curve->keys[j] <= ext->timer && ext->timer < curve->keys[j + 1]) {
                        float f = (ext->timer - curve->keys[j]) * (1.0f / (curve->keys[j + 1] - curve->keys[j]));
                        ext->children[i]->scale =
                            f * (curve->scale[j + 1] - curve->scale[j]) + curve->scale[j];
                        ext->children[i]->slot.alpha =
                            f * (curve->alpha[j + 1] - curve->alpha[j]) + curve->alpha[j];
                    }
                }
            } else {
                ext->children[i]->scale = 0.0f;
                ext->children[i]->slot.alpha = 0.0f;
            }
            ext->children[i]->slot.visible = self->slot.visible;
            pos = ext->children[i]->pos;
            VfxSlot_SetPositionFromVec(&ext->children[i]->slot, &pos);
            VfxSlot_SetScaleUniform(ext->children[i]->scale, &ext->children[i]->slot);
        }
    }
}

/* EffectVfx83_ItemWingBurst_Tick (0x800C1BAC): feather burst (resource
 * 0x83) from a kart hand joint. Normal feathers fly out in a random cone
 * and fall; the 0x190 variant flies toward the camera. The sprite is
 * rotated to face its screen-space velocity. */

extern float Vec3_HorizontalYawTo(const Vec *from, const Vec *to);
extern float Vec3_PitchTo(const Vec *from, const Vec *to);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], void *src);

void EffectVfx83_ItemWingBurst_Tick(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    Vec trans;
    Vec a;
    Vec b;
    Vec local;
    Vec c1;
    Vec c2;
    Vec pos;

    if (self->variant == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xA));
    } else {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xB));
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x83, 0);
        self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
        GetSpawnPosition(&self->slot.color, 1.0f, 0.5f, 0.0f);
        self->slot.alpha = 1.0f;
        Vec3_Copy(&self->pos, &trans);
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->scale = 0.7f * Rand_RangeFloat(0.5f, 1.5f);
        if (!self->flags[0]) {
            GetSpawnPosition(&self->vel, 0.0f, Rand_RangeFloat(0.6f, 1.0f), 1.3f);
            Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-25.0f, 15.0f));
            Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * (180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
            Vec3_Scale(Rand_RangeFloat(1.8f, 3.0f), &self->vel, &self->vel);
            local = self->vel;
            Mtx44_TransformVec3(&self->vel, root, &local);
            Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        } else {
            Vec *eye = &lbl_805DF3D0.eye;
            float yaw = Vec3_HorizontalYawTo(&self->pos, eye);
            float pitch = Vec3_PitchTo(&self->pos, eye);
            yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + yaw);
            pitch = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + pitch);
            GetSpawnPosition(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 3.0f));
            Vec2_RotateX(&self->vel, &self->vel, pitch);
            Vec2_RotateY(&self->vel, &self->vel, yaw);
        }
        self->timers[0] = (signed char)Rand_RangeInt(5, 15);
        Vec3_Scale(0.2f, &self->vel, &self->vel);
        if (!self->flags[0]) {
            self->param[0] = 3.0f;
        } else {
            self->param[0] = 1.0f;
        }
        self->state++;
    case 1:
        if (self->timers[0] == 0) {
            Vec3_Scale(5.0f, &self->vel, &self->vel);
            if (!self->flags[0]) {
                self->timers[0] = 0;
            } else {
                self->timers[0] = (signed char)Rand_RangeInt(15, 30);
            }
            self->state++;
        }
        break;
    case 2:
        self->param[0] -= 0.5f;
        if (self->param[0] < 1.0f) {
            self->param[0] = 1.0f;
        }
        if (!self->flags[0]) {
            self->vel.y -= 0.07f;
        }
        if (self->timers[0] == 0) {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    self->vel.y -= 0.015f;
    Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
    Mtx44_Inverse_GaussJordan(inv, &lbl_805DF3D0);
    c1 = self->pos;
    Mtx44_TransformVec3(&a, inv, &c1);
    Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
    c2 = b;
    Mtx44_TransformVec3(&b, inv, &c2);
    Vec3_Subtract_DestFirst(&a, &b, &a);
    self->rot.z = atan2(a.x, a.y);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(lbl_806D51BC * self->rot.z, &self->slot);
    VfxSlot_SetScaleVec3(&self->slot, self->scale, self->scale, self->scale);
    if (self->flags[0]) {
        if (self->driver->visible_238 == 0) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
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

/* EffectVfx72_ItemStarAura_Tick (0x800C2124): star aura (resource 0x72) at
 * a kart hand joint; its size comes from a per-character table and it
 * fades out once its timer runs out. */

extern const float lbl_806D53D4; /* -35.0 */
extern const float EffectVfx72_ItemStarAura_Tick_rodata_8032A21C[];

static inline float ItemStarAura_GetPitch(KartDriver *driver)
{
    float pitch;

    if (driver == 0) {
        return 0.0f;
    }
    if (g_kartVariant < 2) {
        return 1.0f;
    }
    pitch = 0.0f;
    if (driver->chara == 11) {
        pitch = lbl_806D53D4;
    }
    return pitch;
}

static inline int ItemStarAura_GetCharacter(KartDriver *driver)
{
    int slot;
    int character;

    if (driver == 0) {
        return -1;
    }
    slot = driver->slot;
    if (slot < 0 || slot > 3) {
        return -1;
    }
    if (g_gameMode == 2) {
        if (((unsigned int)PcbSlot_GetByIndex(slot)[6] >> 1 & 3) < 2) {
            return -1;
        }
    } else {
        if (g_kartVariant < 2) {
            return -1;
        }
        if (g_cupId >= 9) {
            return -1;
        }
    }
    character = driver->chara;
    if (character < 0 || character >= 15) {
        return -1;
    }
    return character;
}

void EffectVfx72_ItemStarAura_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec local;
    Vec pos;

    if (self->variant == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xA));
    } else {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->driver, 0xB));
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0: {
        float pitch;
        int character;

        VfxSlot_BindResourceEx(&self->slot, 0x72, 0);
        self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        GetSpawnPosition(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&self->vel, &self->vel, lbl_806D5348);
        pitch = ItemStarAura_GetPitch(self->driver);
        if (0.0f != pitch) {
            Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * pitch);
        }
        if (self->flags[0]) {
            Vec3_Scale(1.5f, &self->vel, &self->vel);
        }
        local = self->vel;
        Mtx44_TransformVec3(&self->vel, root, &local);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        GetSpawnPosition(&self->offset, 0.0f, 0.0f, 0.0f);
        self->param[0] = Rand_RangeFloat(0.8f, 1.2f);
        character = ItemStarAura_GetCharacter(self->driver);
        self->param[1] = character < 0 ? 1.0f : EffectVfx72_ItemStarAura_Tick_rodata_8032A21C[character];
        self->scale = self->param[0] * self->param[1];
        if (self->flags[0]) {
            self->param[0] *= 1.5f;
        }
        self->slot.alpha = 1.0f;
        self->timers[0] = 3;
        self->state++;
    }
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->param[1] -= 0.15f;
        if (self->param[1] <= 0.0f) {
            self->slot.visible = 0;
            DrawEffect_Free(self);
            return;
        }
    }
    if (!self->flags[0]) {
        self->slot.alpha = 0.5f * self->scale;
    } else {
        self->slot.alpha = self->scale;
    }
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &trans, &self->offset);
    self->scale = self->param[0] * self->param[1];
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetRotationZ(self->rot.z, &self->slot);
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

/* KartFx_DispatchGroupB_AuxStarBurst: star aura, wing burst and horn blast
 * effects of the kart effect controller (KartFxState). The timer only enables the star variant; a zero timer does not clear it.
 */
void EffectVfx72_ItemStarAura_Tick(DrawEffect *);
void EffectVfx83_ItemWingBurst_Tick(DrawEffect *);
void EffectVfx55_HornBlastTrio_Tick(DrawEffect *);
DrawEffect *DrawEffect_SpawnDirect(void *callback);

void KartFx_DispatchGroupB_AuxStarBurst(void *owner, KartFxState *payload, void *motion, int enabled) {
    int edge = 0;
    if (payload->previousActive == 0 && payload->active != 0) edge = 1;
    payload->previousActive = payload->active;
    if (payload->timer != 0) --payload->timer;
    if (enabled && payload->active) {
        { int i; for (i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx72_ItemStarAura_Tick);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->driver = payload->kart;
                if (payload->timer) effect->flags[0] = 1;
            }
        } }
    }
    if (g_gameMode == 2 && payload->kart->forceDraw == 0) return;
    if (enabled && edge) {
        { int variant; for (variant = 0; variant < 2; ++variant) {
            if (variant != 0 && payload->kart->visible_238 == 0) continue;
            { int side; for (side = 0; side < 2; ++side) {
                { int count; for (count = 0; count < 8; ++count) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx83_ItemWingBurst_Tick);
                    if (effect) {
                        effect->variant = (unsigned char)side;
                        effect->driver = payload->kart;
                        effect->flags[0] = variant;
                    }
                } }
            } }
        } }
    }
    if (enabled && edge) {
        { int i; for (i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx55_HornBlastTrio_Tick);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->driver = payload->kart;
            }
        } }
    }
}

extern const float lbl_806D51C0;
extern void *g_drawManager;
void cLNormal3DWrap_Slot_GetOrLoadJointTransform(void *slot, Vec *out);
void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self);
void clDrawMan_AddSorted_DepthRange(void *man, void (*draw)(void *), void *obj,
                                    float x, float y, float z, float depth);

static inline void RenderIfUnmasked(VfxSlot *self)
{
    switch (self->active & 2) {
    case 0: {
        Vec position;
        void *manager;
        if (self->alpha <= lbl_806D51C0) return;
        cLNormal3DWrap_Slot_GetOrLoadJointTransform(self->slot, &position);
        manager = SINGLETON_INSTANCE(g_drawManager);
        clDrawMan_AddSorted_DepthRange(manager, (void (*)(void *))EffectVfx_KartChild_SetRotQuatAndRender,
                                       self, position.x, position.y, position.z, lbl_806D51C0);
        break;
    }
    }
}

/* Draw hook of a VfxSlot attached to a kart child: queue it for sorted
 * drawing unless it is hidden. */
void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self)
{
    if (!self->slot) return;
    if (!self->visible) return;
    RenderIfUnmasked(self);
}

void cLNormal3DWrap_Slot_SetRotationQuat(void *model, float x, float y, float z, float w);
void cLNormal3DWrap_Slot_Render(void *model);

void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self)
{
    void *slot = self->slot;
    cLNormal3DWrap_Slot_SetRotationQuat(slot, self->color.x, self->color.y, self->color.z, self->alpha);
    cLNormal3DWrap_Slot_Render(slot);
}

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
extern float FAbs_FloatAsDouble(float x);
extern double cos(double x);
extern void Vec3_ScaleXZ(Vec *out, const Vec *in, float s);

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
extern void SoundMgr_PlaySE_Positional(int id, Vec pos, int a);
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
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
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

/* Smoke-cloud effect: the parent follows the emitter, and each of its eight
 * sub-puffs drifts upward, is pulled back within a growing leash radius of
 * the emitter, grows, and fades out once its hold timer has run down. */

extern const float lbl_806D53E8, lbl_806D53EC, lbl_806D53F0, lbl_806D53F4, lbl_806D540C;
extern const float lbl_806D5424, lbl_806D5428, lbl_806D5434, lbl_806D5454;
extern const float lbl_806D5470, lbl_806D5474, lbl_806D5478;
static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }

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

/* Compound ring placement, 0x800C3EBC..0x800C4204.
 * Matching: the tilt assignment sits inside the orientation expression in
 * both modes, which gives the target its i/3, i%3 register order.
 * Unsupported mode values deliberately leave orientation/tilt live, as in target. */

typedef struct RingPair { float value[2]; } RingPair;

extern const RingVec Effect_CompoundRing_PlaceChildren_rodata_8032A754, Effect_CompoundRing_PlaceChildren_rodata_8032A760;
extern const RingPair lbl_806D53E0;
extern const float lbl_806D5484, lbl_806D544C, lbl_806D5488;
extern const float lbl_806D5464, lbl_806D5410, lbl_806D5400, lbl_806D5404;
extern const float lbl_806D548C, lbl_806D5490;
double sin(double);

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

/* The kart aura: a parent effect and its six independently owned children. */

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

/* Wave glow follows the kart root with a local-space offset. */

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

/* Three-child smoke ring. */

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

/* Dust burst: four independent resource slots share a curve table. */
/* Time, scale and alpha triples share one array so the shifted interval
 * view can index all three without crossing a subarray boundary. */

extern DustCurve Effect_DustBurst4_Update_data_8041A398[4];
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

/* Hit flash: a spark that drifts with its kart or tracks an item. */

/* The item a flash tracks. */
typedef struct HitItem { unsigned char pad[0xA0]; Vec position; } HitItem;
#define HIT_ITEM(e) ((HitItem *)(e)->target)

extern const float lbl_806D54A8, lbl_806D54AC, lbl_806D54B0, lbl_806D54B4;
extern const float lbl_806D54B8, lbl_806D54BC, lbl_806D54C0, lbl_806D54C4;
extern const float lbl_806D54C8, lbl_806D54CC, lbl_806D54D0, lbl_806D54D4;
extern const float lbl_806D54D8, lbl_806D54DC, lbl_806D54E0, lbl_806D54E4;
extern const float lbl_806D54E8, lbl_806D54EC, lbl_806D54F0, lbl_806D54F4;
int Item_AdvanceTrackedHomingState(HitItem *, Vec *, float);

void Effect_HitFlash_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case 0:
        switch (effect->variant) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x4D, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x80, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x81, 0); break;
        case 3: VfxSlot_BindResourceEx(&effect->slot, 0x57, 0); break;
        case 4: VfxSlot_BindResourceEx(&effect->slot, 0x58, 0); break;
        }
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        switch (effect->variant) {
        case 0: break;
        case 1: effect->param[0] *= lbl_806D54B0; break;
        case 2: break;
        case 3: effect->param[0] *= lbl_806D54B4; break;
        case 4: effect->param[0] *= lbl_806D54B4; break;
        }
        if (effect->flags[0]) effect->param[0] *= lbl_806D54B0;
        effect->param[1] = lbl_806D54B8;
        effect->param[2] = Rand_RangeFloat(lbl_806D54BC, lbl_806D54C0);
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        effect->param[3] = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54D0, lbl_806D54D4);
        effect->timers[0] = 30;
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        if (HIT_ITEM(effect)) {
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &HIT_ITEM(effect)->position);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            Rand_RangeFloat(lbl_806D54D8, lbl_806D54DC);
            effect->param[4] = Rand_RangeFloat(lbl_806D54C0, lbl_806D54E0);
        }
        ++effect->state;
        break;
    case 1: break;
    }
    if (effect->timers[0] == 0) {
        effect->param[1] -= lbl_806D54E4;
        if (effect->param[1] < lbl_806D54E8) {
            DrawEffect_Free(effect);
            return;
        }
    }
    effect->vel.y += lbl_806D54EC;
    effect->vel.x *= lbl_806D54F0;
    effect->vel.z *= lbl_806D54F0;
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[3]);
    if (FAbs_FloatAsDouble(effect->param[2]) < lbl_806D54F4) effect->param[2] = lbl_806D54E8;
    else if (effect->param[2] < lbl_806D54E8) effect->param[2] += lbl_806D54F4;
    else effect->param[2] -= lbl_806D54F4;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
    }
    if (HIT_ITEM(effect)) {
        if (Item_AdvanceTrackedHomingState(HIT_ITEM(effect), &effect->offset, effect->param[4]) == 1) effect->timers[0] = 0;
        Vec3_Add_DestFirst(&effect->pos, &HIT_ITEM(effect)->position, &effect->offset);
    }
    effect->scale = effect->param[0] * effect->param[1];
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
    {
        float one, anisotropy, scale;
        anisotropy = effect->param[2];
        one = lbl_806D54B8;
        scale = effect->scale;
        VfxSlot_SetScaleVec3(&effect->slot, scale * (one + anisotropy), scale * (one - anisotropy), scale);
    }
    if (effect->timers[0]) --effect->timers[0];
    if (effect->timers[1]) --effect->timers[1];
    if (effect->timers[2]) --effect->timers[2];
    if (effect->timers[3]) --effect->timers[3];
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

/* One piece of an explosion: a puff that grows, fades and follows its kart. */

extern const float lbl_806D54B0, lbl_806D54B4, lbl_806D54B8, lbl_806D54C0;
extern const float lbl_806D54C4, lbl_806D54C8, lbl_806D54CC, lbl_806D54E0;
extern const float lbl_806D54E8, lbl_806D54F4, lbl_806D54F8, lbl_806D54FC;
extern const float lbl_806D5500, lbl_806D5504, lbl_806D5508, lbl_806D550C;
extern const float lbl_806D5510, lbl_806D5514, lbl_806D5518, lbl_806D551C;

void Effect_ExplosionPiece_Update(DrawEffect *effect) {
    Vec translation;
    Vec delta;
    switch (effect->state) {
    case 0:
        switch (effect->flags[2]) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x6D, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x6F, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x6E, 0); break;
        }
        Vec3_Copy(&effect->slot.color, &effect->offset);
        if (effect->flags[0] == 0) effect->param[0] = 1.0f;
        else effect->param[0] = lbl_806D54E8;
        switch (effect->flags[1]) {
        case 1: effect->param[1] = lbl_806D54C0 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 2: effect->param[1] = Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 3: effect->param[1] = lbl_806D54E0 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        case 4: effect->param[1] = lbl_806D5500 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC); break;
        }
        if (effect->flags[0] == 0) effect->param[2] = lbl_806D54E8;
        else effect->param[2] = 1.0f;
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        effect->param[3] = lbl_806D54C4 * Rand_RangeFloat(lbl_806D5504, lbl_806D5508);
        if (effect->driver) Mtx44_GetTranslation_RowMajor(&effect->offset, KartDriver_GetKartRootMtx(effect->driver));
        GetSpawnPosition(&effect->origin, lbl_806D54E8, lbl_806D54E8, lbl_806D54E8);
        effect->timers[0] = 15;
        effect->param[4] = 1.0f;
        ++effect->state;
        break;
    case 1:
        {
            float limit;
            effect->param[0] += lbl_806D54B4;
            limit = 1.0f;
            if (limit <= effect->param[0]) effect->param[0] = limit;
        }
        {
            float limit;
            effect->param[2] += lbl_806D54B4;
            limit = 1.0f;
            if (limit <= effect->param[2]) effect->param[2] = limit;
        }
        if (1.0f <= effect->param[0] && 1.0f <= effect->param[2]) ++effect->state;
        break;
    case 2:
        effect->param[0] += lbl_806D550C;
        effect->param[2] -= lbl_806D5510;
        if (effect->param[2] < lbl_806D54E8) { DrawEffect_Free(effect); return; }
        break;
    }
    if (effect->timers[0] == 0) {
        float zero;
        effect->param[4] -= lbl_806D5514;
        zero = 0.0f;
        if (effect->param[4] < zero) effect->param[4] = zero;
    }
    Vec3_Scale(lbl_806D5518, &effect->vel, &effect->vel);
    effect->vel.y += lbl_806D54F4;
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    if (effect->driver) {
        Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
        Vec3_Subtract_DestFirst(&delta, &translation, &effect->offset);
        Vec3_Scale(effect->param[4], &delta, &delta);
        Vec3_Add_DestFirst(&effect->pos, &effect->pos, &delta);
        Vec3_Copy(&effect->offset, &translation);
        Vec3_Copy(&effect->origin, &delta);
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z + effect->param[3]);
    switch (effect->flags[2]) {
    case 0: effect->scale = lbl_806D54B0 * (effect->param[0] * effect->param[1]); break;
    case 1: effect->scale = lbl_806D5508 * (effect->param[0] * effect->param[1]); break;
    case 2: effect->scale = lbl_806D5508 * (effect->param[0] * effect->param[1]); break;
    }
    switch (effect->flags[3]) {
    case 0: effect->slot.alpha = lbl_806D54C0 * effect->param[2]; break;
    case 1: effect->slot.alpha = effect->param[2]; break;
    case 2: effect->slot.alpha = lbl_806D551C * effect->param[2]; break;
    }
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

/* Kart-relative orbit spark. */

extern const float lbl_806D54A8, lbl_806D54AC, lbl_806D54E8;
extern const float lbl_806D5520, lbl_806D54E0, lbl_806D54BC;
extern const float lbl_806D5524, lbl_806D5528, lbl_806D54B8;
extern const float lbl_806D54C0, lbl_806D5510;
double sin(double);

void Effect_KartOrbitSpark_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        effect->pos.x += Rand_RangeFloat(lbl_806D5520, lbl_806D54E0);
        effect->pos.y += Rand_RangeFloat(lbl_806D54BC, lbl_806D54E0);
        effect->pos.z += Rand_RangeFloat(lbl_806D5520, lbl_806D54E0);
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Subtract_DestFirst(&effect->offset, &effect->pos, &translation);
        } else {
            Vec3_Copy(&effect->offset, &effect->pos);
        }
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        ++effect->state;
    case 1:
    {
        float wave, pulse;
        effect->offset.y -= lbl_806D5524;
        effect->param[1] = BuildOrientationFromYaw(lbl_806D5528 + effect->param[1]);
        wave = (float)sin(effect->param[1]);
        pulse = ((1.0f + wave) / 2.0f) / 2.0f + 0.5f;
        effect->scale = effect->param[0] * pulse;
        if (effect->driver) {
            Vec translation;
            Mtx44_GetTranslation_RowMajor(&translation, KartDriver_GetKartRootMtx(effect->driver));
            Vec3_Add_DestFirst(&effect->pos, &translation, &effect->offset);
        } else {
            Vec3_Copy(&effect->pos, &effect->offset);
        }
        effect->param[0] -= lbl_806D5510;
        if (effect->param[0] < lbl_806D54E8) {
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    }
    if (FinalLapCoinJump_CheckActiveForObject(effect->driver)) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
}

/* A spark that only pulses and shrinks; its owner places it. */

extern const float lbl_806D54F8, lbl_806D54FC, lbl_806D552C;
extern const float lbl_806D5524, lbl_806D5528, lbl_806D54B8, lbl_806D54C0, lbl_806D5510;
int Rand_RangeIntMax(int);
double sin(double);

void Effect_SparkPlain_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        effect->slot.visible = 0;
        effect->param[0] = Rand_RangeFloat(lbl_806D54A8, lbl_806D54AC);
        effect->param[1] = lbl_806D54E8;
        GetSpawnPosition(&effect->offset,
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC));
        if (Rand_RangeIntMax(15) % 2) effect->offset.x *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.y *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.z *= lbl_806D552C;
        effect->param[2] = lbl_806D54E8;
        ++effect->state;
    case 1:
        effect->param[2] -= lbl_806D5524;
        effect->param[1] = BuildOrientationFromYaw(lbl_806D5528 + effect->param[1]);
        {
            float oscillation = (float)sin(effect->param[1]);
            effect->scale = effect->param[0] * (((1.0f + oscillation) / 2.0f) / 2.0f + 0.5f);
        }
        effect->param[0] -= lbl_806D5510;
        if (effect->param[0] < lbl_806D54E8) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}

/* Target-observed field view; live Ghidra types were unavailable. */
extern const float lbl_806D54F8, lbl_806D54FC, lbl_806D54E8, lbl_806D552C;
extern const float lbl_806D54C8, lbl_806D54CC, lbl_806D54C4, lbl_806D5530;
extern const float lbl_806D5534, lbl_806D54B8, lbl_806D5514;
extern void VfxSlot_ResolveJoint(void *slot, const char *name);
int Rand_RangeIntMax(int);
float Rand_RangeFloat(float, float);
float BuildOrientationFromYaw(float);
double sin(double);
float FAbs_FloatAsDouble(float);
void Effect_StarBurst_Update(DrawEffect *effect) {
    switch (effect->state) {
    case 2:
        break;
    default:
        break;
    case 0:
        if (!effect->flags[0]) VfxSlot_BindResourceEx(&effect->slot, 0x7f, 0);
        else VfxSlot_BindResourceEx(&effect->slot, 3, 0);
        if ((unsigned char)effect->slot.resource == 3) {
            StarJoints joints = Effect_StarBurst_Update_rodata_8032A7C0;
            VfxSlot_ResolveJoint(&effect->slot, joints.joints[Rand_RangeIntMax(15) % 3]);
        }
        effect->slot.visible = 0;
        effect->param[0] = lbl_806D54F8 * Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC);
        effect->param[1] = lbl_806D54E8;
        GetSpawnPosition(&effect->offset,
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC),
            Rand_RangeFloat(lbl_806D54F8, lbl_806D54FC));
        if (Rand_RangeIntMax(15) % 2) effect->offset.x *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.y *= lbl_806D552C;
        if (Rand_RangeIntMax(15) % 2) effect->offset.z *= lbl_806D552C;
        effect->param[2] = lbl_806D54E8;
        effect->rot.z = lbl_806D54C4 * Rand_RangeFloat(lbl_806D54C8, lbl_806D54CC);
        ++effect->state;
        effect->step = 0;
    case 1:
        effect->rot.z = BuildOrientationFromYaw(lbl_806D5530 + effect->rot.z);
        effect->scale = effect->param[0] * (lbl_806D54B8 - FAbs_FloatAsDouble((float)sin(lbl_806D54C4 * (lbl_806D54CC * effect->param[1] + lbl_806D5534))));
        effect->param[1] += lbl_806D5514;
        if (lbl_806D54B8 < effect->param[1]) {
            effect->slot.visible = 0;
            effect->finished = 1;
            ++effect->state;
        }
        break;
    }
}

/* Places the eight children of a spark spray around its position. */

void Effect_SparkSpray_PlaceChildren(DrawEffect *effect, const Vec *position, float scale, float alpha) {
    if (effect) {
        DrawEffectLinks *group;
        DrawEffect *child;
        Vec3_Copy(&effect->pos, position);
        effect->scale = scale;
        group = (DrawEffectLinks *)&effect->target;
        effect->slot.alpha = alpha;
        { int i; for (i = 0; i < 8; ++i) {
            child = group->children[i];
            if (child) {
                Vec offset;
                Vec3_Scale(scale, &offset, &child->offset);
                Vec3_Add_DestFirst(&child->pos, position, &offset);
                child->pos.y += child->param[2];
                VfxSlot_SetPositionFromVec_ByValue(&child->slot, child->pos);
                VfxSlot_SetRotationZ(child->rot.z, &child->slot);
                VfxSlot_SetScaleUniform(child->scale, &child->slot);
                child->slot.alpha = alpha;
                if (!group->children[i]->finished) child->slot.visible = 1;
            }
        } }
    }
}

/* Spark spray: keeps up to eight sparks alive, one new one every few frames. */

extern void Effect_StarBurst_Update(DrawEffect *self);
extern void Effect_SparkPlain_Update(DrawEffect *self);

static inline void ReleaseSprayChildren(DrawEffect *effect, DrawEffectLinks *group) {
    int index;
    for (index = 0; index < 8; ++index) {
        DrawEffect_Free(group->children[index]);
        group->children[index] = 0;
    }
    DrawEffect_Free(effect);
}

void Effect_SparkSprayCompound_Update(DrawEffect *effect) {
    int freeIndex;
    DrawEffectLinks *group = (DrawEffectLinks *)&effect->target;
    switch (effect->state) {
    case 0:
        group->timers[0] = 0;
        ++effect->state;
        break;
    case 1: break;
    }
    { int i; for (i = 0; i < 8; ++i) {
        if (group->children[i] && group->children[i]->finished) {
            DrawEffect_Free(group->children[i]);
            group->children[i] = 0;
        }
    } }
    if (group->timers[0] == 0) {
        for (freeIndex = 0; freeIndex < 8; ++freeIndex) {
            if (group->children[freeIndex] == 0) {
                switch (effect->variant) {
                case 0: group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_StarBurst_Update); break;
                case 1: group->children[freeIndex] = DrawEffect_SpawnDirect(Effect_SparkPlain_Update); break;
                }
                if (group->children[freeIndex]) {
                    Vec3_Copy(&group->children[freeIndex]->pos, &effect->pos);
                    group->children[freeIndex]->flags[0] = group->flags[0];
                }
                switch (effect->variant) {
                case 0: group->timers[0] = 15; break;
                case 1: group->timers[0] = 10; break;
                }
                break;
            }
        }
    }
    if (effect->finished) {
        ReleaseSprayChildren(effect, group);
    } else {
        if (group->timers[0]) --group->timers[0];
        if (group->timers[1]) --group->timers[1];
        if (group->timers[2]) --group->timers[2];
        if (group->timers[3]) --group->timers[3];
    }
}

/* ---- DrawEffect_ApplyScaleAndIntensity (0x800C5FBC), VfxEffect_InitVariantAndResetPos (0x800C6040) ---- */


/* Places an effect and sets its size and opacity; hidden at zero opacity. */
void DrawEffect_ApplyScaleAndIntensity(DrawEffect *effect, Vec position, float scale, float intensity) {
    if (effect != 0) {
        Vec3_Copy(&effect->pos, &position);
        effect->scale = scale;
        effect->slot.alpha = intensity;
        if (0.0f < intensity) {
            effect->slot.visible = 1;
        } else {
            effect->slot.visible = 0;
        }
    }
}

/* Sets an effect's variant and its colour. */
void VfxEffect_InitVariantAndResetPos(DrawEffect *self, unsigned char variant, float x, float y, float z)
{
    if (self != 0) {
        self->variant = variant;
        GetSpawnPosition(&self->slot.color, x, y, z);
    }
}

/* ---- Effect_Cluster16_Update (0x800C6074) ---- */
/* A trail of sixteen sprites that follow one another. */


void Effect_Cluster16_Update(DrawEffect *effect) {
    int i;
    int shift;
    DrawEffectLinks *group=(DrawEffectLinks *)&effect->target;
    float ordinal;
    int spawn;
    switch(effect->state) {
    case 0:
        for(spawn=0;spawn<16;++spawn) {
            group->children[spawn]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(group->children[spawn]) {
                switch(effect->variant) {
                case 0: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x8A,0); break;
                case 1: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x89,0); break;
                case 2: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x57,0); break;
                case 3: VfxSlot_BindResourceEx(&group->children[spawn]->slot,0x58,0); break;
                }
                Vec3_Copy(&group->children[spawn]->slot.color,&effect->slot.color);
                Vec3_Copy(&group->children[spawn]->pos,&effect->pos);
            }
        }
        group->param[0]=0.0f;
        ++effect->state;
    case 1:
        group->param[0]+=0.05f;
        if(1.0f<group->param[0]) group->param[0]=1.0f;
        for(shift=0;shift<15;++shift) {
            if(group->children[15-shift] && group->children[14-shift])
                Vec3_Copy(&group->children[15-shift]->pos,&group->children[14-shift]->pos);
        }
        if(group->children[0]) Vec3_Copy(&group->children[0]->pos,&effect->pos);
        ordinal=0.0f;
        for(i=0;i<16;++i,ordinal+=1.0f) {
            if(group->children[i]) {
                Vec delta;
                float magnitude, limit, scale, alpha;
                Vec3_Subtract_DestFirst(&delta,&group->children[i]->pos,&effect->pos);
                magnitude=Vec3_Magnitude_Wrapper(&delta);
                limit=10.0f*((1.0f+ordinal)*(effect->scale*group->param[0]));
                if(limit<magnitude) {
                    Vec3_Scale(1.0f/limit, &delta, &delta);
                    Vec3_Add_DestFirst(&group->children[i]->pos,&effect->pos,&delta);
                }
                VfxSlot_SetPositionFromVec_ByValue(&group->children[i]->slot,group->children[i]->pos);
                if(effect->variant==2 || effect->variant==3)
                    VfxSlot_SetRotationZ(0.017453288659453392f*Rand_RangeFloat(-180.0f,180.0f), &group->children[i]->slot);
                scale=0.9f*((16.0f-(ordinal-8.0f))/16.0f)+0.1f;
                if(1.0f<scale) scale=1.0f;
                switch(effect->variant) {
                case 0: break;
                case 1: scale*=2.0f; break;
                case 2: scale*=1.3f; break;
                case 3: scale*=1.3f; break;
                }
                group->children[i]->scale=scale*effect->scale;
                VfxSlot_SetScaleUniform(group->children[i]->scale, &group->children[i]->slot);
                alpha=0.8f*((16.0f-ordinal)/16.0f)+0.2f;
                switch(effect->variant) {
                case 2: break;
                case 3: break;
                case 0: alpha*=0.15f; break;
                case 1: alpha*=0.15f; break;
                }
                group->children[i]->slot.alpha=alpha*effect->slot.alpha;
                group->children[i]->slot.visible=effect->slot.visible;
                if(effect->variant==2 || effect->variant==3)
                    Vec3_Copy(&group->children[i]->slot.color,&effect->slot.color);
            }
        }
        if(effect->finished) {
            for(i=0;i<16;++i) {
                DrawEffect_Free(group->children[i]);
                group->children[i]=0;
            }
            DrawEffect_Free(effect);
        }
        break;
    }
}

/* ---- Effect_KartJoint15_Res7B_Update (0x800C64A8): a column (resource
 * 0x7B) standing on the kart at the height of joint 15; it stretches
 * upwards and fades. ---- */
extern const float lbl_806D5550, lbl_806D5554, lbl_806D5558;
extern const float lbl_806D555C, lbl_806D5560, lbl_806D5564;
extern float KartFxParam_GetConst1p5(void *);
static inline void VfxSlot_SetRotationXYZFromVec_ByValue(void *slot, Vec rot) { VfxSlot_SetRotationXYZFromVec(slot, &rot); }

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

/* ---- Effect_KartAttach_Res59_Update (0x800C66BC): a sprite (resource
 * 0x59) that keeps its offset from the kart until its animation ends;
 * variant 1 appears four frames late. ---- */
extern const float lbl_806D5568, lbl_806D556C, lbl_806D555C;
extern void VfxSlot_SetAnimFrame(void *slot, float frame);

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

/* ---- Effect_Burst_Res8F_Update (0x800C68A8) ---- */
/* A short-lived spark (resource 0x8F) flying off in a random direction. */

extern const float lbl_806D555C, lbl_806D5560, lbl_806D5570, lbl_806D5574, lbl_806D5578;
int Rand_RangeInt(int lo, int hi);
float Rand_RangeFloatMax(float max);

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

/* ---- VfxEffect_UpdateTwoChildSpinAndSound_Helper (0x800C6A40) ---- */
/* Update two orbiting children and maintain their positional sound. */

extern double sin(double);
extern int SoundMgr_CountActiveSEInstances(int sound);
extern void SoundMgr_PlaySE_WithChannel(int sound, Vec position, int channel);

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

/* ---- Effect_TwoChild_Res8F_Update (0x800C6CB0) ---- */
/* Parent of two sparks (resource 0x8F) and their looping sound. */

void SoundMgr_StopSE_OrSpecial(int id, int handle);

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

/* ---- Effect_Spark_Res72_Update (0x800C6DB4) ---- */
/* A spark (resource 0x72) thrown up by an explosion; it falls and fades. */

extern const float lbl_806D556C, lbl_806D558C, lbl_806D555C;
extern const float lbl_806D5590, lbl_806D5574, lbl_806D5594, lbl_806D5598;
extern const float lbl_806D559C, lbl_806D5584, lbl_806D55A0, lbl_806D55A4;
int Rand_RangeInt(int lo, int hi);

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

/* ---- Effect_DriftExplosion_Res7A_JointChain_Update (0x800C6F94) ---- */
/* Ground shock ring of an explosion (resource 0x7A); it steps through a
 * chain of 15 joints while it grows, then fades. */

extern const float lbl_806D555C, lbl_806D556C, lbl_806D5584;
extern const float lbl_806D55A8, lbl_806D55AC, lbl_806D55B0, lbl_806D55B4, lbl_806D55B8;
extern const char *Effect_DriftExplosion_Res7A_JointChain_Update_data_8041A494[15];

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

/* ---- Effect_DriftExplosion_Res79_Update (0x800C7230) ---- */
/* Ground scorch of an explosion (resource 0x79): grows on the ground and fades. */

extern const float lbl_806D555C, lbl_806D55A8, lbl_806D55AC;
extern const float lbl_806D55BC, lbl_806D55B4, lbl_806D556C;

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

/* ---- Effect_Res77or78_Variant_Update (0x800C746C) ---- */
/* Fireball of an explosion: resource 0x77 (variant 0, waits for its owner)
 * or 0x78 (variant 1, nudged towards the camera). */

extern const float lbl_806D555C, lbl_806D55C0, lbl_806D5584;
extern const float lbl_806D55B4, lbl_806D5560, lbl_806D55C4, lbl_806D556C;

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

/* ---- Effect_Explosion_Compound_Update (0x800C7658) ---- */
/* An explosion: spawns the two fireballs, the scorch, the shock ring and
 * the sparks; when the owner ends it, throws six pieces outwards. */

extern const float lbl_806D555C, lbl_806D5584, lbl_806D55C8, lbl_806D558C;
extern const float lbl_806D5574, lbl_806D55CC, lbl_806D55D0, lbl_806D5570;
extern const float lbl_806D55B4, lbl_806D55D4;
extern void Effect_Res77or78_Variant_Update(DrawEffect *effect);
extern void Effect_DriftExplosion_Res79_Update(DrawEffect *effect);
extern void Effect_DriftExplosion_Res7A_JointChain_Update(DrawEffect *effect);
extern void Effect_Spark_Res72_Update(DrawEffect *effect);
extern void Effect_ExplosionPiece_Update(DrawEffect *effect);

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

/* ---- Effect_KartJoint12_3Stage_Update (0x800C7918) ---- */
/* Three sprites (resources 0x5C..0x5E) following a point on the kart; each
 * runs its own two-stage scale and alpha curve over the effect's age. */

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

/* ---- VfxEffect_UpdateChildPosScaleAlpha_Helper (0x800C7C0C): per-frame
 * update of a child sprite: restart its animation when asked, hide it once
 * it is dying or its animation ended, and move, scale and fade it. ---- */
extern const float lbl_806D55DC;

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

/* ---- Effect_Res7Eor62_Variant_Init (0x800C7E8C) ---- */
/* Binds resource 0x7E or 0x62 by variant and hides it; the owner drives it. */

extern const float lbl_806D55E4, lbl_806D5584, lbl_806D555C;
void VfxSlot_SetAnimSpeed(void *slot, float speed);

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

/* ---- VfxEffect_UpdateChildSpinMatrix_Helper (0x800C7F38) ---- */

extern void Mtx44_Scale_Uniform(float scale, float dst[4][4], float src[4][4]);
extern void Mtx44_GetTranslation_ColMajor(Vec *dst, float src[4][4]);
extern double sin(double angle);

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

/* ---- Effect_Res76_MatrixSource_Init (0x800C8038) ---- */
/* Binds resource 0x76 with its own matrix and hides it; the owner drives it. */

extern const float lbl_806D555C, lbl_806D5584;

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

