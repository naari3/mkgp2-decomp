#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"
#include "game/types/RayColors.h"
#include "game/types/FlameCurve.h"
#include "game/types/Vec.h"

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
typedef struct RayEffect {
    unsigned char pad00[0x10]; int index;
    unsigned char slot[0x14], visible, pad29[3]; float opacity;
    Vec color; unsigned char pad3C[0xC]; float matrix[12];
    unsigned char pad78[0x14]; Vec position, rotation;
    unsigned char padA4[0xC]; float scale; signed char state;
    unsigned char padB5[0x67]; struct RayKart *kart; Vec anchor;
    unsigned char pad12C[0x24]; float intensity, growth, size;
    unsigned char pad15C[0x24]; unsigned int timer0, timer1, timer2, timer3;
    signed char special;
} RayEffect;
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

void KartFx_BoostExhaustRayTick(RayEffect *effect) {
    float offsetMatrix[4][4], root[4][4], matrix[4][4];
    Vec second, first, center, translation;
    Vec offset;
    float ground;
    float speed;
    Vec delta;
    float distance;
    float opacity;
    RayColors *colors;
    if (effect->index == 0) {
        Mtx44_GetTranslation_RowMajor(&first, KartDriver_GetJointByIdx(effect->kart, 0));
        Mtx44_GetTranslation_RowMajor(&second, KartDriver_GetJointByIdx(effect->kart, 1));
    } else {
        Mtx44_GetTranslation_RowMajor(&first, KartDriver_GetJointByIdx(effect->kart, 2));
        Mtx44_GetTranslation_RowMajor(&second, KartDriver_GetJointByIdx(effect->kart, 3));
    }
    Vec3_Lerp(&center, first, second, 0.5f);
    center.y -= 2.0f;
    if (effect->index != 0) {
        Mtx_TransposeToMtx44(offsetMatrix, KartDriver_GetKartRootMtx(effect->kart));
        Mtx44_GetTranslation_ColMajor(&translation, offsetMatrix);
        offset = lbl_8032A424;
        Mtx44_TransformVec3_ByValue(&offset, offsetMatrix, offset);
        Vec3_Subtract_DestFirst(&offset, &offset, &translation);
        Vec3_Add_DestFirst(&center, &center, &offset);
    }
    if (effect->state == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(effect->kart));
        effect->rotation.x = Mtx44_GetPitchOfPosZ(root);
        effect->rotation.y = Mtx44_GetYawOfPosZ(root);
        effect->rotation.z = Mtx44_GetPitchOfNegX_Lean(root);
    }
    switch (effect->state) {
    case 0: {
        int character;
        VfxSlot_BindResource(effect->slot, 11);
        VfxSlot_SetMatrixSourceEnabled(effect->slot, 1);
        Vec3_Copy(&effect->position, &center);
        effect->growth = 0.0f;
        character = CharacterIndex(effect->kart);
        effect->size = character < 0 ? 1.0f : lbl_8032A2D0[character];
        Vec3_Copy(&effect->anchor, &center);
        if (CharacterIndex(effect->kart) >= 0) effect->special = 1;
        else effect->special = 0;
        ++effect->state;
        break;
    }
    case 1: break;
    }
    if (effect->index != 0) speed = 5.0f * (4.0f * effect->growth);
    else speed = 5.0f * (4.0f * effect->growth);
    Vec3_Subtract_DestFirst(&delta, &effect->anchor, &center);
    distance = Vec3_Magnitude_Wrapper(&delta);
    if (speed < distance) {
        Vec3_Scale((1.0f / distance) * speed, &delta, &delta);
        Vec3_Add_DestFirst(&effect->anchor, &center, &delta);
    }
    if (ItemObject_GetGroundTypeAt(effect->anchor, &ground, 0) != 0) {
        ground += 1.0f;
        if (effect->anchor.y < ground) {
            effect->anchor.y = ground;
            effect->rotation.x = Item_ProbeForwardGroundPitch(effect->anchor, effect->rotation.y, 5.0f, 1.0f);
            effect->rotation.z = Item_ProbeLateralGroundPitch(effect->anchor, effect->rotation.y, 5.0f, 1.0f);
        }
    }
    Vec3_Copy(&effect->position, &effect->anchor);
    effect->scale = effect->size;
    opacity = 2.0f * (1.0f - effect->growth);
    if (1.0f < opacity) opacity = 1.0f;
    if (effect->index == 0) effect->opacity = opacity;
    else effect->opacity = opacity;
    effect->opacity *= effect->intensity;
    if (!KartFx_BoostExhaustRayTick_bss_806D14B8) {
        KartFx_BoostExhaustRayTick_data_8041A280[1].entries[0] = lbl_8032A354.entries[0];
        KartFx_BoostExhaustRayTick_data_8041A280[1].entries[1] = lbl_8032A354.entries[1];
        KartFx_BoostExhaustRayTick_bss_806D14B8 = 1;
    }
    colors = &KartFx_BoostExhaustRayTick_data_8041A280[effect->special];
    Vec3_Lerp(&effect->color, colors->entries[1], colors->entries[0], effect->growth);
    if (FinalLapCoinJump_CheckActiveForObject(effect->kart)) effect->visible = 0;
    else effect->visible = 1;
    if (effect->index == 0) effect->growth += lbl_806D51D4;
    else effect->growth += lbl_806D51D4;
    if (1.0f < effect->growth) { DrawEffect_Free(effect); return; }
    Matrix4_Identity(matrix);
    Mtx44_Scale_PerAxis(matrix, matrix, 2.0f * effect->scale, 2.0f * effect->scale, effect->scale);
    Matrix4_PreMultiplyRotY(lbl_806D5348, matrix, matrix);
    Matrix4_PreMultiplyRotX(lbl_806D52B8, matrix, matrix);
    Matrix4_PreMultiplyRotX(effect->rotation.x, matrix, matrix);
    Matrix4_PreMultiplyRotZ(effect->rotation.z, matrix, matrix);
    Matrix4_PreMultiplyRotY(effect->rotation.y, matrix, matrix);
    Mtx44_Translate(matrix, matrix, effect->position);
    DbgScene_CopyMatrix3x4Transpose(effect->matrix, matrix);
    if (effect->timer0) --effect->timer0;
    if (effect->timer1) --effect->timer1;
    if (effect->timer2) --effect->timer2;
    if (effect->timer3) --effect->timer3;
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
#ifdef __MWERKS__
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
#endif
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

