#include "game/types/RaceContextSlot.h"
#include "game/MathLib.h"
#include "game/types/KartFxState.h"
#include "game/TerrainFlags.h"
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
#include "game/types/BazookaBlastCurve.h"
#include "game/singleton.h"

/* Shared effect parameter pool, addressed from one section base. */
#include "game/speed_curves.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/VfxSlot.h"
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

const float g_shieldCharacterScales[15] = {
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

const float g_tireMarkScales[15] = { 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 0.0f, 0.0f };
extern const char *g_mutekiStarJointNames[3];

/* .data: the curves and scales of the kart effects below, then the star
 * aura joint names. */
BazookaBlastCurve g_bazookaBlastCurves[3] = {
    { { 0.0f, 2.0f, 4.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 2.0f, 3.0f, 4.0f }, { 0.0f, 0.5f, 1.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 4.0f, 5.5f, 7.0f }, { 1.0f, 1.5f, 2.0f }, { 1.0f, 0.5f, 0.0f } }
};
FlameCurve g_subFlameCurves[2] = {
    { { 0.0f, 1.0f, 10.0f, 22.0f, 29.0f }, { 100.0f, 150.0f, 120.0f, 80.0f, 0.0f } },
    { { 0.0f, 5.0f, 10.0f, 40.0f, 54.0f }, { 60.0f, 80.0f, 100.0f, 50.0f, 30.0f } }
};
Vec g_kartTrailScale = { 1.0f, 0.6f, 1.0f };

static inline void KartFx_Release(DrawEffect **effect, int finished)
{
    if (*effect != 0) {
        (*effect)->finished = finished;
    }
    *effect = 0;
}

/* Releases the tyre mark slots as three pairs: each slot of the
 * flat tireMark array with the one two slots on. */
static inline void ReleaseTrailGroup(KartFxState *fx)
{
    int i;
    for (i = 0; i < 3; i++) {
        DrawEffect **pair = &fx->tireMark[0][i];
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

#include "game/DrawEffectFollowFx.h"

#include "game/Item.h"

#include "game/DrawEffectPool.h"

#include "game/types/math_fns.h"

extern void KartFx_ShieldTick(DrawEffect *effect);


#include "game/DrawEffectHitFx.h"

static inline void SetPosV(VfxSlot *slot, Vec v) { slot->SetPositionFromVec(v); }

#include "game/DrawEffectSmokeFx.h"


class clScreenEffect;

#include "game/TransitionEffect.h"


static inline void ResetShadow(DrawEffect *e) {
    if (e->work.flags[1]) teSingleton<clScreenEffect>::GetInstance()->SetQuadColor(SCREENFX_QUAD,
        0.0f, 0.0f, 0.0f, 0.0f);
    e->work.flags[1] = 0;
}

static inline int DecayTo(float *value, float step, float minimum) {
    *value -= step;
    if (*value < minimum) return 1;
    return 0;
}


static inline int Expired(DrawEffect *effect, float decay)
{
    effect->slot.alpha -= decay;
    if (effect->slot.alpha < 0.0f) return 1;
    return 0;
}

extern void KartFx_CreamTick(DrawEffect *effect);

static inline int Decay(float *value, float step) {
    *value -= step;
    if (*value < 0.0f) return 1;
    return 0;
}

extern void KartFx_KlaxonSparkTick(DrawEffect *effect);

extern void KartFx_KlaxonNoteTick(DrawEffect *effect);

static inline void GrowToLimit(float *value, float step, float limit) {
    float maximum = limit;
    float current = *value;
    *value = current + step;
    if (maximum < *value) *value = maximum;
}

extern void KartFx_KlaxonWaveSparkTick(DrawEffect *effect);

extern void KartFx_ElecSparkTick(DrawEffect *effect);

typedef struct DispatchFlames { unsigned char side[2]; } DispatchFlames;

extern void KartFx_SpinTick(DrawEffect *effect);

extern void KartFx_ElecAuraTick(DrawEffect *effect);

extern void KartFx_FireTick(DrawEffect *effect);

extern void KartFx_SmokePieceSpawnerTick(DrawEffect *effect);

extern void KartFx_TireCrashTick(DrawEffect *effect);

extern void KartFx_StarTick(DrawEffect *effect);

extern void KartFx_KlaxonWaveTick(DrawEffect *effect);

extern void KartFx_KlaxonNoteSpawner(DrawEffect *effect);

extern void KartFx_CreamSpawnerTick(DrawEffect *effect);

extern void KartFx_KartTintTick(DrawEffect *effect);

extern void KartFx_CurseTick(DrawEffect *effect);

extern void DrawEffect_Cb_Kakukaku_Spawner(DrawEffect *effect);

extern void DrawEffect_Cb_CurseSmoke_Spawner(DrawEffect *effect);

extern void DrawEffect_Cb_OilSplash(DrawEffect *effect);

extern void DrawEffect_Cb_GuruSwirl_Tick(DrawEffect *effect);

extern void DrawEffect_Cb_FreezeKart(DrawEffect *effect);

extern void DrawEffect_Cb_ItemSeal(DrawEffect *effect);

extern void DrawEffect_Cb_OnchiSound(DrawEffect *effect);

extern void DrawEffect_Cb_SmokePiece_Spawner(DrawEffect *effect);

typedef struct ShieldChildCursor { unsigned char preceding[0x10]; DrawEffect *child; } ShieldChildCursor;


static inline int ShieldCharacter(KartDriver *kart) {
    int c;
    if (!kart) return -1;
    if (kart->slot < RACESLOT_KART_FIRST || kart->slot > RACESLOT_KART_LAST) return -1;
    if (g_gameMode == GAMEMODE_VS) {
        if (PcbSlot_GetByIndex(kart->slot)->info.classes.bytes.kart < KART_ORIGINAL) return -1;
    } else {
        if (g_kartVariant < KART_ORIGINAL) return -1;
        if (g_cupId >= CUP_MR_CHALLENGE) return -1;
    }
    c=kart->chara;
    if (c<0 || c>=15) return -1;
    return c;
}

static inline int CharacterIndex(KartDriver *kart) {
    int index;
    if (!kart) return -1;
    if (kart->slot < RACESLOT_KART_FIRST || kart->slot > RACESLOT_KART_LAST) return -1;
    if (g_gameMode == GAMEMODE_VS) {
        if (PcbSlot_GetByIndex(kart->slot)->info.classes.bytes.kart < KART_ORIGINAL) return -1;
    } else {
        if (g_kartVariant < KART_ORIGINAL) return -1;
        if (g_cupId >= CUP_MR_CHALLENGE) return -1;
    }
    index = kart->chara;
    if (index < 0 || index >= 15) return -1;
    return index;
}

/* The driver's character for the per-character trail, drift spark and
 * star aura effects, or -1: only for slots 0-3 driving an original kart
 * (g_kartVariant, or in versus the PCB slot's kart class, >= KART_ORIGINAL)
 * outside the challenge cups, and only for characters 0-14. */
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
        if (PcbSlot_GetByIndex(slot)->info.classes.bytes.kart < KART_ORIGINAL) {
            return -1;
        }
    } else {
        if (g_kartVariant < KART_ORIGINAL) {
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
    return self->slot.state;
}

/* rear-wheel joint table {2, 3} */

/* Interpolates between keys i and i + 1 when t lies between them. */
static inline void FlameCurve_Segment(FlameCurve *curve, int i, float t, float *out)
{
    const FlameCurve *c = curve;
    if (c->keys[i] <= t && t < c->keys[i + 1]) {
        *out = (t - c->keys[i]) * ((c->values[i + 1] - c->values[i]) / (c->keys[i + 1] - c->keys[i])) + c->values[i];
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
            FlameCurve_Segment(curve, i, t, &height);
        }
    }
    return height;
}

#include "game/TireSprite.h"

struct Vec;

#include "game/types/mtx_fns.h"


void KartFx_TireMarkTick(DrawEffect *self);

/* The chain reaches its children, kart and flags (type, variant, visibility
 * check, colour = flags[0..3]) through &self->target. */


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
        if (PcbSlot_GetByIndex(ch)->info.classes.bytes.kart < KART_ORIGINAL) {
            return -1;
        }
    } else if (g_kartVariant < KART_ORIGINAL) {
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

/* KartFx_DispatchByTerrain: the kart effect controller (KartFxState)
 * spawns the smoke, tyre marks, boost spark, star and drift effects for
 * the terrain under the wheels (KartFxState::terrain). Aggregate resources remain external and are copied
 * once per loop iteration.
 */


/* These adjacent symbols are copied into a three-byte local aggregate. */


void KartFx_SmokeTick(DrawEffect *);

void KartFx_TireMarkTick(DrawEffect *);

void KartFx_SideWaterPairTick(DrawEffect *);

void KartFx_WaterRingWakeTick(DrawEffect *);

void KartFx_MudOrWaterTipTick(DrawEffect *);

void KartFx_MudTick(DrawEffect *);

void KartFx_GrassAheadTick(DrawEffect *);

void KartFx_GrassBehindTick(DrawEffect *);

void KartFx_DriftSparkTick(DrawEffect *);

void KartFx_DriftGlowTick(DrawEffect *);

void KartFx_DriftBlurTick(DrawEffect *);

#include "game/LUT_Trig.h"

typedef struct RingColor { float value[3]; } RingColor;

typedef struct RingOrder { int value[8]; } RingOrder;

void KartFx_LandSmokeTick(DrawEffect *);

void KartFx_WaterTipTick(DrawEffect *);

void KartFx_WaterRingTick(DrawEffect *);

extern void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self);


extern const float g_starAuraCharScales[];

static inline float ItemStarAura_GetPitch(KartDriver *driver)
{
    float pitch;

    if (driver == 0) {
        return 0.0f;
    }
    if (g_kartVariant < KART_ORIGINAL) {
        return 1.0f;
    }
    pitch = 0.0f;
    if (driver->chara == CHARA_WALUIGI) {
        pitch = -35.0f;
    }
    return pitch;
}

/* KartFx_DispatchDash: the flame tip, grain and bazooka blast
 * effects of the kart effect controller (KartFxState). The timer only enables the star variant; a zero timer does not clear it.
 */
void KartFx_TipFireTick(DrawEffect *);

void KartFx_TubuTick(DrawEffect *);

void KartFx_BazookaBlastTick(DrawEffect *);


#include "game/cLNormal3DWrap.h"
#include "game/SoundMgr_SE.h"
#include "game/types/teSingleton.h"
class clDrawManager;

void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self);

#include "game/clDrawManager.h"
#include "game/DrawEffectKartFx.h"
#include "game/types/SpriteSlot.h"

static inline void RenderIfUnmasked(VfxSlot *self)
{
    switch (self->flags & 2) {
    case 0: {
        Vec position;
        clDrawManager *manager;
        if (self->alpha <= 0.0f) return;
        self->slot->GetPosition(&position.x);
        manager = teSingleton<clDrawManager>::GetInstance();
        manager->AddSorted_DepthRange((void (*)(void *))EffectVfx_KartChild_SetRotQuatAndRender,
                                       self, position.x, position.y, position.z, 0.0f);
        break;
    }
    }
}

struct DrawEffect;
struct DrawEffect;
void KartFx_KyuusyuuTick(DrawEffect *self);
void DrawEffect_Cb_RefreshBand(DrawEffect *self);
void DrawEffect_Cb_Refresh(DrawEffect *self);
void DrawEffect_Cb_RefreshSpawner(DrawEffect *self);
void DrawEffect_Cb_MutekiStar_VfxA(DrawEffect *self);
void DrawEffect_Cb_MutekiStar_VfxB(DrawEffect *self);
void DrawEffect_Cb_ChangeSmoke(DrawEffect *self);
void KartFx_DispatchByStateBits(DrawEffect *owner, KartFxState *fx, ItemEffectBus *bus, int active);
void DrawEffect_Cb_SmokePiece_Spawner(DrawEffect *self);
void DrawEffect_Cb_OnchiSound(DrawEffect *self);
void DrawEffect_Cb_ItemSeal(DrawEffect *self);
void DrawEffect_Cb_FreezeKart(DrawEffect *self);
void DrawEffect_Cb_GuruSwirl_Tick(DrawEffect *self);
void DrawEffect_Cb_OilSplash(DrawEffect *self);
void DrawEffect_Cb_CurseSmoke(DrawEffect *self);
void DrawEffect_Cb_CurseSmoke_Spawner(DrawEffect *self);
void DrawEffect_Cb_Kakukaku_Spawner(DrawEffect *self);
void KartFx_CurseTick(DrawEffect *effect);
void KartFx_KartTintTick(DrawEffect *e);
void KartFx_CreamTick(DrawEffect *effect);
void KartFx_CreamSpawnerTick(DrawEffect *effect);
void KartFx_KlaxonSparkTick(DrawEffect *effect);
void KartFx_KlaxonNoteTick(DrawEffect *effect);
void KartFx_KlaxonNoteSpawner(DrawEffect *effect);
void KartFx_KlaxonWaveSparkTick(DrawEffect *effect);
void KartFx_KlaxonWaveNoteTick(DrawEffect *effect);
void KartFx_KlaxonWaveTick(DrawEffect *effect);
void KartFx_StarTick(DrawEffect *effect);
void KartFx_TireCrashTick(DrawEffect *effect);
void KartFx_SmokePieceTick(DrawEffect *effect);
void KartFx_SmokePieceSpawnerTick(DrawEffect *effect);
void KartFx_FireTick(DrawEffect *effect);
void KartFx_ElecSparkTick(DrawEffect *effect);
void KartFx_ElecAuraTick(DrawEffect *effect);
void KartFx_SpinTick(DrawEffect *effect);
void KartFx_DispatchGroupA(DrawEffect *owner, KartFxState *payload, ItemEffectBus *motion, int enabled);
void KartFx_DashLineTick(DrawEffect *effect);
void KartFx_SwingTick(DrawEffect *effect);
void KartFx_ShieldTick(DrawEffect *e);
void KartFx_DriftBlurTick(DrawEffect *effect);
void KartFx_DriftGlowTick(DrawEffect *self);
void KartFx_DriftSparkTick(DrawEffect *self);
void KartFx_GrassBehindTick(DrawEffect *self);
void KartFx_GrassAheadTick(DrawEffect *self);
void KartFx_MudTick(DrawEffect *self);
void KartFx_MudOrWaterTipTick(DrawEffect *self);
void KartFx_WaterRingWakeTick(DrawEffect *self);
void KartFx_SideWaterTick(DrawEffect *self);
void KartFx_SideWaterPairTick(DrawEffect *self);
void KartFx_TireMarkTick(DrawEffect *self);
void KartFx_SmokeTick(DrawEffect *self);
void KartFx_DispatchByTerrain(DrawEffect *owner, KartFxState *payload, ItemEffectBus *motion, int enabled);
void KartFx_WaterRingTick(DrawEffect *self);
void KartFx_WaterTipTick(DrawEffect *self);
void KartFx_LandSmokeTick(DrawEffect *self);
void KartFx_DispatchLanding(DrawEffect *owner, KartFxState *payload, ItemEffectBus *motion, int enabled);
void KartFx_BazookaBlastTick(DrawEffect *self);
void KartFx_TubuTick(DrawEffect *self);
void KartFx_TipFireTick(DrawEffect *self);
void KartFx_DispatchDash(DrawEffect *owner, KartFxState *payload, ItemEffectBus *motion, int enabled);
void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self);
void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self);

void EffectVfx_KartChild_SetRotQuatAndRender(VfxSlot *self)
{
    cLNormal3DWrap_Slot *slot = self->slot;
    slot->SetColor(self->color.x, self->color.y, self->color.z, self->alpha);
    slot->Render();
}

