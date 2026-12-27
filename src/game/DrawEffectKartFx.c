#define MATHLIB_VEC3_LERP_BY_VALUE
#include "game/MathLib.h"
#include "game/types/KartFxState.h"
#include "game/ItemTimer.h"
#include "game/DrawEffectFreeInline.h"
#include "game/DrawEffectSlotInline.h"
#include "game/GameIds.h"
#include "game/DrawEffectAccess.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/ItemEffectBusInline.h"
#include "game/types/KartDriver.h"
#include "game/types/CameraView.h"
#include "game/types/PhaseTable.h"
#include "game/types/ChargePlacement.h"
#include "game/types/RayColors.h"
#include "game/types/FlameCurve.h"
#include "game/types/StatePair.h"
#include "game/types/HornBlastCurve.h"
#include "game/singleton.h"

/* Shared effect parameter pool, addressed from one section base. */
#include "game/speed_curves.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
#include "game/VfxSlot.h"
#include "game/ItemObjectManager.h"
#include "game/clGame.h"

const float g_starAuraCharScales[15] = {
    1.8f, /* CHARA_MARIO */
    1.5f, /* CHARA_LUIGI */
    1.0f, /* CHARA_WARIO */
    1.1f, /* CHARA_PEACH */
    1.0f, /* CHARA_BOWSER */
    1.1f, /* CHARA_TOAD */
    1.3f, /* CHARA_DK */
    1.0f, /* CHARA_YOSHI */
    1.8f, /* CHARA_PACMAN */
    1.0f, /* CHARA_MSPACMAN */
    1.0f, /* CHARA_BLINKY */
    1.8f, /* CHARA_WALUIGI */
    1.8f, /* CHARA_MAMETCH */
    0.0f,
    0.0f
};

const float g_unusedCharScales[15] = { 1.5f, 1.1f, 1.0f, 1.0f, 1.05f, 1.0f, 1.12f, 0.95f, 1.0f, 1.1f, 1.0f, 2.8f, 1.2f, 0.0f, 0.0f };

const float g_kartTrailCharScales[15] = {
    1.4f, /* CHARA_MARIO */
    1.1f, /* CHARA_LUIGI */
    1.1f, /* CHARA_WARIO */
    1.1f, /* CHARA_PEACH */
    1.1f, /* CHARA_BOWSER */
    1.0f, /* CHARA_TOAD */
    1.5f, /* CHARA_DK */
    1.0f, /* CHARA_YOSHI */
    1.2f, /* CHARA_PACMAN */
    1.4f, /* CHARA_MSPACMAN */
    0.2f, /* CHARA_BLINKY */
    1.4f, /* CHARA_WALUIGI */
    0.8f, /* CHARA_MAMETCH */
    0.0f,
    0.0f
};

const float g_boostRayCharScales[15] = {
    1.0f, /* CHARA_MARIO */
    1.0f, /* CHARA_LUIGI */
    1.0f, /* CHARA_WARIO */
    1.0f, /* CHARA_PEACH */
    1.0f, /* CHARA_BOWSER */
    1.0f, /* CHARA_TOAD */
    1.0f, /* CHARA_DK */
    1.0f, /* CHARA_YOSHI */
    1.0f, /* CHARA_PACMAN */
    1.0f, /* CHARA_MSPACMAN */
    1.0f, /* CHARA_BLINKY */
    1.3f, /* CHARA_WALUIGI */
    1.0f, /* CHARA_MAMETCH */
    0.0f,
    0.0f
};

const float g_burnoutChargeFactors[15] = {
    1.06f, /* CHARA_MARIO */
    1.1f, /* CHARA_LUIGI */
    1.0f, /* CHARA_WARIO */
    1.02f, /* CHARA_PEACH */
    1.0f, /* CHARA_BOWSER */
    1.05f, /* CHARA_TOAD */
    1.0f, /* CHARA_DK */
    1.0f, /* CHARA_YOSHI */
    1.02f, /* CHARA_PACMAN */
    1.0f, /* CHARA_MSPACMAN */
    1.0f, /* CHARA_BLINKY */
    1.08f, /* CHARA_WALUIGI */
    1.0f, /* CHARA_MAMETCH */
    0.0f,
    0.0f
};

const Vec g_driftSparkColor = { 1.0f, 0.2f, 0.2f };

const RayColors g_boostRayBaseColors = { {
    { 1.2f, 0.4f, 0.4f },
    { 0.8f, 0.6f, 0.0f },
} };

const float g_chainIndicatorScales[15] = { 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 0.0f, 0.0f };
extern const char *g_mutekiStarJointNames[3];














/* .data: the curves and scales of the kart effects below, then the star
 * aura joint names. */
HornBlastCurve g_hornBlastCurves[3] = {
    { { 0.0f, 2.0f, 4.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 2.0f, 3.0f, 4.0f }, { 0.0f, 0.5f, 1.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 4.0f, 5.5f, 7.0f }, { 1.0f, 1.5f, 2.0f }, { 1.0f, 0.5f, 0.0f } }
};
FlameCurve g_subFlameCurves[2] = {
    { { 0.0f, 1.0f, 10.0f, 22.0f, 29.0f }, { 100.0f, 150.0f, 120.0f, 80.0f, 0.0f } },
    { { 0.0f, 5.0f, 10.0f, 40.0f, 54.0f }, { 60.0f, 80.0f, 100.0f, 50.0f, 30.0f } }
};
Vec g_kartTrailScale = { 1.0f, 0.6f, 1.0f };
RayColors g_boostRayColors[2] = {
    { { { 0.5f, 1.5f, 0.5f }, { 0.0f, 0.0f, 1.0f } } },
    { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }
};
Vec g_itemStatusScales[11] = {
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 0.9f, 0.9f, 0.9f },
    { 1.2f, 1.2f, 1.2f },
    { 1.1f, 1.1f, 1.1f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.2f, 1.2f, 1.2f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 0.9f, 0.9f, 0.9f }
};

static inline void KartFx_Release(DrawEffect **effect, int finished)
{
    if (*effect != 0) {
        (*effect)->finished = finished;
    }
    *effect = 0;
}

/* Releases the chain indicator slots as three pairs: each slot of the
 * flat chain array with the one two slots on. */
static inline void ReleaseTrailGroup(KartFxState *fx)
{
    int i;
    for (i = 0; i < 3; i++) {
        DrawEffect **pair = &fx->chain[0][i];
        if (pair[0] != 0) {
            pair[0]->finished = 2;
        }
        if (pair[2] != 0) {
            pair[2]->finished = 2;
        }
        pair[0] = 0;
        pair[2] = 0;
    }
}

#include "game/DrawEffectCoinFx.h"





#ifdef __MWERKS__ /* the host calls wrap the pointer form */
#define ITEM_PROBE_BY_VALUE
#endif
#include "game/Item.h"



#ifndef __MWERKS__
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void CoinJumpFx_UpdateParticleGrid_ByValue(void *fx, Vec pos, float scale, float alpha) { CoinJumpFx_UpdateParticleGrid(fx, &pos, scale, alpha); }
#define CoinJumpFx_UpdateParticleGrid CoinJumpFx_UpdateParticleGrid_ByValue
#endif




#include "game/DrawEffectPool.h"







#include "game/types/math_fns.h"

extern void KartFx_BurnoutChargeTick(DrawEffect *effect);

static inline unsigned char KartState_IsDamaged(ItemEffectBus *bus)
{
    if ((bus->mask & 0x4000ULL) == 0) {
        return 0;
    }
    return 1;
}


#include "game/DrawEffectHitFx.h"







#ifndef __MWERKS__
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void Effect_TwoChildRotate_FromPhase150_ByValue(void *fx, Vec pos, float size, float alpha) { Effect_TwoChildRotate_FromPhase150(fx, &pos, size, alpha); }
#define Effect_TwoChildRotate_FromPhase150 Effect_TwoChildRotate_FromPhase150_ByValue
#endif

static inline void SetPosV(void *slot, Vec v) { VfxSlot_SetPositionFromVec(slot, &v); }



#include "game/DrawEffectSmokeFx.h"


static inline float sinf(float x)
{
    return sin(x);
}





static inline void VfxSlot_SetPositionFromVec_ByValue(void *slot, Vec pos) { VfxSlot_SetPositionFromVec(slot, &pos); }


#include "game/singleton/ScreenEffect.h"

#include "game/TransitionEffect.h"


static inline void *PresentOrNull(void *p) { if (!p) p = 0; return p; }

static inline unsigned char SparkFlag(ItemEffectBus *s) {
    unsigned char b;
    if ((s->mask & 0x800ULL) == 0) b = 0; else b = 1;
    return b;
}

static inline void ResetShadow(DrawEffect *e) {
    if (e->work.flags[1]) TransitionEffect_SetQuadColor(PresentOrNull(g_screenEffect), SCREENFX_QUAD,
        0.0f, 0.0f, 0.0f, 0.0f);
    e->work.flags[1] = 0;
}

static inline int DecayTo(float *value, float step, float minimum) {
    *value -= step;
    if (*value < minimum) return 1;
    return 0;
}

typedef struct DustPositions { Vec entries[7]; } DustPositions;


static inline void Mtx44_TransformVec3_ByValue(Vec *out, float m[4][4], Vec v) { Mtx44_TransformVec3(out, m, &v); }

static inline int Expired(DrawEffect *effect, float decay)
{
    effect->slot.alpha -= decay;
    if (effect->slot.alpha < 0.0f) return 1;
    return 0;
}

extern void KartFx_DustStreamerPieceTick(DrawEffect *effect);

static inline int Decay(float *value, float step) {
    *value -= step;
    if (*value < 0.0f) return 1;
    return 0;
}

extern void KartFx_JumpRingGlowTick(DrawEffect *effect);

extern void KartFx_JumpDustSmokeTick(DrawEffect *effect);

static inline void GrowToLimit(float *value, float step, float limit) {
    float maximum = limit;
    float current = *value;
    *value = current + step;
    if (maximum < *value) *value = maximum;
}

extern void KartFx_RingExplodeRayTick(DrawEffect *effect);





/* fakematch (cast): the walker steps one word at a time through the work
 * area.
 * natural: `DrawEffect_FreeAndClear(&payload->children[i]);`, which swaps
 * the counter's and the walker's registers (19 lines; the loop written in
 * the caller, 5: the NULL is loaded instead of copied from the counter). */
static inline void FreeBoostChildren(DrawEffectWork *payload) {
    int i;
    DrawEffectWork *walker = payload;
    for (i = 0; i < 3; ++i) {
        DrawEffect_FreeAndClear(&walker->children[0]);
        walker = (DrawEffectWork *)((unsigned char *)walker + 4);
    }
}


extern void KartFx_DriftPuffParticleTick(DrawEffect *effect);






static inline unsigned char DriftFlag(ItemEffectBus *state) {
    unsigned char result;
    if ((state->mask & 0x20000ULL) == 0) result = 0;
    else result = 1;
    return result;
}







typedef struct DispatchFlames { unsigned char side[2]; } DispatchFlames;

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





typedef struct BurnChildCursor { unsigned char preceding[0x10]; DrawEffect *child; } BurnChildCursor;





extern float Mtx44_GetPitchOfNegX(const void *); /* MathLib.c defines it on a float[3][4]; this unit passes other matrix views */




#include "game/byvalue/Mtx44_Translate.h"

static inline int BurnCharacter(KartDriver *kart) {
    int c;
    if (!kart) return -1;
    if (kart->slot < 0 || kart->slot > 3) return -1;
    if (g_gameMode == GAMEMODE_VS) {
        if (PcbSlot_GetByIndex(kart->slot)->info.classes.bytes.kart < 2) return -1;
    } else {
        if (g_kartVariant < 2) return -1;
        if (g_cupId >= CUP_MR_CHALLENGE) return -1;
    }
    c=kart->chara;
    if (c<0 || c>=15) return -1;
    return c;
}








/* ---- KartFx_BoostExhaustRayTick (0x800BD1BC): boost exhaust ray ---- */


signed char g_boostRayColorsInit;




#ifndef __MWERKS__
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline void Vec3_Lerp_ByValue(Vec *out, Vec from, Vec to, float t) { Vec3_Lerp(out, &from, &to, t); }
#define Vec3_Lerp Vec3_Lerp_ByValue
#endif

#include "game/byvalue/ItemObject_GetGroundTypeAt.h"

#ifndef __MWERKS__
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec origin, float yaw, float distance, float heightAdjustment) { return Item_ProbeForwardGroundPitch(&origin, yaw, distance, heightAdjustment); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif

#ifndef __MWERKS__
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec origin, float yaw, float distance, float heightAdjustment) { return Item_ProbeLateralGroundPitch(&origin, yaw, distance, heightAdjustment); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif

static inline int CharacterIndex(KartDriver *kart) {
    int index;
    if (!kart) return -1;
    if (kart->slot < 0 || kart->slot > 3) return -1;
    if (g_gameMode == GAMEMODE_VS) {
        if (PcbSlot_GetByIndex(kart->slot)->info.classes.bytes.kart < 2) return -1;
    } else {
        if (g_kartVariant < 2) return -1;
        if (g_cupId >= CUP_MR_CHALLENGE) return -1;
    }
    index = kart->chara;
    if (index < 0 || index >= 15) return -1;
    return index;
}

/* ---- EffectVfx10_KartTrail_Tick (0x800BD900) ---- */
/* KartFx_MasterTick passes the owner's payload to the Group E dispatcher;
 * the master effect keeps its KartFxState from +0xCC (target) on. */

/* The driver's character for the per-character trail, drift spark and
 * star aura effects, or -1: only for slots 0-3, with g_kartVariant >= 2
 * outside the challenge cups (in versus, bits 1-2 of the PCB slot's byte 6
 * >= 2), and only for characters 0-14. */
static inline int KartFx_GetCharacter(KartDriver *driver)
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
    if (g_gameMode == GAMEMODE_VS) {
        if (PcbSlot_GetByIndex(slot)->info.classes.bytes.kart < 2) {
            return -1;
        }
    } else {
        if (g_kartVariant < 2) {
            return -1;
        }
        if (g_cupId >= CUP_MR_CHALLENGE) {
            return -1;
        }
    }
    character = driver->chara;
    if (character < 0 || character >= 15) {
        return -1;
    }
    return character;
}

extern const Vec g_driftSparkColor;



static inline int VfxSlot_GetDoneFlag(DrawEffect *self)
{
    return self->slot.animDone;
}

/* rear-wheel joint table {2, 3} */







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

#include "game/TireSprite.h"



struct Vec;





#include "game/types/mtx_fns.h"


void EffectItemChainIndicator_Tick(DrawEffect *self);

/* The chain reaches its children, kart and flags (type, variant, visibility
 * check, colour = flags[0..3]) through &self->target. */

#define CHILD(self, i) ((self)->children[i])

#define KART(self) ((self)->driver)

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
    if (g_gameMode == GAMEMODE_VS) {
        if (PcbSlot_GetByIndex(ch)->info.classes.bytes.kart < 2) {
            return -1;
        }
    } else if (g_kartVariant < 2) {
        return -1;
    } else if (g_cupId >= CUP_MR_CHALLENGE) {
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
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, -1.0f, m, m);
        Matrix4_PreMultiplyRotZ(e->rot.z, m, m);
        Matrix4_PreMultiplyRotX(e->rot.x, m, m);
        Matrix4_PreMultiplyRotY(e->rot.y, m, m);
        Mtx44_Translate(m, m, e->pos);
        Mtx_TransposeFromMtx44(e->slot.mtx, m);
    }
}

/* Puts the piece's two edge points, half a width to either side, into columns 2 and 3. */
static inline void Chain_UpdateEnds(DrawEffect *e)
{
    Vec v;
    Vec ends[2];
    int i;

    if (e != 0) {
        v.z = 0.0f;
        v.y = 0.0f;
        v.x = -e->work.flags[3];
        PSMTXMultVec(e->slot.mtx, &v, &ends[0]);
        v.x = e->work.flags[3];
        PSMTXMultVec(e->slot.mtx, &v, &ends[1]);
        for (i = 0; i < 2; i++) {
            e->slot.mtx[0][2 + i] = ends[i].x;
            e->slot.mtx[1][2 + i] = ends[i].y;
            e->slot.mtx[2][2 + i] = ends[i].z;
        }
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

/* KartFx_DispatchGroupE_StateByte: the kart effect controller (KartFxState)
 * spawns the smoke, chain indicator, boost spark, star and drift effects for
 * the kart's state bytes. Aggregate resources remain external and are copied
 * once per loop iteration.
 */


/* These adjacent symbols are copied into a three-byte local aggregate. */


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




#include "game/LUT_Trig.h"



typedef struct RingColor { float value[3]; } RingColor;

typedef struct RingOrder { int value[8]; } RingOrder;



void EffectVfx1C_DriftSparkRing_Tick(DrawEffect *);

void EffectVfx84_85_BoostChargeRing_Tick(DrawEffect *);

void EffectVfx86_BoostRingCenter_Tick(DrawEffect *);

extern void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self);


extern const float g_starAuraCharScales[];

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
    if (driver->chara == CHARA_WALUIGI) {
        pitch = -35.0f;
    }
    return pitch;
}

/* KartFx_DispatchGroupB_AuxStarBurst: star aura, wing burst and horn blast
 * effects of the kart effect controller (KartFxState). The timer only enables the star variant; a zero timer does not clear it.
 */
void EffectVfx72_ItemStarAura_Tick(DrawEffect *);

void EffectVfx83_ItemWingBurst_Tick(DrawEffect *);

void EffectVfx55_HornBlastTrio_Tick(DrawEffect *);


#include "game/cLNormal3DWrap.h"
#include "game/SoundMgr_SE.h"
#include "game/singleton/DrawManager.h"

void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self);

#include "game/clDrawManager.h"

static inline void RenderIfUnmasked(VfxSlot *self)
{
    switch (self->active & 2) {
    case 0: {
        Vec position;
        void *manager;
        if (self->alpha <= 0.0f) return;
        cLNormal3DWrap_Slot_GetPosition(self->slot, &position);
        manager = DrawManager_Get();
        clDrawMan_AddSorted_DepthRange(manager, (void (*)(void *))EffectVfx_KartChild_SetRotQuatAndRender,
                                       self, position.x, position.y, position.z, 0.0f);
        break;
    }
    }
}
















void DrawEffect_SetPendingTireStrength(DrawEffect *self, float value);
void DrawEffect_SetWarpTransit(DrawEffect *self, unsigned char value);
void DrawEffect_SetDrawSpecialEffect(DrawEffect *self, unsigned char value);
void DrawEffect_SetTerrainTypes(DrawEffect *self, unsigned char left, unsigned char right);
void DrawEffect_SetAverageTireStrength(DrawEffect *self, float left, float right);
DrawEffect *DrawEffect_SetTarget(DrawEffect *self, int value);
void DrawEffect_ReleaseCallbackResources(DrawEffect *self);
void FinalLapCoinJump_Tick(DrawEffect *self);
void DrawEffect_Cb_KartVfx_Bind6_YawZ(DrawEffect *self);
void DrawEffect_Cb_KartVfx_Bind4or5_Variant(DrawEffect *self);
void DrawEffect_Cb_BurstSpawner_Bind6Then4or5(DrawEffect *self);
void DrawEffect_Cb_MutekiStar_VfxA(DrawEffect *self);
void DrawEffect_Cb_MutekiStar_VfxB(DrawEffect *self);
void DrawEffect_Cb_KartVfx_Bind1_Damage(DrawEffect *self);
void KartFx_DispatchByStateBits(DrawEffect *owner, KartFxState *fx, ItemEffectBus *bus, int active);
void DrawEffect_Cb_BurstSpawner_30Frame(DrawEffect *self);
void DrawEffect_Cb_KartTrail_Bind3E(DrawEffect *self);
void DrawEffect_Cb_MatrixSourced_Bind63(DrawEffect *self);
void DrawEffect_Cb_KartItemStatus_Bind0C(DrawEffect *self);
void DrawEffect_Cb_KartFire_WithSE99(DrawEffect *self);
void DrawEffect_Cb_WheelSpark_Bind4D(DrawEffect *self);
void DrawEffect_Cb_KartItem_Bind6E_3Phase(DrawEffect *self);
void DrawEffect_Cb_DualBurstSpawner_2x4(DrawEffect *self);
void DrawEffect_Cb_KartWheel_DualSpawn(DrawEffect *self);
void KartFx_Slot4C_AuxAccelBurstTick(DrawEffect *effect);
void KartFx_Slot60_DriftSparkTick(DrawEffect *e);
void KartFx_DustStreamerPieceTick(DrawEffect *effect);
void KartFx_DustStreamerSpawnerTick(DrawEffect *effect);
void KartFx_JumpRingGlowTick(DrawEffect *effect);
void KartFx_JumpDustSmokeTick(DrawEffect *effect);
void KartFx_Slot68_JumpDustSpawner(DrawEffect *effect);
void KartFx_RingExplodeRayTick(DrawEffect *effect);
void KartFx_RingExplodeSparkTick(DrawEffect *effect);
void KartFx_Slot50_RingExplodeTick(DrawEffect *effect);
void KartFx_Slot5C_TripleStreakTick(DrawEffect *effect);
void KartFx_Slot57_BoostFlameTick(DrawEffect *effect);
void KartFx_JumpLandPuffPieceTick(DrawEffect *effect);
void KartFx_JumpLandPuffTick(DrawEffect *effect);
void KartFx_FlashOrbitTick(DrawEffect *effect);
void KartFx_DriftPuffParticleTick(DrawEffect *effect);
void KartFx_DriftPuffTick(DrawEffect *effect);
void KartFx_HornBlastTick(DrawEffect *effect);
void KartFx_DispatchGroupA(void *owner, KartFxState *payload, ItemEffectBus *motion, int enabled);
void KartFx_DriftSparkParticleTick(DrawEffect *effect);
void KartFx_BoostChargeIconTick(DrawEffect *effect);
void KartFx_BurnoutChargeTick(DrawEffect *e);
void KartFx_BoostExhaustRayTick(DrawEffect *effect);
void EffectVfx10_KartTrail_Tick(DrawEffect *self);
void EffectVfx9_DriftSpark_Tick(DrawEffect *self);
void EffectVfx16_StarItemBurst_Tick(DrawEffect *self);
void EffectVfx15_StarItemAura_Tick(DrawEffect *self);
void EffectVfx13or14_MushroomDust_Tick(DrawEffect *self);
void EffectVfx13_14_84_85_BoostSpark_Tick(DrawEffect *self);
void EffectVfx134_KartHitBurst_Tick(DrawEffect *self);
void EffectVfx29_30_Item4SubFlame_Tick(DrawEffect *self);
void EffectItem4SpawnSubFlamePair_Tick(DrawEffect *self);
void EffectItemChainIndicator_Tick(DrawEffect *self);
void EffectVfx6D_KartSmokeSpark_Tick(DrawEffect *self);
void KartFx_DispatchGroupE_StateByte(void *owner, KartFxState *payload, ItemEffectBus *motion, int enabled);
void EffectVfx86_BoostRingCenter_Tick(DrawEffect *self);
void EffectVfx84_85_BoostChargeRing_Tick(DrawEffect *self);
void EffectVfx1C_DriftSparkRing_Tick(DrawEffect *self);
void KartFx_DispatchGroupD_RingBurst(void *owner, KartFxState *payload, void *motion, int enabled);
void EffectVfx55_HornBlastTrio_Tick(DrawEffect *self);
void EffectVfx83_ItemWingBurst_Tick(DrawEffect *self);
void EffectVfx72_ItemStarAura_Tick(DrawEffect *self);
void KartFx_DispatchGroupB_AuxStarBurst(void *owner, KartFxState *payload, void *motion, int enabled);
void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self);
void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self);