/* Draw hook of a VfxSlot attached to a kart child: queue it for sorted
 * drawing unless it is hidden. */
void EffectVfx_KartChildAttached_RenderHook(VfxSlot *self)
{
    if (!self->slot) return;
    if (!self->visible) return;
    RenderIfUnmasked(self);
}

/* While dashFx is on (KartVisual::SetDashFx: a speed boost, a warp run, a
 * short pulse after a coin): two flame tips at the hands; on the frame it turns
 * on also grains (ef_ch_a_02_tubu.dat) on both sides and the two bazooka
 * blasts, those two not for a remote kart in versus mode. */
void KartFx_DispatchDash(DrawEffect *owner, KartFxState *payload, ItemEffectBus *motion, int enabled) {
    int edge = 0;
    if (payload->previousDashFx == 0 && payload->dashFx != 0) edge = 1;
    payload->previousDashFx = payload->dashFx;
    if (payload->timer != 0) --payload->timer;
    if (enabled && payload->dashFx) {
        { int i; for (i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_TipFireTick);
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
                    DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_TubuTick);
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
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_BazookaBlastTick);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->work.driver = payload->kart;
            }
        } }
    }
}

/* KartFx_TipFireTick (0x800C2124): a flame tip (resource 0x72 [eff_tip_fire.dat]) at
 * a kart hand joint; its size comes from a per-character table and it
 * fades out once its timer runs out. */

void KartFx_TipFireTick(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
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

        self->slot.BindResourceEx(FXMODEL_TIP_FIRE, 0);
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
        Mtx44_TransformVec3(&self->vel, root, self->vel);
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
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* KartFx_TubuTick (0x800C1BAC): grains (resource 0x83
 * [ef_ch_a_02_tubu.dat]) from a kart hand joint. Normal grains fly out in a random cone
 * and fall; the 0x190 variant flies toward the camera. The sprite is
 * rotated to face its screen-space velocity. */

void KartFx_TubuTick(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    Vec trans;
    Vec a;
    Vec b;
    Vec pos;

    if (self->variant == 0) {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->work.driver, 0xA));
    } else {
        Mtx_TransposeToMtx44(root, KartDriver_GetJointByIdx(self->work.driver, 0xB));
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case 0:
        self->slot.BindResourceEx(FXMODEL_CH_A_02_TUBU, 0);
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
            Mtx44_TransformVec3(&self->vel, root, self->vel);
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
                self->Free();
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    self->vel.y -= 0.015f;
    Vec3_Add_DestFirst(&self->pos, &trans, &self->work.offset);
    Mtx44_Inverse_GaussJordan(inv, g_drawEffectCamera.world);
    Mtx44_TransformVec3(&a, inv, self->pos);
    Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
    Mtx44_TransformVec3(&b, inv, b);
    Vec3_Subtract_DestFirst(&a, &b, &a);
    self->rot.z = atan2f(a.x, a.y);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetRotationZ(2.0f * self->rot.z);
    self->slot.SetScaleVec3(self->scale, self->scale, self->scale);
    if (self->work.flags[0]) {
        if (self->work.driver->effectsEnabled == 0) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
    DrawEffect_TickTimers(self->work.timers);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* KartFx_BazookaBlastTick (0x800C1860): a bazooka blast made of three
 * child effects (resources 0x5C-0x5E [bazooka_exp_l/_s, bazooka_flash]) pinned to a kart hand joint; each
 * child's scale/alpha follow a 3-key curve over the timer. */

void KartFx_BazookaBlastTick(DrawEffect *self)
{
    DrawEffectWork *ext;
    BazookaBlastCurve *curve;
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
                    ext->children[i]->slot.BindResourceEx(FXMODEL_BAZOOKA_FLASH, 0);
                    break;
                case 1:
                    ext->children[i]->slot.BindResourceEx(FXMODEL_BAZOOKA_EXP_S, 0);
                    break;
                case 2:
                    ext->children[i]->slot.BindResourceEx(FXMODEL_BAZOOKA_EXP_L, 0);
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
        ext->children[0]->Free();
        ext->children[1]->Free();
        ext->children[2]->Free();
        ext->children[0] = 0;
        ext->children[1] = 0;
        ext->children[2] = 0;
        self->Free();
        return;
    }

    if (self->variant == 0) {
        Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(ext->driver, 0xA));
    } else {
        Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(ext->driver, 0xB));
    }
    if (Kart_IsFirstPersonViewer(ext->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    for (i = 0; i < 3; i++) {
        if (ext->children[i] != 0) {

            Vec3_Copy(&ext->children[i]->pos, &self->pos);
            curve = &g_bazookaBlastCurves[i];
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
            ext->children[i]->slot.SetPositionFromVec(ext->children[i]->pos);
            ext->children[i]->slot.SetScaleUniform(ext->children[i]->scale);
        }
    }
}

/* KartFx_DispatchLanding: the kart effect controller (KartFxState) on a
 * landing. pendingTireStrength comes from KartVisual::ResumeTireEffect (car.cpp
 * passes 2.3 x air time after a hop); at half of it 0.1 or more both wheels on
 * the same terrain give a ring of smoke puffs (road, sand, mud) or water drops
 * and a water ring (water). Local declaration order preserves the target stack
 * layout. */

void KartFx_DispatchLanding(DrawEffect *owner, KartFxState *payload, ItemEffectBus *motion, int enabled) {
    Vec position;
    float base[4][4];
    signed char kind;
    float strength = payload->pendingTireStrength;
    strength *= 0.5f;
    payload->pendingTireStrength = 0.0f;
    if (strength < 0.1f) return;
    kind = 0;
    if (payload->terrain[0] == payload->terrain[1]) kind = payload->terrain[0];
    Mtx_TransposeToMtx44(base, payload->kart->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&position, base);
    switch (kind) {
    case TERRAIN_ROAD: case TERRAIN_SAND: case TERRAIN_MUD:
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
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_LandSmokeTick);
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
    case TERRAIN_WATER_SPLASH:
        if (enabled) {
            float angle = 0.0f;
            { int i; for (i = 0; i < 24; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_WaterTipTick);
                if (effect) {
                    effect->work.driver = payload->kart;
                    effect->work.turn.yaw = angle;
                }
                angle = BuildOrientationFromYaw(0.26179934f + angle);
            } }
        }
        if (g_cupId != CUP_DN && enabled) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_WaterRingTick);
            if (effect) effect->work.driver = payload->kart;
        }
        break;
    }
}

/* KartFx_LandSmokeTick (0x800C0F80): a smoke puff (resource
 * 0x1C [land_smoke.dat]) thrown out from the kart at a jittered yaw. The sprite faces its
 * screen-space velocity and spins while it flies and fades. */

void KartFx_LandSmokeTick(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec dir;
    Vec a;
    Vec b;
    Vec d;
    Vec side;
    Vec pos;

    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&trans, root);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        float yaw;
        float (*view)[4];

        self->slot.BindResourceEx(FXMODEL_LAND_SMOKE, 0);
        switch (self->variant) {
        case TERRAIN_ROAD:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 1.0f);
            break;
        case TERRAIN_SAND:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 0.9f);
            break;
        case TERRAIN_MUD:
            Vec3_Set(&self->slot.color, 0.7f, 0.6f, 0.3f);
            break;
        }
        yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-5.0f, 5.0f) + self->work.driftRing.yaw);
        Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&dir, &dir, yaw);
        Mtx44_TransformVec3(&dir, root, dir);
        Vec3_Subtract_DestFirst(&dir, &dir, &trans);
        Vec3_Scale(!self->work.flags[0] ? Rand_RangeFloat(4.0f, 5.5f) : Rand_RangeFloat(5.5f, 7.5f), &self->work.offset, &dir);
        Vec3_Add_DestFirst(&self->pos, &trans, &self->work.offset);
        Vec3_Scale(Rand_RangeFloat(0.9f, 1.1f), &self->vel, &dir);
        view = g_drawEffectCamera.view;
        Mtx44_TransformVec3(&a, view, self->pos);
        Vec3_Add_DestFirst(&b, &self->pos, &self->vel);
        Mtx44_TransformVec3(&b, view, b);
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
        Mtx44_TransformVec3(&side, root, side);
        Vec3_Subtract_DestFirst(&side, &side, &trans);
        self->work.driftRing.spin = side.x * self->vel.z - side.z * self->vel.x > 0.0f ? 0.02f : -0.02f;
        self->work.driftRing.squash = fabsf(LUTTrig_SinRad(self->work.driftRing.spin));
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
            self->Free();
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
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetRotationZ(self->rot.z);
        self->slot.SetScaleVec3(self->scale, self->scale, self->scale);
        if (Kart_IsFirstPersonViewer(self->work.driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    } else {
        self->slot.visible = 0;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* KartFx_WaterTipTick (0x800C0C7C): a water drop
 * (resource 0x84 [eff_tip_water1.dat]/0x85) placed behind the kart around yaw +0x150, thrown
 * upward/backward in kart space; it rides with the kart, sinks and fades
 * after 10 frames. */

void KartFx_WaterTipTick(DrawEffect *self)
{
    float kart[4][4];
    Vec origin;
    float yaw;

    Mtx_TransposeToMtx44(kart, self->work.driver->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (Rand_RangeIntMax(16) % 2) {
            self->slot.BindResourceEx(FXMODEL_TIP_WATER1, 0);
        } else {
            self->slot.BindResourceEx(FXMODEL_TIP_WATER2, 0);
        }
        yaw = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-5.0f, 5.0f) + self->work.turn.yaw);
        Vec3_Set(&self->work.offset, 0.0f, 2.0f, Rand_RangeFloat(7.0f, 9.0f));
        Vec2_RotateY(&self->work.offset, &self->work.offset, yaw);
        Mtx44_TransformVec3(&self->work.offset, kart, self->work.offset);
        Vec3_Subtract_DestFirst(&self->work.offset, &self->work.offset, &origin);
        Vec3_Set(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-45.0f, -20.0f));
        Vec2_RotateY(&self->vel, &self->vel, yaw);
        Mtx44_TransformVec3(&self->vel, kart, self->vel);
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
            self->Free();
            return;
        }
    }
    self->vel.y -= 0.09f;
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &origin, &self->work.offset);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void KartFx_WaterRingTick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_PLATE_WATERRING);
        self->slot.SetMatrixSourceEnabled(1);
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
        self->Free();
        return;
    }
    self->work.swell.grow += self->work.swell.rate;
    self->scale = self->work.swell.base * self->work.swell.grow;
    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    Matrix4_Identity(local);
    Mtx44_Scale_Uniform(self->scale, local, local);
    Matrix4_PreMultiplyTranslation(0.0f, 2.0f, 0.0f, local, local);
    Matrix4_Multiply(root, local, root);
    Mtx_TransposeFromMtx44(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void KartFx_DispatchByTerrain(DrawEffect *owner, KartFxState *payload,
                                    ItemEffectBus *motion, int enabled) {
    if (enabled) {
        { int i; for (i = 0; i < 2; ++i) {
            StatePair kinds = { { TERRAIN_MUD, TERRAIN_SAND } };
            if (payload->terrain[0] == kinds.value[i] &&
                payload->terrain[1] == kinds.value[i] &&
                payload->tireStrength < 0.5f &&
                2.0f <= payload->speed && !payload->smokeCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_SmokeTick);
                if (effect) {
                    Mtx44_GetTranslation_RowMajor(&effect->pos,
                        payload->kart->GetKartRootMtx());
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
            signed char kinds[3] = { TERRAIN_ROAD, TERRAIN_MUD, TERRAIN_SAND };
            if (payload->terrain[side] == kinds[kind] &&
                payload->kart->effectsEnabled &&
                (kind != 0 || 0.1f <= payload->tireStrength) &&
                payload->tireStrength < 0.5f) {
                if (!payload->tireMark[kind][side]) {
                    payload->tireMark[kind][side] = DrawEffect_SpawnDirect(KartFx_TireMarkTick);
                    if (payload->tireMark[kind][side]) {
                        payload->tireMark[kind][side]->work.driver = payload->kart;
                        Vec3_Copy(&payload->tireMark[kind][side]->vel, &payload->travel);
                        payload->tireMark[kind][side]->variant = (unsigned char)side;
                        payload->tireMark[kind][side]->work.flags[1] = payload->terrain[side];
                    }
                }
            } else if (payload->tireMark[kind][side]) {
                if (payload->terrain[side] != kinds[kind])
                    payload->tireMark[kind][side]->finished = 1;
                else payload->tireMark[kind][side]->finished = 2;
                payload->tireMark[kind][side] = 0;
            }
        } }
    } }
    if (enabled && payload->terrain[0] == TERRAIN_WATER_SPLASH && payload->terrain[1] == TERRAIN_WATER_SPLASH && !payload->sideWater) {
        payload->sideWater = DrawEffect_SpawnDirect(KartFx_SideWaterPairTick);
        if (payload->sideWater) {
            payload->sideWater->work.driver = payload->kart;
            payload->sideWater->work.children[0] = owner;
        }
    }
    if (enabled && (motion->mask & ITEMFX_AMA_GUMO) != 0 &&
        2.0f <= payload->speed && !payload->hitCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_WaterRingWakeTick);
        if (effect) effect->work.driver = payload->kart;
        payload->hitCooldown = 5;
    }
    if (payload->hitCooldown) --payload->hitCooldown;
    if (enabled) {
        StatePair state;
        state.value[0] = payload->terrain[0];
        state.value[1] = payload->terrain[1];
        if ((motion->mask & ITEMFX_AMA_GUMO) != 0) {
            state.value[0] = TERRAIN_WATER_SPLASH;
            state.value[1] = TERRAIN_WATER_SPLASH;
        }
        { int kind; for (kind = 0; kind < 2; ++kind) {
            { int side; for (side = 0; side < 2; ++side) {
                StatePair kinds = { { TERRAIN_WATER_SPLASH, TERRAIN_MUD_SPLASH } };
                if (state.value[side] == kinds.value[kind] && 2.0f <= payload->speed) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_MudOrWaterTipTick);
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
            if (payload->terrain[side] == TERRAIN_MUD_SPLASH && 2.0f <= payload->speed && !payload->mudCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_MudTick);
                if (effect) {
                    effect->variant = (unsigned char)side;
                    effect->work.driver = payload->kart;
                }
                payload->mudCooldown = 3;
            }
        } }
    }
    if (payload->mudCooldown) --payload->mudCooldown;
    if (enabled && payload->terrain[0] == TERRAIN_GRASS && payload->terrain[1] == TERRAIN_GRASS && !payload->grassAhead) {
        payload->grassAhead = DrawEffect_SpawnDirect(KartFx_GrassAheadTick);
        if (payload->grassAhead) {
            payload->grassAhead->work.driver = payload->kart;
            payload->grassAhead->work.children[0] = owner;
        }
    }
    if (enabled && payload->terrain[0] == TERRAIN_GRASS && payload->terrain[1] == TERRAIN_GRASS &&
        2.0f < payload->speed && !payload->starCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_GrassBehindTick);
        if (effect) effect->work.driver = payload->kart;
        payload->starCooldown = 15;
    }
    if (payload->starCooldown) --payload->starCooldown;
    if (0.1f <= payload->tireStrength) {
        payload->driftGrowth += 0.05f;
        if (1.0f < payload->driftGrowth) payload->driftGrowth = 1.0f;
    } else payload->driftGrowth = 0.0f;
    if (enabled && 0.1f <= payload->tireStrength && !payload->driftCooldown) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_DriftSparkTick);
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
    if (enabled && 0.1f <= payload->tireStrength && !payload->driftGlow) {
        payload->driftGlow = DrawEffect_SpawnDirect(KartFx_DriftGlowTick);
        if (payload->driftGlow) {
            payload->driftGlow->work.driver = payload->kart;
            payload->driftGlow->work.children[0] = owner;
        }
    }
    if (0.5f <= payload->tireStrength) {
        payload->exhaustGrowth += 0.05f;
        if (1.0f < payload->exhaustGrowth) payload->exhaustGrowth = 1.0f;
    } else {
        payload->exhaustGrowth -= 0.05f;
        if (payload->exhaustGrowth < 0.0) payload->exhaustGrowth = 0.0f;
    }
    if (enabled && payload->exhaustGrowth) {
        { int side; for (side = 0; side < 2; ++side) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_DriftBlurTick);
            if (effect) {
                effect->variant = (unsigned char)side;
                effect->work.driver = payload->kart;
                effect->work.ray.strength = payload->exhaustGrowth;
            }
        } }
    }
}

/* KartFx_SmokeTick (0x800C0004): a smoke puff (resource 0x6D [eff_smoke_normal_w.dat])
 * spawned at a jittered point behind the kart; it fades in, follows the
 * kart with growing slack, then grows and fades out. */

const Vec g_smokeSparkOffset = { 0.0f, 0.0f, -10.0f };
const Vec g_unusedOffsetLeft = { -2.0f, 0.0f, 0.0f };
const Vec g_unusedOffsetRight = { 2.0f, 0.0f, 0.0f };

void KartFx_SmokeTick(DrawEffect *self)
{
    float root[4][4];
    Vec kartPos;
    Vec diff;
    Vec pos;

    if (self->work.driver != 0) {
        Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
        Mtx44_TransformVec3(&kartPos, root, g_smokeSparkOffset);
    }

    switch (self->state) {
    case 0:
        self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
        switch (self->work.flags[0]) {
        case TERRAIN_ROAD:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 1.0f);
            break;
        case TERRAIN_SAND:
            Vec3_Set(&self->slot.color, 1.0f, 1.0f, 0.9f);
            break;
        case TERRAIN_MUD:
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
            self->Free();
            return;
        }
        break;
    }

    if (self->work.driver != 0) {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->work.offset, &kartPos);
        len = Vec3_Magnitude(&diff);
        if (len && self->work.smokeSpark.reach < len) {
            Vec3_Scale(1.0f / len * self->work.smokeSpark.reach, &diff, &diff);
            Vec3_Add_DestFirst(&self->work.offset, &kartPos, &diff);
        }
        Vec3_Add_DestFirst(&self->pos, &self->work.offset, &self->work.origin);
        self->work.smokeSpark.reach += 1.0f;
    }

    self->scale = self->work.smokeSpark.grow * self->work.smokeSpark.size;
    if ((int)(unsigned char)self->work.flags[0] != TERRAIN_MUD) {
        self->slot.alpha = 0.5f * self->work.smokeSpark.alpha;
    } else if (self->work.driver == 0) {
        self->slot.alpha = 0.8f * self->work.smokeSpark.alpha;
    } else {
        self->slot.alpha = 0.8f * self->work.smokeSpark.alpha;
    }
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
}

/* KartFx_TireMarkTick (0x800BF5B0): a tyre mark, a chain of six
 * ribbon segments (drawn with TireSprite_Queue, the texture picked by the
 * terrain in flags[1]) that trails a wheel. The head effect (index 0) follows
 * the joint, spawns five child segments and, whenever it has moved far
 * enough, shifts every segment's pose one link down the chain; each
 * segment rebuilds its billboard matrix and the two end points the
 * ribbon renderer joins. Command 1 detaches the children, command 2
 * fades the chain out.
 */

void KartFx_TireMarkTick(DrawEffect *self)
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
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(c->driver, 6));
            break;
        case 1:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(c->driver, 7));
            break;
        case 2:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(c->driver, 4));
            break;
        case 3:
            Mtx_TransposeToMtx44(m, KartDriver_GetJointByIdx(c->driver, 5));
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
        case TERRAIN_ROAD:
            self->slot.flags = 0;
            break;
        case TERRAIN_MUD:
            self->slot.flags = 2;
            break;
        case TERRAIN_SAND:
            self->slot.flags = 4;
            break;
        default:
            self->slot.flags = 0;
            break;
        }
        if (c->flags[0] == 5) {
            self->slot.flags++;
        }
        self->slot.draw = (void (*)(VfxSlot *))TireSprite_Queue;
        self->slot.alpha = 0.8f;
        self->slot.visible = 0;
        c->flags[2] = 0;
        if (c->flags[0] == 0) {
            Vec3_Copy(&c->offset, &pos);
            for (i = 0; i < 5; i++) {
                c->children[i] = DrawEffect_SpawnDirect(KartFx_TireMarkTick);
                if (c->children[i] != 0) {
                    c->children[i]->work.flags[0] = i + 1;
                    c->children[i]->work.flags[1] = c->flags[1];
                    c->children[i]->work.driver = c->driver;
                }
            }
        }
        idx = Chain_GetColorIndex(c->driver);
        if (idx < 0) {
            c->flags[3] = 2;
        } else {
            c->flags[3] = (int)g_tireMarkScales[idx];
        }
        self->state++;
    }
    case 1:
        if (c->flags[0] == 0) {
            if (6.0f < Vec3_DistanceSqrt(&pos, &c->offset)) {
                for (i = 4; i >= 1; i--) {
                    DrawEffect *cur = c->children[i];
                    if (cur != 0 && c->children[i - 1] != 0) {
                        Vec3_Copy(&cur->pos, &c->children[i - 1]->pos);
                        Vec3_Copy(&c->children[i]->rot, &c->children[i - 1]->rot);
                        c->children[i]->scale = c->children[i - 1]->scale;
                        c->children[i]->work.flags[2] = c->children[i - 1]->work.flags[2];
                    }
                }
                if (c->children[0] != 0) {
                    Vec3_Subtract_DestFirst(&d, &pos, &c->offset);
                    Vec3_Copy(&c->children[0]->pos, &pos);
                    c->children[0]->rot.x = Vec3_ToPitch(&d);
                    c->children[0]->rot.y = Vec3_ToYaw(&d);
                    c->children[0]->rot.z = Item_ProbeLateralGroundPitch(c->children[0]->pos,
                                                                         c->children[0]->rot.y, 2.0f,
                                                                         1.0f);
                    c->children[0]->scale = Vec3_Magnitude(&d);
                    c->children[0]->work.flags[2] = 1;
                }
                for (i = 0; i < 5; i++) {
                    if (c->children[i] != 0) {
                        Vec3_Copy(&c->children[i]->slot.fixedPos, &pos);
                    }
                    Chain_BuildMatrix(c->children[i], mc);
                    Chain_UpdateEnds(c->children[i]);
                }
                for (i = 4; i > 0; i--) {
                    Chain_Link(c->children[i], c->children[i - 1]);
                    if (c->children[i] != 0 && c->children[i - 1] != 0) {
                        if (c->children[i]->work.flags[2] == 0) {
                            c->children[i - 1]->slot.flags |= 1;
                        } else {
                            *(signed char *)&c->children[i - 1]->slot.flags &= ~1;  /* read as signed here (clrrwi) */
                        }
                    }
                }
                Vec3_Copy(&c->offset, &pos);
            }
            Vec3_Copy(&self->pos, &pos);
            Vec3_Subtract_DestFirst(&self->vel, &self->pos, &c->offset);
            self->scale = Vec3_Magnitude(&self->vel);
            self->rot.x = Vec3_ToPitch(&self->vel);
            self->rot.y = Vec3_ToYaw(&self->vel);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, self->rot.y, 2.0f,
                                                         1.0f);
            Chain_BuildMatrix(self, ms);
            Chain_UpdateEnds(self);
            Chain_Link(c->children[0], self);
            Vec3_Copy(&self->slot.fixedPos, &pos);
        }
        if (self->finished == 1) {
            if (c->flags[0] == 0) {
                for (i = 0; i < 5; i++) {
                    if (c->children[i] != 0) {
                        c->children[i]->finished = 1;
                    }
                    c->children[i] = 0;
                }
            }
            self->state++;
            return;
        }
        if (self->finished == 2) {
            self->slot.alpha -= 0.02f;
            for (i = 0; i < 5; i++) {
                if (c->children[i] != 0) {
                    c->children[i]->slot.alpha = self->slot.alpha;
                }
            }
            if (self->slot.alpha < 0.0f) {
                for (i = 0; i < 5; i++) {
                    if (c->children[i] != 0) {
                        c->children[i]->Free();
                    }
                    c->children[i] = 0;
                }
                self->Free();
                return;
            }
        }
        break;
    case 2:
        self->slot.alpha -= 0.01f;
        if (self->slot.alpha < 0.0f) {
            self->Free();
            return;
        }
        break;
    }

    if (c->flags[2]) {
        if (c->driver->effectsEnabled == 0) {
            self->slot.visible = 0;
        } else if (Kart_IsFirstPersonViewer(c->driver)) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
}

/* children[0] is the effect both flames follow; [1] and [2] are the flames. */
void KartFx_SideWaterPairTick(DrawEffect *self)
{
    DrawEffectWork *links = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 2; i++) {
            links->children[i + 1] = DrawEffect_SpawnDirect(KartFx_SideWaterTick);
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
        links->children[1]->Free();
        links->children[2]->Free();
        links->children[1] = 0;
        links->children[2] = 0;
        self->Free();
    }
}

/* KartFx_SideWaterTick (0x800BF174): side water splash (resource 0x1D
 * [sidewater_in.dat] or 0x1E [sidewater_out.dat]) on the kart root while the linked item is in state 4. Its height
 * follows a 5-key piecewise-linear curve over the frame counter.
 * The segment loop is unrolled by the compiler and the curve is passed as an
 * expression (regalloc_patterns 62). */

void KartFx_SideWaterTick(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];
    DrawEffect *controller;  /* the kart effect controller (KartFx_MasterTick) */
    int active;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->variant == 0) {
            self->slot.BindResource(FXMODEL_SIDEWATER_IN);
        } else {
            self->slot.BindResource(FXMODEL_SIDEWATER_OUT);
        }
        self->slot.SetMatrixSourceEnabled(1);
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
    if (controller != 0 && KartFx_StateOf(controller)->terrain[0] == TERRAIN_WATER_SPLASH &&
        KartFx_StateOf(controller)->terrain[1] == TERRAIN_WATER_SPLASH && 2.0f <= KartFx_StateOf(controller)->speed) {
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
        if (Kart_IsFirstPersonViewer(self->work.driver)) {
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
        Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
        Matrix4_Identity(scale);
        Mtx44_Scale_PerAxis(scale, scale, 1.0f, height * self->work.flame.height, 1.0f);
        Matrix4_Multiply(root, scale, root);
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

/* KartFx_WaterRingWakeTick (0x800BEF18): a water ring (resource 0x86 [eff_plate_waterring.dat])
 * thrown backward in kart space; it grows by a random rate while it fades
 * and is drawn through an explicit model matrix offset 5 units up. */

void KartFx_WaterRingWakeTick(DrawEffect *self)
{
    float m[4][4];
    float t[4][4];
    float kart[4][4];
    Vec origin;

    Mtx_TransposeToMtx44(kart, self->work.driver->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&origin, kart);
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_PLATE_WATERRING);
        self->slot.SetMatrixSourceEnabled(1);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&self->vel, &self->vel, 3.141592f);
        Mtx44_TransformVec3(&self->vel, kart, self->vel);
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

    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* KartFx_MudOrWaterTipTick (0x800BE8E4): mud (resources 0x13/0x14
 * [doro_l/_s.dat]) or, for the type-4 variant, water drops (0x84/0x85)
 * thrown from a wheel joint. They burst out, slow down, drop and fade. */

void KartFx_MudOrWaterTipTick(DrawEffect *self)
{
    int i;
    float root[4][4];
    Vec joint;
    Vec trans;
    Vec dir;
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

        if ((int)(unsigned char)self->work.flags[0] == TERRAIN_WATER_SPLASH) {
            if (Rand_RangeIntMax(0x10) % 2 != 0) {
                self->slot.BindResourceEx(FXMODEL_TIP_WATER1, 0);
            } else {
                self->slot.BindResourceEx(FXMODEL_TIP_WATER2, 0);
            }
        } else {
            if (Rand_RangeIntMax(0x10) % 2 != 0) {
                self->slot.BindResourceEx(FXMODEL_DORO_S, 0);
            } else {
                self->slot.BindResourceEx(FXMODEL_DORO_L, 0);
            }
        }
        if ((int)(unsigned char)self->work.flags[0] == TERRAIN_WATER_SPLASH) {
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
        Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
        Mtx44_GetTranslation_ColMajor(&trans, root);
        yaw = Mtx44_GetYawOfPosZ(root);
        if ((int)(unsigned char)self->work.flags[0] == TERRAIN_WATER_SPLASH) {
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
        Mtx44_TransformVec3(&dir, root, dir);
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
                self->Free();
                return;
            }
        }
        break;
    }

    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Vec3_Add_DestFirst(&self->pos, &joint, &self->work.offset);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.spark.spin);
    self->scale = self->work.spark.size * self->work.spark.life;
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    for (i = 0; i < 4; i++) {
        DrawEffect_TickTimer(&self->work.timers[i]);
    }
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* KartFx_MudTick (0x800BE5A0): a mud clod
 * (resource 0x13 [doro_l.dat] or 0x14) spinning around one of the kart's rear joints. */