void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self)
{
    void *slot = self->slot;
    cLNormal3DWrap_Slot_SetColorRGBA(slot, self->color.x, self->color.y, self->color.z, self->alpha);
    cLNormal3DWrap_Slot_Render(slot);
}

/* Draw hook of a VfxSlot attached to a kart child: queue it for sorted
 * drawing unless it is hidden. */
void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self)
{
    if (!self->slot) return;
    if (!self->visible) return;
    RenderIfUnmasked(self);
}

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
                effect->work.driver = payload->kart;
                if (payload->timer) effect->work.flags[0] = 1;
            }
        } }
    }
    if (g_gameMode == GAMEMODE_VS && payload->kart->localPlayer == 0) return;
    if (enabled && edge) {
        { int variant; for (variant = 0; variant < 2; ++variant) {
            if (variant != 0 && payload->kart->effectsEnabled == 0) continue;
            { int side; for (side = 0; side < 2; ++side) {
                { int count; for (count = 0; count < 8; ++count) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx83_ItemWingBurst_Tick);
                    if (effect) {
                        effect->variant = (unsigned char)side;
                        effect->work.driver = payload->kart;
                        effect->work.flags[0] = variant;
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
                effect->work.driver = payload->kart;
            }
        } }
    }
}

/* EffectVfx72_ItemStarAura_Tick (0x800C2124): star aura (resource 0x72) at
 * a kart hand joint; its size comes from a per-character table and it
 * fades out once its timer runs out. */

void EffectVfx72_ItemStarAura_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec local;
    Vec pos;

    if (self->variant == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->work.driver, 0xA));
    } else {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->work.driver, 0xB));
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        float pitch;
        int character;

        VfxSlot_BindResourceEx(&self->slot, 0x72, 0);
        self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&self->vel, &self->vel, 3.141592f);
        pitch = ItemStarAura_GetPitch(self->work.driver);
        if (0.0f != pitch) {
            Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * pitch);
        }
        if (self->work.flags[0]) {
            Vec3_Scale(1.5f, &self->vel, &self->vel);
        }
        local = self->vel;
        Mtx44_TransformVec3(&self->vel, root, &local);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        Vec3_Set(&self->work.offset, 0.0f, 0.0f, 0.0f);
        self->work.aura.size = Rand_RangeFloat(0.8f, 1.2f);
        character = KartFx_GetCharacter(self->work.driver);
        self->work.aura.charScale = character < 0 ? 1.0f : g_starAuraCharScales[character];
        self->scale = self->work.aura.size * self->work.aura.charScale;
        if (self->work.flags[0]) {
            self->work.aura.size *= 1.5f;
        }
        self->slot.alpha = 1.0f;
        self->work.timers[0] = 3;
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->work.aura.charScale -= 0.15f;
        if (self->work.aura.charScale <= 0.0f) {
            DrawEffect_HideAndFree(self);
            return;
        }
    }
    if (!self->work.flags[0]) {
        self->slot.alpha = 0.5f * self->scale;
    } else {
        self->slot.alpha = self->scale;
    }
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &trans, &self->work.offset);
    self->scale = self->work.aura.size * self->work.aura.charScale;
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx83_ItemWingBurst_Tick (0x800C1BAC): feather burst (resource
 * 0x83) from a kart hand joint. Normal feathers fly out in a random cone
 * and fall; the 0x190 variant flies toward the camera. The sprite is
 * rotated to face its screen-space velocity. */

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
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->work.driver, 0xA));
    } else {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->work.driver, 0xB));
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x83, 0);
        self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
        Vec3_Set(&self->slot.color, 1.0f, 0.5f, 0.0f);
        self->slot.alpha = 1.0f;
        Vec3_Copy(&self->pos, &trans);
        Vec3_Set(&self->work.offset, 0.0f, 0.0f, 0.0f);
        self->scale = 0.7f * Rand_RangeFloat(0.5f, 1.5f);
        if (!self->work.flags[0]) {
            Vec3_Set(&self->vel, 0.0f, Rand_RangeFloat(0.6f, 1.0f), 1.3f);
            Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-25.0f, 15.0f));
            Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * (180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
            Vec3_Scale(Rand_RangeFloat(1.8f, 3.0f), &self->vel, &self->vel);
            local = self->vel;
            Mtx44_TransformVec3(&self->vel, root, &local);
            Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        } else {
            Vec *eye = &g_drawEffectCamera.eye;
            float yaw = Vec3_HorizontalYawTo(&self->pos, eye);
            float pitch = Vec3_PitchTo(&self->pos, eye);
            yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + yaw);
            pitch = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + pitch);
            Vec3_Set(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 3.0f));
            Vec2_RotateX(&self->vel, &self->vel, pitch);
            Vec2_RotateY(&self->vel, &self->vel, yaw);
        }
        self->work.timers[0] = (signed char)Rand_RangeInt(5, 15);
        Vec3_Scale(0.2f, &self->vel, &self->vel);
        if (!self->work.flags[0]) {
            self->work.settle.factor = 3.0f;
        } else {
            self->work.settle.factor = 1.0f;
        }
        self->state++;
    case 1:
        if (self->work.timers[0] == 0) {
            Vec3_Scale(5.0f, &self->vel, &self->vel);
            if (!self->work.flags[0]) {
                self->work.timers[0] = 0;
            } else {
                self->work.timers[0] = (signed char)Rand_RangeInt(15, 30);
            }
            self->state++;
        }
        break;
    case 2:
        self->work.settle.factor -= 0.5f;
        if (self->work.settle.factor < 1.0f) {
            self->work.settle.factor = 1.0f;
        }
        if (!self->work.flags[0]) {
            self->vel.y -= 0.07f;
        }
        if (self->work.timers[0] == 0) {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    self->vel.y -= 0.015f;
    Vec3_Add_DestFirst(&self->pos, &trans, &self->work.offset);
    Mtx44_Inverse_GaussJordan(inv, g_drawEffectCamera.world);
    c1 = self->pos;
    Mtx44_TransformVec3(&a, inv, &c1);
    Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
    c2 = b;
    Mtx44_TransformVec3(&b, inv, &c2);
    Vec3_Subtract_DestFirst(&a, &b, &a);
    self->rot.z = atan2(a.x, a.y);
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    VfxSlot_SetRotationZ(2.0f * self->rot.z, &self->slot);
    VfxSlot_SetScaleVec3(&self->slot, self->scale, self->scale, self->scale);
    if (self->work.flags[0]) {
        if (self->work.driver->effectsEnabled == 0) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
    DrawEffect_TickTimers(self->work.timers);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx55_HornBlastTrio_Tick (0x800C1860): horn blast made of three
 * child effects (resources 0x5C-0x5E) pinned to a kart hand joint; each
 * child's scale/alpha follow a 3-key curve over the timer. */

void EffectVfx55_HornBlastTrio_Tick(DrawEffect *self)
{
    DrawEffectWork *ext;
    HornBlastCurve *curve;
    int i;
    int j;

    ext = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 3; i++) {
            ext->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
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
                Vec3_Set(&ext->children[i]->slot.color, 1.0f, 0.5f, 0.0f);
            }
        }
        ext->clock.time = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    ext->clock.time += 0.5f;
    if (7.0f < ext->clock.time) {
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
            curve = &g_hornBlastCurves[i];
            if (curve->keys[0] <= ext->clock.time && ext->clock.time < curve->keys[2]) {
                for (j = 0; j < 2; j++) {
                    if (curve->keys[j] <= ext->clock.time && ext->clock.time < curve->keys[j + 1]) {
                        float f = (ext->clock.time - curve->keys[j]) * (1.0f / (curve->keys[j + 1] - curve->keys[j]));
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

/* KartFx_DispatchGroupD_RingBurst: the kart effect controller (KartFxState)
 * bursts a ring of drift sparks or boost charge rings. Local declaration order preserves the target stack layout. Native EH is
 * compiler-generated; no resource is owned here.
 */

void KartFx_DispatchGroupD_RingBurst(void *owner, KartFxState *payload, void *motion, int enabled) {
    Vec position;
    float base[4][4];
    signed char kind;
    float strength = payload->strength;
    strength *= 0.5f;
    payload->strength = 0.0f;
    if (strength < 0.1f) return;
    kind = 0;
    if (payload->state[0] == payload->state[1]) kind = payload->state[0];
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(payload->kart));
    Mtx44_GetTranslation_ColMajor(&position, base);
    switch (kind) {
    case 1: case 2: case 3:
        if (enabled) {
            float angles[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
            angles[0] = BuildOrientationFromYaw(1.2217302f);
            angles[1] = BuildOrientationFromYaw(-1.2217302f);
            angles[2] = BuildOrientationFromYaw(2.356194f);
            angles[3] = BuildOrientationFromYaw(1.9198618f);
            angles[4] = BuildOrientationFromYaw(2.7052598f);
            angles[5] = BuildOrientationFromYaw(3.92699f);
            angles[6] = BuildOrientationFromYaw(3.5779243f);
            angles[7] = BuildOrientationFromYaw(4.3633223f);
            {
            RingColor color = { 0.5f, 1.0f, 1.6f };
            RingOrder order = { 1, 1 };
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
                    effect->work.driver = payload->kart;
                    effect->work.driftRing.yaw = angles[i];
                    effect->work.driftRing.strength = strength;
                    effect->work.driftRing.size = color.value[order.value[i]];
                    effect->work.flags[0] = i >= 2 ? 1 : 0;
                }
            } }
            }
        }
        break;
    case 4:
        if (enabled) {
            float angle = 0.0f;
            { int i; for (i = 0; i < 24; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx84_85_BoostChargeRing_Tick);
                if (effect) {
                    effect->work.driver = payload->kart;
                    effect->work.turn.yaw = angle;
                }
                angle = BuildOrientationFromYaw(0.26179934f + angle);
            } }
        }
        if (g_cupId != CUP_DN && enabled) {
            DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx86_BoostRingCenter_Tick);
            if (effect) effect->work.driver = payload->kart;
        }
        break;
    }
}

/* EffectVfx1C_DriftSparkRing_Tick (0x800C0F80): drift spark (resource
 * 0x1C) thrown out from the kart at a jittered yaw. The sprite faces its
 * screen-space velocity and spins while it flies and fades. */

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

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        float yaw;
        float (*view)[4];

        VfxSlot_BindResourceEx(&self->slot, 0x1C, 0);
        switch (self->variant) {
        case 1:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 1.0f);
            break;
        case 2:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 0.9f);
            break;
        case 3:
            Vec3_Set(&self->slot.color, 0.7f, 0.6f, 0.3f);
            break;
        }
        yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-5.0f, 5.0f) + self->work.driftRing.yaw);
        Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&dir, &dir, yaw);
        c1 = dir;
        Mtx44_TransformVec3(&dir, root, &c1);
        Vec3_Subtract_DestFirst(&dir, &dir, &trans);
        Vec3_Scale(!self->work.flags[0] ? Rand_RangeFloat(4.0f, 5.5f) : Rand_RangeFloat(5.5f, 7.5f), &self->work.offset, &dir);
        Vec3_Add_DestFirst(&self->pos, &trans, &self->work.offset);
        Vec3_Scale(Rand_RangeFloat(0.9f, 1.1f), &self->vel, &dir);
        view = g_drawEffectCamera.view;
        c2 = self->pos;
        Mtx44_TransformVec3(&a, view, &c2);
        Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
        c3 = b;
        Mtx44_TransformVec3(&b, view, &c3);
        Vec3_Subtract_DestFirst(&d, &b, &a);
        self->rot.z = BuildOrientationFromYaw(atan2(d.x, d.y));
        if (0.0f < self->rot.z) {
            self->rot.z = BuildOrientationFromYaw(self->rot.z - 1.570796f);
        } else {
            self->rot.z = BuildOrientationFromYaw(1.570796f + self->rot.z);
        }
        self->scale = (float)(unsigned char)!self->work.flags[0] * (self->work.driftRing.size * Rand_RangeFloat(0.7f, 0.9f))
                      ? 0.4f
                      : 0.45f;
        self->slot.alpha = 3.0f * self->work.driftRing.strength;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
        self->work.driftRing.fadeStep = Rand_RangeFloat(0.05f, 0.07f);
        Vec3_Set(&side, 0.0f, 0.0f, 1.0f);
        c4 = side;
        Mtx44_TransformVec3(&side, root, &c4);
        Vec3_Subtract_DestFirst(&side, &side, &trans);
        self->work.driftRing.spin = side.x * self->vel.z - side.z * self->vel.x > 0.0f ? 0.02f : -0.02f;
        self->work.driftRing.squash = __fabs(LUTTrig_SinRad(self->work.driftRing.spin));
        self->work.timers[1] = Rand_RangeInt(0, 5);
        self->work.timers[0] = self->work.timers[1] + 4;
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[1] == 0) {
        self->slot.alpha -= self->work.driftRing.fadeStep;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        if (self->work.timers[0] == 1) {
            self->vel.x *= 0.35f;
            self->vel.z *= 0.35f;
            self->vel.y *= 2.0f;
        }
        self->scale += 0.1f;
        self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.driftRing.spin);
        self->vel.x *= 0.9f * (1.0f + self->work.driftRing.squash);
        self->vel.z *= 0.9f * (1.0f + self->work.driftRing.squash);
        self->vel.y *= 0.9f * (1.0f - self->work.driftRing.squash);
        Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
        Vec3_Add_DestFirst(&self->pos, &trans, &self->work.offset);
        VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
        VfxSlot_SetRotationZ(self->rot.z, &self->slot);
        VfxSlot_SetScaleVec3(&self->slot, self->scale, self->scale, self->scale);
        if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    } else {
        self->slot.visible = 0;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* EffectVfx84_85_BoostChargeRing_Tick (0x800C0C7C): boost-charge spark
 * (resource 0x84/0x85) placed behind the kart around yaw +0x150, thrown
 * upward/backward in kart space; it rides with the kart, sinks and fades
 * after 10 frames. */

void EffectVfx84_85_BoostChargeRing_Tick(DrawEffect *self)
{
    float kart[4][4];
    Vec origin;
    float yaw;

    Mtx_TransposeToMtx44(kart, KartDriver_GetKartRootMtx(self->work.driver));
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (Rand_RangeIntMax(16) % 2) {
            VfxSlot_BindResourceEx(&self->slot, 0x84, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x85, 0);
        }
        yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-5.0f, 5.0f) + self->work.turn.yaw);
        Vec3_Set(&self->work.offset, 0.0f, 2.0f, Rand_RangeFloat(7.0f, 9.0f));
        Vec2_RotateY(&self->work.offset, &self->work.offset, yaw);
        Mtx44_TransformVec3_ByValue(&self->work.offset, kart, self->work.offset);
        Vec3_Subtract_DestFirst(&self->work.offset, &self->work.offset, &origin);
        Vec3_Set(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-45.0f, -20.0f));
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        Mtx44_TransformVec3_ByValue(&self->vel, kart, self->vel);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->scale = Rand_RangeFloat(0.4f, 0.6f);
        self->slot.alpha = 1.0f;
        self->work.timers[0] = 10;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->slot.alpha -= 0.2f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
    }
    self->vel.y -= 0.09f;
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &origin, &self->work.offset);
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimers(self->work.timers);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void EffectVfx86_BoostRingCenter_Tick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 0x86);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = 1.0f;
        self->work.swell.base = Rand_RangeFloat(1.6f, 1.8f);
        self->work.swell.grow = 1.0f;
        self->work.swell.rate = Rand_RangeFloat(0.1f, 0.12f);
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    self->slot.alpha -= 0.1f;
    if (self->slot.alpha < 0.0f) {
        DrawEffect_Free(self);
        return;
    }
    self->work.swell.grow += self->work.swell.rate;
    self->scale = self->work.swell.base * self->work.swell.grow;
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
    Matrix4_Identity(local);
    Mtx44_Scale_Uniform(self->scale, local, local);
    Matrix4_PreMultiplyTranslation(0.0f, 2.0f, 0.0f, local, local);
    Matrix4_Multiply(root, local, root);
    Mtx_TransposeFromMtx44(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void KartFx_DispatchGroupE_StateByte(void *owner, KartFxState *payload,
                                    ItemEffectBus *motion, int enabled) {
    if (enabled) {
        { int i; for (i = 0; i < 2; ++i) {
            StatePair kinds = { { 3, 2 } };
            if (payload->state[0] == kinds.value[i] &&
                payload->state[1] == kinds.value[i] &&
                payload->charge < 0.5f &&
                2.0f <= payload->speed && !payload->smokeCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx6D_KartSmokeSpark_Tick);
                if (effect) {
                    Mtx44_GetTranslation_RowMajor(&effect->pos,
                        KartDriver_GetKartRootMtx(payload->kart));
                    effect->work.flags[0] = kinds.value[i];
                    if (payload->kart->effectsEnabled) effect->work.driver = payload->kart;
                }
                payload->smokeCooldown = 6;
            }
        } }
    }
    if (payload->smokeCooldown) --payload->smokeCooldown;
    { int kind; for (kind = 0; kind < 3; ++kind) {
        { int side; for (side = 0; side < 2; ++side) {
            signed char kinds[3] = { 1, 3, 2 };
            if (payload->state[side] == kinds[kind] &&
                payload->kart->effectsEnabled &&
                (kind != 0 || 0.1f <= payload->charge) &&
                payload->charge < 0.5f) {
                if (!payload->chain[kind][side]) {
                    payload->chain[kind][side] = DrawEffect_SpawnDirect(EffectItemChainIndicator_Tick);
                    if (payload->chain[kind][side]) {
                        payload->chain[kind][side]->work.driver = payload->kart;
                        Vec3_Copy(&payload->chain[kind][side]->vel, &payload->travel);
                        payload->chain[kind][side]->variant = (unsigned char)side;
                        payload->chain[kind][side]->work.flags[1] = payload->state[side];
                    }
                }
            } else if (payload->chain[kind][side]) {
                if (payload->state[side] != kinds[kind])
                    payload->chain[kind][side]->finished = 1;
                else payload->chain[kind][side]->finished = 2;
                payload->chain[kind][side] = 0;
            }
        } }
    } }
    if (enabled && payload->state[0] == 4 && payload->state[1] == 4 && !payload->flamePair) {
        payload->flamePair = DrawEffect_SpawnDirect(EffectItem4SpawnSubFlamePair_Tick);
        if (payload->flamePair) {
            payload->flamePair->work.driver = payload->kart;
            payload->flamePair->work.child = (unsigned char *)owner;
        }
    }
    if (enabled && (motion->mask & 0x100000ULL) != 0 &&
        2.0f <= payload->speed && !payload->hitCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx134_KartHitBurst_Tick);
        if (effect) effect->work.driver = payload->kart;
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
                StatePair kinds = { { 4, 5 } };
                if (state.value[side] == kinds.value[kind] && 2.0f <= payload->speed) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx13_14_84_85_BoostSpark_Tick);
                    if (effect) {
                        effect->work.driver = payload->kart;
                        Vec3_Copy(&effect->vel, &payload->travel);
                        effect->variant = (unsigned char)side;
                        effect->work.flags[0] = state.value[side];
                        if (kind == 0 && Rand_RangeIntMax(15) % 2 != 0) effect->work.flags[1] = 1;
                    }
                }
            } }
        } }
    }
    if (enabled) {
        { int side; for (side = 0; side < 2; ++side) {
            if (payload->state[side] == 5 && 2.0f <= payload->speed && !payload->mushroomCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx13or14_MushroomDust_Tick);
                if (effect) {
                    effect->variant = (unsigned char)side;
                    effect->work.driver = payload->kart;
                }
                payload->mushroomCooldown = 3;
            }
        } }
    }
    if (payload->mushroomCooldown) --payload->mushroomCooldown;
    if (enabled && payload->state[0] == 6 && payload->state[1] == 6 && !payload->starAura) {
        payload->starAura = DrawEffect_SpawnDirect(EffectVfx15_StarItemAura_Tick);
        if (payload->starAura) {
            payload->starAura->work.driver = payload->kart;
            payload->starAura->work.child = (unsigned char *)owner;
        }
    }
    if (enabled && payload->state[0] == 6 && payload->state[1] == 6 &&
        2.0f < payload->speed && !payload->starCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx16_StarItemBurst_Tick);
        if (effect) effect->work.driver = payload->kart;
        payload->starCooldown = 15;
    }
    if (payload->starCooldown) --payload->starCooldown;
    if (0.1f <= payload->charge) {
        payload->driftGrowth += 0.05f;
        if (1.0f < payload->driftGrowth) payload->driftGrowth = 1.0f;
    } else payload->driftGrowth = 0.0f;
    if (enabled && 0.1f <= payload->charge && !payload->driftCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx9_DriftSpark_Tick);
        if (effect) {
            effect->variant = payload->driftSide;
            effect->work.driver = payload->kart;
            Vec3_Copy(&effect->vel, &payload->travel);
            effect->scale = payload->driftGrowth;
        }
        payload->driftSide ^= 1;
        payload->driftCooldown = 5;
    }
    if (payload->driftCooldown) --payload->driftCooldown;
    if (enabled && 0.1f <= payload->charge && !payload->chargeTrail) {
        payload->chargeTrail = DrawEffect_SpawnDirect(EffectVfx10_KartTrail_Tick);
        if (payload->chargeTrail) {
            payload->chargeTrail->work.driver = payload->kart;
            payload->chargeTrail->work.child = (unsigned char *)owner;
        }
    }
    if (0.5f <= payload->charge) {
        payload->exhaustGrowth += 0.05f;
        if (1.0f < payload->exhaustGrowth) payload->exhaustGrowth = 1.0f;
    } else {
        payload->exhaustGrowth -= 0.05f;
        if (payload->exhaustGrowth < 0.0) payload->exhaustGrowth = 0.0f;
    }
    if (enabled && payload->exhaustGrowth) {
        { int side; for (side = 0; side < 2; ++side) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_BoostExhaustRayTick);
            if (effect) {
                effect->variant = (unsigned char)side;
                effect->work.driver = payload->kart;
                effect->work.ray.strength = payload->exhaustGrowth;
            }
        } }
    }
}