void KartFx_MudTick(DrawEffect *self)
{
    Vec trans;
    Vec joint;
    Vec pos;
    float root[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (Rand_RangeIntMax(0x10) % 16 != 0) {
            self->slot.BindResourceEx(FXMODEL_DORO_S, 0);
        } else {
            self->slot.BindResourceEx(FXMODEL_DORO_L, 0);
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
            self->Free();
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
    Vec3_Scale(self->work.driver->GetBoostFxSizeFactor(), &self->pos, &self->pos);
    Vec2_RotateX(&self->pos, &self->pos, self->work.orbit.angle);
    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    Mtx44_TransformVec3(&self->pos, root, self->pos);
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
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* KartFx_GrassAheadTick (0x800BE3A0): grass thrown ahead (resource 0xF
 * [grass_ahead.dat])
 * on the kart root, turned 180 degrees about Y. It fades in while the
 * linked item is in state 6 and plays faster with the item's speed. */

void KartFx_GrassAheadTick(DrawEffect *self)
{
    float root[4][4];
    float rot[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_GRASS_AHEAD);
        self->slot.SetMatrixSourceEnabled(1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        self->Free();
        return;
    }

    if (self->work.children[0] != 0) {
        float speed;
        if (KartFx_StateOf(self->work.children[0])->terrain[0] == TERRAIN_GRASS ||
            KartFx_StateOf(self->work.children[0])->terrain[1] == TERRAIN_GRASS) {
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
        speed = Vec3_Magnitude(&KartFx_StateOf(self->work.children[0])->travel) / 3.0f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        if (3.0f < speed) {
            speed = 3.0f;
        }
        self->slot.SetAnimSpeed(speed);
    }

    if (self->slot.alpha < 0.0f) {
        self->slot.visible = 0;
    } else if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    if (self->slot.visible && self->work.driver != 0) {
        Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
        Matrix4_Identity(rot);
        Matrix4_PreMultiplyRotY(3.141592f, rot, rot);
        Matrix4_Multiply(root, rot, root);
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
}

void KartFx_GrassBehindTick(DrawEffect *self)
{
    float root[4][4];
    float local[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_GRASS_BEHIND);
        self->slot.SetMatrixSourceEnabled(1);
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
        self->Free();
        return;
    }
    if (self->work.driver != 0) {
        float x;
        float y;
        float z;

        Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
        x = 5.0f * self->work.offset.x;
        y = self->work.offset.y;
        z = self->work.offset.z - 12.0f;
        Matrix4_Identity(local);
        Matrix4_PreMultiplyTranslation(x, y, z, local, local);
        Matrix4_Multiply(root, local, root);
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* KartFx_DriftSparkTick (0x800BDD74): drift spark flare (resource 9)
 * at a rear wheel joint on the outer side of the slide. It pulses with a
 * sine over its short life and is aimed outward from the kart. */

void KartFx_DriftSparkTick(DrawEffect *self)
{
    float root[4][4];
    Vec slide;
    Vec trans;
    Vec joint;
    Vec pos;
    Vec dir;
    Vec rot;
    float sx;
    float yaw;
    float size;

    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_DRIFT_SPARK);
        Vec2_RotateY(&slide, &self->vel, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            self->work.flags[0] = 1;
        } else {
            self->work.flags[0] = 0;
        }
        if (KartFx_GetCharacter(self->work.driver) >= 0) {
            self->slot.color = g_driftSparkColor;
        }
        self->work.streak.t = 0.0f;
        self->work.streak.height = 0.5f * self->scale + 0.5f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->work.streak.t += 0.1f;
    if (1.0f < self->work.streak.t) {
        self->Free();
        return;
    }

    self->scale = 0.4f * self->work.driver->GetBoostFxSizeFactor();
    sx = self->scale;
    {
        float s = sinf(3.141592f * self->work.streak.t);
        float sy = self->work.streak.height * (4.0f * (self->scale * ((1.0f + s) / 2.0f)));
        if (self->variant != 0) {
            sy *= 0.5f;
        }
        self->slot.SetScaleVec3(sx, sy, self->scale);
    }
    yaw = 0.017453289f * (45.0f * self->work.streak.t + 135.0f);
    if (self->work.flags[0]) {
        yaw *= -1.0f;
    }
    size = 2.2f * self->work.driver->GetBoostFxSizeFactor();
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (!self->work.flags[0]) {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 6));
    } else {
        Mtx44_GetTranslation_RowMajor(&joint, KartDriver_GetJointByIdx(self->work.driver, 7));
    }
    Vec3_Set(&pos, 0.0f, 0.0f, 1.5f * size);
    Vec2_RotateY(&pos, &pos, yaw);
    Mtx44_TransformVec3(&pos, root, pos);
    Vec3_Subtract_DestFirst(&pos, &pos, &trans);
    Vec3_Add_DestFirst(&pos, &pos, &joint);
    Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
    Vec2_RotateX(&dir, &dir, 0.5235987f);
    Vec2_RotateY(&dir, &dir, yaw);
    Mtx44_TransformVec3(&dir, root, dir);
    Vec3_Subtract_DestFirst(&dir, &dir, &trans);
    rot.x = Vec3_ToPitch(&dir);
    rot.y = Vec3_ToYaw(&dir);
    rot.z = 0.0f;
    Vec3_Copy(&self->pos, &pos);
    Vec3_Copy(&self->rot, &rot);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetRotationXYZFromVec(self->rot);
    self->slot.alpha = 1.0f;
    DrawEffect_TickTimers(self->work.timers);
}

/* KartFxExhaustRay + KartFx_DriftGlowTick (0x800BD1BC..0x800BDD74).
 * One TU: both functions address the shared parameter pool (.rodata
 * 0x80329E20..) through one section anchor (regalloc_patterns 13). */


void KartFx_DriftGlowTick(DrawEffect *self)
{
    float root[4][4];
    float m[4][4];
    float t[4][4];
    Vec slide;
    KartFxState *payload;

    payload = KartFx_StateOf(self->work.children[0]);

    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        int character;

        self->slot.BindResource(FXMODEL_DRIFT_GLOW);
        self->slot.SetMatrixSourceEnabled(1);
        self->work.trail.alpha = 0.0f;
        self->work.trail.scroll = 0.0f;
        if (KartFx_GetCharacter(self->work.driver) >= 0) {
            const Vec *color = &g_driftSparkColor;
            self->slot.color = *color;
        }
        self->state++;
        self->work.flags[0] = 0;
        character = KartFx_GetCharacter(self->work.driver);
        self->work.trail.charScale = character < 0 ? 1.0f : g_kartTrailCharScales[character];
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (0.1f <= payload->tireStrength) {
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
        if (Kart_IsFirstPersonViewer(self->work.driver)) {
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
        self->slot.SetUVScroll(0.05f * self->work.trail.scroll, 0.0f);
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


/* 0x800BD1BC: the drift blur (FXMODEL_DRIFT_BLUR) under the front
 * (variant 0) or rear (variant 1) tire pair, trailing after the kart and
 * kept on the ground. Fades over five frames; per-character colours for
 * original karts. */
void KartFx_DriftBlurTick(DrawEffect *effect) {
    float offsetMatrix[4][4], root[4][4], matrix[4][4];
    Vec second, first, center, translation;
    Vec offset;
    float ground;
    float speed;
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
        Mtx_TransposeToMtx44(offsetMatrix, effect->work.driver->GetKartRootMtx());
        Mtx44_GetTranslation_ColMajor(&translation, offsetMatrix);
        Vec offset = { 0.0f, 0.0f, -7.0f };
        Mtx44_TransformVec3(&offset, offsetMatrix, offset);
        Vec3_Subtract_DestFirst(&offset, &offset, &translation);
        Vec3_Add_DestFirst(&center, &center, &offset);
    }
    if (effect->state == DRAWEFFECT_STATE_SETUP) {
        Mtx_TransposeToMtx44(root, effect->work.driver->GetKartRootMtx());
        effect->rot.x = Mtx44_GetPitchOfPosZ(root);
        effect->rot.y = Mtx44_GetYawOfPosZ(root);
        effect->rot.z = Mtx44_GetPitchOfNegX_Lean(root);
    }
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        int character;
        effect->slot.BindResource(FXMODEL_DRIFT_BLUR);
        effect->slot.SetMatrixSourceEnabled(1);
        Vec3_Copy(&effect->pos, &center);
        effect->work.ray.t = 0.0f;
        character = CharacterIndex(effect->work.driver);
        effect->work.ray.charScale = character < 0 ? 1.0f : g_boostRayCharScales[character];
        Vec3_Copy(&effect->work.offset, &center);
        if (CharacterIndex(effect->work.driver) >= 0) effect->work.flags[0] = 1;
        else effect->work.flags[0] = 0;
        ++effect->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->variant != 0) speed = 5.0f * (4.0f * effect->work.ray.t);
    else speed = 5.0f * (4.0f * effect->work.ray.t);
    Vec delta;
    Vec3_Subtract_DestFirst(&delta, &effect->work.offset, &center);
    distance = Vec3_Magnitude(&delta);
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
    static RayColors s_rayColors[2] = {
        { { { 0.5f, 1.5f, 0.5f }, { 0.0f, 0.0f, 1.0f } } },
        { { g_boostRayBaseColors.entries[0], g_boostRayBaseColors.entries[1] } }
    };
    colors = &s_rayColors[effect->work.flags[0]];
    Vec3_Lerp(&effect->slot.color, colors->entries[1], colors->entries[0], effect->work.ray.t);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    if (effect->variant == 0) effect->work.ray.t += 0.2f;
    else effect->work.ray.t += 0.2f;
    if (1.0f < effect->work.ray.t) { effect->Free(); return; }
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

/* KartFx_ShieldTick: the shield around the kart while item-effect bit
 * 0x40 is set (variant 0: resources 0x2D-0x30, sield_*.dat) or the reflect
 * shield while bit 0x400 is set (variant 1: 0x32/0x33,
 * ef_it_g_01_reflect_shield*.dat). It opens over 30 frames and closes when
 * bit 63 is set; its size comes from g_shieldCharacterScales. */
void KartFx_ShieldTick(DrawEffect *e) {
    float root[4][4], matrix[4][4];
    Vec rotated, offset, world;
    KartFxState *owner=KartFx_StateOf(e->work.children[0]);  /* the kart effect controller */
    int active=0;
    Vec *camera;
    ShieldChildCursor *cursor;
    int i;
    int ending;
    float distance;
    int character;
    float factor;
    float scale;
    ItemEffectBus *motion=e->work.driver->itemBus;
    if (e->variant==0 && (motion->mask & ITEMFX_SHIELD)!=0) active=1;
    if (e->variant==0 && (motion->mask & ITEMFX_HANSYA_SHIELD)!=0) active=0;
    if (e->variant!=0 && (motion->mask & ITEMFX_HANSYA_SHIELD)!=0) active=1;
    ending=0;
    if ((motion->mask & ITEMFX_HIT_BLOCKED)!=0) ending=1;
    switch(e->state) {
    case 0:
        if (e->variant==0) e->slot.BindResourceEx(FXMODEL_SIELD_CUP, 0);
        else e->slot.BindResourceEx(FXMODEL_IT_G_01_REFLECT_SHIELD, 0);
        e->slot.visible=0;
        if (e->variant==0) {
            e->work.children[1]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[1]) { e->work.children[1]->slot.BindResourceEx(FXMODEL_SIELD_ARROW, 0); e->work.children[1]->slot.visible=0; }
        }
        if (e->variant==0) {
            e->work.children[2]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[2]) { e->work.children[2]->slot.BindResourceEx(FXMODEL_SIELD_GLOW, 0); e->work.children[2]->slot.visible=0; }
        }
        if (e->variant!=0) {
            e->work.children[3]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[3]) { e->work.children[3]->slot.BindResourceEx(FXMODEL_IT_G_01_REFLECT_SHIELD_ARROW, 0); e->work.children[3]->slot.visible=0; }
        }
        if (e->variant==0) {
            e->work.children[4]=DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if(e->work.children[4]) { e->work.children[4]->slot.BindResource(FXMODEL_SIELD_WAVE); e->work.children[4]->slot.visible=0; e->work.children[4]->slot.SetMatrixSourceEnabled(1); }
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
        else if(e->work.flags[0] && ending) { e->state=3; e->step=0; }
        break;
    case 2:
        switch(e->step) {
        case DRAWEFFECT_STATE_SETUP:
            e->slot.visible=1;
            if(active) e->slot.alpha=1.0f; else e->slot.alpha=0.0f;
            e->rot.z=0.0f;
            if(e->work.children[1]) {
                e->work.children[1]->slot.visible=1;
                if(active) e->work.children[1]->slot.alpha=1.0f; else e->work.children[1]->slot.alpha=0.0f;
                e->work.children[1]->rot.z=-0.785398f;
            }
            if(e->work.children[2]) e->work.children[2]->slot.visible=0;
            if(e->work.children[3]) {
                e->work.children[3]->slot.visible=1;
                if(active) e->work.children[3]->slot.alpha=1.0f; else e->work.children[3]->slot.alpha=0.0f;
                e->work.children[3]->rot.z=-0.785398f;
            }
            if(e->work.children[4]) { e->work.children[4]->slot.visible=1; e->work.children[4]->slot.alpha=0.0f; }
            e->work.charge.scale=1.0f; e->work.charge.t=0.0f; ++e->step;
            break;
        case DRAWEFFECT_STATE_RUN: break;
        }
        if(active) {
            if(!e->work.flags[0]) { e->slot.alpha=1.0f; e->work.flags[0]=1; e->state=1; e->step=0; break; }
        } else {
            if(e->variant==0 && e->work.flags[1]>=0) e->work.flags[1]=-1;
            e->slot.alpha-=0.05f;
            if(e->slot.alpha<0.0f) e->slot.alpha=0.0f;
            e->work.flags[0]=0;
        }
        e->work.charge.t=BuildOrientationFromYaw(0.087266445f+e->work.charge.t);
        if(e->variant==0) e->work.charge.scale=0.02f*sinf(e->work.charge.t)+1.0f;
        if(e->variant==0) {
            if(0.5f<=owner->tireStrength) {
                float f;
                Vec2_RotateY(&rotated,&owner->travel,-Mtx44_GetYawOfPosZ_Padded(e->work.driver->GetKartRootMtx()));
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
            if(active && 0.5f<=owner->tireStrength) {
                e->work.children[4]->slot.alpha+=0.1f;
                if(1.0f<e->work.children[4]->slot.alpha) e->work.children[4]->slot.alpha=1.0f;
            } else {
                e->work.children[4]->slot.alpha-=0.05f;
                if(e->work.children[4]->slot.alpha<0.0f) e->work.children[4]->slot.alpha=0.0f;
            }
        }
        if(e->work.flags[0] && ending) { e->state=3; e->step=0; }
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
        if(e->variant==0) e->work.charge.scale=0.2f*FAbs_FloatAsDouble(sinf(4.712388f*e->work.charge.t))+1.0f;
        if(e->work.children[3]) e->work.children[3]->rot.z=BuildOrientationFromYaw(6.283184f*e->work.charge.t+-0.785398f);
        e->work.charge.t+=0.125f;
        if(1.0f<e->work.charge.t) { e->state=1; e->step=0; }
        else if(e->work.flags[0] && ending) { e->state=3; e->step=0; }
        break;
    }
    if(e->finished) {
        e->work.children[1]->Free(); e->work.children[2]->Free(); e->work.children[3]->Free(); e->work.children[4]->Free();
        e->work.children[1]=0; e->work.children[2]=0; e->work.children[3]=0; e->work.children[4]=0;
        if(e->work.flags[1]>=0) e->work.flags[1]=-1;
        e->Free(); return;
    }
    Mtx_TransposeToMtx44(root,e->work.driver->GetKartRootMtx());
    Vec3_Set(&offset,0.0f,7.0f,0.0f);
    Vec3_Scale(e->work.driver->GetFxSizeFactor(), &offset, &offset);
    Mtx44_TransformVec3(&world,root,offset);
    camera=&g_drawEffectCamera.eye;
    Vec3_Subtract_DestFirst(&offset,&world,camera);
    distance=Vec3_Magnitude(&offset);
    distance=1.0f/distance;
    distance=-8.0f*distance;
    distance=e->scale*distance;
    Vec3_Scale(distance, &offset, &offset);
    Vec3_Add_DestFirst(&e->pos,&world,&offset);
    character=ShieldCharacter(e->work.driver);
    factor=character<0 ? 1.0f : g_shieldCharacterScales[character];
    scale=1.3f*e->work.driver->GetFxSizeFactor();
    scale=e->work.charge.scale*scale;
    scale=scale*factor;
    e->scale=scale;
    if(e->variant!=0) {
        float f=Vec3_Magnitude(&owner->travel)/100.0f;
        if(0.033333335f<f) f=0.033333335f;
        if(f<0.001f) f=0.001f;
        e->slot.SetUVScroll(f, 0.0f);
    }
    e->slot.SetPositionFromVec(e->pos);
    DrawEffect_UpdateSlotRotScale(e);
    if(Kart_IsFirstPersonViewer(e->work.driver)) e->slot.flags|=2;
    else e->slot.flags&=~2;
    /* fakematch (cast): a byte cursor walks the effect's children[1..4].
     * natural: `work->children[i]` with `work = &e->work`, which only puts
     * the `i = 1` one instruction too early (12-27; the same with do / while
     * loops, an inline accessor or `work` used in the whole function).
     * Lane 1, 12-27: e->work.children[i] at every use, no `work`, is 30
     * lines off (the walker is based at e, not at e->work); `work` in a block
     * of its own, with or without `i` declared there, gives the early `i = 1`
     * again; i from 0 with children[i + 1] is 40 lines off.
     * 12-28: a pointer to children (at [0] or [1], indexed or stepped) is 13
     * to 18 off; a reference to the slot, `work` set in the loop header after
     * `i = 1`, `i` counted from a variable: the early `i = 1` every time.
     * Later 12-28: 370 generated forms (while and do loops, a second index,
     * every integer type for i, a local for the child): 2 at best. */
    cursor=(ShieldChildCursor *)((unsigned char *)e+0xD0);
    for(i=1;i<5;++i,cursor=(ShieldChildCursor *)((unsigned char *)cursor+4)) {
        if(cursor->child) {
            if(Kart_IsFirstPersonViewer(e->work.driver)) cursor->child->slot.flags|=2;
            else cursor->child->slot.flags&=~2;
            Vec3_Copy(&cursor->child->pos,&e->pos);
            cursor->child->scale=e->scale;
            if(i==4) cursor->child->scale*=0.9f;
            if(i!=4) {
                cursor->child->slot.SetPositionFromVec(cursor->child->pos);
                cursor->child->slot.SetRotationZ(cursor->child->rot.z);
                cursor->child->slot.SetScaleUniform(cursor->child->scale);
            } else {
                float pitch=Mtx44_GetPitchOfPosZ_Padded(e->work.driver->GetKartRootMtx());
                float yaw=Vec3_HorizontalYawTo(camera,&cursor->child->pos);
                float roll=Mtx44_GetPitchOfNegX(e->work.driver->GetKartRootMtx());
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
                e->work.flags[1]=SoundMgr_FindFreeSEChannel(0xA3);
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

/* The swing arc (FXMODEL_SWING_EFFECT) when the driver throws an item
 * (KartDriver::chargeIconPending), coloured per character. */
void KartFx_SwingTick(DrawEffect *effect) {
    float base[4][4], local[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_SWING_EFFECT, 0);
        effect->slot.SetMatrixSourceEnabled(1);
        effect->slot.SetAnimFrame(0.0f);
        effect->slot.SetAnimSpeed(1.0f);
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
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    if ((int)effect->slot.state == SPRITE_ANIM_DONE) {
        effect->Free();
        return;
    }
    Mtx_TransposeToMtx44(base, effect->work.driver->GetKartRootMtx());
    Matrix4_Identity(local);
    Matrix4_PreMultiplyTranslation(effect->work.offset.x, effect->work.offset.y, effect->work.offset.z, local, local);
    Matrix4_Multiply(base, local, base);
    Matrix4_Identity(local);
    Mtx44_Scale_PerAxis(local, local, effect->work.origin.x, effect->work.origin.y, effect->work.origin.z);
    Matrix4_Multiply(base, local, base);
    Mtx_TransposeFromMtx44(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
}

/* One speed line (FXMODEL_LINE_DASH_W) in front of the camera while the
 * kart dashes faster than 5; KartFx_MasterTick spawns more with speed. */
void KartFx_DashLineTick(DrawEffect *effect) {
    float matrix[4][4];
    Vec screen, cameraOffset, kartOffset;
    switch (effect->state) {
    case 0:
        effect->slot.BindResourceEx(FXMODEL_LINE_DASH_W, 0);
        effect->slot.flags = 1;
        Vec3_Set(&cameraOffset, 0.0f, 0.0f, 50.0f);
        Mtx44_TransformVec3(&cameraOffset, g_drawEffectCamera.world, cameraOffset);
        Vec3_Subtract_DestFirst(&cameraOffset, &cameraOffset, &g_drawEffectCamera.eye);
        Vec3_Set(&kartOffset, 0.0f, 20.0f, 0.0f);
        Mtx_TransposeToMtx44(matrix, effect->work.driver->GetKartRootMtx());
        Mtx44_TransformVec3(&kartOffset, matrix, kartOffset);
        Vec3_Add_DestFirst(&effect->pos, &kartOffset, &cameraOffset);
        Mtx44_TransformVec3(&screen, g_drawEffectCamera.view, effect->pos);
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
        effect->slot.SetRotationZ(effect->rot.z);
        effect->scale = 1.0f;
        if (Rand_RangeIntMax(15) < 12) {
            effect->slot.SetScaleVec3((0.25f * effect->scale) * Rand_RangeFloat(0.8f, 1.2f), effect->scale, effect->scale);
        } else {
            effect->slot.SetScaleVec3(effect->scale * Rand_RangeFloat(0.8f, 1.2f), effect->scale, effect->scale);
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
            effect->Free();
            return;
        }
        break;
    }
    if (effect->pos.x < -1.1f || 1.1f < effect->pos.x ||
        effect->pos.y < -1.1f || 1.1f < effect->pos.y) {
        effect->Free();
        return;
    }
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->vel);
    screen.x = 13.58f * effect->pos.x;
    screen.y = 10.955f * effect->pos.y;
    screen.z = 20.0f;
    Mtx44_TransformVec3(&screen, g_drawEffectCamera.world, screen);
    effect->slot.SetPositionFromVec(screen);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    DrawEffect_TickTimers(effect->work.timers);
}

/* KartFx_DispatchGroupA: the kart effect controller (KartFxState) spawns
 * the effects for the kart's item effect bus flags. The flags and latches are independent: callbacks
 * can mutate kart state, so later dispatches deliberately reload their flags.
 */

void KartFx_DispatchGroupA(DrawEffect *owner, KartFxState *payload, ItemEffectBus *motion, int enabled) {
    if (enabled) {
        /* Keep the double result named: this also preserves compare direction. */
        float magnitude = FAbs_FloatAsDouble(motion->slipYawRate);
        if (magnitude && !payload->spin) {
            payload->spin = DrawEffect_SpawnDirect(KartFx_SpinTick);
            if (payload->spin) payload->spin->work.driver = payload->kart;
        }
    }
    if (enabled && (ItemEffectBus_HasFlag(motion, ITEMFX_DENGEKI_STICK) ||
                    (motion->mask & ITEMFX_THUNDER_SHOCK) != 0) && !payload->elec) {
        payload->elec = DrawEffect_SpawnDirect(KartFx_ElecAuraTick);
        if (payload->elec) payload->elec->work.driver = payload->kart;
    }
    if (enabled && (motion->mask & ITEMFX_FIRE) != 0 && payload->flashDelay == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_FireTick);
        if (effect) {
            effect->work.driver = payload->kart;
            effect->variant = payload->flashIndex;
            payload->flashIndex = (payload->flashIndex + 1) % 4;
        }
        payload->flashDelay = 10;
    }
    if (payload->flashDelay) --payload->flashDelay;
    if ((motion->mask & ITEMFX_FIRE) != 0) payload->landDelay = 30;
    else if (payload->landDelay && enabled && payload->kart->effectsEnabled) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_SmokePieceSpawnerTick);
        if (effect) effect->work.driver = payload->kart;
    }
    if (payload->landDelay) --payload->landDelay;
    if (enabled) {
        DispatchFlames flames = {0, 0};
        if ((motion->mask & ITEMFX_PUNCTURE) != 0) {
            switch (motion->actionMode) {
            case 0: flames.side[0] = 1; flames.side[1] = 1; break;
            case 1: flames.side[0] = 1; break;
            case 2: flames.side[1] = 1; break;
            }
        }
        { int i; for (i = 0; i < 2; ++i) {
            if (payload->boostPrevious[i] == 0 && flames.side[i] != 0) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_TireCrashTick);
                if (effect) {
                    effect->work.driver = payload->kart;
                    effect->variant = i;
                }
            }
        } }
        payload->boostPrevious[0] = flames.side[0];
        payload->boostPrevious[1] = flames.side[1];
    }
    if (enabled && (motion->mask & ITEMFX_DIZZY) != 0 && !payload->dizzyStars) {
        payload->dizzyStars = DrawEffect_SpawnDirect(KartFx_StarTick);
        if (payload->dizzyStars) payload->dizzyStars->work.driver = payload->kart;
    }
    if (enabled && (motion->mask & ITEMFX_KLAXON_HIT) != 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_KlaxonWaveTick);
        if (effect) effect->work.driver = payload->kart;
    }
    if ((motion->mask & ITEMFX_KLAXON_HIT) != 0 && payload->kart->effectsEnabled) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_KlaxonNoteSpawner);
        if (effect) effect->work.driver = payload->kart;
    }
    if ((motion->mask & ITEMFX_PIE) != 0 && payload->kart->effectsEnabled) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_CreamSpawnerTick);
        if (effect) effect->work.driver = payload->kart;
    }
    if ((ItemEffectBus_HasFlag(motion, ITEMFX_ENRAKU) || (motion->mask & ITEMFX_ONARA) != 0 ||
         (motion->mask & ITEMFX_BIKUURI_BALL) != 0) && payload->kart->effectsEnabled && !payload->tint) {
        payload->tint = DrawEffect_SpawnDirect(KartFx_KartTintTick);
        if (payload->tint) {
            payload->tint->work.driver = payload->kart;
            KartFx_KartTintTick(payload->tint);
        }
    }
    if (enabled && payload->drawSpecial && payload->auxDelay == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_CurseTick);
        if (effect) effect->work.driver = payload->kart;
        payload->auxDelay = 15;
    }
    if (payload->auxDelay) --payload->auxDelay;
    if (enabled && (ItemEffectBus_HasFlag(motion, ITEMFX_DEKATIBI_TIYA) || (motion->mask & ITEMFX_KAKUKAKU_TIYA) != 0) && !payload->kakukaku) {
        payload->kakukaku = DrawEffect_SpawnDirect(DrawEffect_Cb_Kakukaku_Spawner);
        if (payload->kakukaku) payload->kakukaku->work.driver = payload->kart;
    }
    if (enabled) {
        signed char edge = 0;
        if (ItemEffectBus_HasFlag(motion, ITEMFX_DEKATIBI_TIYA) || (motion->mask & ITEMFX_KAKUKAKU_TIYA) != 0) edge = 1;
        if (payload->wheelPrevious == 0 && edge) {
            DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_CurseSmoke_Spawner);
            if (effect) effect->work.driver = payload->kart;
        }
        payload->wheelPrevious = edge;
    }
    if (enabled && (motion->mask & ITEMFX_OIL) != 0 &&
        2.0f <= payload->speed && payload->wheelDelay == 0) {
        { int i; for (i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_OilSplash);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->work.driver = payload->kart;
            }
            payload->wheelDelay = 3;
        } }
    }
    if (payload->wheelDelay) --payload->wheelDelay;
    if ((motion->mask & ITEMFX_MEMAI_KIN) != 0 && !payload->guruSwirl) {
        payload->guruSwirl = DrawEffect_SpawnDirect(DrawEffect_Cb_GuruSwirl_Tick);
        if (payload->guruSwirl) payload->guruSwirl->work.driver = payload->kart;
    }
    if ((motion->mask & ITEMFX_YUKI_GUMO) != 0 && !payload->freeze) {
        payload->freeze = DrawEffect_SpawnDirect(DrawEffect_Cb_FreezeKart);
        if (payload->freeze) payload->freeze->work.driver = payload->kart;
    }
    if (enabled && (motion->mask & ITEMFX_ITEM_FUUIN) != 0 && !payload->itemSeal) {
        payload->itemSeal = DrawEffect_SpawnDirect(DrawEffect_Cb_ItemSeal);
        if (payload->itemSeal) payload->itemSeal->work.driver = payload->kart;
    }
    if ((motion->mask & ITEMFX_ONCHI_HIT) != 0 && !payload->onchiSound) {
        payload->onchiSound = DrawEffect_SpawnDirect(DrawEffect_Cb_OnchiSound);
        if (payload->onchiSound) payload->onchiSound->work.driver = payload->kart;
    }
    if ((ItemEffectBus_HasFlag(motion, ITEMFX_ENRAKU) || (motion->mask & ITEMFX_ONARA) != 0 ||
         (motion->mask & ITEMFX_KINOKO_NO_KONA) != 0) && payload->kart->effectsEnabled == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_SmokePiece_Spawner);
        if (effect) {
            effect->work.driver = payload->kart;
            if (ItemEffectBus_HasFlag(motion, ITEMFX_ENRAKU)) effect->variant = 0;
            else if ((motion->mask & ITEMFX_ONARA) != 0) effect->variant = 1;
            else effect->variant = 2;
        }
    }
}