/* EffectVfx6D_KartSmokeSpark_Tick (0x800C0004): smoke spark (resource 0x6D)
 * spawned at a jittered point behind the kart; it fades in, follows the
 * kart with growing slack, then grows and fades out. */

const Vec g_smokeSparkOffset = { 0.0f, 0.0f, -10.0f };
const Vec g_unusedOffsetLeft = { -2.0f, 0.0f, 0.0f };
const Vec g_unusedOffsetRight = { 2.0f, 0.0f, 0.0f };

void EffectVfx6D_KartSmokeSpark_Tick(DrawEffect *self)
{
    float root[4][4];
    Vec kartPos;
    Vec diff;
    Vec off;
    Vec pos;

    if (self->work.driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
        off = g_smokeSparkOffset;
        Mtx44_TransformVec3(&kartPos, root, &off);
    }

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x6D, 0);
        switch (self->work.flags[0]) {
        case 1:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 1.0f);
            break;
        case 2:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 0.9f);
            break;
        case 3:
            Vec3_Set(&self->slot.color, 0.7f, 0.6f, 0.3f);
            break;
        }
        self->work.smokeSpark.grow = 1.0f;
        self->work.smokeSpark.size = 3.0f * Rand_RangeFloat(0.5f, 1.5f);
        self->work.smokeSpark.alpha = 0.0f;
        if (self->work.driver != 0) {
            Vec3_Copy(&self->pos, &kartPos);
        }
        self->pos.x += Rand_RangeFloat(-2.0f, 2.0f);
        self->pos.y += Rand_RangeFloat(-2.0f, 2.0f);
        self->pos.z += Rand_RangeFloat(-2.0f, 2.0f);
        if (self->work.driver != 0) {
            Vec3_Copy(&self->work.offset, &kartPos);
            Vec3_Subtract_DestFirst(&self->work.origin, &self->pos, &kartPos);
            self->work.smokeSpark.reach = 0.0f;
        }
        self->state++;
    case 1:
        self->work.smokeSpark.alpha += 0.25f;
        if (1.0f <= self->work.smokeSpark.alpha) {
            self->work.smokeSpark.alpha = 1.0f;
            self->state++;
        }
        break;
    case 2:
        self->work.smokeSpark.grow += 0.015f;
        self->work.smokeSpark.alpha -= 0.05f;
        if (self->work.smokeSpark.alpha <= 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (self->work.driver != 0) {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->work.offset, &kartPos);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (len && self->work.smokeSpark.reach < len) {
            Vec3_Scale(1.0f / len * self->work.smokeSpark.reach, &diff, &diff);
            Vec3_Add_DestFirst(&self->work.offset, &kartPos, &diff);
        }
        Vec3_Add_DestFirst(&self->pos, &self->work.offset, &self->work.origin);
        self->work.smokeSpark.reach += 1.0f;
    }

    self->scale = self->work.smokeSpark.grow * self->work.smokeSpark.size;
    if ((int)(unsigned char)self->work.flags[0] != 3) {
        self->slot.alpha = 0.5f * self->work.smokeSpark.alpha;
    } else if (self->work.driver == 0) {
        self->slot.alpha = 0.8f * self->work.smokeSpark.alpha;
    } else {
        self->slot.alpha = 0.8f * self->work.smokeSpark.alpha;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
}

/* EffectItemChainIndicator_Tick (0x800BF5B0): a chain of six ribbon
 * segments that trails a kart joint. The head effect (index 0) follows
 * the joint, spawns five child segments and, whenever it has moved far
 * enough, shifts every segment's pose one link down the chain; each
 * segment rebuilds its billboard matrix and the two end points the
 * ribbon renderer joins. Command 1 detaches the children, command 2
 * fades the chain out.
 */

void EffectItemChainIndicator_Tick(DrawEffect *self)
{
    DrawEffectWork *c = &self->work;
    float m[4][4];
    float mc[4][4];
    float ms[4][4];
    Vec pos;
    Vec d;
    int i;

    if (self->work.flags[0] == 0) {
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
                pos.y = 0.85f + groundY;
            }
        }
    }

    switch (self->state) {
    case 0: {
        int idx;

        switch (c->flags[1]) {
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
        if (c->flags[0] == 5) {
            self->slot.active++;
        }
        self->slot.draw = (void (*)(VfxSlot *))TireSprite_Queue;
        self->slot.alpha = 0.8f;
        self->slot.visible = 0;
        c->flags[2] = 0;
        if (c->flags[0] == 0) {
            Vec3_Copy(&c->offset, &pos);
            for (i = 0; i < 5; i++) {
                CHILD(c, i) = DrawEffect_SpawnDirect(EffectItemChainIndicator_Tick);
                if (CHILD(c, i) != 0) {
                    CHILD(c, i)->work.flags[0] = i + 1;
                    CHILD(c, i)->work.flags[1] = c->flags[1];
                    CHILD(c, i)->work.driver = KART(c);
                }
            }
        }
        idx = Chain_GetColorIndex(KART(c));
        if (idx < 0) {
            c->flags[3] = 2;
        } else {
            c->flags[3] = (int)g_chainIndicatorScales[idx];
        }
        self->state++;
    }
    case 1:
        if (c->flags[0] == 0) {
            if (6.0f < Vec3_DistanceSqrt(&pos, &c->offset)) {
                for (i = 4; i >= 1; i--) {
                    DrawEffect *cur = CHILD(c, i);
                    if (cur != 0 && CHILD(c, i - 1) != 0) {
                        Vec3_Copy(&cur->pos, &CHILD(c, i - 1)->pos);
                        Vec3_Copy(&CHILD(c, i)->rot, &CHILD(c, i - 1)->rot);
                        CHILD(c, i)->scale = CHILD(c, i - 1)->scale;
                        CHILD(c, i)->work.flags[2] = CHILD(c, i - 1)->work.flags[2];
                    }
                }
                if (CHILD(c, 0) != 0) {
                    Vec3_Subtract_DestFirst(&d, &pos, &c->offset);
                    Vec3_Copy(&CHILD(c, 0)->pos, &pos);
                    CHILD(c, 0)->rot.x = Vec3_ToPitch(&d);
                    CHILD(c, 0)->rot.y = Vec3_ToYaw(&d);
                    CHILD(c, 0)->rot.z = Item_ProbeLateralGroundPitch(CHILD(c, 0)->pos,
                                                                         CHILD(c, 0)->rot.y, 2.0f,
                                                                         1.0f);
                    CHILD(c, 0)->scale = Vec3_Magnitude_Wrapper(&d);
                    CHILD(c, 0)->work.flags[2] = 1;
                }
                for (i = 0; i < 5; i++) {
                    if (CHILD(c, i) != 0) {
                        Vec3_Copy(&CHILD(c, i)->slot.fixedPos, &pos);
                    }
                    Chain_BuildMatrix(CHILD(c, i), mc);
                    Chain_UpdateEnds(CHILD(c, i));
                }
                for (i = 4; i > 0; i--) {
                    Chain_Link(CHILD(c, i), CHILD(c, i - 1));
                    if (CHILD(c, i) != 0 && CHILD(c, i - 1) != 0) {
                        if (CHILD(c, i)->work.flags[2] == 0) {
                            CHILD(c, i - 1)->slot.active |= 1;
                        } else {
                            *(signed char *)&CHILD(c, i - 1)->slot.active &= ~1;  /* read as signed here (clrrwi) */
                        }
                    }
                }
                Vec3_Copy(&c->offset, &pos);
            }
            Vec3_Copy(&self->pos, &pos);
            Vec3_Subtract_DestFirst(&self->vel, &self->pos, &c->offset);
            self->scale = Vec3_Magnitude_Wrapper(&self->vel);
            self->rot.x = Vec3_ToPitch(&self->vel);
            self->rot.y = Vec3_ToYaw(&self->vel);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, self->rot.y, 2.0f,
                                                         1.0f);
            Chain_BuildMatrix(self, ms);
            Chain_UpdateEnds(self);
            Chain_Link(CHILD(c, 0), self);
            Vec3_Copy(&self->slot.fixedPos, &pos);
        }
        if (self->finished == 1) {
            if (c->flags[0] == 0) {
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
            self->slot.alpha -= 0.02f;
            for (i = 0; i < 5; i++) {
                if (CHILD(c, i) != 0) {
                    CHILD(c, i)->slot.alpha = self->slot.alpha;
                }
            }
            if (self->slot.alpha < 0.0f) {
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
        self->slot.alpha -= 0.01f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    if (c->flags[2]) {
        if (KART(c)->effectsEnabled == 0) {
            self->slot.visible = 0;
        } else if (FinalLapCoinJump_CheckActiveForObject(KART(c))) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
}

/* children[0] is the effect both flames follow; [1] and [2] are the flames. */
void EffectItem4SpawnSubFlamePair_Tick(DrawEffect *self)
{
    DrawEffectWork *links = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; i++) {
            links->children[i + 1] = DrawEffect_SpawnDirect(EffectVfx29_30_Item4SubFlame_Tick);
            if (links->children[i + 1] != 0) {
                links->children[i + 1]->work.driver = links->driver;
                links->children[i + 1]->work.children[0] = links->children[0];
                links->children[i + 1]->variant = i;
            }
        }
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(links->children[1]);
        DrawEffect_Free(links->children[2]);
        links->children[1] = 0;
        links->children[2] = 0;
        DrawEffect_Free(self);
    }
}

/* EffectVfx29_30_Item4SubFlame_Tick (0x800BF174): flame jet (resource 0x1D
 * or 0x1E) on the kart root while the linked item is in state 4. Its height
 * follows a 5-key piecewise-linear curve over the frame counter.
 * The segment loop is unrolled by the compiler and the curve is passed as an
 * expression (regalloc_patterns 62). */

void EffectVfx29_30_Item4SubFlame_Tick(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];
    DrawEffect *controller;  /* the kart effect controller (KartFx_MasterTick) */
    int active;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->variant == 0) {
            VfxSlot_BindResource(&self->slot, 0x1D);
        } else {
            VfxSlot_BindResource(&self->slot, 0x1E);
        }
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = 1.0f;
        self->scale = 1.0f;
        self->work.flags[0] = 0;
        self->work.flame.frame = 0.0f;
        self->work.flame.height = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    controller = self->work.children[0];
    active = 0;
    if (controller != 0 && KartFx_StateOf(controller)->state[0] == 4 &&
        KartFx_StateOf(controller)->state[1] == 4 && 2.0f <= KartFx_StateOf(controller)->speed) {
        active = 1;
    }
    if (active && !self->work.flags[0]) {
        self->work.flame.frame = 0.0f;
    }
    self->work.flags[0] = active;
    self->work.flame.frame += 1.0f;
    if (60.0f < self->work.flame.frame) {
        self->work.flame.frame = 60.0f;
    }
    if (active) {
        self->work.flame.height = 1.0f;
    }
    self->work.flame.height -= 0.3f;
    if (self->work.flame.height < 0.0f) {
        self->work.flame.height = 0.0f;
    }
    if (self->work.flame.height) {
        self->slot.visible = 1;
        if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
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

        height = FlameCurve_Evaluate(g_subFlameCurves + idx, self->work.flame.frame);

        height /= 100.0f;
        if (!height) {
            self->slot.visible = 0;
            return;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
        Matrix4_Identity(scale);
        Mtx44_Scale_PerAxis(scale, scale, 1.0f, height * self->work.flame.height, 1.0f);
        Matrix4_Multiply(root, scale, root);
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

/* EffectVfx134_KartHitBurst_Tick (0x800BEF18): smoke burst (resource 0x86)
 * thrown backward in kart space; it grows by a random rate while it fades
 * and is drawn through an explicit model matrix offset 5 units up. */

void EffectVfx134_KartHitBurst_Tick(DrawEffect *self)
{
    float m[4][4];
    float t[4][4];
    float kart[4][4];
    Vec origin;
    Vec local;

    Mtx_TransposeToMtx44(kart, KartDriver_GetKartRootMtx(self->work.driver));
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 0x86);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&self->vel, &self->vel, 3.141592f);
        local = self->vel;
        Mtx44_TransformVec3(&self->vel, kart, &local);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->slot.alpha = 1.0f;
        self->work.swell.base = Rand_RangeFloat(1.6f, 1.8f);
        self->work.swell.grow = 1.0f;
        self->scale = self->work.swell.base * self->work.swell.grow;
        self->work.swell.rate = Rand_RangeFloat(0.1f, 0.12f);
        Vec3_Set(&self->work.offset, 0.0f, 0.0f, 0.0f);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        self->slot.alpha -= 0.1f;
        if (self->slot.alpha < 0.0f) {
            DrawEffect_HideAndFree(self);
            return;
        }
        self->work.swell.grow += self->work.swell.rate;
        self->scale = self->work.swell.base * self->work.swell.grow;
        Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 5.0f, m, m);
        Matrix4_Multiply(m, m, kart);
        Matrix4_Identity(t);
        Mtx44_Translate(t, t, self->work.offset);
        Matrix4_Multiply(m, m, t);
        Mtx_TransposeFromMtx44(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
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
    int i;
    float root[4][4];
    Vec joint;
    Vec trans;
    Vec dir;
    Vec local;
    Vec pos;

    if (!self->work.flags[1]) {
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 6));
        } else {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 7));
        }
    } else {
        if (self->variant == 0) {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 2));
        } else {
            Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 3));
        }
    }

    switch (self->state) {
    case 0: {
        float yaw;

        if ((int)(unsigned char)self->work.flags[0] == 4) {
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
        if ((int)(unsigned char)self->work.flags[0] == 4) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.8f;
        }
        self->work.spark.size = Rand_RangeFloat(0.6f, 1.4f);
        self->work.spark.life = 1.0f;
        switch ((int)(unsigned char)self->slot.resource) {
        case 0x84:
            self->work.spark.size *= 0.4f;
            break;
        case 0x85:
            self->work.spark.size *= 0.4f;
            break;
        case 0x14:
            self->work.spark.size *= 0.4f;
            break;
        case 0x13:
            self->work.spark.size *= 0.1f;
            break;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        yaw = Mtx44_GetYawOfPosZ(root);
        if ((int)(unsigned char)self->work.flags[0] == 4) {
            if (!self->work.flags[1]) {
                Vec3_Set(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
                Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-60.0f, -45.0f));
                Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
            } else {
                Vec3_Set(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 2.0f));
                Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-45.0f, -20.0f));
                Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
            }
        } else {
            float rel = BuildOrientationFromYaw(Vec3_ToYaw(&self->vel) - yaw);
            Vec3_Set(&dir, 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&dir, &dir, 0.017453289f * Rand_RangeFloat(-50.0f, -45.0f));
            Vec2_RotateY(&dir, &dir, rel);
            Vec2_RotateY(&dir, &dir, 0.017453289f * (180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
        }
        local = dir;
        Mtx44_TransformVec3(&dir, root, &local);
        Vec3_Subtract_DestFirst(&self->vel, &dir, &trans);
        self->work.offset.x = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.offset.y = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.offset.z = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.timers[0] = 0;
        Vec3_Scale(0.2f, &self->vel, &self->vel);
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.spark.spin = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->state++;
    }
    case 1:
        if (self->work.timers[0] == 0) {
            Vec3_Scale(5.0f, &self->vel, &self->vel);
            self->work.timers[0] = 5;
            self->state++;
        }
        break;
    case 2:
        if ((int)(unsigned char)self->work.flags[0] == 4) {
            self->vel.y -= 0.07f;
        } else {
            self->vel.y -= 0.11f;
        }
        if (self->work.timers[0] == 0) {
            self->work.spark.life -= 0.34f;
            if (self->work.spark.life < 0.0f) {
                DrawEffect_Free(self);
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &joint, &self->work.offset);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.spark.spin);
    self->scale = self->work.spark.size * self->work.spark.life;
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    for (i = 0; i < 4; i++) {
        DrawEffect_TickTimer(&self->work.timers[i]);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx13or14_MushroomDust_Tick (0x800BE5A0): mushroom boost dust puff
 * (resource 0x13 or 0x14) spinning around one of the kart's rear joints. */

void EffectVfx13or14_MushroomDust_Tick(DrawEffect *self)
{
    Vec trans;
    Vec joint;
    Vec local;
    Vec pos;
    float root[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (Rand_RangeIntMax(0x10) % 16 != 0) {
            VfxSlot_BindResourceEx(&self->slot, 0x14, 0);
        } else {
            VfxSlot_BindResourceEx(&self->slot, 0x13, 0);
        }
        self->slot.alpha = 0.0f;
        self->work.orbit.size = Rand_RangeFloat(0.8f, 1.2f);
        self->work.orbit.angle = 0.0f;
        self->work.offset.x = Rand_RangeFloat(-1.0f, 1.0f);
        self->work.offset.y = 0.0f;
        self->work.offset.z = 0.0f;
        self->work.timers[0] = 5;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.orbit.spin = 0.017453289f * Rand_RangeFloat(-10.0f, 10.0f);
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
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

    self->work.orbit.angle = BuildOrientationFromYaw(0.13962631f + self->work.orbit.angle);
    Vec3_Set(&self->pos, 0.0f, -2.5f, 0.0f);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->work.offset);
    Vec3_Scale(KartCharacterParam_GetBoostFxSizeFactor(self->work.driver), &self->pos, &self->pos);
    Vec2_RotateX(&self->pos, &self->pos, self->work.orbit.angle);
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
    local = self->pos;
    Mtx44_TransformVec3(&self->pos, root, &local);
    Mtx44_GetTranslation_ColMajor(&trans, root);
    Vec3_Subtract_DestFirst(&self->pos, &self->pos, &trans);
    {
        int joints[2] = { 2, 3 };
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, joints[self->variant]));
    }
    Vec3_Add_DestFirst(&self->pos, &joint, &self->pos);
    self->pos.y += 0.5f;
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.orbit.spin);
    self->scale = 0.4f * self->work.orbit.size;
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx15_StarItemAura_Tick (0x800BE3A0): star-item aura (resource 0xF)
 * on the kart root, turned 180 degrees about Y. It fades in while the
 * linked item is in state 6 and plays faster with the item's speed. */