/* The spin swirl (FXMODEL_KART_SPIN) while the kart slides
 * (ItemEffectBus::slipYawRate), with its sound 0x61. */
void KartFx_SpinTick(DrawEffect *effect) {
    float base[4][4], rotation[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResource(FXMODEL_KART_SPIN);
        effect->slot.SetMatrixSourceEnabled(1);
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
        effect->Free();
        return;
    }
    effect->work.steer.yawRate = effect->work.driver->itemBus->slipYawRate;
    if (0.069813155f < FAbs_FloatAsDouble(effect->work.steer.yawRate)) {
        effect->slot.alpha += 0.2f;
        if (1.0f < effect->slot.alpha) effect->slot.alpha = 1.0f;
        effect->work.steer.spin = effect->work.steer.yawRate;
        if (effect->work.flags[0] < 0) {
            effect->work.flags[0] = SoundMgr_FindFreeSEChannel(0x61);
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
    Mtx_TransposeToMtx44(base, effect->work.driver->GetKartRootMtx());
    Matrix4_Identity(rotation);
    Matrix4_PreMultiplyRotY(effect->rot.y, rotation, rotation);
    Matrix4_Multiply(base, rotation, base);
    Mtx_TransposeFromMtx44(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
    if (effect->work.flags[0] >= 0) SoundMgr_PlaySE_WithChannel(0x61, effect->pos, effect->work.flags[0]);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

/* KartFx_ElecAuraTick (0x800BABDC): the shock around a kart hit by the
 * dengeki stick or the thunder (ITEMFX_DENGEKI_STICK, ITEMFX_THUNDER_SHOCK),
 * eff_kart_elec.dat facing the camera, with a KartFx_ElecSparkTick every 10
 * to 30 frames while it lasts. */
void KartFx_ElecAuraTick(DrawEffect *effect) {
    ItemEffectBus *kartState = effect->work.driver->itemBus;
    float transform[4][4], base[4][4];
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResource(FXMODEL_KART_ELEC);
        effect->slot.SetMatrixSourceEnabled(1);
        effect->slot.SetAnimSpeed(0.5f);
        effect->slot.visible = 0;
        effect->work.flags[0] = 0;
        effect->scale = 1.0f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (effect->finished) { effect->Free(); return; }
    if (effect->work.flags[0]) {
        if (effect->work.timers[0] == 0) {
            DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_ElecSparkTick);
            if (piece) piece->work.driver = effect->work.driver;
            effect->work.timers[0] = Rand_RangeInt(10, 30);
        }
        if ((int)effect->slot.state == SPRITE_ANIM_WRAP) {
            if (ItemEffectBus_HasFlag(kartState, ITEMFX_DENGEKI_STICK) == 0 && (kartState->mask & ITEMFX_THUNDER_SHOCK) == 0) effect->work.flags[0] = 0;
        }
    } else {
        if (ItemEffectBus_HasFlag(kartState, ITEMFX_DENGEKI_STICK) != 0 || (kartState->mask & ITEMFX_THUNDER_SHOCK) != 0) effect->work.flags[0] = 1;
    }
    if (effect->work.flags[0]) {
        DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    } else effect->slot.visible = 0;
    Mtx_TransposeToMtx44(base, effect->work.driver->GetKartRootMtx());
    Matrix4_Identity(transform);
    Matrix4_PreMultiplyTranslation(0.0f, 8.0f, 0.0f, transform, transform);
    Matrix4_Multiply(base, transform, base);
    Mtx44_Inverse_GaussJordan(transform, base);
    {
        Vec camera;
        Mtx44_TransformVec3(&camera, transform, g_drawEffectCamera.eye);
    Matrix4_Identity(transform);
    Mtx44_Scale_Uniform(1.6f, transform, transform);
    Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 12.0f, transform, transform);
    Matrix4_PreMultiplyRotY(BuildOrientationFromYaw(atan2f(camera.x, camera.z)), transform, transform);
    Matrix4_Multiply(base, transform, base);
    }
    Mtx_TransposeFromMtx44(effect->slot.mtx, base);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->slot.mtx);
    DrawEffect_TickTimers(effect->work.timers);
}

/* KartFx_ElecSparkTick (0x800BA988): one spark (electric.dat) at a random
 * spot around the kart; it grows, shrinks and frees itself. */
void KartFx_ElecSparkTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0: {
        effect->slot.BindResourceEx(FXMODEL_ELECTRIC, 0);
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
            effect->Free();
            return;
        }
        break;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->work.driver->GetKartRootMtx());
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->work.offset);
    effect->scale = effect->work.scaled.base * effect->work.scaled.grow;
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_TickTimers(effect->work.timers);
}