void EffectVfx15_StarItemAura_Tick(DrawEffect *self)
{
    float root[4][4];
    float rot[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 0xF);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }

    if (self->work.child != 0) {
        float speed;
        if (KartFx_StateOf(self->work.children[0])->state[0] == 6 ||
            KartFx_StateOf(self->work.children[0])->state[1] == 6) {
            self->slot.alpha += 0.1f;
            if (1.0f < self->slot.alpha) {
                self->slot.alpha = 1.0f;
            }
            self->slot.visible = 1;
        } else {
            self->slot.alpha -= 0.1f;
            if (self->slot.alpha < 0.0f) {
                self->slot.alpha = 0.0f;
                self->slot.visible = 0;
            }
        }
        speed = Vec3_Magnitude_Wrapper(&KartFx_StateOf(self->work.children[0])->travel) / 3.0f;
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
    } else if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    if (self->slot.visible && self->work.driver != 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
        Matrix4_Identity(rot);
        Matrix4_PreMultiplyRotY(3.141592f, rot, rot);
        Matrix4_Multiply(root, rot, root);
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

void EffectVfx16_StarItemBurst_Tick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 0x10);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->scale = 1.0f;
        self->work.offset.x = Rand_RangeFloat(-1.0f, 1.0f);
        self->work.offset.y = 0.0f;
        self->work.offset.z = 0.0f;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (VfxSlot_GetDoneFlag(self) == 1) {
        DrawEffect_Free(self);
        return;
    }
    if (self->work.driver != 0) {
        float x;
        float y;
        float z;

        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
        x = 5.0f * self->work.offset.x;
        y = self->work.offset.y;
        z = self->work.offset.z - 12.0f;
        Matrix4_Identity(local);
        Matrix4_PreMultiplyTranslation(x, y, z, local, local);
        Matrix4_Multiply(root, local, root);
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* EffectVfx9_DriftSpark_Tick (0x800BDD74): drift spark flare (resource 9)
 * at a rear wheel joint on the outer side of the slide. It pulses with a
 * sine over its short life and is aimed outward from the kart. */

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

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 9);
        Vec2_RotateY(&slide, &self->vel, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            self->work.flags[0] = 1;
        } else {
            self->work.flags[0] = 0;
        }
        if (KartFx_GetCharacter(self->work.driver) >= 0) {
            self->slot.color.x = g_driftSparkColor.x;
            self->slot.color.y = g_driftSparkColor.y;
            self->slot.color.z = g_driftSparkColor.z;
        }
        self->work.streak.t = 0.0f;
        self->work.streak.height = 0.5f * self->scale + 0.5f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->work.streak.t += 0.1f;
    if (1.0f < self->work.streak.t) {
        DrawEffect_Free(self);
        return;
    }

    self->scale = 0.4f * KartCharacterParam_GetBoostFxSizeFactor(self->work.driver);
    sx = self->scale;
    {
        float s = sin(3.141592f * self->work.streak.t);
        float sy = self->work.streak.height * (4.0f * (self->scale * ((1.0f + s) / 2.0f)));
        if (self->variant != 0) {
            sy *= 0.5f;
        }
        VfxSlot_SetScaleVec3(&self->slot, sx, sy, self->scale);
    }
    yaw = 0.017453289f * (45.0f * self->work.streak.t + 135.0f);
    if (self->work.flags[0]) {
        yaw *= -1.0f;
    }
    size = 2.2f * KartCharacterParam_GetBoostFxSizeFactor(self->work.driver);
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (!self->work.flags[0]) {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 6));
    } else {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 7));
    }
    Vec3_Set(&pos, 0.0f, 0.0f, 1.5f * size);
    Vec2_RotateY(&pos, &pos, yaw);
    c1 = pos;
    Mtx44_TransformVec3(&pos, root, &c1);
    Vec3_Subtract_DestFirst(&pos, &pos, &trans);
    Vec3_Add_DestFirst(&pos, &pos, &joint);
    Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
    Vec2_RotateX(&dir, &dir, 0.5235987f);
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
    DrawEffect_TickTimers(self->work.timers);
}

/* KartFxExhaustRay + EffectVfx10_KartTrail_Tick (0x800BD1BC..0x800BDD74).
 * One TU: both functions address the shared parameter pool (.rodata
 * 0x80329E20..) through one section anchor (regalloc_patterns 13). */


void EffectVfx10_KartTrail_Tick(DrawEffect *self)
{
    float root[4][4];
    float m[4][4];
    float t[4][4];
    Vec slide;
    KartFxState *payload;

    payload = KartFx_StateOf(self->work.children[0]);

    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        int character;

        VfxSlot_BindResource(&self->slot, 0xA);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->work.trail.alpha = 0.0f;
        self->work.trail.scroll = 0.0f;
        if (KartFx_GetCharacter(self->work.driver) >= 0) {
            const Vec *color = &g_driftSparkColor;
            self->slot.color.x = color->x;
            self->slot.color.y = color->y;
            self->slot.color.z = color->z;
        }
        self->state++;
        self->work.flags[0] = 0;
        character = KartFx_GetCharacter(self->work.driver);
        self->work.trail.charScale = character < 0 ? 1.0f : g_kartTrailCharScales[character];
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (0.1f <= payload->charge) {
        self->work.trail.alpha += 0.1f;
        if (1.0f < self->work.trail.alpha) {
            self->work.trail.alpha = 1.0f;
        }
        self->work.flags[0] = 1;
    } else {
        self->work.trail.alpha -= 0.05f;
        if (self->work.trail.alpha < 0.0f) {
            self->work.trail.alpha = 0.0f;
            self->work.flags[0] = 0;
        }
    }
    self->slot.alpha = self->work.trail.alpha;
    if (self->work.flags[0]) {
        if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    } else {
        self->slot.visible = 0;
    }

    if (self->slot.visible) {
        Vec2_RotateY(&slide, &payload->travel, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            self->work.trail.scroll += 0.05f;
            if (1.0f < self->work.trail.scroll) {
                self->work.trail.scroll = 1.0f;
            }
        } else {
            self->work.trail.scroll -= 0.05f;
            if (self->work.trail.scroll < -1.0f) {
                self->work.trail.scroll = -1.0f;
            }
        }
        VfxSlot_SetUVScroll(&self->slot, 0.05f * self->work.trail.scroll, 0.0f);
    }

    self->scale = 1.5f * self->work.trail.charScale;
    if (self->slot.visible) {
        Vec off = { 0.0f, 0.0f, 0.0f };
        off.z = -8.0f * self->work.trail.charScale;
        Matrix4_Copy(m, root);
        Matrix4_Identity(t);
        Matrix4_PreMultiplyRotY(3.141592f, t, t);
        Mtx44_Translate(t, t, off);
        Matrix4_Multiply(m, t, m);
        Matrix4_Identity(t);
        Mtx44_Scale_PerAxis(t, t, self->scale * g_kartTrailScale.x, self->scale * g_kartTrailScale.y, self->scale * g_kartTrailScale.z);
        Matrix4_Multiply(m, t, m);
        Mtx_TransposeFromMtx44(self->slot.mtx, m);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

const Vec g_boostRayOffset = { 0.0f, 0.0f, -7.0f };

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
        Mtx44_GetTranslation_RowMajor(&first, KartDriver_GetJointByIdx(effect->work.driver, 0));
        Mtx44_GetTranslation_RowMajor(&second, KartDriver_GetJointByIdx(effect->work.driver, 1));
    } else {
        Mtx44_GetTranslation_RowMajor(&first, KartDriver_GetJointByIdx(effect->work.driver, 2));
        Mtx44_GetTranslation_RowMajor(&second, KartDriver_GetJointByIdx(effect->work.driver, 3));
    }
    Vec3_Lerp(&center, first, second, 0.5f);
    center.y -= 2.0f;
    if (effect->variant != 0) {
        Mtx_TransposeToMtx44(offsetMatrix, KartDriver_GetKartRootMtx(effect->work.driver));
        Mtx44_GetTranslation_ColMajor(&translation, offsetMatrix);
        offset = g_boostRayOffset;
        Mtx44_TransformVec3_ByValue(&offset, offsetMatrix, offset);
        Vec3_Subtract_DestFirst(&offset, &offset, &translation);
        Vec3_Add_DestFirst(&center, &center, &offset);
    }
    if (effect->state == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(effect->work.driver));
        effect->rot.x = Mtx44_GetPitchOfPosZ(root);
        effect->rot.y = Mtx44_GetYawOfPosZ(root);
        effect->rot.z = Mtx44_GetPitchOfNegX_Lean(root);
    }
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        int character;
        VfxSlot_BindResource(&effect->slot, 11);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        Vec3_Copy(&effect->pos, &center);
        effect->work.ray.t = 0.0f;
        character = CharacterIndex((KartDriver *)effect->work.driver);
        effect->work.ray.charScale = character < 0 ? 1.0f : g_boostRayCharScales[character];
        Vec3_Copy(&effect->work.offset, &center);
        if (CharacterIndex((KartDriver *)effect->work.driver) >= 0) effect->work.flags[0] = 1;
        else effect->work.flags[0] = 0;
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->variant != 0) speed = 5.0f * (4.0f * effect->work.ray.t);
    else speed = 5.0f * (4.0f * effect->work.ray.t);
    Vec3_Subtract_DestFirst(&delta, &effect->work.offset, &center);
    distance = Vec3_Magnitude_Wrapper(&delta);
    if (speed < distance) {
        Vec3_Scale((1.0f / distance) * speed, &delta, &delta);
        Vec3_Add_DestFirst(&effect->work.offset, &center, &delta);
    }
    if (ItemObject_GetGroundTypeAt(effect->work.offset, &ground, 0) != 0) {
        ground += 1.0f;
        if (effect->work.offset.y < ground) {
            effect->work.offset.y = ground;
            effect->rot.x = Item_ProbeForwardGroundPitch(effect->work.offset, effect->rot.y, 5.0f, 1.0f);
            effect->rot.z = Item_ProbeLateralGroundPitch(effect->work.offset, effect->rot.y, 5.0f, 1.0f);
        }
    }
    Vec3_Copy(&effect->pos, &effect->work.offset);
    effect->scale = effect->work.ray.charScale;
    opacity = 2.0f * (1.0f - effect->work.ray.t);
    if (1.0f < opacity) opacity = 1.0f;
    if (effect->variant == 0) effect->slot.alpha = opacity;
    else effect->slot.alpha = opacity;
    effect->slot.alpha *= effect->work.ray.strength;
    if (!g_boostRayColorsInit) {
        g_boostRayColors[1].entries[0] = g_boostRayBaseColors.entries[0];
        g_boostRayColors[1].entries[1] = g_boostRayBaseColors.entries[1];
        g_boostRayColorsInit = 1;
    }
    colors = &g_boostRayColors[effect->work.flags[0]];
    Vec3_Lerp(&effect->slot.color, colors->entries[1], colors->entries[0], effect->work.ray.t);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    if (effect->variant == 0) effect->work.ray.t += 0.2f;
    else effect->work.ray.t += 0.2f;
    if (1.0f < effect->work.ray.t) { DrawEffect_Free(effect); return; }
    Matrix4_Identity(matrix);
    Mtx44_Scale_PerAxis(matrix, matrix, 2.0f * effect->scale, 2.0f * effect->scale, effect->scale);
    Matrix4_PreMultiplyRotY(3.141592f, matrix, matrix);
    Matrix4_PreMultiplyRotX(1.570796f, matrix, matrix);
    Matrix4_PreMultiplyRotX(effect->rot.x, matrix, matrix);
    Matrix4_PreMultiplyRotZ(effect->rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotY(effect->rot.y, matrix, matrix);
    Mtx44_Translate(matrix, matrix, effect->pos);
    Mtx_TransposeFromMtx44(effect->slot.mtx, matrix);
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_BurnoutChargeTick(DrawEffect *e) {
    float root[4][4], matrix[4][4];
    Vec rotated, offset, world;
    KartFxState *owner=KartFx_StateOf(e->work.children[0]);  /* the kart effect controller */
    int charging=0;
    Vec *camera;
    BurnChildCursor *cursor;
    int i;
    int released;
    float distance;
    int character;
    float factor;
    float scale;
    ItemEffectBus *motion=e->work.driver->itemBus;
    if (e->variant==0 && (motion->mask & 0x40ULL)!=0) charging=1;
    if (e->variant==0 && (motion->mask & 0x400ULL)!=0) charging=0;
    if (e->variant!=0 && (motion->mask & 0x400ULL)!=0) charging=1;
    released=0;
    if ((motion->mask & 0x8000000000000000ULL)!=0) released=1;
    switch(e->state) {
    case 0:
        if (e->variant==0) VfxSlot_BindResourceEx(&e->slot,0x2F,0);
        else VfxSlot_BindResourceEx(&e->slot,0x32,0);
        e->slot.visible=0;
        if (e->variant==0) {
            e->work.children[1]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[1]) { VfxSlot_BindResourceEx(&e->work.children[1]->slot,0x2D,0); e->work.children[1]->slot.visible=0; }
        }
        if (e->variant==0) {
            e->work.children[2]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[2]) { VfxSlot_BindResourceEx(&e->work.children[2]->slot,0x2E,0); e->work.children[2]->slot.visible=0; }
        }
        if (e->variant!=0) {
            e->work.children[3]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[3]) { VfxSlot_BindResourceEx(&e->work.children[3]->slot,0x33,0); e->work.children[3]->slot.visible=0; }
        }
        if (e->variant==0) {
            e->work.children[4]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[4]) { VfxSlot_BindResource(&e->work.children[4]->slot,0x30); e->work.children[4]->slot.visible=0; VfxSlot_SetMatrixSourceEnabled(&e->work.children[4]->slot,1); }
        }
        e->work.charge.scale=1.0f; e->work.flags[0]=0; e->work.flags[1]=-1; e->state=2; e->step=0;
        break;
    case 1:
        switch(e->step) {
        case DRAWEFFECT_STATE_SETUP:
            e->slot.visible=1; e->slot.alpha=1.0f; e->rot.z=0.0f;
            if(e->work.children[1]) { e->work.children[1]->slot.visible=1; e->work.children[1]->slot.alpha=1.0f; }
            if(e->work.children[2]) e->work.children[2]->slot.visible=0;
            if(e->work.children[3]) { e->work.children[3]->slot.visible=1; e->work.children[3]->slot.alpha=1.0f; }
            if(e->work.children[4]) e->work.children[4]->slot.visible=0;
            e->work.charge.scale=1.0f; e->work.charge.t=0.0f; ++e->step;
            break;
        case DRAWEFFECT_STATE_RUN: break;
        }
        if(e->variant==0) {
            float f=3.0f*e->work.charge.t-1.0f;
            if(f<0.0f) f=0.0f;
            if(1.0f<f) f=1.0f;
            e->rot.z=BuildOrientationFromYaw(6.283184f * -f);
        }
        if(e->work.children[1]) e->work.children[1]->rot.z=BuildOrientationFromYaw(6.283184f*e->work.charge.t+-0.785398f);
        if(e->work.children[3]) e->work.children[3]->rot.z=BuildOrientationFromYaw(6.283184f*e->work.charge.t+-0.785398f);
        e->work.charge.t+=0.033333335f;
        if(1.0f<e->work.charge.t) { e->state=2; e->step=0; }
        else if(e->work.flags[0] && released) { e->state=3; e->step=0; }
        break;
    case 2:
        switch(e->step) {
        case DRAWEFFECT_STATE_SETUP:
            e->slot.visible=1;
            if(charging) e->slot.alpha=1.0f; else e->slot.alpha=0.0f;
            e->rot.z=0.0f;
            if(e->work.children[1]) {
                e->work.children[1]->slot.visible=1;
                if(charging) e->work.children[1]->slot.alpha=1.0f; else e->work.children[1]->slot.alpha=0.0f;
                e->work.children[1]->rot.z=-0.785398f;
            }
            if(e->work.children[2]) e->work.children[2]->slot.visible=0;
            if(e->work.children[3]) {
                e->work.children[3]->slot.visible=1;
                if(charging) e->work.children[3]->slot.alpha=1.0f; else e->work.children[3]->slot.alpha=0.0f;
                e->work.children[3]->rot.z=-0.785398f;
            }
            if(e->work.children[4]) { e->work.children[4]->slot.visible=1; e->work.children[4]->slot.alpha=0.0f; }
            e->work.charge.scale=1.0f; e->work.charge.t=0.0f; ++e->step;
            break;
        case DRAWEFFECT_STATE_RUN: break;
        }
        if(charging) {
            if(!e->work.flags[0]) { e->slot.alpha=1.0f; e->work.flags[0]=1; e->state=1; e->step=0; break; }
        } else {
            if(e->variant==0 && e->work.flags[1]>=0) e->work.flags[1]=-1;
            e->slot.alpha-=0.05f;
            if(e->slot.alpha<0.0f) e->slot.alpha=0.0f;
            e->work.flags[0]=0;
        }
        e->work.charge.t=BuildOrientationFromYaw(0.087266445f+e->work.charge.t);
        if(e->variant==0) e->work.charge.scale=0.02f*(float)sin(e->work.charge.t)+1.0f;
        if(e->variant==0) {
            if(0.5f<=owner->charge) {
                float f;
                Vec2_RotateY(&rotated,&owner->travel,-Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(e->work.driver)));
                f=rotated.x/10.0f;
                if(f<-1.0f) f=-1.0f;
                if(1.0f<f) f=1.0f;
                e->rot.z=1.570796f*f;
                if(e->work.children[4]) {
                    float yaw;
                    if(0.0f<f) yaw=1.570796f; else yaw=-1.570796f;
                    if(yaw!=e->work.children[4]->rot.y) e->work.children[4]->slot.alpha=0.0f;
                    e->work.children[4]->rot.y=yaw;
                }
            } else e->rot.z*=0.95f;
        }
        if(e->work.children[1]) { e->work.children[1]->slot.alpha-=0.1f; if(e->work.children[1]->slot.alpha<0.0f) e->work.children[1]->slot.alpha=0.0f; }
        if(e->work.children[3]) { e->work.children[3]->slot.alpha-=0.1f; if(e->work.children[3]->slot.alpha<0.0f) e->work.children[3]->slot.alpha=0.0f; }
        if(e->work.children[4]) {
            if(charging && 0.5f<=owner->charge) {
                e->work.children[4]->slot.alpha+=0.1f;
                if(1.0f<e->work.children[4]->slot.alpha) e->work.children[4]->slot.alpha=1.0f;
            } else {
                e->work.children[4]->slot.alpha-=0.05f;
                if(e->work.children[4]->slot.alpha<0.0f) e->work.children[4]->slot.alpha=0.0f;
            }
        }
        if(e->work.flags[0] && released) { e->state=3; e->step=0; }
        break;
    case 3:
        switch(e->step) {
        case DRAWEFFECT_STATE_SETUP:
            if(e->variant==0) e->slot.visible=0;
            else { e->slot.visible=1; e->slot.alpha=1.0f; e->rot.z=0.0f; }
            if(e->work.children[1]) e->work.children[1]->slot.visible=0;
            if(e->work.children[2]) { e->work.children[2]->slot.visible=1; e->work.children[2]->slot.alpha=1.0f; }
            if(e->work.children[3]) { e->work.children[3]->slot.visible=1; e->work.children[3]->slot.alpha=1.0f; e->work.children[3]->rot.z=0.0f; }
            if(e->work.children[4]) e->work.children[4]->slot.visible=0;
            e->work.charge.scale=1.0f; e->work.charge.t=0.0f;
            if(e->variant!=0) SoundMgr_PlaySE_Positional(0xA4,e->pos,0);
            ++e->step;
            break;
        case DRAWEFFECT_STATE_RUN: break;
        }
        if(e->variant==0) e->work.charge.scale=0.2f*FAbs_FloatAsDouble((float)sin(4.712388f*e->work.charge.t))+1.0f;
        if(e->work.children[3]) e->work.children[3]->rot.z=BuildOrientationFromYaw(6.283184f*e->work.charge.t+-0.785398f);
        e->work.charge.t+=0.125f;
        if(1.0f<e->work.charge.t) { e->state=1; e->step=0; }
        else if(e->work.flags[0] && released) { e->state=3; e->step=0; }
        break;
    }
    if(e->finished) {
        DrawEffect_Free(e->work.children[1]); DrawEffect_Free(e->work.children[2]); DrawEffect_Free(e->work.children[3]); DrawEffect_Free(e->work.children[4]);
        e->work.children[1]=0; e->work.children[2]=0; e->work.children[3]=0; e->work.children[4]=0;
        if(e->work.flags[1]>=0) e->work.flags[1]=-1;
        DrawEffect_Free(e); return;
    }
    Mtx_TransposeToMtx44(root,KartDriver_GetKartRootMtx(e->work.driver));
    Vec3_Set(&offset,0.0f,7.0f,0.0f);
    Vec3_Scale(KartCharacterParam_GetFxSizeFactor(e->work.driver), &offset, &offset);
    Mtx44_TransformVec3_ByValue(&world,root,offset);
    camera=&g_drawEffectCamera.eye;
    Vec3_Subtract_DestFirst(&offset,&world,camera);
    distance=Vec3_Magnitude_Wrapper(&offset);
    distance=1.0f/distance;
    distance=-8.0f*distance;
    distance=e->scale*distance;
    Vec3_Scale(distance, &offset, &offset);
    Vec3_Add_DestFirst(&e->pos,&world,&offset);
    character=BurnCharacter(e->work.driver);
    factor=character<0 ? 1.0f : g_burnoutChargeFactors[character];
    scale=1.3f*KartCharacterParam_GetFxSizeFactor(e->work.driver);
    scale=e->work.charge.scale*scale;
    scale=scale*factor;
    e->scale=scale;
    if(e->variant!=0) {
        float f=Vec3_Magnitude_Wrapper(&owner->travel)/100.0f;
        if(0.033333335f<f) f=0.033333335f;
        if(f<0.001f) f=0.001f;
        VfxSlot_SetUVScroll(&e->slot,f,0.0f);
    }
    VfxSlot_SetPositionFromVec_ByValue(&e->slot,e->pos);
    DrawEffect_UpdateSlotRotScale(e);
    if(FinalLapCoinJump_CheckActiveForObject(e->work.driver)) e->slot.active|=2;
    else e->slot.active&=~2;
    /* fakematch (cast): a byte cursor walks the effect's children[1..4].
     * natural: `work->children[i]` with `work = &e->work`, which only puts
     * the `i = 1` one instruction too early (12-27; the same with do / while
     * loops, an inline accessor or `work` used in the whole function).
     * Lane 1, 12-27: e->work.children[i] at every use, no `work`, is 30
     * lines off (the walker is based at e, not at e->work); `work` in a block
     * of its own, with or without `i` declared there, gives the early `i = 1`
     * again; i from 0 with children[i + 1] is 40 lines off. */
    cursor=(BurnChildCursor *)((unsigned char *)e+0xD0);
    for(i=1;i<5;++i,cursor=(BurnChildCursor *)((unsigned char *)cursor+4)) {
        if(cursor->child) {
            if(FinalLapCoinJump_CheckActiveForObject(e->work.driver)) cursor->child->slot.active|=2;
            else cursor->child->slot.active&=~2;
            Vec3_Copy(&cursor->child->pos,&e->pos);
            cursor->child->scale=e->scale;
            if(i==4) cursor->child->scale*=0.9f;
            if(i!=4) {
                VfxSlot_SetPositionFromVec_ByValue(&cursor->child->slot,cursor->child->pos);
                VfxSlot_SetRotationZ(cursor->child->rot.z, &cursor->child->slot);
                VfxSlot_SetScaleUniform(cursor->child->scale, &cursor->child->slot);
            } else {
                float pitch=Mtx44_GetPitchOfPosZ_Padded(KartDriver_GetKartRootMtx(e->work.driver));
                float yaw=Vec3_HorizontalYawTo(camera,&cursor->child->pos);
                float roll=Mtx44_GetPitchOfNegX(KartDriver_GetKartRootMtx(e->work.driver));
                Matrix4_Identity(matrix);
                Mtx44_Scale_Uniform(e->work.children[4]->scale, matrix, matrix);
                Matrix4_PreMultiplyRotY(cursor->child->rot.y, matrix, matrix);
                Matrix4_PreMultiplyRotX(pitch, matrix, matrix);
                Matrix4_PreMultiplyRotZ(roll, matrix, matrix);
                Matrix4_PreMultiplyRotY(yaw, matrix, matrix);
                Mtx44_Translate(matrix,matrix,e->work.children[4]->pos);
                Mtx_TransposeFromMtx44(e->work.children[4]->slot.mtx,matrix);
            }
        }
    }
    if(e->variant==0) {
        if(e->work.flags[1]<0) {
            if(e->work.flags[0]) {
                e->work.flags[1]=SoundMgr_CountActiveSEInstances(0xA3);
                if(e->work.flags[1]>=0) SoundMgr_PlaySE_Positional(0xA3,e->pos,e->work.flags[1]);
            }
        } else SoundMgr_PlaySE_WithChannel(0xA3,e->pos,e->work.flags[1]);
    }
    DrawEffect_TickTimers(e->work.timers);
}

const Vec g_driftSparkColors[7] = {
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.8f, 0.8f },
    { 0.8f, 1.0f, 0.8f },
    { 0.8f, 0.8f, 1.0f },
    { 0.8f, 1.0f, 1.0f },
    { 1.0f, 0.8f, 1.0f },
    { 1.0f, 1.0f, 0.8f }
};

/* the burst spawner's piece colours, by variant */
static const Vec s_burstPink = { 1.0f, 0.3f, 0.5f };
static const Vec s_burstYellow = { 1.0f, 0.8f, 0.0f };
static const Vec s_burstPurple = { 0.7f, 0.3f, 1.0f };

const ChargePlacement g_boostChargePlacements[11] = {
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

void KartFx_BoostChargeIconTick(DrawEffect *effect) {
    float base[4][4], local[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 0x0E, 0);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        VfxSlot_SetAnimFrame(&effect->slot, 0.0f);
        VfxSlot_SetAnimSpeed(&effect->slot, 1.0f);
        effect->scale = 1.0f;
        switch ((unsigned int)effect->work.driver->chara) {
        case CHARA_MARIO: effect->work.flags[0] = 0; break;
        case CHARA_LUIGI: effect->work.flags[0] = 1; break;
        case CHARA_WARIO: effect->work.flags[0] = 2; break;
        case CHARA_PEACH: effect->work.flags[0] = 3; break;
        case CHARA_BOWSER: effect->work.flags[0] = 4; break;
        case CHARA_TOAD: effect->work.flags[0] = 5; break;
        case CHARA_DK: effect->work.flags[0] = 6; break;
        case CHARA_YOSHI: effect->work.flags[0] = 7; break;
        case CHARA_PACMAN: effect->work.flags[0] = 8; break;
        case CHARA_MSPACMAN: effect->work.flags[0] = 9; break;
        case CHARA_BLINKY: effect->work.flags[0] = 10; break;
        }
        Vec3_Copy(&effect->work.offset, &g_boostChargePlacements[effect->work.flags[0]].offset);
        Vec3_Copy(&effect->work.origin, &g_boostChargePlacements[effect->work.flags[0]].scale);
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    if ((int)effect->slot.animDone == 1) {
        DrawEffect_Free(effect);
        return;
    }
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(effect->work.driver));
    Matrix4_Identity(local);
    Matrix4_PreMultiplyTranslation(effect->work.offset.x, effect->work.offset.y, effect->work.offset.z, local, local);
    Matrix4_Multiply(base, local, base);
    Matrix4_Identity(local);
    Mtx44_Scale_PerAxis(local, local, effect->work.origin.x, effect->work.origin.y, effect->work.origin.z);
    Matrix4_Multiply(base, local, base);
    Mtx_TransposeFromMtx44(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
}

void KartFx_DriftSparkParticleTick(DrawEffect *effect) {
    float matrix[4][4];
    Vec screen, cameraOffset, kartOffset;
    switch (effect->state) {
    case 0:
        VfxSlot_BindResourceEx(&effect->slot, 0x8c, 0);
        effect->slot.active = 1;
        Vec3_Set(&cameraOffset, 0.0f, 0.0f, 50.0f);
        Mtx44_TransformVec3_ByValue(&cameraOffset, g_drawEffectCamera.world, cameraOffset);
        Vec3_Subtract_DestFirst(&cameraOffset, &cameraOffset, &g_drawEffectCamera.eye);
        Vec3_Set(&kartOffset, 0.0f, 20.0f, 0.0f);
        Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(effect->work.driver));
        Mtx44_TransformVec3_ByValue(&kartOffset, matrix, kartOffset);
        Vec3_Add_DestFirst(&effect->pos, &kartOffset, &cameraOffset);
        Mtx44_TransformVec3_ByValue(&screen, g_drawEffectCamera.view, effect->pos);
        Vec3_Scale(1.0f / screen.z, &screen, &screen);
        effect->pos.x = 1.7f * screen.x;
        effect->pos.y = 1.7f * screen.y;
        effect->pos.z = 0.0f;
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        Vec3_Set(&effect->vel, 0.0f, -0.1f, 0.0f);
        Vec2_RotateZ(&effect->vel, &effect->vel, effect->rot.z);
        effect->vel.y *= -1.0f;
        effect->slot.alpha = 0.0f;
        effect->work.glow.peak = Rand_RangeFloat(0.4f, 0.8f);
        VfxSlot_SetRotationZ(effect->rot.z, &effect->slot);
        effect->scale = 1.0f;
        if (Rand_RangeIntMax(15) < 12) {
            VfxSlot_SetScaleVec3(&effect->slot,
                (0.25f * effect->scale) * Rand_RangeFloat(0.8f, 1.2f),
                effect->scale, effect->scale);
        } else {
            VfxSlot_SetScaleVec3(&effect->slot,
                effect->scale * Rand_RangeFloat(0.8f, 1.2f),
                effect->scale, effect->scale);
        }
        Vec3_Copy(&effect->slot.color, &g_driftSparkColors[Rand_RangeIntMax(31) % 7]);
        ++effect->state;
    case 1:
        effect->slot.alpha += 0.2f * effect->work.glow.peak;
        if (effect->work.glow.peak < effect->slot.alpha) {
            effect->slot.alpha = effect->work.glow.peak;
            ++effect->state;
        }
        break;
    case 2:
        effect->slot.alpha -= 0.2f * effect->work.glow.peak;
        if (effect->slot.alpha < 0.0f) {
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
    screen.x = 13.58f * effect->pos.x;
    screen.y = 10.955f * effect->pos.y;
    screen.z = 20.0f;
    Mtx44_TransformVec3_ByValue(&screen, g_drawEffectCamera.world, screen);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, screen);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    DrawEffect_TickTimers(effect->work.timers);
}

/* KartFx_DispatchGroupA: the kart effect controller (KartFxState) spawns
 * the effects for the kart's item effect bus flags. The flags and latches are independent: callbacks
 * can mutate kart state, so later dispatches deliberately reload their flags.
 */

void KartFx_DispatchGroupA(void *owner, KartFxState *payload, ItemEffectBus *motion, int enabled) {
    if (enabled) {
        /* Keep the double result named: this also preserves compare direction. */
        float magnitude = FAbs_FloatAsDouble(motion->slipYawRate);
        if (magnitude && !payload->horn) {
            payload->horn = DrawEffect_SpawnDirect(KartFx_HornBlastTick);
            if (payload->horn) payload->horn->work.driver = payload->kart;
        }
    }
    if (enabled && (Flag(motion, 0x20000ULL) ||
                    (motion->mask & 0x4000000000000000ULL) != 0) && !payload->drift) {
        payload->drift = DrawEffect_SpawnDirect(KartFx_DriftPuffTick);
        if (payload->drift) payload->drift->work.driver = payload->kart;
    }
    if (enabled && (motion->mask & 0x80000ULL) != 0 && payload->flashDelay == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_FlashOrbitTick);
        if (effect) {
            effect->work.driver = payload->kart;
            effect->variant = payload->flashIndex;
            payload->flashIndex = (payload->flashIndex + 1) % 4;
        }
        payload->flashDelay = 10;
    }
    if (payload->flashDelay) --payload->flashDelay;
    if ((motion->mask & 0x80000ULL) != 0) payload->landDelay = 30;
    else if (payload->landDelay && enabled && payload->kart->effectsEnabled) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_JumpLandPuffTick);
        if (effect) effect->work.driver = payload->kart;
    }
    if (payload->landDelay) --payload->landDelay;
    if (enabled) {
        DispatchFlames flames = {0, 0};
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
                    effect->work.driver = payload->kart;
                    effect->variant = i;
                }
            }
        } }
        payload->boostPrevious[0] = flames.side[0];
        payload->boostPrevious[1] = flames.side[1];
    }
    if (enabled && (motion->mask & 0x0200000000000000ULL) != 0 && !payload->streak) {
        payload->streak = DrawEffect_SpawnDirect(KartFx_Slot5C_TripleStreakTick);
        if (payload->streak) payload->streak->work.driver = payload->kart;
    }
    if (enabled && (motion->mask & 0x2000ULL) != 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot50_RingExplodeTick);
        if (effect) effect->work.driver = payload->kart;
    }
    if ((motion->mask & 0x2000ULL) != 0 && payload->kart->effectsEnabled) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot68_JumpDustSpawner);
        if (effect) effect->work.driver = payload->kart;
    }
    if ((motion->mask & 0x200ULL) != 0 && payload->kart->effectsEnabled) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_DustStreamerSpawnerTick);
        if (effect) effect->work.driver = payload->kart;
    }
    if ((Flag(motion, 0x800ULL) || (motion->mask & 0x200000000ULL) != 0 ||
         (motion->mask & 0x4000000000ULL) != 0) && payload->kart->effectsEnabled && !payload->spark) {
        payload->spark = DrawEffect_SpawnDirect(KartFx_Slot60_DriftSparkTick);
        if (payload->spark) {
            payload->spark->work.driver = payload->kart;
            KartFx_Slot60_DriftSparkTick(payload->spark);
        }
    }
    if (enabled && payload->auxAccel && payload->auxDelay == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot4C_AuxAccelBurstTick);
        if (effect) effect->work.driver = payload->kart;
        payload->auxDelay = 15;
    }
    if (payload->auxDelay) --payload->auxDelay;
    if (enabled && (Flag(motion, 8ULL) || (motion->mask & 0x10ULL) != 0) && !payload->wheel) {
        payload->wheel = DrawEffect_SpawnDirect(DrawEffect_Cb_KartWheel_DualSpawn);
        if (payload->wheel) payload->wheel->work.driver = payload->kart;
    }
    if (enabled) {
        signed char edge = 0;
        if (Flag(motion, 8ULL) || (motion->mask & 0x10ULL) != 0) edge = 1;
        if (payload->wheelPrevious == 0 && edge) {
            DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_DualBurstSpawner_2x4);
            if (effect) effect->work.driver = payload->kart;
        }
        payload->wheelPrevious = edge;
    }
    if (enabled && (motion->mask & 0x40000ULL) != 0 &&
        2.0f <= payload->speed && payload->wheelDelay == 0) {
        { int i; for (i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_WheelSpark_Bind4D);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->work.driver = payload->kart;
            }
            payload->wheelDelay = 3;
        } }
    }
    if (payload->wheelDelay) --payload->wheelDelay;
    if ((motion->mask & 0x1000000000000000ULL) != 0 && !payload->fire) {
        payload->fire = DrawEffect_SpawnDirect(DrawEffect_Cb_KartFire_WithSE99);
        if (payload->fire) payload->fire->work.driver = payload->kart;
    }
    if ((motion->mask & 0x400000ULL) != 0 && !payload->status) {
        payload->status = DrawEffect_SpawnDirect(DrawEffect_Cb_KartItemStatus_Bind0C);
        if (payload->status) payload->status->work.driver = payload->kart;
    }
    if (enabled && (motion->mask & 0x40000000ULL) != 0 && !payload->matrix) {
        payload->matrix = DrawEffect_SpawnDirect(DrawEffect_Cb_MatrixSourced_Bind63);
        if (payload->matrix) payload->matrix->work.driver = payload->kart;
    }
    if ((motion->mask & 0x2000000ULL) != 0 && !payload->trail) {
        payload->trail = DrawEffect_SpawnDirect(DrawEffect_Cb_KartTrail_Bind3E);
        if (payload->trail) payload->trail->work.driver = payload->kart;
    }
    if ((Flag(motion, 0x800ULL) || (motion->mask & 0x200000000ULL) != 0 ||
         (motion->mask & 0x2000000000ULL) != 0) && payload->kart->effectsEnabled == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_BurstSpawner_30Frame);
        if (effect) {
            effect->work.driver = payload->kart;
            if (Flag(motion, 0x800ULL)) effect->variant = 0;
            else if ((motion->mask & 0x200000000ULL) != 0) effect->variant = 1;
            else effect->variant = 2;
        }
    }
}

void KartFx_HornBlastTick(DrawEffect *effect) {
    float base[4][4], rotation[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&effect->slot, 0x7C);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        effect->slot.visible = 1;
        effect->slot.alpha = 0.0f;
        effect->scale = 1.0f;
        effect->work.steer.spin = 0.0f;
        effect->work.timers[0] = 0;
        effect->work.flags[0] = -1;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->finished) {
        if (effect->work.flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x61, effect->work.flags[0]);
            effect->work.flags[0] = -1;
        }
        DrawEffect_Free(effect);
        return;
    }
    effect->work.steer.yawRate = ((KartDriver *)effect->work.driver)->itemBus->slipYawRate;
    if (0.069813155f < FAbs_FloatAsDouble(effect->work.steer.yawRate)) {
        effect->slot.alpha += 0.2f;
        if (1.0f < effect->slot.alpha) effect->slot.alpha = 1.0f;
        effect->work.steer.spin = effect->work.steer.yawRate;
        if (effect->work.flags[0] < 0) {
            effect->work.flags[0] = SoundMgr_CountActiveSEInstances(0x61);
            if (effect->work.flags[0] >= 0) SoundMgr_PlaySE_Positional(0x61, effect->pos, effect->work.flags[0]);
        }
        effect->work.timers[0] = 10;
    } else {
        if (effect->work.timers[0] == 0) {
            effect->slot.alpha -= 0.1f;
            if (effect->slot.alpha < 0.0f) {
                effect->slot.alpha = 0.0f;
                if (effect->work.flags[0] >= 0) {
                    SoundMgr_StopSE_OrSpecial(0x61, effect->work.flags[0]);
                    effect->work.flags[0] = -1;
                }
            }
        }
        effect->rot.y = BuildOrientationFromYaw(effect->rot.y + effect->work.steer.spin);
    }
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(effect->work.driver));
    Matrix4_Identity(rotation);
    Matrix4_PreMultiplyRotY(effect->rot.y, rotation, rotation);
    Matrix4_Multiply(base, rotation, base);
    Mtx_TransposeFromMtx44(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
    if (effect->work.flags[0] >= 0) SoundMgr_PlaySE_WithChannel(0x61, effect->pos, effect->work.flags[0]);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_DriftPuffTick(DrawEffect *effect) {
    ItemEffectBus *kartState = effect->work.driver->itemBus;
    float transform[4][4], base[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&effect->slot, 0x7D);
        VfxSlot_SetMatrixSourceEnabled(&effect->slot, 1);
        VfxSlot_SetAnimSpeed(&effect->slot, 0.5f);
        effect->slot.visible = 0;
        effect->work.flags[0] = 0;
        effect->scale = 1.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->finished) { DrawEffect_Free(effect); return; }
    if (effect->work.flags[0]) {
        if (effect->work.timers[0] == 0) {
            DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_DriftPuffParticleTick);
            if (piece) piece->work.driver = effect->work.driver;
            effect->work.timers[0] = Rand_RangeInt(10, 30);
        }
        if ((int)effect->slot.animDone == 2) {
            if (DriftFlag(kartState) == 0 && (kartState->mask & 0x4000000000000000ULL) == 0) effect->work.flags[0] = 0;
        }
    } else {
        if (DriftFlag(kartState) != 0 || (kartState->mask & 0x4000000000000000ULL) != 0) effect->work.flags[0] = 1;
    }
    if (effect->work.flags[0]) {
        DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    } else effect->slot.visible = 0;
    Mtx_TransposeToMtx44(base, KartDriver_GetKartRootMtx(effect->work.driver));
    Matrix4_Identity(transform);
    Matrix4_PreMultiplyTranslation(0.0f, 8.0f, 0.0f, transform, transform);
    Matrix4_Multiply(base, transform, base);
    Mtx44_Inverse_GaussJordan(transform, base);
    {
        Vec camera;
        Mtx44_TransformVec3_ByValue(&camera, transform, g_drawEffectCamera.eye);
    Matrix4_Identity(transform);
    Mtx44_Scale_Uniform(1.6f, transform, transform);
    Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 12.0f, transform, transform);
    Matrix4_PreMultiplyRotY(BuildOrientationFromYaw((float)atan2(camera.x, camera.z)), transform, transform);
    Matrix4_Multiply(base, transform, base);
    }
    Mtx_TransposeFromMtx44(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_DriftPuffParticleTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0: {
        VfxSlot_BindResourceEx(&effect->slot, 0x71, 0);
        effect->slot.alpha = 1.0f;
        Vec3_Set(&effect->work.offset, 0.0f,
            Rand_RangeFloat(5.0f, 15.0f),
            Rand_RangeFloat(10.0f, 15.0f));
        Vec2_RotateY(&effect->work.offset, &effect->work.offset, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        effect->work.scaled.base = Rand_RangeFloat(0.5f, 1.0f);
        effect->work.scaled.grow = 0.0f;
        ++effect->state;
        break;
    }
    case 1: {
        float maximum, step, current;
        current = effect->work.scaled.grow;
        step = 0.4f;
        maximum = 1.0f;
        effect->work.scaled.grow = current + step;
        if (maximum < effect->work.scaled.grow) { effect->work.scaled.grow = maximum; ++effect->state; }
        break;
    }
    case 2:
        effect->work.scaled.grow -= 0.4f;
        if (effect->work.scaled.grow < 0.0f) {
            effect->slot.visible = 1;
            DrawEffect_Free(effect);
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetKartRootMtx(effect->work.driver));
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->work.offset);
    effect->scale = effect->work.scaled.base * effect->work.scaled.grow;
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_TickTimers(effect->work.timers);
}