const float g_flashOrbitParams[4] = { 0.3f, -0.3f, -1.0f, 1.0f };

/* One flame (FXMODEL_FIRE) on the burning kart (ITEMFX_FIRE), one of four
 * positions round it (variant). */
void KartFx_FireTick(DrawEffect *effect) {
    Vec displacement;
    Vec *camera;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_FIRE, 0);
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
        effect->Free();
        return;
    }
    effect->work.offset.y += 0.16666667f;
    if (effect->work.ramp.t < 0.75f)
        effect->slot.alpha = effect->work.ramp.t / 0.75;
    else
        effect->slot.alpha = 1.0 - (effect->work.ramp.t - 0.75) / 0.25;
    effect->slot.alpha *= 0.6f;
    effect->scale = effect->work.driver->GetFxSizeFactor();
    effect->slot.SetScaleVec3(effect->scale * (2.0f * (0.25f * effect->work.ramp.t + 0.75f)), effect->scale * (1.5f * (0.625f * effect->work.ramp.t + 0.375f)), effect->scale);
    Mtx44_GetTranslation_RowMajor(&effect->pos, effect->work.driver->GetKartRootMtx());
    camera = &g_drawEffectCamera.eye;
    Vec3_Subtract_DestFirst(&displacement, &effect->pos, camera);
    Vec3_Scale(effect->scale * (-12.0f * (1.0f / Vec3_Magnitude(&displacement))), &displacement, &displacement);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &displacement);
    Vec3_Scale(effect->scale, &displacement, &effect->work.offset);
    Mtx44_TransformVec3(&displacement, g_drawEffectCamera.world, displacement);
    Vec3_Subtract_DestFirst(&displacement, &displacement, camera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &displacement);
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
}

/* After the fire goes out: five smoke puffs, one every three frames. */
void KartFx_SmokePieceSpawnerTick(DrawEffect *effect) {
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
            DrawEffect *child = DrawEffect_SpawnDirect(KartFx_SmokePieceTick);
            if (child) {
                Vec3_Copy(&child->work.offset, &effect->work.offset);
                child->work.driver = effect->work.driver;
            }
            ++effect->work.flags[0];
            if (effect->work.flags[0] >= 5) {
                effect->Free();
                return;
            }
            effect->work.timers[0] = 3;
        }
        break;
    }
    DrawEffect_TickTimers(effect->work.timers);
}

/* One smoke puff (FXMODEL_SMOKE_NORMAL_W) that grows and fades. */
void KartFx_SmokePieceTick(DrawEffect *effect) {
    float matrix[4][4];
    Vec root, translation;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        effect->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W, 0);
        Vec3_Set(&effect->slot.color, 0.5f, 0.5f, 0.5f);
        effect->rot.z = 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f);
        Mtx_TransposeToMtx44(matrix, effect->work.driver->GetKartRootMtx());
        Mtx44_TransformVec3(&effect->pos, matrix, effect->work.offset);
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
            effect->Free();
            return;
        }
    }
    Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&root, effect->work.driver->GetKartRootMtx());
    Vec3_Add_DestFirst(&effect->pos, &root, &effect->work.offset);
    if (effect->work.timers[0]) effect->work.piece.grow += 0.05f;
    else effect->work.piece.grow -= 0.02f;
    effect->scale = effect->work.piece.grow * effect->work.piece.size;
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_TickTimers(effect->work.timers);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
}

/* The burst tire (FXMODEL_TIRE_CRASH) on the left (variant 0) or right
 * side when ITEMFX_PUNCTURE starts. */
void KartFx_TireCrashTick(DrawEffect *effect) {
    Vec position;
    Vec direction;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_TIRE_CRASH, 0);
        effect->work.ramp.t = 0.0f;
        if (effect->variant == 0) effect->rot.z = -0.785398f;
        else effect->rot.z = 2.356194f;
        ++effect->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    effect->work.ramp.t += 0.1f;
    if (1.0f < effect->work.ramp.t) {
        effect->Free();
        return;
    }
    if (effect->variant == 0)
        Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetJointByIdx(effect->work.driver, 6));
    else Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetJointByIdx(effect->work.driver, 7));
    Vec3_Subtract_DestFirst(&direction, &position, &g_drawEffectCamera.eye);
    Vec3_Scale(-6.0f * (1.0f / Vec3_Magnitude(&direction)), &direction, &direction);
    Vec3_Add_DestFirst(&position, &position, &direction);
    Vec3_Copy(&effect->pos, &position);
    effect->scale = effect->work.ramp.t * effect->work.driver->GetBoostFxSizeFactor();
    effect->slot.alpha = 2.0f * (1.0f - effect->work.ramp.t);
    if (1.0f < effect->slot.alpha) effect->slot.alpha = 1.0f;
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
}

/* Three stars (FXMODEL_STAR1) circling the dizzy driver's head
 * (ITEMFX_DIZZY). */
void KartFx_StarTick(DrawEffect *effect) {
    int i;
    DrawEffectWork *payload = &effect->work;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP: {
        for (i = 0; i < 3; ++i) {
            payload->children[i] = DrawEffect_SpawnDirect(DrawEffect_NoopUpdate);
            if (payload->children[i])
                payload->children[i]->slot.BindResourceEx(FXMODEL_STAR1, 0);
        }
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
        for (i = 0; i < 3; ++i) {
            DrawEffect_FreeAndClear(&payload->children[i]);
        }
        effect->Free();
        return;
    }
    if ((payload->driver->itemBus->mask & ITEMFX_DIZZY) != 0)
        payload->timers[0] = 120;
    if (payload->timers[0]) effect->slot.alpha = 1.0f;
    else {
        float current = effect->slot.alpha;
        float faded = current - 0.05f;
        effect->slot.alpha = faded;
        if (effect->slot.alpha < 0.0f) effect->slot.alpha = 0.0f;
    }
    if (effect->slot.alpha) {
        DrawEffect_HideInFirstPerson(effect, payload->driver);
    } else effect->slot.visible = 0;
    effect->scale = payload->driver->GetBoostFxSizeFactor();
    effect->rot.y = Mtx44_GetYawOfPosZ_Padded(payload->driver->GetKartRootMtx());
    payload->turn.yaw = BuildOrientationFromYaw(0.13962631f + payload->turn.yaw);
    for (i = 0; i < 3; ++i) {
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
        Vec3_Copy(&offset, &offsets[payload->driver->GetCharaIndex()]);
        Vec3_Set(&position, 0.0f, 0.0f, offset.z);
        Vec3_Scale(effect->scale, &position, &position);
        Vec2_RotateY(&position, &position,
            BuildOrientationFromYaw(payload->turn.yaw + effect->rot.y + (&yaw.x)[i]));
        Vec2_RotateX(&position, &position, (&pitch.x)[i]);
        position.y += offset.y;
        Mtx_TransposeToMtx44(matrix, KartDriver_GetJointByIdx(payload->driver, 15));
        Mtx44_TransformVec3(&payload->children[i]->pos, matrix, position);
        payload->children[i]->scale = 0.35f;
        payload->children[i]->slot.alpha = effect->slot.alpha;
        payload->children[i]->slot.visible = effect->slot.visible;
        payload->children[i]->slot.SetPositionFromVec(payload->children[i]->pos);
        payload->children[i]->slot.SetScaleUniform(payload->children[i]->scale);
    }
    ItemObject_TickTimers(payload->timers);
}

/* The klaxon's sound wave (FXMODEL_KLAXON_WAVE) on a kart it hit
 * (ITEMFX_KLAXON_HIT), spawning notes and a spark. */
void KartFx_KlaxonWaveTick(DrawEffect *effect) {
    Vec towardCamera;
    float magnitude;
    DrawEffect *ray;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_KLAXON_WAVE, 0);
        effect->slot.alpha = 1.0f;
        effect->work.fade.level = 1.0f;
        effect->state = DRAWEFFECT_STATE_RUN;
        effect->step = 0;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (Decay(&effect->work.fade.level, 0.2f)) {
        effect->slot.visible = 0;
        if (effect->work.driver->effectsEnabled == 0) {
            float yaw;
            yaw = Mtx44_GetYawOfPosZ_Padded(effect->work.driver->GetKartRootMtx());
            { int i; for (i = 0; i < 4; ++i) {
                DrawEffect *spark = DrawEffect_SpawnDirect(KartFx_KlaxonWaveNoteTick);
                if (spark) {
                    spark->work.driver = effect->work.driver;
                    spark->rot.y = BuildOrientationFromYaw(0.017453289f * Rand_RangeFloat(-15.0f, 15.0f) + yaw);
                }
                yaw = BuildOrientationFromYaw(1.570796f + yaw);
            } }
        }
        ray = DrawEffect_SpawnDirect(KartFx_KlaxonWaveSparkTick);
        if (ray) ray->work.driver = effect->work.driver;
        effect->Free();
        return;
    }
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->work.driver, 15));
    Vec3_Subtract_DestFirst(&towardCamera, &g_drawEffectCamera.eye, &effect->pos);
    magnitude = Vec3_Magnitude(&towardCamera);
    magnitude = 1.0f / magnitude;
    Vec3_Scale(10.0f * magnitude, &towardCamera, &towardCamera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &towardCamera);
    effect->scale = 4.0f * effect->work.fade.level;
    effect->slot.SetPositionFromVec(effect->pos);
    effect->slot.SetScaleUniform(effect->scale);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

/* One note (FXMODEL_KLAXON_NOTE1..3) of KartFx_KlaxonWaveTick. */
void KartFx_KlaxonWaveNoteTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        switch (Rand_RangeIntMax(15) % 3) {
        case 0: effect->slot.BindResourceEx(FXMODEL_KLAXON_NOTE1, 0); break;
        case 1: effect->slot.BindResourceEx(FXMODEL_KLAXON_NOTE2, 0); break;
        case 2: effect->slot.BindResourceEx(FXMODEL_KLAXON_NOTE3, 0); break;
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
        effect->state = DRAWEFFECT_STATE_RUN;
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
        effect->Free();
        return;
    }
    effect->vel.y -= 0.4f;
    Vec3_Add_DestFirst(&effect->work.offset, &effect->work.offset, &effect->vel);
    Mtx44_GetTranslation_RowMajor(&effect->pos, KartDriver_GetJointByIdx(effect->work.driver, 15));
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &effect->work.offset);
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

/* The spark (FXMODEL_KLAXON_SPARK) of KartFx_KlaxonWaveTick. */
void KartFx_KlaxonWaveSparkTick(DrawEffect *effect) {
    Vec towardCamera;
    float magnitude;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_KLAXON_SPARK, 0);
        effect->slot.alpha = 1.0f;
        effect->work.ramp.t = 0.0f;
        effect->state = DRAWEFFECT_STATE_RUN;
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
    magnitude = Vec3_Magnitude(&towardCamera);
    magnitude = 1.0f / magnitude;
    Vec3_Scale(10.0f * magnitude, &towardCamera, &towardCamera);
    Vec3_Add_DestFirst(&effect->pos, &effect->pos, &towardCamera);
    effect->scale = 3.0f * effect->work.ramp.t;
    effect->slot.SetPositionFromVec(effect->pos);
    effect->slot.SetScaleUniform(effect->scale);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    DrawEffect_TickTimers(effect->work.timers);
}

/* Spawns one note and one spark over a kart the klaxon hit, then frees
 * itself. */
void KartFx_KlaxonNoteSpawner(DrawEffect *effect) {
    Vec position;
    DrawEffect *child;
    position.x = 13.58f * Rand_RangeFloat(-1.0f, 1.0f);
    position.y = 10.955f * Rand_RangeFloat(-1.0f, 1.0f);
    position.z = 20.0f;
    child = DrawEffect_SpawnDirect(KartFx_KlaxonNoteTick);
    if (child) {
        child->work.driver = effect->work.driver;
        Vec3_Copy(&child->pos, &position);
    }
    child = DrawEffect_SpawnDirect(KartFx_KlaxonSparkTick);
    if (child) {
        child->work.driver = effect->work.driver;
        Vec3_Copy(&child->pos, &position);
    }
    effect->Free();
}

/* One note (FXMODEL_KLAXON_NOTE1..3) of KartFx_KlaxonNoteSpawner. */
void KartFx_KlaxonNoteTick(DrawEffect *effect) {
    switch (effect->state) {
    case 0:
        switch (Rand_RangeIntMax(15) % 3) {
        case 0: effect->slot.BindResourceEx(FXMODEL_KLAXON_NOTE1, 0); break;
        case 1: effect->slot.BindResourceEx(FXMODEL_KLAXON_NOTE2, 0); break;
        case 2: effect->slot.BindResourceEx(FXMODEL_KLAXON_NOTE3, 0); break;
        }
        effect->slot.flags = 1;
        effect->slot.SetRotationZ(0.017453289f * Rand_RangeFloat(-45.0f, 45.0f));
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
            effect->Free();
            return;
        }
        effect->slot.alpha = effect->scale;
        break;
    }
    }
    {
        Vec transformed;
        Mtx44_TransformVec3(&transformed, g_drawEffectCamera.world, effect->pos);
        effect->slot.SetPositionFromVec(transformed);
    }
    effect->slot.SetScaleUniform(effect->scale);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

/* The spark (FXMODEL_KLAXON_SPARK) of KartFx_KlaxonNoteSpawner. */
void KartFx_KlaxonSparkTick(DrawEffect *effect) {
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_KLAXON_SPARK, 0);
        effect->slot.flags = 1;
        effect->slot.alpha = 1.0f;
        effect->scale = 0.0f;
        effect->state = DRAWEFFECT_STATE_RUN;
        effect->step = 0;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (Decay(&effect->slot.alpha, 0.1f)) {
        effect->Free();
        return;
    }
    {
        Vec transformed;
        float step, maximum, current;
        Mtx44_TransformVec3(&transformed, g_drawEffectCamera.world, effect->pos);
        effect->slot.SetPositionFromVec(transformed);
        current = effect->scale;
        step = 0.1f;
        maximum = 1.0f;
        effect->scale = current + step;
        if (maximum < effect->scale) effect->scale = maximum;
    }
    effect->slot.SetScaleUniform(3.0f * effect->scale);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
}

void KartFx_CreamSpawnerTick(DrawEffect *effect)
{
    { int i; for (i = 0; i < 7; ++i) {
        DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_CreamTick);
        if (piece) {
            piece->variant = (unsigned char)i;
            piece->work.driver = effect->work.driver;
        }
    } }
    effect->Free();
}