const float g_flashOrbitParams[4] = { 0.3f, -0.3f, -1.0f, 1.0f };

void KartFx_FlashOrbitTick(DrawEffect *effect) {
    Vec displacement;
    Vec *camera;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 0x4C, 0);
        effect->work.ramp.t = 0.0f;
        effect->work.offset.x = 2.0f * g_flashOrbitParams[effect->variant]
            + Rand_RangeFloat(-1.0f, 1.0f);
        effect->work.offset.y = Rand_RangeFloat(-1.0f, 1.0f) - 3.0f;
        effect->work.offset.z = 0.1f * Rand_RangeFloat(-1.0f, 1.0f);
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    effect->work.ramp.t += 0.025f;
    if (1.0f < effect->work.ramp.t) {
        DrawEffect_Free(effect);
        return;
    }
    effect->work.offset.y += 0.16666667f;
    if (effect->work.ramp.t < 0.75f)
        effect->slot.alpha = effect->work.ramp.t / 0.75;
    else
        effect->slot.alpha = 1.0 - (effect->work.ramp.t - 0.75) / 0.25;
    effect->slot.alpha *= 0.6f;
    effect->scale = KartCharacterParam_GetFxSizeFactor(effect->work.driver);
    VfxSlot_SetScaleVec3(&effect->slot,
        effect->scale * (2.0f * (0.25f * effect->work.ramp.t + 0.75f)),
        effect->scale * (1.5f * (0.625f * effect->work.ramp.t + 0.375f)),
        effect->scale);
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetKartRootMtx(effect->work.driver));
    camera = &g_drawEffectCamera.eye;
    Vec3_Subtract_DestFirst(&displacement, &effect->pos, camera);
    Vec3_Scale(effect->scale * (-12.0f * (1.0f / Vec3_Magnitude_Wrapper(&displacement))), &displacement, &displacement);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &displacement);
    Vec3_Scale(effect->scale, &displacement, &effect->work.offset);
    Mtx44_TransformVec3_ByValue(&displacement, g_drawEffectCamera.world, displacement);
    Vec3_Subtract_DestFirst(&displacement, &displacement, camera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &displacement);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
}

void KartFx_JumpLandPuffTick(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        Vec3_Set(&effect->work.offset, 0.0f, 5.0f, 6.0f);
        Vec2_RotateX(&effect->work.offset, &effect->work.offset,
            0.017453289f * Rand_RangeFloat(-60.0f, 0.0f));
        if (Rand_RangeIntMax(16) % 2) {
            Vec2_RotateY(&effect->work.offset, &effect->work.offset,
                0.017453289f * (180.0f + Rand_RangeFloat(-90.0f, -15.0f)));
        } else {
            Vec2_RotateY(&effect->work.offset, &effect->work.offset,
                0.017453289f * (180.0f + Rand_RangeFloat(15.0f, 90.0f)));
        }
        effect->work.timers[0] = 0;
        effect->work.flags[0] = 0;
        ++effect->state;
    case DRAWEFFECT_STATE_RUN:
        if (effect->work.timers[0] == 0) {
            DrawEffect *child = DrawEffect_SpawnDirect(KartFx_JumpLandPuffPieceTick);
            if (child) {
                Vec3_Copy(&child->work.offset, &effect->work.offset);
                child->work.driver = effect->work.driver;
            }
            ++effect->work.flags[0];
            if (effect->work.flags[0] >= 5) {
                DrawEffect_Free(effect);
                return;
            }
            effect->work.timers[0] = 3;
        }
        break;
    }
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_JumpLandPuffPieceTick(DrawEffect *effect) {
    float matrix[4][4];
    Vec root, translation;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        VfxSlot_BindResourceEx(&effect->slot, 0x6D, 0);
        Vec3_Set(&effect->slot.color, 0.5f, 0.5f, 0.5f);
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(effect->work.driver));
        Mtx44_TransformVec3_ByValue(&effect->pos, matrix, effect->work.offset);
        Mtx44_GetTranslation_ColMajor(&translation, matrix);
        Vec3_Subtract_DestFirst(&effect->work.offset, &effect->pos, &translation);
        Vec3_Set(&effect->vel, 0.0f, 0.5f, 0.0f);
        effect->work.piece.grow = 0.2f;
        effect->work.piece.size = Rand_RangeFloat(0.8f, 1.2f);
        effect->slot.alpha = 0.3f;
        effect->work.timers[0] = 10;
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->work.timers[0] == 0) {
        effect->slot.alpha -= 0.015000001f;
        if (effect->slot.alpha <= 0.0f) {
            DrawEffect_Free(effect);
            return;
        }
    }
    Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->work.driver));
    Vec3_Add_DestFirst(&effect->pos, &root, &effect->work.offset);
    if (effect->work.timers[0]) effect->work.piece.grow += 0.05f;
    else effect->work.piece.grow -= 0.02f;
    effect->scale = effect->work.piece.grow * effect->work.piece.size;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_TickTimers(effect->work.timers);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
}

void KartFx_Slot57_BoostFlameTick(DrawEffect *effect) {
    Vec position;
    Vec direction;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 0xD, 0);
        effect->work.ramp.t = 0.0f;
        if (effect->variant == 0) effect->rot.z = -0.785398f;
        else effect->rot.z = 2.356194f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    effect->work.ramp.t += 0.1f;
    if (1.0f < effect->work.ramp.t) {
        DrawEffect_Free(effect);
        return;
    }
    if (effect->variant == 0)
        Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetJointByIdx(effect->work.driver, 6));
    else Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetJointByIdx(effect->work.driver, 7));
    Vec3_Subtract_DestFirst(&direction, &position, &g_drawEffectCamera.eye);
    Vec3_Scale(-6.0f * (1.0f / Vec3_Magnitude_Wrapper(&direction)), &direction, &direction);
    Vec3_Add_DestFirst(&position, &position, &direction);
    Vec3_Copy(&effect->pos, &position);
    effect->scale = effect->work.ramp.t * KartCharacterParam_GetBoostFxSizeFactor(effect->work.driver);
    effect->slot.alpha = 2.0f * (1.0f - effect->work.ramp.t);
    if (1.0f < effect->slot.alpha) effect->slot.alpha = 1.0f;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
}

void KartFx_Slot5C_TripleStreakTick(DrawEffect *effect) {
    int childIndex;
    DrawEffectWork *payload = &effect->work;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        { int i; for (i = 0; i < 3; ++i) {
            payload->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (payload->children[i])
                VfxSlot_BindResourceEx(&payload->children[i]->slot, 0x11, 0);
        } }
        payload->turn.yaw = 0.0f;
        effect->slot.alpha = 0.0f;
        effect->slot.visible = 0;
        payload->timers[0] = 0;
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->finished) {
        FreeBoostChildren(payload);
        DrawEffect_Free(effect);
        return;
    }
    if ((payload->driver->itemBus->mask & 0x0200000000000000ULL) != 0)
        payload->timers[0] = 120;
    if (payload->timers[0]) effect->slot.alpha = 1.0f;
    else {
        float current = effect->slot.alpha;
        float faded = current - 0.05f;
        effect->slot.alpha = faded;
        if (effect->slot.alpha < 0.0f) effect->slot.alpha = 0.0f;
    }
    if (effect->slot.alpha) {
        DrawEffect_HideDuringCoinJump(effect, payload->driver);
    } else effect->slot.visible = 0;
    effect->scale = KartCharacterParam_GetBoostFxSizeFactor(payload->driver);
    effect->rot.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(payload->driver));
    payload->turn.yaw = BuildOrientationFromYaw(0.13962631f + payload->turn.yaw);
    for (childIndex = 0; childIndex < 3; ++childIndex) {
        Vec yaw = { 0.0f, 2.0943947f, 4.1887894f };
        Vec pitch = { -0.17453289f, 0.0f, 0.17453289f };
        Vec offsets[11] = {
            { 0.0f, 5.0f, 4.0f },
            { 0.0f, 5.0f, 4.0f },
            { 0.0f, 3.0f, 5.0f },
            { 0.0f, 4.0f, 4.0f },
            { 0.0f, 3.0f, 3.5f },
            { 0.0f, 3.0f, 5.0f },
            { 0.0f, 3.0f, 3.0f },
            { 0.0f, 4.0f, 3.5f },
            { 0.0f, 5.0f, 4.0f },
            { 0.0f, 5.0f, 4.0f },
            { 0.0f, 3.0f, 4.0f }
        };
        Vec offset;
        Vec position;
        float matrix[4][4];
        Vec3_Copy(&offset, &offsets[KartCharacterParam_GetIdentityIndex(payload->driver)]);
        Vec3_Set(&position, 0.0f, 0.0f, offset.z);
        Vec3_Scale(effect->scale, &position, &position);
        Vec2_RotateY(&position, &position,
            BuildOrientationFromYaw(payload->turn.yaw + effect->rot.y + (&yaw.x)[childIndex]));
        Vec2_RotateX(&position, &position, (&pitch.x)[childIndex]);
        position.y += offset.y;
        Mtx_TransposeToMtx44(matrix, KartDriver_GetJointByIdx(payload->driver, 15));
        Mtx44_TransformVec3_ByValue(&payload->children[childIndex]->pos, matrix, position);
        payload->children[childIndex]->scale = 0.35f;
        payload->children[childIndex]->slot.alpha = effect->slot.alpha;
        payload->children[childIndex]->slot.visible = effect->slot.visible;
        VfxSlot_SetPositionFromVec_ByValue(&payload->children[childIndex]->slot, payload->children[childIndex]->pos);
        VfxSlot_SetScaleUniform(payload->children[childIndex]->scale, &payload->children[childIndex]->slot);
    }
    ItemObject_TickTimers(payload->timers);
}

void KartFx_Slot50_RingExplodeTick(DrawEffect *effect) {
    Vec towardCamera;
    float magnitude;
    DrawEffect *ray;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 0x3A, 0);
        effect->slot.alpha = 1.0f;
        effect->work.fade.level = 1.0f;
        effect->state = 1;
        effect->step = 0;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (Decay(&effect->work.fade.level, 0.2f)) {
        effect->slot.visible = 0;
        if (effect->work.driver->effectsEnabled == 0) {
            float yaw;
            yaw = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(effect->work.driver));
            { int i; for (i = 0; i < 4; ++i) {
                DrawEffect *spark = DrawEffect_SpawnDirect(KartFx_RingExplodeSparkTick);
                if (spark) {
                    spark->work.driver = effect->work.driver;
                    spark->rot.y = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + yaw);
                }
                yaw = BuildOrientationFromYaw(1.570796f + yaw);
            } }
        }
        ray = DrawEffect_SpawnDirect(KartFx_RingExplodeRayTick);
        if (ray) ray->work.driver = effect->work.driver;
        DrawEffect_Free(effect);
        return;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->work.driver, 15));
    Vec3_Subtract_DestFirst(&towardCamera, &g_drawEffectCamera.eye, &effect->pos);
    magnitude = Vec3_Magnitude_Wrapper(&towardCamera);
    magnitude = 1.0f / magnitude;
    Vec3_Scale(10.0f * magnitude, &towardCamera, &towardCamera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &towardCamera);
    effect->scale = 4.0f * effect->work.fade.level;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_RingExplodeSparkTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        switch (Rand_RangeIntMax(15) % 3) {
        case 0: VfxSlot_BindResourceEx(&effect->slot, 0x37, 0); break;
        case 1: VfxSlot_BindResourceEx(&effect->slot, 0x38, 0); break;
        case 2: VfxSlot_BindResourceEx(&effect->slot, 0x39, 0); break;
        }
        Vec3_Set(&effect->work.offset, 0.0f, 0.0f, 0.0f);
        Vec3_Set(&effect->vel, 0.0f, 0.0f, 3.0f);
        Vec2_RotateX(&effect->vel, &effect->vel, -0.785398f);
        Vec2_RotateY(&effect->vel, &effect->vel, effect->rot.y);
        effect->work.timers[0] = 5;
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-45.0f, 45.0f);
        effect->scale = 0.5f;
        effect->slot.visible = 1;
        effect->slot.alpha = 1.0f;
        effect->state = 1;
        effect->step = 0;
    case 1:
        if (effect->work.timers[0] == 0) { effect->state = 2; effect->step = 0; }
        break;
    case 2:
        if (Decay(&effect->slot.alpha, 0.2f)) {
            effect->slot.visible = 0; effect->state = 3; effect->step = 0;
        }
        break;
    case 3:
        DrawEffect_Free(effect);
        return;
    }
    effect->vel.y -= 0.4f;
    Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->work.driver, 15));
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->work.offset);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_RingExplodeRayTick(DrawEffect *effect) {
    Vec towardCamera;
    float magnitude;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 0x3B, 0);
        effect->slot.alpha = 1.0f;
        effect->work.ramp.t = 0.0f;
        effect->state = 1;
        effect->step = 0;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    GrowToLimit(&effect->work.ramp.t, 0.3f, 1.0f);
    if (Decay(&effect->slot.alpha, 0.1f)) {
        DrawEffect_HideAndFree(effect);
        return;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->work.driver, 15));
    Vec3_Subtract_DestFirst(&towardCamera, &g_drawEffectCamera.eye, &effect->pos);
    magnitude = Vec3_Magnitude_Wrapper(&towardCamera);
    magnitude = 1.0f / magnitude;
    Vec3_Scale(10.0f * magnitude, &towardCamera, &towardCamera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &towardCamera);
    effect->scale = 3.0f * effect->work.ramp.t;
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_Slot68_JumpDustSpawner(DrawEffect *effect) {
    Vec position;
    DrawEffect *child;
    position.x = 13.58f * Rand_RangeFloat(-1.0f, 1.0f);
    position.y = 10.955f * Rand_RangeFloat(-1.0f, 1.0f);
    position.z = 20.0f;
    child = DrawEffect_SpawnDirect(KartFx_JumpDustSmokeTick);
    if (child) {
        child->work.driver = effect->work.driver;
        Vec3_Copy(&child->pos, &position);
    }
    child = DrawEffect_SpawnDirect(KartFx_JumpRingGlowTick);
    if (child) {
        child->work.driver = effect->work.driver;
        Vec3_Copy(&child->pos, &position);
    }
    DrawEffect_Free(effect);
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
        VfxSlot_SetRotationZ(0.017453289f * Rand_RangeFloat(-45.0f, 45.0f), &effect->slot);
        effect->slot.alpha = 1.0f;
        effect->scale = 0.0f;
        ++effect->state;
    case 1: {
        float step, maximum, current;
        current = effect->scale;
        step = 0.1f;
        maximum = 1.0f;
        effect->scale = current + step;
        if (maximum < effect->scale) {
            effect->scale = maximum;
            ++effect->state;
        }
        break;
    }
    case 2: {
        effect->scale -= 0.065f;
        if (effect->scale < 0.0f) {
            DrawEffect_Free(effect);
            return;
        }
        effect->slot.alpha = effect->scale;
        break;
    }
    }
    {
        Vec transformed;
        Mtx44_TransformVec3_ByValue(&transformed, g_drawEffectCamera.world, effect->pos);
        VfxSlot_SetPositionFromVec_ByValue(&effect->slot, transformed);
    }
    VfxSlot_SetScaleUniform(effect->scale, &effect->slot);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

void KartFx_JumpRingGlowTick(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 0x3B, 0);
        effect->slot.active = 1;
        effect->slot.alpha = 1.0f;
        effect->scale = 0.0f;
        effect->state = 1;
        effect->step = 0;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (Decay(&effect->slot.alpha, 0.1f)) {
        DrawEffect_Free(effect);
        return;
    }
    {
        Vec transformed;
        float step, maximum, current;
        Mtx44_TransformVec3_ByValue(&transformed, g_drawEffectCamera.world, effect->pos);
        VfxSlot_SetPositionFromVec_ByValue(&effect->slot, transformed);
        current = effect->scale;
        step = 0.1f;
        maximum = 1.0f;
        effect->scale = current + step;
        if (maximum < effect->scale) effect->scale = maximum;
    }
    VfxSlot_SetScaleUniform(3.0f * effect->scale, &effect->slot);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

void KartFx_DustStreamerSpawnerTick(DrawEffect *effect)
{
    { int i; for (i = 0; i < 7; ++i) {
        DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_DustStreamerPieceTick);
        if (piece) {
            piece->variant = (unsigned char)i;
            piece->work.driver = effect->work.driver;
        }
    } }
    DrawEffect_Free(effect);
}

const Vec g_dustStreamerPositions[7] = {
    { 0.0f, 0.83f, 0.0f },
    { -0.65f, -0.46f, 0.01f },
    { -0.71f, 0.2f, 0.02f },
    { -0.63f, 0.57f, 0.03f },
    { 0.42f, 0.43f, 0.04f },
    { 0.64f, -0.09f, 0.05f },
    { 0.63f, -0.55f, 0.06f }
};

void KartFx_DustStreamerPieceTick(DrawEffect *effect)
{
    DustPositions positions = *(const DustPositions *)g_dustStreamerPositions;
    Vec transformed;
    float scale;
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) VfxSlot_BindResourceEx(&effect->slot, 0x73, 0);
        else VfxSlot_BindResourceEx(&effect->slot, 0x74, 0);
        effect->slot.active = 1;
        Vec3_Copy(&effect->pos, &positions.entries[effect->variant]);
        if (effect->variant != 0)
            VfxSlot_SetRotationZ(0.017453289f * Rand_RangeFloat(-180.0f, 180.0f), &effect->slot);
        effect->scale = 1.0f;
        if (effect->variant == 0) effect->scale *= 1.2f;
        else effect->scale *= Rand_RangeFloat(0.6f, 1.0f);
        effect->work.streamer.grow = 0.0f;
        effect->work.streamer.stretchY = 1.0f;
        effect->slot.alpha = 1.0f;
        effect->state = 1;
        effect->step = 0;
        /* Initialization continues immediately into the growth state. */
    case 1:
        switch (effect->step) {
        case 0:
            effect->work.timers[0] = 0;
            if (effect->variant != 0) effect->work.timers[0] = Rand_RangeInt(5, 10);
            effect->work.timers[1] = 3;
            ++effect->step;
        case 1:
            if (effect->work.timers[0] == 0) {
                effect->work.streamer.grow += 0.3f;
                if (1.0f < effect->work.streamer.grow) {
                    effect->work.streamer.grow = 1.0f;
                    effect->work.timers[0] = 10;
                    ++effect->step;
                }
            }
            break;
        case 2:
            if (effect->work.timers[0] == 0) {
                effect->work.timers[0] = 0;
                if (effect->variant != 0) effect->work.timers[0] = Rand_RangeInt(10, 30);
                ++effect->step;
            }
            break;
        case 3:
            if (effect->work.timers[0] == 0) {
                if (effect->variant == 0) effect->vel.y -= 0.001f;
                else effect->vel.y -= 0.0015f;
                if (effect->variant == 0) effect->work.streamer.stretchY += 0.015f;
                if (effect->pos.y < (-3.0f)) {
                    DrawEffect_Free(effect);
                    return;
                }
            }
            break;
        }
        {
            ItemEffectBus *state = effect->work.driver->itemBus;
            if (effect->work.timers[1] == 0 && (state->mask & 0x10000ULL) != 0) {
                effect->state = 2;
                effect->step = 0;
            }
        }
        break;
    case 2:
        switch (effect->step) {
        case DRAWEFFECT_STATE_SETUP:
            Vec3_Set(&effect->vel, 0.0f, 0.0f, 0.0f);
            ++effect->step;
        case DRAWEFFECT_STATE_RUN:
            effect->work.streamer.grow += 0.2f;
            if (Expired(effect, 0.1f)) {
                DrawEffect_Free(effect);
                return;
            }
            break;
        }
        break;
    }
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    transformed.x = 13.58f * effect->pos.x;
    transformed.y = 10.955f * effect->pos.y;
    transformed.z = 20.0f + effect->pos.z;
    Mtx44_TransformVec3_ByValue(&transformed, g_drawEffectCamera.world, transformed);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, transformed);
    scale = effect->scale * effect->work.streamer.grow;
    if (effect->variant == 0)
        VfxSlot_SetScaleVec3(&effect->slot, scale, scale * effect->work.streamer.stretchY, scale);
    else VfxSlot_SetScaleUniform(scale, &effect->slot);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    DrawEffect_TickTimers(effect->work.timers);
}