void KartFx_CreamTick(DrawEffect *effect)
{
    Vec positions[7] = {
        { 0.0f, 0.83f, 0.0f },
        { -0.65f, -0.46f, 0.01f },
        { -0.71f, 0.2f, 0.02f },
        { -0.63f, 0.57f, 0.03f },
        { 0.42f, 0.43f, 0.04f },
        { 0.64f, -0.09f, 0.05f },
        { 0.63f, -0.55f, 0.06f }
    };
    Vec transformed;
    float scale;
    switch (effect->state) {
    case 0:
        if (effect->variant == 0) effect->slot.BindResourceEx(FXMODEL_CREAM_L, 0);
        else effect->slot.BindResourceEx(FXMODEL_PLATE_CREAM_S, 0);
        effect->slot.flags = 1;
        Vec3_Copy(&effect->pos, &positions[effect->variant]);
        if (effect->variant != 0)
            effect->slot.SetRotationZ(0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
        effect->scale = 1.0f;
        if (effect->variant == 0) effect->scale *= 1.2f;
        else effect->scale *= Rand_RangeFloat(0.6f, 1.0f);
        effect->work.streamer.grow = 0.0f;
        effect->work.streamer.stretchY = 1.0f;
        effect->slot.alpha = 1.0f;
        effect->state = DRAWEFFECT_STATE_RUN;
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
                    effect->Free();
                    return;
                }
            }
            break;
        }
        {
            ItemEffectBus *state = effect->work.driver->itemBus;
            if (effect->work.timers[1] == 0 && (state->mask & ITEMFX_ITEM_STRUCK) != 0) {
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
                effect->Free();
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
    Mtx44_TransformVec3(&transformed, g_drawEffectCamera.world, transformed);
    effect->slot.SetPositionFromVec(transformed);
    scale = effect->scale * effect->work.streamer.grow;
    if (effect->variant == 0)
        effect->slot.SetScaleVec3(scale, scale * effect->work.streamer.stretchY, scale);
    else effect->slot.SetScaleUniform(scale);
    if (effect->work.driver->effectsEnabled == 0) effect->slot.visible = 0;
    else effect->slot.visible = 1;
    DrawEffect_TickTimers(effect->work.timers);
}

/* Tints the kart red (ITEMFX_ENRAKU), green (ITEMFX_ONARA) or blue
 * (ITEMFX_BIKUURI_BALL), fading in and out, and restores it at the end. */
void KartFx_KartTintTick(DrawEffect *e) {
    ItemEffectBus *s = e->work.driver->itemBus;
    int red = 0;
    int green;
    int blue;
    int interrupt;
    if (ItemEffectBus_HasFlag(s, ITEMFX_ENRAKU)) red = 1;
    green = 0;
    if ((s->mask & ITEMFX_ONARA) != 0) green = 1;
    blue = 0;
    if ((s->mask & ITEMFX_BIKUURI_BALL) != 0) blue = 1;
    interrupt = 0;
    if ((s->mask & ITEMFX_ITEM_STRUCK) != 0) interrupt = 1;
    if (e->finished) { ResetShadow(e); e->Free(); return; }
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
                e->state = DRAWEFFECT_STATE_RUN; e->step = 0; return;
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
            teSingleton<clScreenEffect>::GetInstance()->SetQuadColor(SCREENFX_QUAD, e->slot.color.x, e->slot.color.y, e->slot.color.z, e->slot.alpha);
            e->work.flags[1] = 1;
        }
        break;
    }
    ItemObject_TickTimers(e->work.timers);
}

/* One curse wisp (FXMODEL_NOROI) rising from the kart, every 15 frames
 * while KartFxState::drawSpecial is set (KartVisual state 6). */
void KartFx_CurseTick(DrawEffect *effect) {
    Vec root, joint, displacement, currentRoot;
    switch (effect->state) {
    case DRAWEFFECT_STATE_SETUP:
        effect->slot.BindResourceEx(FXMODEL_NOROI, 0);
        effect->slot.alpha = 0.3f;
        effect->work.flags[0] = Rand_RangeIntMax(15) % 2;
        Vec3_Set(&effect->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateX(&effect->vel, &effect->vel, -0.785398f);
        if ((effect->work.driver->itemBus->mask & ITEMFX_TERESA) != 0) {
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
        Mtx44_GetTranslation_RowMajor(&root, effect->work.driver->GetKartRootMtx());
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
    Mtx44_GetTranslation_RowMajor(&currentRoot, effect->work.driver->GetKartRootMtx());
    Vec3_Add_DestFirst(&effect->pos, &currentRoot, &effect->work.offset);
    effect->scale = 1.5f * (effect->work.scaled.base * effect->work.scaled.grow);
    DrawEffect_HideInFirstPerson(effect, effect->work.driver);
    effect->slot.SetPositionFromVec(effect->pos);
    DrawEffect_UpdateSlotRotScale(effect);
    DrawEffect_TickTimers(effect->work.timers);
}

/* DrawEffect_Cb_Kakukaku_Spawner (0x800B7C9C): parent of two wheel
 * children (DrawEffect_Kakukaku_SpawnChildren), one per rear wheel.
 * It fades in while the driver has ITEMFX_DEKATIBI_TIYA or
 * ITEMFX_KAKUKAKU_TIYA, spins at a
 * random rate and drives both children each frame. */

const PhaseTable g_wheelSpawnPhases = { { 0.0f, 4.712388f, 1.570796f, 3.141592f } };

void DrawEffect_Cb_Kakukaku_Spawner(DrawEffect *self)
{
    DrawEffectWork *d = &self->work;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        d->children[0] = DrawEffect_SpawnDirect(DrawEffect_Kakukaku_SpawnChildren);
        d->children[1] = DrawEffect_SpawnDirect(DrawEffect_Kakukaku_SpawnChildren);
        self->slot.alpha = 0.0f;
        d->kakukaku.angle = 0.0f;
        d->kakukaku.speed = 0.0f;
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
        self->Free();
        return;
    }
    {
        ItemEffectBus *st = d->driver->itemBus;
        int active = 0;
        if (ItemEffectBus_HasFlag(st, ITEMFX_DEKATIBI_TIYA)) {
            active = 1;
        }
        if (st->mask & ITEMFX_KAKUKAKU_TIYA) {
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
        d->kakukaku.speed = 0.017453289f * Rand_RangeFloat(1.0f, 6.0f);
        d->timers[0] = Rand_RangeInt(30, 60);
    }
    d->kakukaku.angle = BuildOrientationFromYaw(d->kakukaku.angle + d->kakukaku.speed);
    if (Kart_IsFirstPersonViewer(d->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    for (i = 0; i < 2; i++) {
        if (d->children[i] != 0) {
            Vec wheel;
            PhaseTable offs;
            float k;
            if (i == 0) {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 2));
            } else {
                Mtx44_GetTranslation_RowMajor(&wheel, KartDriver_GetJointByIdx(d->driver, 3));
            }
            offs = g_wheelSpawnPhases;
            k = 0.8f * ((1.0f + sinf(BuildOrientationFromYaw(d->kakukaku.angle + offs.v[i]))) / 2.0f) + 0.2f;
            if (self->slot.visible) {
                DrawEffect_Kakukaku_Update(d->children[i], wheel, 0.9f, self->slot.alpha * k);
            } else {
                DrawEffect_Kakukaku_Update(d->children[i], wheel, 0.9f, 0.0f);
            }
            d->children[i]->work.ramp.t += 0.007142857f;
            if (1.0f < d->children[i]->work.ramp.t) {
                d->children[i]->work.ramp.t -= 1.0f;
            }
        }
    }
    DrawEffect_TickTimers(d->timers);
}

void DrawEffect_Cb_CurseSmoke_Spawner(DrawEffect *self)
{
    int side;
    int i;

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 4; i++) {
            DrawEffect *e = DrawEffect_SpawnDirect(DrawEffect_Cb_CurseSmoke);
            if (e != 0) {
                e->variant = (unsigned char)side;
                e->work.driver = self->work.driver;
            }
        }
    }
    self->Free();
}

/* DrawEffect_Cb_CurseSmoke (0x800B7864): puff (resource 0x6E [eff_smoke_curse_purple.dat])
 * thrown off one rear wheel (self->variant picks the side), drifting in the
 * kart's local frame. Phase 1 fades it in, phase 2 fades it out. */

void DrawEffect_Cb_CurseSmoke(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    float m[4][4];
    Vec trans;
    Vec pos;

    switch (self->state) {
    case 0:
        self->slot.BindResourceEx(FXMODEL_SMOKE_CURSE_PURPLE, 0);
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
        Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
        Mtx44_GetTranslation_ColMajor(&trans, root);
        Mtx_TransposeToMtx44(inv, self->work.driver->GetKartRootMtx());
        Mtx44_Inverse_GaussJordan(inv, inv);
        Mtx44_TransformVec3(&self->work.offset, inv, self->pos);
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
            self->Free();
            return;
        }
        break;
    }

    Vec3_Scale(0.95f, &self->vel, &self->vel);
    self->vel.y += 0.003f;
    Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &self->vel);
    Mtx_TransposeToMtx44(m, self->work.driver->GetKartRootMtx());
    Mtx44_TransformVec3(&self->pos, m, self->work.offset);
    self->rot.z = BuildOrientationFromYaw(self->rot.z + self->work.piece.spin);
    self->scale = 3.0f * (self->work.piece.grow * self->work.piece.size);
    self->slot.alpha = self->work.piece.alpha;
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_OilSplash (0x800B75B8): an oil splash (resource 0x4D [oil_hane.dat])
 * shot out behind a rear wheel joint (2 or 3 by variant) in kart space,
 * with a little random drift; it sinks and fades out after 10 frames.
 *
 * The local `joints` initializer is the TU's own .sdata2 at 0x806D51B4
 * (4 mod 8), and the 0.0f literal is redirected to the shared pool's 0.0f
 * by postprocess_sdata2.py. */

void DrawEffect_Cb_OilSplash(DrawEffect *self)
{
    float m[4][4];
    Vec origin;
    Vec wheel;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {

        self->slot.BindResourceEx(FXMODEL_OIL_HANE, 0);
        self->work.fadeOut.level = 1.0f;
        self->work.fadeOut.size = 0.25f * Rand_RangeFloat(0.5f, 1.5f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.8f, 1.2f));
        Vec2_RotateX(&self->vel, &self->vel, 0.017453289f * Rand_RangeFloat(-50.0f, -45.0f));
        Vec2_RotateY(&self->vel, &self->vel, 0.017453289f * (180.0f + Rand_RangeFloat(-10.0f, 10.0f)));
        Mtx_TransposeToMtx44(m, self->work.driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->vel, m, self->vel);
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
            self->Free();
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
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_GuruSwirl_Tick (0x800B72FC): the dizzy swirl of a stuck
 * memai kin. It keeps a two-child swirl (Effect_GuruSwirl_Init, ef_guru2 and
 * ef_k_guru2.dat) on the kart's joint 15, pulled toward the camera, and loops
 * SE 0x99 while the kart has ITEMFX_MEMAI_KIN. */

void DrawEffect_Cb_GuruSwirl_Tick(DrawEffect *self)
{
    int on;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.children[0] = DrawEffect_SpawnDirect(Effect_GuruSwirl_Init);
        if (self->work.children[0] != 0) {
            Effect_GuruSwirl_Init(self->work.children[0]);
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
        if (self->work.children[0] != 0) {
            self->work.children[0]->finished = 1;
        }
        self->work.children[0] = 0;
        self->Free();
        return;
    }

    on = 0;
    if (self->work.driver->itemBus->mask & ITEMFX_MEMAI_KIN) {
        on = 1;
    }
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->work.children[0] != 0) {
        Vec pos;
        Vec d;
        float size;

        self->work.children[0]->work.flags[0] = on;
        Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(self->work.driver, 0xF));
        Vec3_Subtract_DestFirst(&d, &g_drawEffectCamera.eye, &pos);
        Vec3_Scale(10.0f * (1.0f / Vec3_Magnitude(&d)), &d, &d);
        Vec3_Add_DestFirst(&pos, &pos, &d);
        size = self->work.driver->GetFxSizeFactor();
        if (self->slot.visible) {
            Effect_GuruSwirl_FollowItem(self->work.children[0], pos, size, 1.0f);
        } else {
            Effect_GuruSwirl_FollowItem(self->work.children[0], pos, size, 0.0f);
        }
        Vec3_Copy(&self->pos, &pos);
    }
    if (on) {
        if (self->work.flags[0] < 0) {
            self->work.flags[0] = SoundMgr_FindFreeSEChannel(0x99);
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

/* DrawEffect_Cb_FreezeKart (0x800B6FA0): the frozen-kart overlay
 * (resource 0xC [freeze_kart.dat]) on the kart's root matrix. It scrolls its
 * UVs in bursts with random pauses and fades in while the driver's 0x400000
 * status flag is set. */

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

void DrawEffect_Cb_FreezeKart(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_FREEZE_KART);
        self->slot.SetMatrixSourceEnabled(1);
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
        self->Free();
        return;
    }
    if (self->work.timers[0] == 0) {
        if (1.0f <= self->work.ramp.t) {
            self->slot.SetUVScroll(0.0f, 0.0f);
            self->work.ramp.t = 0.0f;
            self->work.timers[0] = Rand_RangeInt(1, 5) * 60;
        } else {
            self->work.ramp.t += 0.06666667f;
            self->slot.SetUVScroll(-0.06666667f, -0.06666667f);
        }
        {
            float s = sinf(0.017453289f * (180.0f * self->work.ramp.t));
            float k = 0.6f * s + 1.0f;
            Vec3_Set(&self->slot.color, k, k, k);
        }
    }
    if (self->work.driver->itemBus->mask & ITEMFX_YUKI_GUMO) {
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
    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    Matrix4_Identity(scale);
    Mtx44_Scale_PerAxis(scale, scale, g_itemStatusScales[self->variant].x, g_itemStatusScales[self->variant].y,
                        g_itemStatusScales[self->variant].z);
    Matrix4_Multiply(root, scale, root);
    Mtx_TransposeFromMtx44(self->slot.mtx, root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    self->scale = 1.0f;
    DrawEffect_TickTimers(self->work.timers);
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

void DrawEffect_Cb_ItemSeal(DrawEffect *self)
{
    float root[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_IT_E_00_ITEM_SEAL);
        self->slot.SetMatrixSourceEnabled(1);
        self->slot.visible = 0;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        break;
    }
    if (self->finished) {
        self->Free();
        return;
    }
    if (self->work.driver->itemBus->mask & ITEMFX_ITEM_FUUIN) {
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
        Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
        Mtx_TransposeFromMtx44(self->slot.mtx, root);
        Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
    }
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}

/* DrawEffect_Cb_OnchiSound (0x800B6C24): the Onchi Speaker's scrolling
 * sound waves (resource 0x3E [ef_it_j_02_onchi_sound.dat]) on kart joint 15. It fades in while the driver's item-effect flag
 * 0x02000000 is set and fades out otherwise. It is pulled 10 units towards
 * the camera. */

void DrawEffect_Cb_OnchiSound(DrawEffect *self)
{
    Vec d;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_IT_J_02_ONCHI_SOUND, 0);
        self->slot.SetUVScroll(0.0f, -0.033333335f);
        self->scale = 1.0f;
        self->slot.alpha = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        self->Free();
        return;
    }

    if (self->work.driver->itemBus->mask & ITEMFX_ONCHI_HIT) {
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

    self->scale = 2.0f * self->work.driver->GetFxSizeFactor();
    Mtx44_GetTranslation_RowMajor(&self->pos, KartDriver_GetJointByIdx(self->work.driver, 0xF));
    Vec3_Subtract_DestFirst(&d, &g_drawEffectCamera.eye, &self->pos);
    Vec3_Scale(10.0f * (1.0f / Vec3_Magnitude(&d)), &d, &d);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &d);

    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    {
        self->slot.SetPositionFromVec(self->pos);
    }
    self->slot.SetScaleUniform(self->scale);
}

/* DrawEffect_Cb_SmokePiece_Spawner (0x800B69C4): over 30 frames, spawns
 * a burst of explosion pieces at the kart's joint 15 every 5 frames (four
 * on the first wave, one afterwards), coloured by variant. */

void DrawEffect_Cb_SmokePiece_Spawner(DrawEffect *self)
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
        self->Free();
        return;
    }
    if (self->work.timers[1] == 0) {
        int n = 4;
        int i;

        if (self->work.flags[0]) {
            n = 1;
        }
        for (i = 0; i < n; i++) {
            DrawEffect *e = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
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
 * effects (damage, star, burst, kyuusyuu, the two shields) for the state
 * bits set in the kart's 64-bit flag word. */

void KartFx_DispatchByStateBits(DrawEffect *owner, KartFxState *fx, ItemEffectBus *bus, int active)
{
    DrawEffect *e;

    if (active) {
        if (ItemEffectBus_HasFlag(bus, 0x4000ULL) || (bus->mask & 0x8000ULL)) {
            e = DrawEffect_SpawnDirect(DrawEffect_Cb_ChangeSmoke);
            if (e != 0) {
                e->work.driver = fx->kart;
            }
        }
    }
    if (active && (bus->mask & ITEMFX_INVINCIBLE) && fx->mutekiCooldown == 0) {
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
    if (active && (bus->mask & ITEMFX_REFRESH)) {
        e = DrawEffect_SpawnDirect(DrawEffect_Cb_RefreshSpawner);
        if (e != 0) {
            e->work.driver = fx->kart;
        }
    }
    if ((bus->mask & ITEMFX_MAGNET) && fx->kyuusyuu == 0) {
        fx->kyuusyuu = DrawEffect_SpawnDirect(KartFx_KyuusyuuTick);
        if (fx->kyuusyuu != 0) {
            fx->kyuusyuu->work.driver = fx->kart;
        }
    }
    if ((bus->mask & ITEMFX_SHIELD) && fx->shield == 0) {
        fx->shield = DrawEffect_SpawnDirect(KartFx_ShieldTick);
        if (fx->shield != 0) {
            fx->shield->work.driver = fx->kart;
            fx->shield->work.children[0] = owner;
        }
    }
    if ((bus->mask & ITEMFX_HANSYA_SHIELD) && fx->reflectShield == 0) {
        fx->reflectShield = DrawEffect_SpawnDirect(KartFx_ShieldTick);
        if (fx->reflectShield != 0) {
            fx->reflectShield->variant = 1;
            fx->reflectShield->work.driver = fx->kart;
            fx->reflectShield->work.children[0] = owner;
        }
    }
}

/* DrawEffect_Cb_ChangeSmoke (0x800B6534): kart-attached smoke
 * billboard (resource 1 [change_smoke.dat]) floated 5 units above the kart root and pulled
 * 2.5*scale towards the camera. */

void DrawEffect_Cb_ChangeSmoke(DrawEffect *self)
{
    float m[4][4];
    Vec off;
    Vec world;
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_CHANGE_SMOKE, 0);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if ((int)self->slot.state == SPRITE_ANIM_DONE) {
        DrawEffect_HideAndFree(self);
        return;
    }

    self->scale = 4.0f * self->work.driver->GetItemSizeFactor();
    Mtx_TransposeToMtx44(m, self->work.driver->GetKartRootMtx());
    Vec3_Set(&off, 0.0f, 5.0f, 0.0f);
    Mtx44_TransformVec3(&world, m, off);
    Vec3_Subtract_DestFirst(&off, &world, &g_drawEffectCamera.eye);
    Vec3_Scale(self->scale * (-2.5f * (1.0f / Vec3_Magnitude(&off))), &off, &off);
    Vec3_Add_DestFirst(&self->pos, &world, &off);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetScaleUniform(self->scale);
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_MutekiStar_VfxB (0x800B61D4): companion sparkle that orbits
 * the kart in a random direction while rising, breathing in and out. */
void DrawEffect_Cb_MutekiStar_VfxB(DrawEffect *self)
{
    float root[4][4];
    Vec r;
    Vec pos;
    float t;
    float s;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_MUTEKI, 0);
        self->slot.ResolveJoint(g_mutekiStarJointNames[Rand_RangeIntMax(0xF) % 3]);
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
        self->Free();
        return;
    }
    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    if (self->work.flags[0]) {
        Vec2_RotateY(&r, &self->work.offset, 0.017453289f * (180.0f * self->work.flash.t));
    } else {
        Vec2_RotateY(&r, &self->work.offset, 0.017453289f * (-1.0f * (180.0f * self->work.flash.t)));
    }
    s = sinf(0.017453289f * (180.0f * self->work.flash.t));
    Vec3_ScaleXZ(&r, &r, 0.5f * s + 0.5f);
    r.y = 10.0f * self->work.flash.t + r.y;
    Mtx44_TransformVec3(&self->pos, root, r);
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
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->slot.SetPositionFromVec(self->pos);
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
        self->slot.BindResourceEx(FXMODEL_MUTEKI, 0);
        self->slot.ResolveJoint(g_mutekiStarJointNames[Rand_RangeIntMax(0xF) % 3]);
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
        self->Free();
        return;
    }
    self->work.offset.y += 1.0f;
    Mtx_TransposeToMtx44(root, self->work.driver->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (0.0f == self->work.starTrail.reach) {
        Vec3_Copy(&follow, &trans);
    } else {
        float len;
        Vec3_Subtract_DestFirst(&diff, &self->work.origin, &trans);
        len = Vec3_Magnitude(&diff);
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
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->slot.SetPositionFromVec(self->pos);
    DrawEffect_UpdateSlotRotScale(self);
    DrawEffect_TickTimers(self->work.timers);
}

void DrawEffect_Cb_RefreshSpawner(DrawEffect *self)
{
    DrawEffect *child;
    int i;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        child = DrawEffect_SpawnDirect(DrawEffect_Cb_RefreshBand);
        if (child != 0) {
            child->work.driver = self->work.driver;
        }
        self->work.timers[0] = 0xE;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            for (i = 0; i < 2; i++) {
                child = DrawEffect_SpawnDirect(DrawEffect_Cb_Refresh);
                if (child != 0) {
                    child->variant = (unsigned char)i;
                    child->work.driver = self->work.driver;
                }
            }
            self->Free();
            return;
        }
        break;
    }
    DrawEffect_TickTimers(self->work.timers);
}

/* DrawEffect_Cb_Refresh (0x800B5B00): a short refresh flash
 * (resource 4 or 5 [refresh1/2.dat] by variant) that fades in/out over 21 frames and sits
 * slightly in front of the kart toward the camera. */

void DrawEffect_Cb_Refresh(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->variant) {
        case 0:
            self->slot.BindResourceEx(FXMODEL_REFRESH1, 0);
            break;
        case 1:
            self->slot.BindResourceEx(FXMODEL_REFRESH2, 0);
            break;
        }
        self->work.ramp.t = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    self->work.ramp.t += 0.04761905f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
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
    self->scale = 0.8f * self->work.driver->GetItemSizeFactor();
    if (self->variant == 0) {
        self->slot.SetScaleUniform(self->scale);
    } else {
        self->slot.SetScaleVec3(self->scale * (1.0f - 0.5f * self->work.ramp.t), self->scale * (1.5999999f * self->work.ramp.t + 0.2f), self->scale);
    }
    Mtx44_GetTranslation_RowMajor(&self->pos, self->work.driver->GetKartRootMtx());
    {
        Vec d;
        Vec3_Subtract_DestFirst(&d, &self->pos, &g_drawEffectCamera.eye);
        Vec3_Scale(-10.0f * (self->scale * (1.0f / Vec3_Magnitude(&d))), &d, &d);
        Vec3_Add_DestFirst(&self->pos, &self->pos, &d);
    }
    self->pos.y -= 4.0f;
    {
        self->slot.SetPositionFromVec(self->pos);
    }
}

/* DrawEffect_Cb_RefreshBand (0x800B5930): the one-shot refresh band
 * (resource 6 [refresh_obi.dat]) that grows, spins around the kart yaw and rises over 45
 * frames, fading in over the first 10% and out over the last 30%. */

void DrawEffect_Cb_RefreshBand(DrawEffect *self)
{
    float s;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_REFRESH_OBI);
        self->work.ramp.t = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }

    self->work.ramp.t += 0.022222223f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
        return;
    }
    if (self->work.ramp.t < 0.1f) {
        self->slot.alpha = self->work.ramp.t / 0.1f;
    } else if (0.7f < self->work.ramp.t) {
        self->slot.alpha = (1.0f - self->work.ramp.t) / 0.3f;
    } else {
        self->slot.alpha = 1.0f;
    }

    self->scale = 0.6f * self->work.driver->GetItemSizeFactor();
    s = self->scale * (0.5f * self->work.ramp.t + 1.0f);
    self->slot.SetScaleVec3(s, self->scale, s);

    self->rot.y = BuildOrientationFromYaw(
        16.755157f * self->work.ramp.t + Mtx44_GetYawOfPosZ_Padded(self->work.driver->GetKartRootMtx()));
    {
        self->slot.SetRotationXYZFromVec(self->rot);
    }

    Mtx44_GetTranslation_RowMajor(&self->pos, self->work.driver->GetKartRootMtx());
    self->pos.y = (10.0f * (1.0f - self->work.ramp.t) + 5.0f) * self->scale + self->pos.y;
    {
        self->slot.SetPositionFromVec(self->pos);
    }
}

/* KartFx_KyuusyuuTick (0x800B5694): drives the kyuusyuu (absorb) rings
 * (ef_9syu_ring/_uzu/_wind.dat, KyuusyuuFx_*) on the kart's joint 13 while
 * the kart has the magnet (ITEMFX_MAGNET), fading them in and out with a
 * looping SE 0x9F. */

void KartFx_KyuusyuuTick(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.children[0] = DrawEffect_SpawnDirect(KyuusyuuFx_Init);
        if (self->work.children[0] != 0) {
            self->work.children[0]->variant = 1;
        }
        self->slot.alpha = 0.0f;
        self->work.flags[0] = -1;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        if (self->work.children[0] != 0) {
            self->work.children[0]->finished = 1;
        }
        self->work.children[0] = 0;
        if (self->work.flags[0] >= 0) {
            SoundMgr_StopSE_OrSpecial(0x9F, self->work.flags[0]);
            self->work.flags[0] = -1;
        }
        self->Free();
        return;
    }

    if (self->work.driver->itemBus->mask & ITEMFX_MAGNET) {
        self->slot.alpha += 0.05f;
        if (1.0f < self->slot.alpha) {
            self->slot.alpha = 1.0f;
        }
        if (self->work.flags[0] < 0) {
            self->work.flags[0] = SoundMgr_FindFreeSEChannel(0x9F);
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
    self->scale = 0.6f * self->work.driver->GetItemSizeFactor();
    if (Kart_IsFirstPersonViewer(self->work.driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
    if (self->slot.visible) {
        KyuusyuuFx_Update(self->work.children[0], self->pos, self->scale, self->slot.alpha);
    } else {
        KyuusyuuFx_Update(self->work.children[0], self->pos, self->scale, 0.0f);
    }
}

/* DrawEffect::ReleaseCallbackResources (0x800B542C): flags every child
 * effect held by a kart effect controller as finished (1, or 2 for the
 * tyre mark slots) and frees the controller. */

void DrawEffect::ReleaseCallbackResources()
{
    KartFxState *fx;

    if (this == 0) {
        return;
    }
    fx = KartFx_StateOf(this);
    KartFx_Release(&fx->spin, 1);
    KartFx_Release(&fx->elec, 1);
    KartFx_Release(&fx->dizzyStars, 1);
    KartFx_Release(&fx->tint, 1);
    KartFx_Release(&fx->kakukaku, 1);
    KartFx_Release(&fx->guruSwirl, 1);
    KartFx_Release(&fx->freeze, 1);
    KartFx_Release(&fx->itemSeal, 1);
    KartFx_Release(&fx->onchiSound, 1);
    KartFx_Release(&fx->kyuusyuu, 1);
    KartFx_Release(&fx->effect88, 1);
    KartFx_Release(&fx->shield, 1);
    KartFx_Release(&fx->reflectShield, 1);
    ReleaseTrailGroup(fx);
    KartFx_Release(&fx->sideWater, 1);
    KartFx_Release(&fx->grassAhead, 1);
    KartFx_Release(&fx->driftGlow, 1);
    Free();
}

DrawEffect *DrawEffect::SetTarget(int value)
{
    if (this != 0) {
        this->work.target = (void *)value;
    }
    return this;
}

void DrawEffect::SetAverageTireStrength(float left, float right)
{
    if (this != 0) {
        left += right;
        KartFx_StateOf(this)->tireStrength = left / 2.0f;
    }
}

void DrawEffect::SetTerrainTypes(signed char left, signed char right)
{
    if (this != 0) {
        KartFx_StateOf(this)->terrain[0] = left;
        KartFx_StateOf(this)->terrain[1] = right;
    }
}

void DrawEffect::SetDrawSpecialEffect(unsigned char value)
{
    if (this != 0) {
        KartFx_StateOf(this)->drawSpecial = value;
    }
}

void DrawEffect::SetDashFx(unsigned char value)
{
    if (this != 0) {
        KartFx_StateOf(this)->dashFx = value;
    }
}

void DrawEffect::SetPendingTireStrength(float value)
{
    if (this != 0) {
        KartFx_StateOf(this)->pendingTireStrength = value;
    }
}

/*
 * KartFx_MasterTick, 0x800B510C..0x800B53BC: per-frame driver of the kart
 * effect block at kart+0xCC. State 0 seeds the previous root position; state 1
 * computes the local-space offset and per-frame travel, gates the effects on
 * distance/height, spawns the swing effect and the dash lines and runs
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
        Mtx44_GetTranslation_RowMajor(&fx->prevRoot, fx->kart->GetKartRootMtx());
        fx->terrain[0] = 0;
        fx->terrain[1] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        bus = fx->kart->itemBus;
        Mtx44_GetTranslation_RowMajor(&self->pos, fx->kart->GetKartRootMtx());
        Mtx44_Inverse_GaussJordan(mtx, g_drawEffectCamera.world);
        Mtx44_TransformVec3(&fx->viewPos, mtx, self->pos);
        fx->viewDist = Vec3_Magnitude(&fx->viewPos);
        Vec3_Subtract_DestFirst(&fx->travel, &self->pos, &fx->prevRoot);
        fx->speed = Vec3_Magnitude(&fx->travel);
        if (15.0f < fx->speed) {
            fx->speed = 15.0f;
        }
        Vec3_Copy(&fx->prevRoot, &self->pos);
        if (fx->terrain[0] == TERRAIN_NONE || fx->terrain[1] == TERRAIN_NONE) {
            fx->tireStrength = 0.0f;
        }
        if (bus->slipYawRate) {
            fx->tireStrength = 0.0f;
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
            eff = DrawEffect_SpawnDirect(KartFx_SwingTick);
            if (eff != 0) {
                eff->work.driver = fx->kart;
            }
        }
        if (5.0f < fx->speed && fx->dashFx != 0) {
            if (fx->kart->effectsEnabled != 0) {
                fx->sparkAccum += 0.2f * fx->speed;
                while (1.0f <= fx->sparkAccum) {
                    fx->sparkAccum -= 1.0f;
                    eff = DrawEffect_SpawnDirect(KartFx_DashLineTick);
                    if (eff != 0) {
                        eff->work.driver = fx->kart;
                    }
                }
            }
        } else {
            fx->sparkAccum = 0.0f;
        }
        KartFx_DispatchGroupA(self, fx, bus, enabled);
        KartFx_DispatchDash(self, fx, bus, enabled);
        KartFx_DispatchByStateBits(self, fx, bus, enabled);
        KartFx_DispatchLanding(self, fx, bus, enabled);
        KartFx_DispatchByTerrain(self, fx, bus, enabled);
        break;
    }
}


const char *g_mutekiStarJointNames[3] = {
    "muteki_muteki_b_joint",
    "muteki_muteki_p_joint",
    "muteki_muteki_y_joint"
};