void KartFx_Slot60_DriftSparkTick(DrawEffect *e) {
    ItemEffectBus *s = e->work.driver->itemBus;
    int red = 0;
    int green;
    int blue;
    int interrupt;
    if (SparkFlag(s)) red = 1;
    green = 0;
    if ((s->mask & 0x200000000ULL) != 0) green = 1;
    blue = 0;
    if ((s->mask & 0x4000000000ULL) != 0) blue = 1;
    interrupt = 0;
    if ((s->mask & 0x10000ULL) != 0) interrupt = 1;
    if (e->finished) { ResetShadow(e); DrawEffect_Free(e); return; }
    switch (e->state) {
    case 0:
        e->work.tint.alpha = 0.0f;
        e->work.tint.red = 0.0f; e->work.tint.green = 0.0f; e->work.tint.blue = 0.0f;
        if (red) e->work.tint.red = 1.0f;
        if (green) e->work.tint.green = 1.0f;
        if (blue) e->work.tint.blue = 1.0f;
        if (red) e->work.flags[0] = 1;
        if (green) e->work.flags[0] = 2;
        if (blue) e->work.flags[0] = 3;
        e->work.flags[1] = 0; ++e->state; e->step = 0;
    case 1:
        if (red || green || blue) {
            e->work.tint.red = 0.0f; e->work.tint.green = 0.0f; e->work.tint.blue = 0.0f;
            if (red) e->work.tint.red = 1.0f;
            if (green) e->work.tint.green = 1.0f;
            if (blue) e->work.tint.blue = 1.0f;
            if (red) e->work.flags[0] = 1;
            if (green) e->work.flags[0] = 2;
            if (blue) e->work.flags[0] = 3;
            e->work.timers[3] = 0; ++e->state; e->step = 0;
        }
        break;
    case 2:
        if (e->work.timers[3] == 0 && (red || green || blue)) {
            if (red) e->work.flags[0] = 1;
            if (green) e->work.flags[0] = 2;
            if (blue) e->work.flags[0] = 3;
            e->step = 0; e->work.timers[3] = 60;
        }
        switch (e->step) {
        case 0:
            if (e->work.flags[0] == 0) e->work.timers[0] = 120;
            else e->work.timers[0] = 60;
            e->work.timers[1] = 10; e->work.timers[2] = 3; e->work.flags[1] = 1; ++e->step;
        case 1:
            if (e->work.timers[1] != 0) {
                e->work.tint.alpha += 0.2f;
                if (1.0f < e->work.tint.alpha) e->work.tint.alpha = 1.0f;
            } else {
                if (DecayTo(&e->work.tint.alpha, 0.01f, 0.9f)) e->work.tint.alpha = 0.9f;
            }
            if (e->work.timers[2] == 0 && interrupt) e->work.timers[0] = 0;
            if (e->work.timers[0] == 0) ++e->step;
            break;
        case 2:
            if (DecayTo(&e->work.tint.alpha, 0.01f, 0.0f)) {
                e->work.tint.alpha = 0.0f; ResetShadow(e);
                e->state = 1; e->step = 0; return;
            }
            break;
        }
        switch (e->work.flags[0]) {
        case 1: e->work.tint.red += 0.05f; e->work.tint.green -= 0.05f; e->work.tint.blue -= 0.05f; break;
        case 2: e->work.tint.red -= 0.05f; e->work.tint.green += 0.05f; e->work.tint.blue -= 0.05f; break;
        case 3: e->work.tint.red -= 0.05f; e->work.tint.green -= 0.05f; e->work.tint.blue += 0.05f; break;
        }
        if (e->work.tint.red < 0.0f) e->work.tint.red = 0.0f;
        if (e->work.tint.green < 0.0f) e->work.tint.green = 0.0f;
        if (e->work.tint.blue < 0.0f) e->work.tint.blue = 0.0f;
        if (1.0f < e->work.tint.red) e->work.tint.red = 1.0f;
        if (1.0f < e->work.tint.green) e->work.tint.green = 1.0f;
        if (1.0f < e->work.tint.blue) e->work.tint.blue = 1.0f;
        {
            Vec a = { 1.0f, 0.3f, 0.5f }, b = { 1.0f, 0.8f, 0.0f }, c = { 1.0f, 1.0f, 1.0f };
            Vec3_Set(&e->slot.color, 0.0f, 0.0f, 0.0f);
            Vec3_Lerp(&e->slot.color, a, e->slot.color, e->work.tint.red);
            Vec3_Lerp(&e->slot.color, b, e->slot.color, e->work.tint.green);
            Vec3_Lerp(&e->slot.color, c, e->slot.color, e->work.tint.blue);
        }
        e->slot.alpha = e->work.tint.alpha;
        if (e->work.driver->effectsEnabled == 0) ResetShadow(e);
        else {
            TransitionEffect_SetQuadColor(PresentOrNull(g_screenEffect), SCREENFX_QUAD, e->slot.color.x, e->slot.color.y, e->slot.color.z, e->slot.alpha);
            e->work.flags[1] = 1;
        }
        break;
    }
    ItemObject_TickTimers(e->work.timers);
}

void KartFx_Slot4C_AuxAccelBurstTick(DrawEffect *effect) {
    Vec root, joint, displacement, currentRoot;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&effect->slot, 2, 0);
        effect->slot.alpha = 0.3f;
        effect->work.flags[0] = Rand_RangeIntMax(15) % 2;
        Vec3_Set(&effect->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateX(&effect->vel, &effect->vel, -0.785398f);
        if ((((KartDriver *)effect->work.driver)->itemBus->mask & 2) != 0) {
            Vec2_RotateY(&effect->vel, &effect->vel,
                0.017453289f * Rand_RangeFloat(-90.0f, 90.0f));
            effect->work.flags[0] = 0;
        } else if (effect->work.flags[0] == 0) {
            Vec2_RotateY(&effect->vel, &effect->vel,
                0.017453289f * Rand_RangeFloat(-90.0f, 90.0f));
        } else {
            if (Rand_RangeIntMax(15) % 2 != 0) {
                Vec2_RotateY(&effect->vel, &effect->vel,
                    0.017453289f * Rand_RangeFloat(90.0f, 180.0f));
            } else {
                Vec2_RotateY(&effect->vel, &effect->vel,
                    0.017453289f * Rand_RangeFloat(-180.0f, -90.0f));
            }
        }
        Vec3_Scale(3.0f, &effect->work.offset, &effect->vel);
        Mtx44_GetTranslation_RowMajor(&root, KartDriver_GetKartRootMtx(effect->work.driver));
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(effect->work.driver, 15));
        Vec3_Subtract_DestFirst(&displacement, &joint, &root);
        Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &displacement);
        Vec3_Scale(0.2f, &effect->vel, &effect->vel);
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        if (effect->work.flags[0] == 0)
            effect->work.scaled.base = Rand_RangeFloat(0.1f, 0.2f);
        else
            effect->work.scaled.base = Rand_RangeFloat(0.2f, 0.4f);
        effect->work.scaled.grow = 0.2f;
        effect->scale = effect->work.scaled.base * effect->work.scaled.grow;
        effect->work.timers[0] = 60;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->work.timers[0] == 0) {
        effect->slot.alpha -= 0.05f;
        if (effect->slot.alpha < 0.0f) {
            DrawEffect_HideAndFree(effect);
            return;
        }
    } else {
        if (effect->work.flags[0] == 0) effect->slot.alpha += 0.02f;
        else effect->slot.alpha += 0.05f;
        if (1.0f < effect->slot.alpha) effect->slot.alpha = 1.0f;
    }
    effect->rot.z = BuildOrientationFromYaw(effect->rot.z - 0.087266445f);
    effect->work.scaled.grow += 0.05f;
    if (1.0f < effect->work.scaled.grow) effect->work.scaled.grow = 1.0f;
    Vec3_Scale(0.95f, &effect->vel, &effect->vel);
    effect->vel.y += 0.003f;
    Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&currentRoot, KartDriver_GetKartRootMtx(effect->work.driver));
    Vec3_Add_DestFirst(&effect->pos, &currentRoot, &effect->work.offset);
    effect->scale = 1.5f * (effect->work.scaled.base * effect->work.scaled.grow);
    DrawEffect_HideDuringCoinJump(effect, effect->work.driver);
    VfxSlot_SetPositionFromVec_ByValue(&effect->slot, effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_TickTimers(effect->work.timers);
}

/* DrawEffect_Cb_KartWheel_DualSpawn (0x800B7C9C): parent of two wheel
 * children (DrawEffect_KartWheel_TripleChildSpawn), one per rear wheel.
 * It fades in while the driver has status flag 8 or 0x10 set, spins at a
 * random rate and drives both children each frame. */

const PhaseTable g_wheelSpawnPhases = { { 0.0f, 4.712388f, 1.570796f, 3.141592f } };

void DrawEffect_Cb_KartWheel_DualSpawn(DrawEffect *self)
{
    DrawEffectWork *d = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        d->children[0] = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        d->children[1] = DrawEffect_SpawnDirect(DrawEffect_KartWheel_TripleChildSpawn);
        self->slot.alpha = 0.0f;
        d->wheelPair.angle = 0.0f;
        d->wheelPair.speed = 0.0f;
        d->timers[0] = 0;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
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
        ItemEffectBus *st = d->driver->itemBus;
        int active = 0;
        if (ItemEffectBus_HasFlag(st, 8ULL)) {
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
        d->wheelPair.speed = 0.017453289f * Rand_RangeFloat(1.0f, 6.0f);
        d->timers[0] = Rand_RangeInt(30, 60);
    }
    d->wheelPair.angle = BuildOrientationFromYaw(d->wheelPair.angle + d->wheelPair.speed);
    if (FinalLapCoinJump_CheckActiveForObject(d->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    for (i = 0; i < 2; i++) {
        if (d->children[i] != 0) {
            Vec wheel;
            PhaseTable offs;
            Vec shownPos;
            Vec hiddenPos;
            float k;
            if (i == 0) {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 2));
            } else {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 3));
            }
            offs = g_wheelSpawnPhases;
            k = 0.8f * ((1.0f + sinf(BuildOrientationFromYaw(d->wheelPair.angle + offs.v[i]))) / 2.0f) + 0.2f;
            if (self->slot.visible) {
                shownPos = wheel;
                DrawEffect_KartWheel_TripleChildUpdate(d->children[i], &shownPos, 0.9f, self->slot.alpha * k);
            } else {
                hiddenPos = wheel;
                DrawEffect_KartWheel_TripleChildUpdate(d->children[i], &hiddenPos, 0.9f, 0.0f);
            }
            d->children[i]->work.ramp.t += 0.007142857f;
            if (1.0f < d->children[i]->work.ramp.t) {
                d->children[i]->work.ramp.t -= 1.0f;
            }
        }
    }
    DrawEffect_TickTimers(d->timers);
}

void DrawEffect_Cb_DualBurstSpawner_2x4(DrawEffect *self)
{
    int side;
    int i;

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 4; i++) {
            DrawEffect *e = DrawEffect_SpawnDirect(DrawEffect_Cb_KartItem_Bind6E_3Phase);
            if (e != 0) {
                e->variant = (unsigned char)side;
                e->work.driver = self->work.driver;
            }
        }
    }
    DrawEffect_Free(self);
}

/* DrawEffect_Cb_KartItem_Bind6E_3Phase (0x800B7864): puff (resource 0x6E)
 * thrown off one rear wheel (self->variant picks the side), drifting in the
 * kart's local frame. Phase 1 fades it in, phase 2 fades it out. */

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
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->work.driver, 2));
        } else {
            Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->work.driver, 3));
        }
        self->work.piece.grow = 1.0f;
        self->work.piece.size = 0.2f * Rand_RangeFloat(0.5f, 1.5f);
        self->work.piece.alpha = 0.0f;
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.piece.spin = 0.017453289f * Rand_RangeFloat(-2.0f, 2.0f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 0.2f * Rand_RangeFloat(0.5f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-90.0f, 0.0f));
        Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(90.0f, 180.0f));
        if (self->variant != 0) {
            self->vel.x *= -1.0f;
        }
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
        Mtx44_GetTranslation_ColMajor(&trans, root);
        Mtx_TransposeToMtx44(inv, KartDriver_GetKartRootMtx(self->work.driver));
        Mtx44_Inverse_GaussJordan(inv, inv);
        local = self->pos;
        Mtx44_TransformVec3(&self->work.offset, inv, &local);
        self->work.offset.z = self->work.offset.z - 3.0f;
        self->state++;
        break;
    case 1:
        self->work.piece.grow += 0.3f;
        if (1.0f <= self->work.piece.grow) {
            self->work.piece.grow = 1.0f;
        }
        self->work.piece.alpha += 0.3f;
        if (1.0f <= self->work.piece.alpha) {
            self->work.piece.alpha = 1.0f;
        }
        if (1.0f <= self->work.piece.grow && 1.0f <= self->work.piece.alpha) {
            self->state++;
        }
        break;
    case 2:
        self->work.piece.grow += 0.005f;
        self->work.piece.alpha -= 0.05f;
        if (self->work.piece.alpha < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
        break;
    }

    Vec3_Scale(0.95f, &self->vel, &self->vel);
    self->vel.y += 0.003f;
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->work.driver));
    cur = self->work.offset;
    Mtx44_TransformVec3(&self->pos, m, &cur);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.piece.spin);
    self->scale = 3.0f * (self->work.piece.grow * self->work.piece.size);
    self->slot.alpha = self->work.piece.alpha;
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_WheelSpark_Bind4D (0x800B75B8): wheel spark (resource 0x4D)
 * shot out behind a rear wheel joint (2 or 3 by variant) in kart space,
 * with a little random drift; it sinks and fades out after 10 frames.
 *
 * The local `joints` initializer is the TU's own .sdata2 at 0x806D51B4
 * (4 mod 8: SDATA2_ALIGN4_TUS), and the 0.0f literal is redirected to the
 * shared pool's 0.0f by postprocess_sdata2.py, with its stray 4 bytes
 * trimmed by postprocess_sdata2_trim.py. */

void DrawEffect_Cb_WheelSpark_Bind4D(DrawEffect *self)
{
    float m[4][4];
    Vec origin;
    Vec wheel;
    Vec dir;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {

        VfxSlot_BindResourceEx(&self->slot, 0x4D, 0);
        self->work.fadeOut.level = 1.0f;
        self->work.fadeOut.size = 0.25f * Rand_RangeFloat(0.5f, 1.5f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.8f, 1.2f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-50.0f, -45.0f));
        Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * (180.0f + Rand_RangeFloat(-10.0f, 10.0f)));
        Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->work.driver));
        dir = self->vel;
        Mtx44_TransformVec3(&self->vel, m, &dir);
        Mtx44_GetTranslation_ColMajor(&origin, m);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &origin);
        self->work.offset.x = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.offset.y = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.offset.z = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.timers[0] = 10;
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->work.fadeOut.level -= 0.2f;
        if (self->work.fadeOut.level < 0.0f) {
            DrawEffect_Free(self);
            return;
        }
    }
    self->vel.y -= 0.07f;
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    {
        int joints[2] = {2, 3};
        Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(self->work.driver, joints[self->variant]));
        Vec3_Add_DestFirst(&self->pos, &wheel, &self->work.offset);
    }
    self->scale = self->work.fadeOut.level * self->work.fadeOut.size;
    SetPosV(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_KartFire_WithSE99 (0x800B72FC): kart fire effect. It keeps
 * a two-child flame on the kart's joint 15, pulled toward the camera, and
 * loops SE 0x99 while the kart's 0x1000000000000000 state bit is set. */

void DrawEffect_Cb_KartFire_WithSE99(DrawEffect *self)
{
    int on;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.children[0] = DrawEffect_SpawnDirect(Effect_TwoChild_Res3C_3D_Init);
        if (self->work.child != 0) {
            Effect_TwoChild_Res3C_3D_Init((DrawEffect *)self->work.child);
        }
        self->work.flags[0] = -1;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        if (self->work.flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x99, self->work.flags[0]);
            self->work.flags[0] = -1;
        }
        if (self->work.child != 0) {
            self->work.children[0]->finished = 1;
        }
        self->work.child = 0;
        DrawEffect_Free(self);
        return;
    }

    on = 0;
    if (self->work.driver->itemBus->mask & 0x1000000000000000ULL) {
        on = 1;
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->work.child != 0) {
        Vec pos;
        Vec d;
        float size;

        self->work.children[0]->work.flags[0] = on;
        Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(self->work.driver, 0xF));
        Vec3_Subtract_DestFirst(&d, &g_drawEffectCamera.eye, &pos);
        Vec3_Scale(10.0f * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
        Vec3_Add_DestFirst(&pos, &pos, &d);
        size = KartCharacterParam_GetFxSizeFactor(self->work.driver);
        if (self->slot.visible) {
            Effect_TwoChildRotate_FromPhase150(self->work.children[0], pos, size, 1.0f);
        } else {
            Effect_TwoChildRotate_FromPhase150(self->work.children[0], pos, size, 0.0f);
        }
        Vec3_Copy(&self->pos, &pos);
    }
    if (on) {
        if (self->work.flags[0] < 0) {
            self->work.flags[0] = SoundMgr_CountActiveSEInstances(0x99);
            if (self->work.flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0x99, self->pos, self->work.flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x99, self->pos, self->work.flags[0]);
        }
    } else if (self->work.flags[0] >= 0) {
        SoundMgr_StopSE_OrSpecial(0x99, self->work.flags[0]);
        self->work.flags[0] = -1;
    }
}

/* DrawEffect_Cb_KartItemStatus_Bind0C (0x800B6FA0): per-character item
 * status overlay (resource 0xC) on the kart's root matrix. It scrolls its
 * UVs in bursts with random pauses and fades in while the driver's 0x400000
 * status flag is set. */

void DrawEffect_Cb_KartItemStatus_Bind0C(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 0xC);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.alpha = 0.0f;
        switch ((unsigned int)self->work.driver->chara) {
        case CHARA_MARIO: self->variant = 0; break;
        case CHARA_LUIGI: self->variant = 1; break;
        case CHARA_TOAD: self->variant = 2; break;
        case CHARA_BOWSER: self->variant = 3; break;
        case CHARA_WARIO: self->variant = 4; break;
        case CHARA_PEACH: self->variant = 5; break;
        case CHARA_YOSHI: self->variant = 6; break;
        case CHARA_DK: self->variant = 7; break;
        case CHARA_PACMAN: self->variant = 8; break;
        case CHARA_MSPACMAN: self->variant = 9; break;
        case CHARA_BLINKY: self->variant = 10; break;
        }
        self->work.ramp.t = 0.0f;
        self->work.timers[0] = 0;
        self->work.flags[0] = -1;
        self->work.flags[1] = -1;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->work.timers[0] == 0) {
        if (1.0f <= self->work.ramp.t) {
            VfxSlot_SetUVScroll(&self->slot, 0.0f, 0.0f);
            self->work.ramp.t = 0.0f;
            self->work.timers[0] = Rand_RangeInt(1, 5) * 60;
        } else {
            self->work.ramp.t += 0.06666667f;
            VfxSlot_SetUVScroll(&self->slot, -0.06666667f, -0.06666667f);
        }
        {
            float s = sin(0.017453289f * (180.0f * self->work.ramp.t));
            float k = 0.6f * s + 1.0f;
            Vec3_Set(&self->slot.color, k, k, k);
        }
    }
    if (self->work.driver->itemBus->mask & 0x400000ULL) {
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
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
    Matrix4_Identity(scale);
    Mtx44_Scale_PerAxis(scale, scale, g_itemStatusScales[self->variant].x, g_itemStatusScales[self->variant].y,
                        g_itemStatusScales[self->variant].z);
    Matrix4_Multiply(root, scale, root);
    Mtx_TransposeFromMtx44(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    self->scale = 1.0f;
    DrawEffect_TickTimers(self->work.timers);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void DrawEffect_Cb_MatrixSourced_Bind63(DrawEffect *self)
{
    float root[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 0x63);
        VfxSlot_SetMatrixSourceEnabled(&self->slot, 1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }
    if (self->work.driver->itemBus->mask & 0x40000000ULL) {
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
    if (self->slot.alpha) {
        self->slot.visible = 1;
    } else {
        self->slot.visible = 0;
    }
    if (self->slot.visible) {
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_KartTrail_Bind3E (0x800B6C24): scrolling trail (resource
 * 0x3E) on kart joint 15. It fades in while the driver's item-effect flag
 * 0x02000000 is set and fades out otherwise. It is pulled 10 units towards
 * the camera. */

void DrawEffect_Cb_KartTrail_Bind3E(DrawEffect *self)
{
    Vec d;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&self->slot, 0x3E, 0);
        VfxSlot_SetUVScroll(&self->slot, 0.0f, -0.033333335f);
        self->scale = 1.0f;
        self->slot.alpha = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        DrawEffect_Free(self);
        return;
    }

    if (self->work.driver->itemBus->mask & 0x02000000ULL) {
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

    self->scale = 2.0f * KartCharacterParam_GetFxSizeFactor(self->work.driver);
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->work.driver, 0xF));
    Vec3_Subtract_DestFirst(&d, &g_drawEffectCamera.eye, &self->pos);
    Vec3_Scale(10.0f * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &d);

    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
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

/* DrawEffect_Cb_BurstSpawner_30Frame (0x800B69C4): over 30 frames, spawns
 * a burst of explosion pieces at the kart's joint 15 every 5 frames (four
 * on the first wave, one afterwards), coloured by variant. */

void DrawEffect_Cb_BurstSpawner_30Frame(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.timers[0] = 30;
        self->work.timers[1] = 0;
        self->work.flags[0] = 0;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        DrawEffect_Free(self);
        return;
    }
    if (self->work.timers[1] == 0) {
        int n = 4;
        int i;

        if (self->work.flags[0]) {
            n = 1;
        }
        for (i = 0; i < n; i++) {
            DrawEffect *e = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (e == 0) {
                continue;
            }
            Mtx44_GetTranslation_RowMajor(&e->pos, KartDriver_GetJointByIdx(self->work.driver, 0xF));
            e->pos.x += Rand_RangeFloat(-1.0f, 1.0f);
            e->pos.y += Rand_RangeFloat(-1.0f, 1.0f);
            e->pos.z += Rand_RangeFloat(-1.0f, 1.0f);
            Vec3_Set(&e->vel, 0.0f, 0.0f, 0.5f);
            Vec2_RotateX(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(&e->vel, &e->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            e->work.flags[0] = 0;
            e->work.flags[1] = 2;
            e->work.flags[2] = 0;
            e->work.flags[3] = 1;
            e->work.driver = self->work.driver;
            switch (self->variant) {
            case 0:
                Vec3_Copy(&e->work.offset, &s_burstPink);
                break;
            case 1:
                Vec3_Copy(&e->work.offset, &s_burstYellow);
                break;
            case 2:
                Vec3_Copy(&e->work.offset, &s_burstPurple);
                break;
            }
        }
        self->work.flags[0] = 1;
        self->work.timers[1] = 5;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* KartFx_DispatchByStateBits (0x800B6700): spawns the per-kart state
 * effects (damage, star, burst, coin jump, burnout charges) for the state
 * bits set in the kart's 64-bit flag word. */

void KartFx_DispatchByStateBits(DrawEffect *owner, KartFxState *fx, ItemEffectBus *bus, int active)
{
    DrawEffect *e;

    if (active) {
        if (KartState_IsDamaged(bus) || (bus->mask & 0x8000ULL)) {
            e = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind1_Damage);
            if (e != 0) {
                e->work.driver = fx->kart;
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
                e->work.driver = fx->kart;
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
            e->work.driver = fx->kart;
        }
    }
    if ((bus->mask & 0x400000000000ULL) && fx->coinJump == 0) {
        fx->coinJump = DrawEffect_SpawnDirect(FinalLapCoinJump_Tick);
        if (fx->coinJump != 0) {
            fx->coinJump->work.driver = fx->kart;
        }
    }
    if ((bus->mask & 0x40ULL) && fx->burnoutA == 0) {
        fx->burnoutA = DrawEffect_SpawnDirect(KartFx_BurnoutChargeTick);
        if (fx->burnoutA != 0) {
            fx->burnoutA->work.driver = fx->kart;
            fx->burnoutA->work.child = (unsigned char *)owner;
        }
    }
    if ((bus->mask & 0x400ULL) && fx->burnoutB == 0) {
        fx->burnoutB = DrawEffect_SpawnDirect(KartFx_BurnoutChargeTick);
        if (fx->burnoutB != 0) {
            fx->burnoutB->variant = 1;
            fx->burnoutB->work.driver = fx->kart;
            fx->burnoutB->work.child = (unsigned char *)owner;
        }
    }
}

/* DrawEffect_Cb_KartVfx_Bind1_Damage (0x800B6534): kart-attached damage
 * billboard (resource 1) floated 5 units above the kart root and pulled
 * 2.5*scale towards the camera. */

void DrawEffect_Cb_KartVfx_Bind1_Damage(DrawEffect *self)
{
    float m[4][4];
    Vec off;
    Vec world;
    Vec tmp;
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&self->slot, 1, 0);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if ((int)self->slot.animDone == 1) {
        DrawEffect_HideAndFree(self);
        return;
    }

    self->scale = 4.0f * KartFxParam_GetConst1p5(self->work.driver);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(self->work.driver));
    Vec3_Set(&off, 0.0f, 5.0f, 0.0f);
    tmp = off;
    Mtx44_TransformVec3(&world, m, &tmp);
    Vec3_Subtract_DestFirst(&off, &world, &g_drawEffectCamera.eye);
    Vec3_Scale(self->scale * (-2.5f * (1.0f / Vec3_Magnitude_Wrapper(&off))), &off, &off);
    Vec3_Add_DestFirst(&self->pos, &world, &off);
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    VfxSlot_SetScaleUniform(self->scale, &self->slot);
    DrawEffect_TickTimers(self->work.timers);
}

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
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&self->slot, 3, 0);
        VfxSlot_ResolveJoint(&self->slot, g_mutekiStarJointNames[Rand_RangeIntMax(0xF) % 3]);
        self->work.flash.t = 0.0f;
        Vec3_Set(&self->work.offset, 0.0f, Rand_RangeFloat(0.0f, 5.0f), Rand_RangeFloat(8.0f, 10.0f));
        Vec2_RotateY(&self->work.offset, &self->work.offset, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.flash.size = Rand_RangeFloat(0.5f, 1.2f);
        self->work.flags[0] = Rand_RangeIntMax(0xF) % 2;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->work.flash.t += 0.05f;
    if (1.0f < self->work.flash.t) {
        DrawEffect_Free(self);
        return;
    }
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
    if (self->work.flags[0]) {
        Vec2_RotateY(&r, &self->work.offset, 0.017453289f * (180.0f * self->work.flash.t));
    } else {
        Vec2_RotateY(&r, &self->work.offset, 0.017453289f * (-1.0f * (180.0f * self->work.flash.t)));
    }
    s = sin(0.017453289f * (180.0f * self->work.flash.t));
    Vec3_ScaleXZ(&r, &r, 0.5f * s + 0.5f);
    r.y = 10.0f * self->work.flash.t + r.y;
    local = r;
    Mtx44_TransformVec3(&self->pos, root, &local);
    self->rot.z = BuildOrientationFromYaw(0.034906577f + self->rot.z);
    t = self->work.flash.t;
    if (t < 0.2f) {
        s = t / 0.2f;
    } else if (t < 0.8f) {
        s = 1.0f;
    } else {
        s = (1.0f - t) / 0.2f;
    }
    self->scale = 0.8f * (self->work.flash.size * s);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_MutekiStar_VfxA (0x800B5E68): star-power sparkle (resource
 * 3) bound to one of three random joints. It rises from a lagging anchor
 * that chases the kart, spinning, and scales in and out over its life. */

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
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResourceEx(&self->slot, 3, 0);
        VfxSlot_ResolveJoint(&self->slot, g_mutekiStarJointNames[Rand_RangeIntMax(0xF) % 3]);
        self->work.starTrail.t = 0.0f;
        Vec3_Set(&self->work.offset, 0.0f, Rand_RangeFloat(0.0f, 5.0f), Rand_RangeFloat(8.0f, 10.0f));
        Vec2_RotateY(&self->work.offset, &self->work.offset, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        self->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        self->work.starTrail.size = Rand_RangeFloat(0.5f, 1.2f);
        Vec3_Set(&self->work.origin, 0.0f, 0.0f, 0.0f);
        self->work.starTrail.reach = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->work.starTrail.t += 0.05f;
    if (1.0f < self->work.starTrail.t) {
        DrawEffect_Free(self);
        return;
    }
    self->work.offset.y += 1.0f;
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(self->work.driver));
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (0.0f == self->work.starTrail.reach) {
        Vec3_Copy(&follow, &trans);
    } else {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->work.origin, &trans);
        len = Vec3_Magnitude_Wrapper(&diff);
        if (self->work.starTrail.reach < len) {
            Vec3_Scale(1.0f / len * self->work.starTrail.reach, &diff, &diff);
            Vec3_Add_DestFirst(&follow, &trans, &diff);
        } else {
            Vec3_Copy(&follow, &self->work.origin);
        }
    }
    Vec3_Copy(&self->work.origin, &follow);
    self->work.starTrail.reach += 2.0f;
    Vec3_Add_DestFirst(&self->pos, &follow, &self->work.offset);
    self->rot.z = BuildOrientationFromYaw(0.034906577f + self->rot.z);
    t = self->work.starTrail.t;
    if (t < 0.2f) {
        s = 0.8f * (t / 0.2f);
    } else if (t < 0.8f) {
        s = 0.8f;
    } else {
        s = 0.8f * ((1.0f - t) / 0.2f);
    }
    self->scale = 0.8f * (0.8f * (self->work.starTrail.size * s));
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    VfxSlot_SetPositionFromVec_ByValue(&self->slot, self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
}

void DrawEffect_Cb_BurstSpawner_Bind6Then4or5(DrawEffect *self)
{
    DrawEffect *child;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        child = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind6_YawZ);
        if (child != 0) {
            child->work.driver = self->work.driver;
        }
        self->work.timers[0] = 0xE;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            for (i = 0; i < 2; i++) {
                child = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind4or5_Variant);
                if (child != 0) {
                    child->variant = (unsigned char)i;
                    child->work.driver = self->work.driver;
                }
            }
            DrawEffect_Free(self);
            return;
        }
        break;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_KartVfx_Bind4or5_Variant (0x800B5B00): short kart flash
 * (resource 4 or 5 by variant) that fades in/out over 21 frames and sits
 * slightly in front of the kart toward the camera. */

void DrawEffect_Cb_KartVfx_Bind4or5_Variant(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->variant) {
        case 0:
            VfxSlot_BindResourceEx(&self->slot, 4, 0);
            break;
        case 1:
            VfxSlot_BindResourceEx(&self->slot, 5, 0);
            break;
        }
        self->work.ramp.t = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->work.ramp.t += 0.04761905f;
    if (1.0f < self->work.ramp.t) {
        DrawEffect_Free(self);
        return;
    }
    if (self->work.ramp.t < 0.1f) {
        self->slot.alpha = self->work.ramp.t / 0.1f;
    } else if (0.7f < self->work.ramp.t) {
        self->slot.alpha = (1.0f - self->work.ramp.t) / 0.3f;
    } else {
        self->slot.alpha = 1.0f;
    }
    if (self->variant == 0) {
        self->slot.alpha *= 0.5f;
    }
    self->scale = 0.8f * KartFxParam_GetConst1p5(self->work.driver);
    if (self->variant == 0) {
        VfxSlot_SetScaleUniform(self->scale, &self->slot);
    } else {
        VfxSlot_SetScaleVec3(&self->slot, self->scale * (1.0f - 0.5f * self->work.ramp.t),
                             self->scale * (1.5999999f * self->work.ramp.t + 0.2f), self->scale);
    }
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(self->work.driver));
    {
        Vec d;
        Vec3_Subtract_DestFirst(&d, &self->pos, &g_drawEffectCamera.eye);
        Vec3_Scale(-10.0f * (self->scale * (1.0f / Vec3_Magnitude_Wrapper(&d))), &d, &d);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &d);
    }
    self->pos.y -= 4.0f;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
}

/* DrawEffect_Cb_KartVfx_Bind6_YawZ (0x800B5930): one-shot kart ring
 * (resource 6) that grows, spins around the kart yaw and rises over 45
 * frames, fading in over the first 10% and out over the last 30%. */

void DrawEffect_Cb_KartVfx_Bind6_YawZ(DrawEffect *self)
{
    float s;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        VfxSlot_BindResource(&self->slot, 6);
        self->work.ramp.t = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    self->work.ramp.t += 0.022222223f;
    if (1.0f < self->work.ramp.t) {
        DrawEffect_Free(self);
        return;
    }
    if (self->work.ramp.t < 0.1f) {
        self->slot.alpha = self->work.ramp.t / 0.1f;
    } else if (0.7f < self->work.ramp.t) {
        self->slot.alpha = (1.0f - self->work.ramp.t) / 0.3f;
    } else {
        self->slot.alpha = 1.0f;
    }

    self->scale = 0.6f * KartFxParam_GetConst1p5(self->work.driver);
    s = self->scale * (0.5f * self->work.ramp.t + 1.0f);
    VfxSlot_SetScaleVec3(&self->slot, s, self->scale, s);

    self->rot.y = BuildOrientationFromYaw(
        16.755157f * self->work.ramp.t + Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(self->work.driver)));
    {
        Vec rot = self->rot;
        VfxSlot_SetRotationXYZFromVec(&self->slot, &rot);
    }

    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(self->work.driver));
    self->pos.y = (10.0f * (1.0f - self->work.ramp.t) + 5.0f) * self->scale + self->pos.y;
    {
        Vec pos = self->pos;
        VfxSlot_SetPositionFromVec(&self->slot, &pos);
    }
}

/* FinalLapCoinJump_Tick (0x800B5694): drives the coin-jump particle grid
 * on the kart's joint 13 while the kart's 0x400000000000 state bit is set,
 * fading it in/out with a looping SE 0x9F. */

void FinalLapCoinJump_Tick(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.children[0] = DrawEffect_SpawnDirect(CoinJumpFx_SpawnSlots);
        if (self->work.child != 0) {
            self->work.children[0]->variant = 1;
        }
        self->slot.alpha = 0.0f;
        self->work.flags[0] = -1;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        if (self->work.child != 0) {
            self->work.children[0]->finished = 1;
        }
        self->work.child = 0;
        if (self->work.flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x9F, self->work.flags[0]);
            self->work.flags[0] = -1;
        }
        DrawEffect_Free(self);
        return;
    }

    if (self->work.driver->itemBus->mask & 0x400000000000ULL) {
        self->slot.alpha += 0.05f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
        if (self->work.flags[0] < 0) {
            self->work.flags[0] = SoundMgr_CountActiveSEInstances(0x9F);
            if (self->work.flags[0] >= 0) {
                SoundMgr_PlaySE_Positional(0x9F, self->pos, self->work.flags[0]);
            }
        } else {
            SoundMgr_PlaySE_WithChannel(0x9F, self->pos, self->work.flags[0]);
        }
    } else {
        self->slot.alpha -= 0.05f;
        if (self->slot.alpha < 0.0f) {
            self->slot.alpha = 0.0f;
        }
        if (self->work.flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x9F, self->work.flags[0]);
            self->work.flags[0] = -1;
        }
    }

    KartDriver_GetJoint13_WorldPos(&self->pos, self->work.driver);
    self->scale = 0.6f * KartFxParam_GetConst1p5(self->work.driver);
    if (FinalLapCoinJump_CheckActiveForObject(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->slot.visible) {
        CoinJumpFx_UpdateParticleGrid(self->work.children[0], self->pos, self->scale, self->slot.alpha);
    } else {
        CoinJumpFx_UpdateParticleGrid(self->work.children[0], self->pos, self->scale, 0.0f);
    }
}

/* DrawEffect_ReleaseCallbackResources (0x800B542C): flags every child
 * effect held by a kart effect controller as finished (1, or 2 for the
 * chain indicator slots) and frees the controller. */

void DrawEffect_ReleaseCallbackResources(DrawEffect *self)
{
    KartFxState *fx;

    if (self == 0) {
        return;
    }
    fx = KartFx_StateOf(self);
    KartFx_Release(&fx->horn, 1);
    KartFx_Release(&fx->drift, 1);
    KartFx_Release(&fx->streak, 1);
    KartFx_Release(&fx->spark, 1);
    KartFx_Release(&fx->wheel, 1);
    KartFx_Release(&fx->fire, 1);
    KartFx_Release(&fx->status, 1);
    KartFx_Release(&fx->matrix, 1);
    KartFx_Release(&fx->trail, 1);
    KartFx_Release(&fx->coinJump, 1);
    KartFx_Release(&fx->effect88, 1);
    KartFx_Release(&fx->burnoutA, 1);
    KartFx_Release(&fx->burnoutB, 1);
    ReleaseTrailGroup(fx);
    KartFx_Release(&fx->flamePair, 1);
    KartFx_Release(&fx->starAura, 1);
    KartFx_Release(&fx->chargeTrail, 1);
    DrawEffect_Free(self);
}

DrawEffect *DrawEffect_SetTarget(DrawEffect *self, int value)
{
    if (self != 0) {
        self->work.target = (unsigned char *)value;
    }
    return self;
}

void DrawEffect_SetAverageTireStrength(DrawEffect *self, float left, float right)
{
    if (self != 0) {
        left += right;
        KartFx_StateOf(self)->charge = left / 2.0f;
    }
}

void DrawEffect_SetTerrainTypes(DrawEffect *self, unsigned char left, unsigned char right)
{
    if (self != 0) {
        KartFx_StateOf(self)->state[0] = left;
        KartFx_StateOf(self)->state[1] = right;
    }
}

void DrawEffect_SetDrawSpecialEffect(DrawEffect *self, unsigned char value)
{
    if (self != 0) {
        KartFx_StateOf(self)->auxAccel = value;
    }
}

void DrawEffect_SetWarpTransit(DrawEffect *self, unsigned char value)
{
    if (self != 0) {
        KartFx_StateOf(self)->active = value;
    }
}

void DrawEffect_SetPendingTireStrength(DrawEffect *self, float value)
{
    if (self != 0) {
        KartFx_StateOf(self)->strength = value;
    }
}

/*
 * KartFx_MasterTick, 0x800B510C..0x800B53BC: per-frame driver of the kart
 * effect block at kart+0xCC. State 0 seeds the previous root position; state 1
 * computes the local-space offset and per-frame travel, gates the effects on
 * distance/height, spawns the boost-charge icon and the drift sparks and runs
 * the five effect dispatch groups.
 */

void KartFx_MasterTick(DrawEffect *self)
{
    float mtx[4][4];
    KartFxState *fx;
    ItemEffectBus *bus;
    DrawEffect *eff;
    int enabled;

    fx = KartFx_StateOf(self);
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        Mtx44_GetTranslation_RowMajor(&fx->prevRoot, KartDriver_GetKartRootMtx(fx->kart));
        fx->state[0] = 0;
        fx->state[1] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        bus = fx->kart->itemBus;
        Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetKartRootMtx(fx->kart));
        Mtx44_Inverse_GaussJordan(mtx, g_drawEffectCamera.world);
        Mtx44_TransformVec3_ByValue(&fx->viewPos, mtx, self->pos);
        fx->viewDist = Vec3_Magnitude_Wrapper(&fx->viewPos);
        Vec3_Subtract_DestFirst(&fx->travel, &self->pos, &fx->prevRoot);
        fx->speed = Vec3_Magnitude_Wrapper(&fx->travel);
        if (15.0f < fx->speed) {
            fx->speed = 15.0f;
        }
        Vec3_Copy(&fx->prevRoot, &self->pos);
        if (fx->state[0] == 0 || fx->state[1] == 0) {
            fx->charge = 0.0f;
        }
        if (bus->slipYawRate) {
            fx->charge = 0.0f;
        }
        enabled = 1;
        if (500.0f < fx->viewDist) {
            enabled = 0;
        }
        if (fx->viewPos.z < -20.0f) {
            enabled = 0;
        }
        if (enabled && fx->kart->chargeIconPending != 0) {
            fx->kart->chargeIconPending = 0;
            eff = DrawEffect_SpawnDirect(KartFx_BoostChargeIconTick);
            if (eff != 0) {
                eff->work.driver = fx->kart;
            }
        }
        if (5.0f < fx->speed && fx->active != 0) {
            if (fx->kart->effectsEnabled != 0) {
                fx->sparkAccum += 0.2f * fx->speed;
                while (1.0f <= fx->sparkAccum) {
                    fx->sparkAccum -= 1.0f;
                    eff = DrawEffect_SpawnDirect(KartFx_DriftSparkParticleTick);
                    if (eff != 0) {
                        eff->work.driver = fx->kart;
                    }
                }
            }
        } else {
            fx->sparkAccum = 0.0f;
        }
        KartFx_DispatchGroupA(self, fx, bus, enabled);
        KartFx_DispatchGroupB_AuxStarBurst(self, fx, bus, enabled);
        KartFx_DispatchByStateBits(self, fx, bus, enabled);
        KartFx_DispatchGroupD_RingBurst(self, fx, bus, enabled);
        KartFx_DispatchGroupE_StateByte(self, fx, bus, enabled);
        break;
    }
}


const char *g_mutekiStarJointNames[3] = {
    "muteki_muteki_b_joint",
    "muteki_muteki_p_joint",
    "muteki_muteki_y_joint"
};
