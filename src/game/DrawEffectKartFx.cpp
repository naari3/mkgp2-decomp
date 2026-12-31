/* The kart effect controller: KartFx_Master_Update (one DRAWFX_KART effect per
 * kart, KartFxState in its work) and the effects it spawns and drives: the
 * dispatchers DrawEffect::Dispatch*Fx pick them by the dash state, landings,
 * the terrain under the tyres (TerrainType), the item effect bus flags and the
 * kart's state bits; each KartFx_X_Update / Effect_X_Update below is one
 * effect's per-frame callback. The tables first: per-character scales (CHARA_*
 * order) and the curves the effects read. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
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
#include "game/types/KartDriver.h"
#include "game/types/SwingPlacement.h"
#include "game/types/RayColors.h"
#include "game/types/FlameCurve.h"
#include "game/types/StatePair.h"
#include "game/types/GrowFadeCurve.h"

#include "game/speed_curves.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/VfxSlot.h"
#include "game/ItemObjectManager.h"
#include "game/clGame.h"
#include "game/DrawEffectFollowFx.h"
#include "game/Item.h"
#include "game/DrawEffectPool.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectSmokeFx.h"
#include "game/TransitionEffect.h"
#include "game/TireSprite.h"
#include <dolphin/mtx.h>
#include "game/LUT_Trig.h"
#include "game/cLNormal3DWrap.h"
#include "game/SoundMgr_SE.h"
#include "game/types/teSingleton.h"
#include "game/clDrawManager.h"
#include "game/DrawEffectKartFx.h"
#include "game/types/SpriteSlot.h"
#include "game/FloatStep.h"
#include "game/DrawEffectScatter.h"
#include "game/AngleTurnInline.h"
#include "game/BazookaBlastCurves.h"
#include "game/KeepWithin.h"

/* The effect callbacks of this file, in the order they are first named. */
void KartFx_Cream_Update(DrawEffect *self);
void KartFx_KlaxonSpark_Update(DrawEffect *self);
void KartFx_KlaxonNote_Update(DrawEffect *self);
void KartFx_KlaxonWaveSpark_Update(DrawEffect *self);
void KartFx_ElecSpark_Update(DrawEffect *self);
void KartFx_Spin_Update(DrawEffect *self);
void KartFx_ElecAura_Update(DrawEffect *self);
void KartFx_Fire_Update(DrawEffect *self);
void KartFx_SmokePieceSpawner_Update(DrawEffect *self);
void KartFx_TireCrash_Update(DrawEffect *self);
void KartFx_Star_Update(DrawEffect *self);
void KartFx_KlaxonWave_Update(DrawEffect *self);
void KartFx_KlaxonNoteSpawner_Update(DrawEffect *self);
void KartFx_CreamSpawner_Update(DrawEffect *self);
void KartFx_ScreenTint_Update(DrawEffect *self);
void KartFx_Curse_Update(DrawEffect *self);
void Effect_KakukakuSpawner_Update(DrawEffect *self);
void Effect_CurseSmokeSpawner_Update(DrawEffect *self);
void Effect_OilSplash_Update(DrawEffect *self);
void Effect_GuruSwirl_Update(DrawEffect *self);
void Effect_FreezeKart_Update(DrawEffect *self);
void Effect_ItemSeal_Update(DrawEffect *self);
void Effect_OnchiSound_Update(DrawEffect *self);
void Effect_SmokePieceSpawner_Update(DrawEffect *self);
void KartFx_TireMark_Update(DrawEffect *self);
void KartFx_Smoke_Update(DrawEffect *self);
void KartFx_SideWaterPair_Update(DrawEffect *self);
void KartFx_WaterRingWake_Update(DrawEffect *self);
void KartFx_MudOrWaterTip_Update(DrawEffect *self);
void KartFx_Mud_Update(DrawEffect *self);
void KartFx_GrassAhead_Update(DrawEffect *self);
void KartFx_GrassBehind_Update(DrawEffect *self);
void KartFx_DriftSpark_Update(DrawEffect *self);
void KartFx_DriftGlow_Update(DrawEffect *self);
void KartFx_DriftBlur_Update(DrawEffect *self);
void KartFx_LandSmoke_Update(DrawEffect *self);
void KartFx_WaterTip_Update(DrawEffect *self);
void KartFx_WaterRing_Update(DrawEffect *self);
void KartFx_TipFire_Update(DrawEffect *self);
void KartFx_Tubu_Update(DrawEffect *self);
void KartFx_BazookaBlast_Update(DrawEffect *self);
void KartFx_Kyuusyuu_Update(DrawEffect *self);
void Effect_RefreshBand_Update(DrawEffect *self);
void Effect_Refresh_Update(DrawEffect *self);
void Effect_RefreshSpawner_Update(DrawEffect *self);
void Effect_MutekiStarTrail_Update(DrawEffect *self);
void Effect_MutekiStarOrbit_Update(DrawEffect *self);
void Effect_ChangeSmoke_Update(DrawEffect *self);
void Effect_CurseSmoke_Update(DrawEffect *self);
void KartFx_KlaxonWaveNote_Update(DrawEffect *self);
void KartFx_SmokePiece_Update(DrawEffect *self);
void KartFx_SideWater_Update(DrawEffect *self);

const float g_tipFireCharScales[15] = {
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

const float g_unusedCharScales[15] = { 1.5f, 1.1f, 1.0f, 1.0f, 1.05f, 1.0f, 1.12f, 0.95f, 1.0f,
    1.1f, 1.0f, 2.8f, 1.2f, 0.0f, 0.0f };

const float g_driftGlowCharScales[15] = {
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

const float g_driftBlurCharScales[15] = {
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

const RayColors g_driftBlurKartColors = { {
    { 1.2f, 0.4f, 0.4f },
    { 0.8f, 0.6f, 0.0f },
} };

const float g_tireMarkScales[15] = { 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f,
    2.0f, 2.0f, 2.0f, 0.0f, 0.0f };
extern const char *g_mutekiStarJointNames[3];

/* .data: the curves and scales of the kart effects below, then the
 * invincible kart's star joint names. */
FlameCurve g_sideWaterCurves[2] = {
    { { 0.0f, 1.0f, 10.0f, 22.0f, 29.0f }, { 100.0f, 150.0f, 120.0f, 80.0f, 0.0f } },
    { { 0.0f, 5.0f, 10.0f, 40.0f, 54.0f }, { 60.0f, 80.0f, 100.0f, 50.0f, 30.0f } }
};
Vec g_driftGlowScale = { 1.0f, 0.6f, 1.0f };

/* DrawEffect::finished of the tyre mark effects. */
enum TireMarkEnd {
    TIREMARK_DETACH = 1, /* the ground changed: leave the last piece behind */
    TIREMARK_FADE = 2
};

/* Releases the tyre mark slots as three pairs: each slot of the
 * flat tireMark array with the one two slots on. */
inline void KartFxState::ReleaseTrailGroup() {
    for (int i = 0; i < 3; i++) {
        DrawEffect **pair = &tireMark[0][i];
        if (pair[0] != 0) {
            pair[0]->finished = TIREMARK_FADE;
        }
        if (pair[2] != 0) {
            pair[2]->finished = TIREMARK_FADE;
        }
        pair[0] = 0;
        pair[2] = 0;
    }
}

inline void VfxSlot::SetPosV(Vec v) { SetPositionFromVec(v); }

inline void DrawEffect::ResetScreenTint() {
    if (work.screenTint.covering) teSingleton<clScreenEffect>::GetInstance()->SetQuadColor(SCREENFX_QUAD,
        0.0f, 0.0f, 0.0f, 0.0f);
    work.screenTint.covering = 0;
}

static inline int Decay(float *value, float step) {
    *value -= step;
    if (*value < 0.0f) return 1;
    return 0;
}

struct ShieldChildCursor {
    unsigned char preceding[0x10];
    DrawEffect *child;
};

/* The driver's character for the per-character sizes and colours of the muffler
 * flames, drift effects and shield, or -1: only for slots 0-3 driving an
 * original kart (g_kartVariant, or in versus the PCB slot's kart class, >=
 * KART_ORIGINAL) outside the challenge cups, and only for characters 0-14. */
static inline int KartFx_GetCharacter(KartDriver *driver)
{
    if (driver == 0) {
        return -1;
    }
    int slot = driver->slot;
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
    if (driver->chara < 0 || driver->chara >= 15) {
        return -1;
    }
    return driver->chara;
}

extern const Vec g_driftSparkColor;

/* Interpolates between keys i and i + 1 when t lies between them. */
inline void FlameCurve::Segment(int i, float t, float *out) {
    const FlameCurve *curve = this;
    if (curve->keys[i] <= t && t < curve->keys[i + 1]) {
        *out = (t - curve->keys[i]) *
            ((curve->values[i + 1] - curve->values[i]) / (curve->keys[i + 1] - curve->keys[i])) +
            curve->values[i];
    }
}

/* The curve's value at t: piecewise linear through its five keys, held
 * after the last. */
inline float FlameCurve::Evaluate(float t) {
    float height;

    if (keys[4] <= t) {
        height = values[4];
    } else {
        for (int i = 0; i < 4; i++) {
            Segment(i, t, &height);
        }
    }
    return height;
}

/* The matrix of a tyre mark piece: its place and turn, 1 back. */
inline void DrawEffect::ChainBuildMatrix(float m[4][4])
{
    if (this != 0) {
        Matrix4_Identity(m);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, -1.0f, m, m);
        Matrix4_RotateZXY(m, rot);
        Mtx44_Translate(m, m, pos);
        slot.SetMatrix(m);
    }
}

/* Puts the piece's two edge points, half a width to either side, into columns
 * 2 and 3. */
inline void DrawEffect::ChainUpdateEnds()
{
    if (this != 0) {
        Vec edge;
        Vec ends[2];
        edge.z = 0.0f;
        edge.y = 0.0f;
        edge.x = -work.tireMark.halfWidth;
        PSMTXMultVec(slot.mtx, &edge, &ends[0]);
        edge.x = work.tireMark.halfWidth;
        PSMTXMultVec(slot.mtx, &edge, &ends[1]);
        for (int i = 0; i < 2; i++) {
            slot.mtx[0][2 + i] = ends[i].x;
            slot.mtx[1][2 + i] = ends[i].y;
            slot.mtx[2][2 + i] = ends[i].z;
        }
    }
}

/* Starts this ribbon segment where `prev` ends: prev's end columns (3
 * and 2) become this one's start columns (0 and 1). */
inline void DrawEffect::ChainLink(DrawEffect *prev)
{
    if (this != 0 && prev != 0) {
        slot.mtx[0][0] = prev->slot.mtx[0][3];
        slot.mtx[1][0] = prev->slot.mtx[1][3];
        slot.mtx[2][0] = prev->slot.mtx[2][3];
        slot.mtx[0][1] = prev->slot.mtx[0][2];
        slot.mtx[1][1] = prev->slot.mtx[1][2];
        slot.mtx[2][1] = prev->slot.mtx[2][2];
    }
}

extern void EffectVfx_KartChildAttached_RenderHook(void *arg);

extern const float g_tipFireCharScales[];

/* The tilt of the muffler flames in degrees: 1 on the karts before
 * KART_ORIGINAL, else -35 for Waluigi and 0 for the rest. */
static inline float TipFire_GetPitch(KartDriver *driver)
{
    if (driver == 0) {
        return 0.0f;
    }
    if (g_kartVariant < KART_ORIGINAL) {
        return 1.0f;
    }
    float pitch = 0.0f;
    if (driver->chara == CHARA_WALUIGI) {
        pitch = -35.0f;
    }
    return pitch;
}


void EffectVfx_KartChild_SetRotQuatAndRender(void *arg);

/* Queues the slot for sorted drawing at its position unless it is hidden
 * or fully transparent. */
inline void VfxSlot::RenderIfUnmasked() {
    switch (flags & SPRITE_HIDDEN) {
    case 0: {
        Vec position;
        if (alpha <= 0.0f) return;
        slot->GetPosition(&position.x);
        teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange(EffectVfx_KartChild_SetRotQuatAndRender,
                                       this, position.x, position.y, position.z, 0.0f);
        break;
    }
    }
}

void EffectVfx_KartChildAttached_RenderHook(void *arg);

void EffectVfx_KartChild_SetRotQuatAndRender(void *arg)
{
    VfxSlot *self = (VfxSlot *)arg;
    cLNormal3DWrap_Slot *slot = self->slot;
    slot->SetColor(self->color.x, self->color.y, self->color.z, self->alpha);
    slot->Render();
}

/* Draw hook of a VfxSlot attached to a kart child: queue it for sorted
 * drawing unless it is hidden. */
void EffectVfx_KartChildAttached_RenderHook(void *arg)
{
    VfxSlot *self = (VfxSlot *)arg;
    if (!self->slot) return;
    if (!self->visible) return;
    self->RenderIfUnmasked();
}

/* Spawns an effect of the kart. */
static inline void SpawnAtKart(DrawEffectCallback update, KartFxState *fx) {
    DrawEffect *effect = DrawEffect_SpawnDirect(update);
    if (effect) effect->work.driver = fx->kart;
}

/* The same, kept in the controller while it plays. */
static inline void StartAtKart(DrawEffect *&slot, DrawEffectCallback update, KartFxState *fx) {
    slot = DrawEffect_SpawnDirect(update);
    if (slot) slot->work.driver = fx->kart;
}

/* The same, for an effect that reads the controller's state. */
static inline void StartFollowing(DrawEffect *&slot, DrawEffectCallback update, KartFxState *fx, DrawEffect *master) {
    slot = DrawEffect_SpawnDirect(update);
    if (slot) {
        slot->work.driver = fx->kart;
        slot->work.children[0] = master;
    }
}

/* Spawns the effect of one side (variant) for the kart. */
static inline void SpawnSide(DrawEffectCallback callback, KartFxState *fx, unsigned char side) {
    DrawEffect *effect = DrawEffect_SpawnDirect(callback);
    if (effect) {
        effect->variant = side;
        effect->work.driver = fx->kart;
    }
}

/* The flames at both mufflers while the kart dashes. `timer` would make them
 * strong, but nothing starts it. */
static inline void SpawnTipFires(KartFxState *fx, int active) {
    if (active && fx->dashFx) {
        for (int i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_TipFire_Update);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->work.driver = fx->kart;
                if (fx->timer) effect->work.tipFire.strong = 1;
            }
        }
    }
}

/* While dashFx is on (KartVisual::SetDashFx: a speed boost, a warp run, a short
 * pulse after a coin): two flame tips at the mufflers; on the frame it turns on
 * also grains (ef_ch_a_02_tubu.dat) on both sides and the two bazooka blasts,
 * those two not for a remote kart in versus mode. */
void DrawEffect::DispatchDashFx(KartFxState *fx, ItemEffectBus *bus, int active) {
    int edge = 0;
    if (fx->previousDashFx == 0 && fx->dashFx != 0) edge = 1;
    fx->previousDashFx = fx->dashFx;
    if (fx->timer != 0) --fx->timer;
    SpawnTipFires(fx, active);
    if (g_gameMode == GAMEMODE_VS && fx->kart->localPlayer == 0) return;
    if (active && edge) {
        for (int variant = 0; variant < 2; ++variant) {
            if (variant != 0 && fx->kart->effectsEnabled == 0) continue;
            for (int side = 0; side < 2; ++side) {
                for (int count = 0; count < 8; ++count) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Tubu_Update);
                    if (effect) {
                        effect->variant = (unsigned char)side;
                        effect->work.driver = fx->kart;
                        effect->work.grain.towardCamera = variant;
                    }
                }
            }
        }
    }
    if (active && edge) {
        for (int i = 0; i < 2; ++i) {
            SpawnSide(KartFx_BazookaBlast_Update, fx, i);
        }
    }
}

/* The matrix and position of the muffler the effect comes out of. */
static inline void KartFx_ReadMuffler(DrawEffect *self, float (*root)[4], Vec &trans)
{
    if (self->variant == DRAWFXSIDE_LEFT) {
        self->work.driver->GetJointMatrix44(KARTJOINT_MUFFLER_L, root);
    } else {
        self->work.driver->GetJointMatrix44(KARTJOINT_MUFFLER_R, root);
    }
    Mtx44_GetTranslation_ColMajor(&trans, root);
}

/* A flame tip (FXMODEL_TIP_FIRE) at a muffler; its size comes from a
 * per-character table and it fades out once its timer runs out. */
void KartFx_TipFire_Update(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec pos;

    KartFx_ReadMuffler(self, root, trans);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        self->slot.BindResourceEx(FXMODEL_TIP_FIRE);
        self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
        self->TiltAtRandom(180.0f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&self->vel, &self->vel, DEG_TO_RAD(180.0f));
        float pitch = TipFire_GetPitch(self->work.driver);
        if (pitch != 0.0f) {
            Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(pitch));
        }
        if (self->work.tipFire.strong) {
            Vec3_Scale(1.5f, &self->vel, &self->vel);
        }
        Mtx44_TransformVec3(&self->vel, root, self->vel);
        Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        Vec3_Set(&self->work.offset, 0.0f, 0.0f, 0.0f);
        self->work.tipFlame.size = Rand_RangeFloat(0.8f, 1.2f);
        int character = KartFx_GetCharacter(self->work.driver);
        self->work.tipFlame.charScale = character < 0 ? 1.0f : g_tipFireCharScales[character];
        self->scale = self->work.tipFlame.size * self->work.tipFlame.charScale;
        if (self->work.tipFire.strong) {
            self->work.tipFlame.size *= 1.5f;
        }
        self->slot.alpha = 1.0f;
        self->work.timers[0] = 3;
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->work.tipFlame.charScale -= 0.15f;
        if (self->work.tipFlame.charScale <= 0.0f) {
            self->HideAndFree();
            return;
        }
    }
    if (!self->work.tipFire.strong) {
        self->slot.alpha = 0.5f * self->scale;
    } else {
        self->slot.alpha = self->scale;
    }
    self->MoveOffset();
    self->StayByAnchor(trans);
    self->scale = self->work.tipFlame.size * self->work.tipFlame.charScale;
    self->PlaceSlot();
    self->TickTimers();
    self->HideInFirstPerson();
}

/* Grains (FXMODEL_CH_A_02_TUBU) from a muffler, flying out in a random
 * cone and falling, or flying at the camera (grain.towardCamera). The sprite is
 * rotated to face its screen-space velocity. */
void KartFx_Tubu_Update(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    Vec trans;
    Vec from;
    Vec to;
    Vec pos;

    KartFx_ReadMuffler(self, root, trans);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_CH_A_02_TUBU);
        self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
        Vec3_Set(&self->slot.color, 1.0f, 0.5f, 0.0f);
        self->slot.alpha = 1.0f;
        Vec3_Copy(&self->pos, &trans);
        Vec3_Set(&self->work.offset, 0.0f, 0.0f, 0.0f);
        self->scale = 0.7f * Rand_RangeFloat(0.5f, 1.5f);
        if (!self->work.grain.towardCamera) {
            Vec3_Set(&self->vel, 0.0f, Rand_RangeFloat(0.6f, 1.0f), 1.3f);
            Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(Rand_RangeFloat(-25.0f, 15.0f)));
            Vec2_RotateY(&self->vel, &self->vel, DEG_TO_RAD(180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
            Vec3_Scale(Rand_RangeFloat(1.8f, 3.0f), &self->vel, &self->vel);
            Mtx44_TransformVec3(&self->vel, root, self->vel);
            Vec3_Subtract_DestFirst(&self->vel, &self->vel, &trans);
        } else {
            Vec *eye = &g_drawEffectCamera.eye;
            float yaw = Vec3_HorizontalYawTo(&self->pos, eye);
            float pitch = Vec3_PitchTo(&self->pos, eye);
            yaw = Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(-15.0f, 15.0f)) + yaw);
            pitch = Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(-15.0f, 15.0f)) + pitch);
            Vec3_Set(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 3.0f));
            Vec2_RotateX(&self->vel, &self->vel, pitch);
            Vec2_RotateY(&self->vel, &self->vel, yaw);
        }
        self->work.timers[0] = (signed char)Rand_RangeInt(5, 15);
        Vec3_Scale(0.2f, &self->vel, &self->vel);
        if (!self->work.grain.towardCamera) {
            self->work.settle.factor = 3.0f;
        } else {
            self->work.settle.factor = 1.0f;
        }
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            Vec3_Scale(5.0f, &self->vel, &self->vel);
            if (!self->work.grain.towardCamera) {
                self->work.timers[0] = 0;
            } else {
                self->work.timers[0] = (signed char)Rand_RangeInt(15, 30);
            }
            self->state++;
        }
        break;
    case DRAWEFFECT_STATE_OUT:
        Float_StepDown(&self->work.settle.factor, 0.5f, 1.0f);
        if (!self->work.grain.towardCamera) {
            self->vel.y -= 0.07f;
        }
        if (self->work.timers[0] == 0 && self->FadeStep(0.1f)) {
            self->Free();
            return;
        }
        break;
    }

    self->MoveOffset();
    self->vel.y -= 0.015f;
    self->StayByAnchor(trans);
    Mtx44_Inverse_GaussJordan(inv, g_drawEffectCamera.world);
    Mtx44_TransformVec3(&from, inv, self->pos);
    Vec3_Add_DestFirst(&to, &self->pos, &self->vel);
    Mtx44_TransformVec3(&to, inv, to);
    Vec3_Subtract_DestFirst(&from, &to, &from);
    self->rot.z = atan2f(from.x, from.y);
    self->slot.SetPositionFromVec(self->pos);
    self->slot.SetRotationZ(2.0f * self->rot.z);
    self->slot.SetScaleVec3(self->scale, self->scale, self->scale);
    if (self->work.grain.towardCamera) {
        if (self->work.driver->effectsEnabled == 0) {
            self->slot.visible = 0;
        } else {
            self->slot.visible = 1;
        }
    }
    self->TickTimers();
    self->HideInFirstPerson();
}

/* A bazooka blast made of three child effects (FXMODEL_BAZOOKA_FLASH, _EXP_S
 * and _EXP_L) pinned to a muffler; each child's scale/alpha follow a
 * 3-key curve over the timer. */
void KartFx_BazookaBlast_Update(DrawEffect *self)
{
    int i;

    DrawEffectWork *group = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (i = 0; i < 3; i++) {
            group->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            self->slot.draw = EffectVfx_KartChildAttached_RenderHook;
            if (group->children[i] != 0) {
                switch (i) {
                case 0:
                    group->children[i]->slot.BindResourceEx(FXMODEL_BAZOOKA_FLASH);
                    break;
                case 1:
                    group->children[i]->slot.BindResourceEx(FXMODEL_BAZOOKA_EXP_S);
                    break;
                case 2:
                    group->children[i]->slot.BindResourceEx(FXMODEL_BAZOOKA_EXP_L);
                    break;
                }
                Vec3_Set(&group->children[i]->slot.color, 1.0f, 0.5f, 0.0f);
            }
        }
        group->clock.time = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    group->clock.time += 0.5f;
    if (7.0f < group->clock.time) {
        DrawEffect_FreeThreeChildren(group);
        self->Free();
        return;
    }

    if (self->variant == DRAWFXSIDE_LEFT) {
        group->driver->GetJointTranslation(KARTJOINT_MUFFLER_L, &self->pos);
    } else {
        group->driver->GetJointTranslation(KARTJOINT_MUFFLER_R, &self->pos);
    }
    self->HideInFirstPerson(group->driver);

    for (i = 0; i < 3; i++) {
        if (group->children[i] != 0) {
            Vec3_Copy(&group->children[i]->pos, &self->pos);
            GrowFadeCurve *curve = &kBazookaBlastCurves[i];
            if (curve->time[0] <= group->clock.time && group->clock.time < curve->time[2]) {
                for (int j = 0; j < 2; j++) {
                    if (curve->time[j] <= group->clock.time && group->clock.time < curve->time[j + 1]) {
                        float blend = (group->clock.time - curve->time[j]) *
                            (1.0f / (curve->time[j + 1] - curve->time[j]));
                        group->children[i]->scale =
                            blend * (curve->scale[j + 1] - curve->scale[j]) + curve->scale[j];
                        group->children[i]->slot.alpha =
                            blend * (curve->alpha[j + 1] - curve->alpha[j]) + curve->alpha[j];
                    }
                }
            } else {
                group->children[i]->scale = 0.0f;
                group->children[i]->slot.alpha = 0.0f;
            }
            group->children[i]->slot.visible = self->slot.visible;
            DrawEffect_PlaceChildUnturned(group->children[i]);
        }
    }
}

static inline void FollowMatrix(DrawEffect *self, Mtx44 root) {
    self->slot.SetMatrix(root);
    Mtx44_GetTranslation_RowMajor(&self->pos, self->slot.mtx);
}

/* The kart effect controller (KartFxState) on a landing. pendingTireStrength
 * comes from KartVisual::ResumeTireEffect (car.cpp passes 2.3 x air time
 * after a hop); at half of it 0.1 or more both wheels on the same terrain
 * give a ring of smoke puffs (road, sand, mud) or water drops and a water
 * ring (water). */
void DrawEffect::DispatchLandingFx(KartFxState *fx, ItemEffectBus *bus, int active) {
    Vec position;
    float base[4][4];
    float strength = fx->pendingTireStrength;
    strength *= 0.5f;
    fx->pendingTireStrength = 0.0f;
    if (strength < 0.1f) return;
    signed char kind = 0;
    if (fx->terrain[0] == fx->terrain[1]) kind = fx->terrain[0];
    fx->kart->GetRootMatrix44(base, &position);
    switch (kind) {
    case TERRAIN_ROAD: case TERRAIN_SAND: case TERRAIN_MUD:
        if (active) {
            float angles[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
            angles[0] = Angle_Wrap(DEG_TO_RAD(70.0f));
            angles[1] = Angle_Wrap(DEG_TO_RAD(-70.0f));
            angles[2] = Angle_Wrap(DEG_TO_RAD(135.0f));
            angles[3] = Angle_Wrap(DEG_TO_RAD(110.0f));
            angles[4] = Angle_Wrap(DEG_TO_RAD(155.0f));
            angles[5] = Angle_Wrap(DEG_TO_RAD(225.0f));
            angles[6] = Angle_Wrap(DEG_TO_RAD(205.0f));
            angles[7] = Angle_Wrap(DEG_TO_RAD(250.0f));
            {
                float sizes[3] = { 0.5f, 1.0f, 1.6f };
                int order[8] = { 1, 1 };
                for (int i = 0; i < 2; ++i) {
                    int first = Rand_RangeInt(0, 2);
                    int second = first + Rand_RangeInt(1, 2);
                    if (second >= 3) second -= 3;
                    order[i * 3 + 2] = first;
                    order[i * 3 + 3] = second;
                    order[i * 3 + 4] = 3 - first - second;
                }
                for (int i = 0; i < 8; ++i) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_LandSmoke_Update);
                    if (effect) {
                        effect->variant = (unsigned char)kind;
                        effect->work.driver = fx->kart;
                        effect->work.landPuff.yaw = angles[i];
                        effect->work.landPuff.strength = strength;
                        effect->work.landPuff.size = sizes[order[i]];
                        effect->work.landSmoke.outer = i >= 2;
                    }
                }
            }
        }
        break;
    case TERRAIN_WATER_SPLASH:
        if (active) {
            float angle = 0.0f;
            for (int i = 0; i < 24; ++i) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_WaterTip_Update);
                if (effect) {
                    effect->work.driver = fx->kart;
                    effect->work.turn.yaw = angle;
                }
                Angle_TurnBy(angle, 15.0f);
            }
        }
        if (g_cupId != CUP_DN && active) {
            SpawnAtKart(KartFx_WaterRing_Update, fx);
        }
        break;
    }
}

/* A smoke puff (FXMODEL_LAND_SMOKE) thrown out from the kart at a jittered
 * yaw. The sprite faces its screen-space velocity and spins while it flies
 * and fades. */
void KartFx_LandSmoke_Update(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec dir;
    Vec from;
    Vec to;
    Vec move;
    Vec side;
    Vec pos;

    self->work.driver->GetRootMatrix44(root, &trans);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        float (*view)[4];

        self->slot.BindResourceEx(FXMODEL_LAND_SMOKE);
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
        float yaw = Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(-5.0f, 5.0f)) + self->work.landPuff.yaw);
        Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&dir, &dir, yaw);
        Mtx44_TransformVec3(&dir, root, dir);
        Vec3_Subtract_DestFirst(&dir, &dir, &trans);
        Vec3_Scale(!self->work.landSmoke.outer ? Rand_RangeFloat(4.0f, 5.5f)
                   : Rand_RangeFloat(5.5f, 7.5f), &self->work.offset, &dir);
        self->StayByAnchor(trans);
        Vec3_Scale(Rand_RangeFloat(0.9f, 1.1f), &self->vel, &dir);
        view = g_drawEffectCamera.view;
        Mtx44_TransformVec3(&from, view, self->pos);
        Vec3_Add_DestFirst(&to, &self->pos, &self->vel);
        Mtx44_TransformVec3(&to, view, to);
        Vec3_Subtract_DestFirst(&move, &to, &from);
        self->rot.z = Angle_Wrap(atan2(move.x, move.y));
        if (0.0f < self->rot.z) {
            Angle_TurnBackBy(self->rot.z, 90.0f);
        } else {
            Angle_TurnBy(self->rot.z, 90.0f);
        }
        /* Original bug: read as `(... * size) ? 0.4f : 0.45f`, so the puff's
         * size is never used. */
        self->scale = (float)(unsigned char)!self->work.landSmoke.outer *
            (self->work.landPuff.size * Rand_RangeFloat(0.7f, 0.9f))
                      ? 0.4f
                      : 0.45f;
        self->slot.alpha = 3.0f * self->work.landPuff.strength;
        KeepAtMost(self->slot.alpha, 1.0f);
        self->work.landPuff.fadeStep = Rand_RangeFloat(0.05f, 0.07f);
        Vec3_Set(&side, 0.0f, 0.0f, 1.0f);
        Mtx44_TransformVec3(&side, root, side);
        Vec3_Subtract_DestFirst(&side, &side, &trans);
        self->work.landPuff.spin = side.x * self->vel.z - side.z * self->vel.x > 0.0f ? 0.02f : -0.02f;
        self->work.landPuff.squash = fabsf(LUTTrig_SinRad(self->work.landPuff.spin));
        self->work.timers[1] = Rand_RangeInt(0, 5);
        self->work.timers[0] = self->work.timers[1] + 4;
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[1] == 0) {
        if (self->FadeStep(self->work.landPuff.fadeStep)) {
            self->Free();
            return;
        }
        if (self->work.timers[0] == 1) {
            self->vel.x *= 0.35f;
            self->vel.z *= 0.35f;
            self->vel.y *= 2.0f;
        }
        self->scale += 0.1f;
        Angle_Turn(self->rot.z, self->work.landPuff.spin);
        self->vel.x *= 0.9f * (1.0f + self->work.landPuff.squash);
        self->vel.z *= 0.9f * (1.0f + self->work.landPuff.squash);
        self->vel.y *= 0.9f * (1.0f - self->work.landPuff.squash);
        self->MoveOffset();
        self->StayByAnchor(trans);
        self->slot.SetPositionFromVec(self->pos);
        self->slot.SetRotationZ(self->rot.z);
        self->slot.SetScaleVec3(self->scale, self->scale, self->scale);
        self->HideInFirstPerson();
    } else {
        self->slot.visible = 0;
    }
    self->TickTimers();
}

/* A water drop (FXMODEL_TIP_WATER1/2) of the ring thrown up all round a
 * landing kart (work.turn.yaw: its place in the ring), up and outward; it
 * rides with the kart, sinks and fades after 10 frames. */
void KartFx_WaterTip_Update(DrawEffect *self)
{
    float kart[4][4];
    Vec origin;
    float yaw;

    self->work.driver->GetRootMatrix44(kart, &origin);
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->BindEither(FXMODEL_TIP_WATER1, FXMODEL_TIP_WATER2);
        yaw = Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(-5.0f, 5.0f)) + self->work.turn.yaw);
        Vec3_Set(&self->work.offset, 0.0f, 2.0f, Rand_RangeFloat(7.0f, 9.0f));
        Vec2_RotateY(&self->work.offset, &self->work.offset, yaw);
        Mtx44_TransformVec3(&self->work.offset, kart, self->work.offset);
        Vec3_Subtract_DestFirst(&self->work.offset, &self->work.offset, &origin);
        Vec3_Set(&self->vel, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(Rand_RangeFloat(-45.0f, -20.0f)));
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

    if (self->work.timers[0] == 0 && self->FadeStep(0.2f)) {
        self->Free();
        return;
    }
    self->vel.y -= 0.09f;
    self->MoveOffset();
    self->StayByAnchor(origin);
    self->PlaceSlotUnturned();
    self->TickTimers();
    self->HideInFirstPerson();
}

/* A ripple (FXMODEL_PLATE_WATERRING) under a kart in water: it spreads at
 * a random rate from a random size, 2 above the kart's root, and fades out
 * over 10 frames. */
void KartFx_WaterRing_Update(DrawEffect *self)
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
    if (self->FadeStep(0.1f)) {
        self->Free();
        return;
    }
    self->work.swell.grow += self->work.swell.rate;
    self->scale = self->work.swell.base * self->work.swell.grow;
    self->work.driver->GetRootMatrix44(root);
    Matrix4_FromScale(local, self->scale);
    Matrix4_PreMultiplyTranslation(0.0f, 2.0f, 0.0f, local, local);
    Matrix4_Multiply(root, local, root);
    FollowMatrix(self, root);
    self->HideInFirstPerson();
}

/* One drift spark, on the wheels' sides in turn. */
static inline void SpawnDriftSpark(KartFxState *fx) {
    DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_DriftSpark_Update);
    if (effect) {
        effect->variant = fx->driftSide;
        effect->work.driver = fx->kart;
        Vec3_Copy(&effect->vel, &fx->travel);
        effect->scale = fx->driftGrowth;
    }
    fx->driftSide ^= 1;
    fx->driftCooldown = 5;
}

/* The kart effect controller (KartFxState) spawns the smoke, tyre marks,
 * water, mud, grass and drift effects for the terrain under the wheels
 * (KartFxState::terrain) and how hard the tyres slip (tireStrength). */
void DrawEffect::DispatchTerrainFx(KartFxState *fx, ItemEffectBus *bus, int active) {
    if (active) {
        for (int i = 0; i < 2; ++i) {
            StatePair kinds = { { TERRAIN_MUD, TERRAIN_SAND } };
            if (fx->terrain[0] == kinds.value[i] &&
                fx->terrain[1] == kinds.value[i] &&
                fx->tireStrength < 0.5f &&
                2.0f <= fx->speed && !fx->smokeCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Smoke_Update);
                if (effect) {
                    Mtx44_GetTranslation_RowMajor(&effect->pos,
                        fx->kart->GetKartRootMtx());
                    effect->work.spray.ground = kinds.value[i];
                    if (fx->kart->effectsEnabled) effect->work.driver = fx->kart;
                }
                fx->smokeCooldown = 6;
            }
        }
    }
    if (fx->smokeCooldown) --fx->smokeCooldown;
    for (int kind = 0; kind < 3; ++kind) {
        for (int side = 0; side < 2; ++side) {
            signed char kinds[3] = { TERRAIN_ROAD, TERRAIN_MUD, TERRAIN_SAND };
            if (fx->terrain[side] == kinds[kind] &&
                fx->kart->effectsEnabled &&
                (kind != 0 || 0.1f <= fx->tireStrength) &&
                fx->tireStrength < 0.5f) {
                if (!fx->tireMark[kind][side]) {
                    fx->tireMark[kind][side] = DrawEffect_SpawnDirect(KartFx_TireMark_Update);
                    if (fx->tireMark[kind][side]) {
                        fx->tireMark[kind][side]->work.driver = fx->kart;
                        Vec3_Copy(&fx->tireMark[kind][side]->vel, &fx->travel);
                        fx->tireMark[kind][side]->variant = (unsigned char)side;
                        fx->tireMark[kind][side]->work.tireMark.ground = fx->terrain[side];
                    }
                }
            } else if (fx->tireMark[kind][side]) {
                if (fx->terrain[side] != kinds[kind])
                    fx->tireMark[kind][side]->finished = TIREMARK_DETACH;
                else fx->tireMark[kind][side]->finished = TIREMARK_FADE;
                fx->tireMark[kind][side] = 0;
            }
        }
    }
    if (active && fx->terrain[0] == TERRAIN_WATER_SPLASH && fx->terrain[1] == TERRAIN_WATER_SPLASH && !fx->sideWater) {
        StartFollowing(fx->sideWater, KartFx_SideWaterPair_Update, fx, this);
    }
    if (active && bus->HasFlag(ITEMFX_AMA_GUMO) &&
        2.0f <= fx->speed && !fx->ringCooldown) {
        SpawnAtKart(KartFx_WaterRingWake_Update, fx);
        fx->ringCooldown = 5;
    }
    if (fx->ringCooldown) --fx->ringCooldown;
    if (active) {
        StatePair state;
        state.value[0] = fx->terrain[0];
        state.value[1] = fx->terrain[1];
        if (bus->HasFlag(ITEMFX_AMA_GUMO)) {
            state.value[0] = TERRAIN_WATER_SPLASH;
            state.value[1] = TERRAIN_WATER_SPLASH;
        }
        for (int kind = 0; kind < 2; ++kind) {
            for (int side = 0; side < 2; ++side) {
                StatePair kinds = { { TERRAIN_WATER_SPLASH, TERRAIN_MUD_SPLASH } };
                if (state.value[side] == kinds.value[kind] && 2.0f <= fx->speed) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_MudOrWaterTip_Update);
                    if (effect) {
                        effect->work.driver = fx->kart;
                        Vec3_Copy(&effect->vel, &fx->travel);
                        effect->variant = (unsigned char)side;
                        effect->work.spray.ground = state.value[side];
                        if (kind == 0 && Rand_RangeIntMax(15) % 2 != 0) effect->work.spray.fromTire = 1;
                    }
                }
            }
        }
    }
    if (active) {
        for (int side = 0; side < 2; ++side) {
            if (fx->terrain[side] == TERRAIN_MUD_SPLASH && 2.0f <= fx->speed && !fx->mudCooldown) {
                SpawnSide(KartFx_Mud_Update, fx, side);
                fx->mudCooldown = 3;
            }
        }
    }
    if (fx->mudCooldown) --fx->mudCooldown;
    if (active && fx->terrain[0] == TERRAIN_GRASS && fx->terrain[1] == TERRAIN_GRASS && !fx->grassAhead) {
        StartFollowing(fx->grassAhead, KartFx_GrassAhead_Update, fx, this);
    }
    if (active && fx->terrain[0] == TERRAIN_GRASS && fx->terrain[1] == TERRAIN_GRASS &&
        2.0f < fx->speed && !fx->grassCooldown) {
        SpawnAtKart(KartFx_GrassBehind_Update, fx);
        fx->grassCooldown = 15;
    }
    if (fx->grassCooldown) --fx->grassCooldown;
    if (0.1f <= fx->tireStrength) {
        Float_StepUp(&fx->driftGrowth, 0.05f, 1.0f);
    } else fx->driftGrowth = 0.0f;
    if (active && 0.1f <= fx->tireStrength && !fx->driftCooldown) {
        SpawnDriftSpark(fx);
    }
    if (fx->driftCooldown) --fx->driftCooldown;
    if (active && 0.1f <= fx->tireStrength && !fx->driftGlow) {
        StartFollowing(fx->driftGlow, KartFx_DriftGlow_Update, fx, this);
    }
    if (0.5f <= fx->tireStrength) {
        Float_StepUp(&fx->blurGrowth, 0.05f, 1.0f);
    } else {
        fx->blurGrowth -= 0.05f;
        if (fx->blurGrowth < 0.0) fx->blurGrowth = 0.0f;
    }
    if (active && fx->blurGrowth) {
        for (int side = 0; side < 2; ++side) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_DriftBlur_Update);
            if (effect) {
                effect->variant = (unsigned char)side;
                effect->work.driver = fx->kart;
                effect->work.blur.strength = fx->blurGrowth;
            }
        }
    }
}

const Vec g_kartSmokeOffset = { 0.0f, 0.0f, -10.0f };
const Vec g_unusedOffsetLeft = { -2.0f, 0.0f, 0.0f };
const Vec g_unusedOffsetRight = { 2.0f, 0.0f, 0.0f };

/* Colours the puff by the ground and starts it near the kart, at a random
 * size. */
static inline void Smoke_Setup(DrawEffect *self, Vec &kartPos) {
    self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W);
    switch (self->work.spray.ground) {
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
    self->work.kartSmoke.grow = 1.0f;
    self->work.kartSmoke.size = 3.0f * Rand_RangeFloat(0.5f, 1.5f);
    self->work.kartSmoke.alpha = 0.0f;
    if (self->work.driver != 0) {
        Vec3_Copy(&self->pos, &kartPos);
    }
    self->pos.x += Rand_RangeFloat(-2.0f, 2.0f);
    self->pos.y += Rand_RangeFloat(-2.0f, 2.0f);
    self->pos.z += Rand_RangeFloat(-2.0f, 2.0f);
    if (self->work.driver != 0) {
        Vec3_Copy(&self->work.offset, &kartPos);
        Vec3_Subtract_DestFirst(&self->work.origin, &self->pos, &kartPos);
        self->work.kartSmoke.reach = 0.0f;
    }
    self->state++;
}

/* A smoke puff (FXMODEL_SMOKE_NORMAL_W) spawned at a jittered point behind
 * the kart, tinted by the terrain in work.spray.ground (sand pale yellow, mud
 * brown and thicker); it fades in, follows the kart with growing slack, then
 * grows and fades out. */
void KartFx_Smoke_Update(DrawEffect *self)
{
    Vec kartPos;
    Vec pos;

    if (self->work.driver != 0) {
        float root[4][4];
        self->work.driver->GetRootMatrix44(root);
        Mtx44_TransformVec3(&kartPos, root, g_kartSmokeOffset);
    }

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        Smoke_Setup(self, kartPos);
    case DRAWEFFECT_STATE_RUN:
        self->work.kartSmoke.alpha += 0.25f;
        if (1.0f <= self->work.kartSmoke.alpha) {
            self->work.kartSmoke.alpha = 1.0f;
            self->state++;
        }
        break;
    case DRAWEFFECT_STATE_OUT:
        self->work.kartSmoke.grow += 0.015f;
        self->work.kartSmoke.alpha -= 0.05f;
        if (self->work.kartSmoke.alpha <= 0.0f) {
            self->Free();
            return;
        }
        break;
    }

    if (self->work.driver != 0) {
        Vec diff;
        Vec3_Subtract_DestFirst(&diff, &self->work.offset, &kartPos);
        float len = Vec3_Magnitude(&diff);
        if (len && self->work.kartSmoke.reach < len) {
            Vec3_Scale(1.0f / len * self->work.kartSmoke.reach, &diff, &diff);
            Vec3_Add_DestFirst(&self->work.offset, &kartPos, &diff);
        }
        Vec3_Add_DestFirst(&self->pos, &self->work.offset, &self->work.origin);
        self->work.kartSmoke.reach += 1.0f;
    }

    self->scale = self->work.kartSmoke.grow * self->work.kartSmoke.size;
    if (self->work.spray.ground != TERRAIN_MUD) {
        self->slot.alpha = 0.5f * self->work.kartSmoke.alpha;
    } else if (self->work.driver == 0) {
        self->slot.alpha = 0.8f * self->work.kartSmoke.alpha;
    } else {
        self->slot.alpha = 0.8f * self->work.kartSmoke.alpha;
    }
    self->HideInFirstPerson();
    self->PlaceSlotUnturned();
}

/* Each piece takes the place of the one ahead of it. */
static inline void ShiftBack(DrawEffectWork *mark) {
    for (int i = 4; i >= 1; i--) {
        DrawEffect *cur = mark->children[i];
        if (cur != 0 && mark->children[i - 1] != 0) {
            Vec3_Copy(&cur->pos, &mark->children[i - 1]->pos);
            Vec3_Copy(&mark->children[i]->rot, &mark->children[i - 1]->rot);
            mark->children[i]->scale = mark->children[i - 1]->scale;
            mark->children[i]->work.tireMark.drawn = mark->children[i - 1]->work.tireMark.drawn;
        }
    }
}

/* The matrix of the wheel on the ground that this track belongs to. */
static inline void GetWheelMatrix(DrawEffect *self, DrawEffectWork *mark, float (*m)[4]) {
    switch (self->variant) {
    case 0:
        mark->driver->GetJointMatrix44(KARTJOINT_GROUND_RL, m);
        break;
    case 1:
        mark->driver->GetJointMatrix44(KARTJOINT_GROUND_RR, m);
        break;
    case 2:
        mark->driver->GetJointMatrix44(KARTJOINT_GROUND_FL, m);
        break;
    case 3:
        mark->driver->GetJointMatrix44(KARTJOINT_GROUND_FR, m);
        break;
    }
}

/* A tyre mark, a chain of six ribbon segments (drawn with TireSprite_Queue,
 * the texture picked by the terrain in tireMark.ground) that trails a wheel.
 * The head effect (place 0) follows the joint, spawns five child segments and,
 * whenever it has moved more than 6, shifts every segment's pose one link down
 * the chain; each segment rebuilds its matrix and the two end points the
 * ribbon renderer joins. When finished, TIREMARK_DETACH leaves the segments
 * behind to fade slowly, TIREMARK_FADE fades the chain out. */
void KartFx_TireMark_Update(DrawEffect *self)
{
    DrawEffectWork *mark = &self->work;
    float m[4][4];
    float mc[4][4];
    float ms[4][4];
    Vec pos;
    Vec travel;
    int i;

    if (self->work.tireMark.place == 0) {
        GetWheelMatrix(self, mark, m);
        float groundY;

        Mtx44_GetTranslation_ColMajor(&pos, m);
        if (ItemObject_GetGroundTypeAt(pos, &groundY)) {
            pos.y = 0.85f + groundY;
        }
    }

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        switch (mark->tireMark.ground) {
        case TERRAIN_ROAD:
            self->slot.flags = TIRECELL_ROAD;
            break;
        case TERRAIN_MUD:
            self->slot.flags = TIRECELL_MUD;
            break;
        case TERRAIN_SAND:
            self->slot.flags = TIRECELL_SAND;
            break;
        default:
            self->slot.flags = TIRECELL_ROAD;
            break;
        }
        if (mark->tireMark.place == 5) {
            self->slot.flags++;
        }
        self->slot.draw = TireSprite_Queue;
        self->slot.alpha = 0.8f;
        self->slot.visible = 0;
        mark->tireMark.drawn = 0;
        if (mark->tireMark.place == 0) {
            Vec3_Copy(&mark->offset, &pos);
            for (i = 0; i < 5; i++) {
                mark->children[i] = DrawEffect_SpawnDirect(KartFx_TireMark_Update);
                if (mark->children[i] != 0) {
                    mark->children[i]->work.tireMark.place = i + 1;
                    mark->children[i]->work.tireMark.ground = mark->tireMark.ground;
                    mark->children[i]->work.driver = mark->driver;
                }
            }
        }
        int idx = KartFx_GetCharacter(mark->driver);
        if (idx < 0) {
            mark->tireMark.halfWidth = 2;
        } else {
            mark->tireMark.halfWidth = (int)g_tireMarkScales[idx];
        }
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN:
        if (mark->tireMark.place == 0) {
            if (6.0f < Vec3_Distance(&pos, &mark->offset)) {
                ShiftBack(mark);
                if (mark->children[0] != 0) {
                    Vec3_Subtract_DestFirst(&travel, &pos, &mark->offset);
                    Vec3_Copy(&mark->children[0]->pos, &pos);
                    mark->children[0]->rot.x = Vec3_ToPitch(&travel);
                    mark->children[0]->rot.y = Vec3_ToYaw(&travel);
                    mark->children[0]->rot.z = Item_ProbeLateralGroundPitch(mark->children[0]->pos,
                                                                         mark->children[0]->rot.y, 2.0f,
                                                                         1.0f);
                    mark->children[0]->scale = Vec3_Magnitude(&travel);
                    mark->children[0]->work.tireMark.drawn = 1;
                }
                for (i = 0; i < 5; i++) {
                    if (mark->children[i] != 0) {
                        Vec3_Copy(&mark->children[i]->slot.fixedPos, &pos);
                    }
                    mark->children[i]->ChainBuildMatrix(mc);
                    mark->children[i]->ChainUpdateEnds();
                }
                for (i = 4; i > 0; i--) {
                    mark->children[i]->ChainLink(mark->children[i - 1]);
                    if (mark->children[i] != 0 && mark->children[i - 1] != 0) {
                        if (mark->children[i]->work.tireMark.drawn == 0) {
                            mark->children[i - 1]->slot.flags |= TIRECELL_END;
                        } else {
                            mark->children[i - 1]->slot.flags &= ~TIRECELL_END;
                        }
                    }
                }
                Vec3_Copy(&mark->offset, &pos);
            }
            Vec3_Copy(&self->pos, &pos);
            Vec3_Subtract_DestFirst(&self->vel, &self->pos, &mark->offset);
            self->scale = Vec3_Magnitude(&self->vel);
            self->rot.x = Vec3_ToPitch(&self->vel);
            self->rot.y = Vec3_ToYaw(&self->vel);
            self->rot.z = Item_ProbeLateralGroundPitch(self->pos, self->rot.y, 2.0f,
                                                         1.0f);
            self->ChainBuildMatrix(ms);
            self->ChainUpdateEnds();
            mark->children[0]->ChainLink(self);
            Vec3_Copy(&self->slot.fixedPos, &pos);
        }
        if (self->finished == TIREMARK_DETACH) {
            if (mark->tireMark.place == 0) {
                for (i = 0; i < 5; i++) {
                    DrawEffect_FinishAndClear(&mark->children[i]);
                }
            }
            self->state++;
            return;
        }
        if (self->finished == TIREMARK_FADE) {
            self->slot.alpha -= 0.02f;
            for (i = 0; i < 5; i++) {
                if (mark->children[i] != 0) {
                    mark->children[i]->slot.alpha = self->slot.alpha;
                }
            }
            if (self->slot.alpha < 0.0f) {
                for (i = 0; i < 5; i++) {
                    DrawEffect_FreeIfAny(&mark->children[i]);
                }
                self->Free();
                return;
            }
        }
        break;
    case DRAWEFFECT_STATE_OUT:
        if (self->FadeStep(0.01f)) {
            self->Free();
            return;
        }
        break;
    }

    if (mark->tireMark.drawn) {
        if (mark->driver->effectsEnabled == 0) {
            self->slot.visible = 0;
        } else self->HideInFirstPerson(mark->driver);
    }
}

/* The water thrown up on the kart's two sides. children[0] is the kart effect
 * controller both follow; [1] and [2] are the sides. */
void KartFx_SideWaterPair_Update(DrawEffect *self)
{
    DrawEffectWork *links = &self->work;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        for (int i = 0; i < 2; i++) {
            links->children[i + 1] = DrawEffect_SpawnDirect(KartFx_SideWater_Update);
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

static inline void SideWater_Setup(DrawEffect *self) {
    if (self->variant == SIDEWATER_IN) {
        self->slot.BindResource(FXMODEL_SIDEWATER_IN);
    } else {
        self->slot.BindResource(FXMODEL_SIDEWATER_OUT);
    }
}

/* Side water splash (FXMODEL_SIDEWATER_IN or _OUT) on the kart root while both
 * wheels are in splashing water and the kart is not nearly still. Its height
 * follows a 5-key piecewise-linear curve over the frame counter. */
void KartFx_SideWater_Update(DrawEffect *self)
{
    DrawEffect *controller;  /* the kart effect controller (KartFx_Master_Update) */

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        SideWater_Setup(self);
        self->slot.SetMatrixSourceEnabled(1);
        self->slot.alpha = 1.0f;
        self->scale = 1.0f;
        self->work.gate.on = 0;
        self->work.sideWater.frame = 0.0f;
        self->work.sideWater.height = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    controller = self->work.children[0];
    int active = 0;
    if (controller != 0 && controller->kartFx.terrain[0] == TERRAIN_WATER_SPLASH &&
        controller->kartFx.terrain[1] == TERRAIN_WATER_SPLASH && 2.0f <= controller->kartFx.speed) {
        active = 1;
    }
    if (active && !self->work.gate.on) {
        self->work.sideWater.frame = 0.0f;
    }
    self->work.gate.on = active;
    Float_StepUp(&self->work.sideWater.frame, 1.0f, 60.0f);
    if (active) {
        self->work.sideWater.height = 1.0f;
    }
    /* Also in the frame that has just set it to 1, so 0.7 at most. */
    Float_StepDown(&self->work.sideWater.height, 0.3f, 0.0f);
    if (self->work.sideWater.height) {
        self->slot.visible = 1;
        self->HideInFirstPerson();
    } else {
        self->slot.visible = 0;
    }

    if (self->slot.visible) {
        float root[4][4];
        float scale[4][4];
        int idx = self->variant;

        float height = g_sideWaterCurves[idx].Evaluate(self->work.sideWater.frame);

        height /= 100.0f;
        if (!height) {
            self->slot.visible = 0;
            return;
        }
        self->work.driver->GetRootMatrix44(root);
        Matrix4_Identity(scale);
        Mtx44_Scale_PerAxis(scale, scale, 1.0f, height * self->work.sideWater.height, 1.0f);
        Matrix4_Multiply(root, scale, root);
        FollowMatrix(self, root);
    }
}

/* A water ring (FXMODEL_PLATE_WATERRING) that a kart under the rain cloud
 * leaves: starts 5 in front of its root and drifts back, growing at a random
 * rate while it fades. */
void KartFx_WaterRingWake_Update(DrawEffect *self)
{
    float m[4][4];
    float t[4][4];
    float kart[4][4];
    Vec origin;

    self->work.driver->GetRootMatrix44(kart, &origin);
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_PLATE_WATERRING);
        self->slot.SetMatrixSourceEnabled(1);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateY(&self->vel, &self->vel, DEG_TO_RAD(180.0f));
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
        if (self->FadeStep(0.1f)) {
            self->HideAndFree();
            return;
        }
        self->work.swell.grow += self->work.swell.rate;
        self->scale = self->work.swell.base * self->work.swell.grow;
        self->MoveOffset();
        Matrix4_FromScale(m, self->scale);
        Matrix4_PreMultiplyTranslation(0.0f, 0.0f, 5.0f, m, m);
        Matrix4_Multiply(m, m, kart);
        Matrix4_Identity(t);
        Mtx44_Translate(t, t, self->work.offset);
        Matrix4_Multiply(m, m, t);
        FollowMatrix(self, m);
        break;
    }

    self->HideInFirstPerson();
}

/* Up and to the back, flatter from a tire. */
static inline void WaterTip_Aim(DrawEffect *self, Vec &dir) {
    if (!self->work.spray.fromTire) {
        Vec3_Set(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.0f, 1.5f));
        Vec2_RotateX(&dir, &dir, DEG_TO_RAD(Rand_RangeFloat(-60.0f, -45.0f)));
        Vec2_RotateY(&dir, &dir, DEG_TO_RAD(180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
    } else {
        Vec3_Set(&dir, 0.0f, 0.0f, Rand_RangeFloat(1.5f, 2.0f));
        Vec2_RotateX(&dir, &dir, DEG_TO_RAD(Rand_RangeFloat(-45.0f, -20.0f)));
        Vec2_RotateY(&dir, &dir, DEG_TO_RAD(180.0f + Rand_RangeFloat(-20.0f, 20.0f)));
    }
}

/* The place on the kart it starts from. */
static inline void MudOrWaterTip_GetPlace(DrawEffect *self, Vec &joint) {
    if (!self->work.spray.fromTire) {
        if (self->variant == DRAWFXSIDE_LEFT) {
            self->work.driver->GetJointTranslation(KARTJOINT_GROUND_RL, &joint);
        } else {
            self->work.driver->GetJointTranslation(KARTJOINT_GROUND_RR, &joint);
        }
    } else if (self->variant == DRAWFXSIDE_LEFT) {
        self->work.driver->GetJointTranslation(KARTJOINT_TIRE_RL, &joint);
    } else {
        self->work.driver->GetJointTranslation(KARTJOINT_TIRE_RR, &joint);
    }
}

/* Mud (FXMODEL_DORO_L/_S) or, on splashing water, water drops
 * (FXMODEL_TIP_WATER1/2) thrown from a wheel joint. They burst out, slow
 * down, drop and fade. */
void KartFx_MudOrWaterTip_Update(DrawEffect *self)
{
    float root[4][4];
    Vec joint;
    Vec trans;
    Vec dir;
    Vec pos;

    MudOrWaterTip_GetPlace(self, joint);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        if (self->work.spray.ground == TERRAIN_WATER_SPLASH) {
            self->BindEither(FXMODEL_TIP_WATER1, FXMODEL_TIP_WATER2);
        } else {
            self->BindEither(FXMODEL_DORO_S, FXMODEL_DORO_L);
        }
        if (self->work.spray.ground == TERRAIN_WATER_SPLASH) {
            self->slot.alpha = 1.0f;
        } else {
            self->slot.alpha = 0.8f;
        }
        self->work.spark.size = Rand_RangeFloat(0.6f, 1.4f);
        self->work.spark.life = 1.0f;
        switch ((unsigned char)self->slot.resource) {
        case FXMODEL_TIP_WATER1:
            self->work.spark.size *= 0.4f;
            break;
        case FXMODEL_TIP_WATER2:
            self->work.spark.size *= 0.4f;
            break;
        case FXMODEL_DORO_S:
            self->work.spark.size *= 0.4f;
            break;
        case FXMODEL_DORO_L:
            self->work.spark.size *= 0.1f;
            break;
        }
        self->work.driver->GetRootMatrix44(root, &trans);
        float yaw = Mtx44_GetYawOfPosZ(root);
        if (self->work.spray.ground == TERRAIN_WATER_SPLASH) {
            WaterTip_Aim(self, dir);
        } else {
            float rel = Angle_Wrap(Vec3_ToYaw(&self->vel) - yaw);
            Vec3_Set(&dir, 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&dir, &dir, DEG_TO_RAD(Rand_RangeFloat(-50.0f, -45.0f)));
            Vec2_RotateY(&dir, &dir, rel);
            Vec2_RotateY(&dir, &dir, DEG_TO_RAD(180.0f + Rand_RangeFloat(-15.0f, 15.0f)));
        }
        Mtx44_TransformVec3(&dir, root, dir);
        Vec3_Subtract_DestFirst(&self->vel, &dir, &trans);
        self->work.offset.x = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.offset.y = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.offset.z = Rand_RangeFloat(-2.0f, 2.0f);
        self->work.timers[0] = 0;
        Vec3_Scale(0.2f, &self->vel, &self->vel);
        self->TiltAtRandom(180.0f);
        self->work.spark.spin = DEG_TO_RAD(Rand_RangeFloat(-10.0f, 10.0f));
        self->state++;
    }
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            Vec3_Scale(5.0f, &self->vel, &self->vel);
            self->work.timers[0] = 5;
            self->state++;
        }
        break;
    case DRAWEFFECT_STATE_OUT:
        if (self->work.spray.ground == TERRAIN_WATER_SPLASH) {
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

    self->MoveOffset();
    self->StayByAnchor(joint);
    Angle_Turn(self->rot.z, self->work.spark.spin);
    self->scale = self->work.spark.size * self->work.spark.life;
    self->PlaceSlot();
    for (int i = 0; i < 4; i++) {
        Timer_Tick(&self->work.timers[i]);
    }
    self->HideInFirstPerson();
}

/* A mud clod (FXMODEL_DORO_L or FXMODEL_DORO_S) spinning around one of the
 * kart's rear joints. */
void KartFx_Mud_Update(DrawEffect *self)
{
    Vec trans;
    Vec joint;
    Vec pos;
    float root[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (Rand_RangeIntMax(16) % 16 != 0) {
            self->slot.BindResourceEx(FXMODEL_DORO_S);
        } else {
            self->slot.BindResourceEx(FXMODEL_DORO_L);
        }
        self->slot.alpha = 0.0f;
        self->work.orbit.size = Rand_RangeFloat(0.8f, 1.2f);
        self->work.orbit.angle = 0.0f;
        self->work.offset.x = Rand_RangeFloat(-1.0f, 1.0f);
        self->work.offset.y = 0.0f;
        self->work.offset.z = 0.0f;
        self->work.timers[0] = 5;
        self->TiltAtRandom(180.0f);
        self->work.orbit.spin = DEG_TO_RAD(Rand_RangeFloat(-10.0f, 10.0f));
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        if (self->FadeStep(0.6f / 10.0f)) {
            self->Free();
            return;
        }
    } else {
        Float_StepUp(&self->slot.alpha, 0.1f, 0.6f);
    }

    Angle_TurnBy(self->work.orbit.angle, 8.0f);
    Vec3_Set(&self->pos, 0.0f, -2.5f, 0.0f);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->work.offset);
    Vec3_Scale(self->work.driver->GetKartSizeFactor(), &self->pos, &self->pos);
    Vec2_RotateX(&self->pos, &self->pos, self->work.orbit.angle);
    self->work.driver->GetRootMatrix44(root);
    Mtx44_TransformVec3(&self->pos, root, self->pos);
    Mtx44_GetTranslation_ColMajor(&trans, root);
    Vec3_Subtract_DestFirst(&self->pos, &self->pos, &trans);
    int joints[2] = { KARTJOINT_TIRE_RL, KARTJOINT_TIRE_RR };
    self->work.driver->GetJointTranslation(joints[self->variant], &joint);
    Vec3_Add_DestFirst(&self->pos, &joint, &self->pos);
    self->pos.y += 0.5f;
    Angle_Turn(self->rot.z, self->work.orbit.spin);
    self->scale = 0.4f * self->work.orbit.size;
    self->PlaceSlot();
    self->TickTimers();
    self->HideInFirstPerson();
}

/* Fades in while a wheel is on grass, out otherwise. */
static inline void ShowOnGrass(DrawEffect *self) {
    if (self->work.children[0]->kartFx.terrain[0] == TERRAIN_GRASS ||
        self->work.children[0]->kartFx.terrain[1] == TERRAIN_GRASS) {
        self->FadeIn(0.1f);
        self->slot.visible = 1;
    } else if (self->FadeStep(0.1f)) {
        self->slot.alpha = 0.0f;
        self->slot.visible = 0;
    }
    float speed = Vec3_Magnitude(&self->work.children[0]->kartFx.travel) / 3.0f;
    KeepWithin(speed, 0.0f, 3.0f);
    self->slot.SetAnimSpeed(speed);
}

/* Grass thrown ahead (FXMODEL_GRASS_AHEAD) on the kart root, turned 180
 * degrees about Y. It fades in while a wheel is on grass and plays faster with
 * the kart's speed. */
void KartFx_GrassAhead_Update(DrawEffect *self)
{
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
        ShowOnGrass(self);
    }

    if (self->slot.alpha < 0.0f) {
        self->slot.visible = 0;
    } else self->HideInFirstPerson();

    if (self->slot.visible && self->work.driver != 0) {
        float root[4][4];
        float rot[4][4];
        self->work.driver->GetRootMatrix44(root);
        Matrix4_Identity(rot);
        Matrix4_PreMultiplyRotY(DEG_TO_RAD(180.0f), rot, rot);
        Matrix4_Multiply(root, rot, root);
        FollowMatrix(self, root);
    }
}

/* Grass thrown up behind a kart driving on grass (FXMODEL_GRASS_BEHIND),
 * 12 behind the kart at a random sideways offset, following it until the
 * animation is done. */
void KartFx_GrassBehind_Update(DrawEffect *self)
{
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
    if (self->slot.AnimState() == SPRITE_ANIM_DONE) {
        self->Free();
        return;
    }
    if (self->work.driver != 0) {
        float root[4][4];
        float local[4][4];

        self->work.driver->GetRootMatrix44(root);
        float x = 5.0f * self->work.offset.x;
        float y = self->work.offset.y;
        float z = self->work.offset.z - 12.0f;
        Matrix4_Identity(local);
        Matrix4_PreMultiplyTranslation(x, y, z, local, local);
        Matrix4_Multiply(root, local, root);
        FollowMatrix(self, root);
    }
    self->HideInFirstPerson();
}

/* Drift spark flare (FXMODEL_DRIFT_SPARK) at a rear wheel joint on the outer
 * side of the slide. It pulses with a sine over its short life and is aimed
 * outward from the kart. */
void KartFx_DriftSpark_Update(DrawEffect *self)
{
    float root[4][4];
    Vec slide;
    Vec trans;
    Vec joint;
    Vec pos;
    Vec dir;
    Vec rot;

    self->work.driver->GetRootMatrix44(root);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_DRIFT_SPARK);
        Vec2_RotateY(&slide, &self->vel, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            self->work.driftSide.right = 1;
        } else {
            self->work.driftSide.right = 0;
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

    self->HideInFirstPerson();
    self->work.streak.t += 0.1f;
    if (1.0f < self->work.streak.t) {
        self->Free();
        return;
    }

    self->scale = 0.4f * self->work.driver->GetKartSizeFactor();
    float sx = self->scale;
    float swing = sinf(DEG_TO_RAD(180.0f) * self->work.streak.t);
    float sy = 4.0f * (self->scale * ((1.0f + swing) / 2.0f)) * self->work.streak.height;
    if (self->variant != DRAWFXSIDE_LEFT) {
        sy *= 0.5f;
    }
    self->slot.SetScaleVec3(sx, sy, self->scale);
    float yaw = DEG_TO_RAD(45.0f * self->work.streak.t + 135.0f);
    if (self->work.driftSide.right) {
        yaw *= -1.0f;
    }
    float size = 2.2f * self->work.driver->GetKartSizeFactor();
    Mtx44_GetTranslation_ColMajor(&trans, root);
    if (!self->work.driftSide.right) {
        self->work.driver->GetJointTranslation(KARTJOINT_GROUND_RL, &joint);
    } else {
        self->work.driver->GetJointTranslation(KARTJOINT_GROUND_RR, &joint);
    }
    Vec3_Set(&pos, 0.0f, 0.0f, 1.5f * size);
    Vec2_RotateY(&pos, &pos, yaw);
    Mtx44_TransformVec3(&pos, root, pos);
    Vec3_Subtract_DestFirst(&pos, &pos, &trans);
    Vec3_Add_DestFirst(&pos, &pos, &joint);
    Vec3_Set(&dir, 0.0f, 0.0f, 1.0f);
    Vec2_RotateX(&dir, &dir, DEG_TO_RAD(30.0f));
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
    self->TickTimers();
}

/* Shows while the tires skid. */
static inline void DriftGlow_Fade(DrawEffect *self, KartFxState *payload) {
    if (0.1f <= payload->tireStrength) {
        Float_StepUp(&self->work.driftGlow.alpha, 0.1f, 1.0f);
        self->work.gate.on = 1;
    } else {
        self->work.driftGlow.alpha -= 0.05f;
        if (self->work.driftGlow.alpha < 0.0f) {
            self->work.driftGlow.alpha = 0.0f;
            self->work.gate.on = 0;
        }
    }
}

/* The glow has the spark's colour and a size per character. */
static inline void DriftGlow_Setup(DrawEffect *self) {
    self->slot.BindResource(FXMODEL_DRIFT_GLOW);
    self->slot.SetMatrixSourceEnabled(1);
    self->work.driftGlow.alpha = 0.0f;
    self->work.driftGlow.scroll = 0.0f;
    if (KartFx_GetCharacter(self->work.driver) >= 0) {
        self->slot.color = g_driftSparkColor;
    }
    self->state++;
    self->work.gate.on = 0;
    int character = KartFx_GetCharacter(self->work.driver);
    self->work.driftGlow.charScale = character < 0 ? 1.0f : g_driftGlowCharScales[character];
}

/* The glow behind the kart while it drifts. */
void KartFx_DriftGlow_Update(DrawEffect *self)
{
    float root[4][4];

    KartFxState *payload = &self->work.children[0]->kartFx;

    self->work.driver->GetRootMatrix44(root);

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        DriftGlow_Setup(self);
    }
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    DriftGlow_Fade(self, payload);
    self->slot.alpha = self->work.driftGlow.alpha;
    if (self->work.gate.on) {
        self->HideInFirstPerson();
    } else {
        self->slot.visible = 0;
    }

    if (self->slot.visible) {
        Vec slide;
        Vec2_RotateY(&slide, &payload->travel, -Mtx44_GetYawOfPosZ(root));
        if (slide.x < 0.0f) {
            Float_StepUp(&self->work.driftGlow.scroll, 0.05f, 1.0f);
        } else {
            Float_StepDown(&self->work.driftGlow.scroll, 0.05f, -1.0f);
        }
        self->slot.SetUVScroll(0.05f * self->work.driftGlow.scroll, 0.0f);
    }

    self->scale = 1.5f * self->work.driftGlow.charScale;
    if (self->slot.visible) {
        float m[4][4];
        float t[4][4];
        Vec off = { 0.0f, 0.0f, 0.0f };
        off.z = -8.0f * self->work.driftGlow.charScale;
        Matrix4_Copy(m, root);
        Matrix4_Identity(t);
        Matrix4_PreMultiplyRotY(DEG_TO_RAD(180.0f), t, t);
        Mtx44_Translate(t, t, off);
        Matrix4_Multiply(m, t, m);
        Matrix4_Identity(t);
        Mtx44_Scale_PerAxis(t, t, self->scale * g_driftGlowScale.x,
                            self->scale * g_driftGlowScale.y, self->scale * g_driftGlowScale.z);
        Matrix4_Multiply(m, t, m);
        FollowMatrix(self, m);
    }
}

/* The drift blur (FXMODEL_DRIFT_BLUR) under the front (DRIFTBLUR_FRONT) or
 * rear tire pair, trailing after the kart and kept on the ground.
 * Fades over five frames; per-character colours for original karts. */
void KartFx_DriftBlur_Update(DrawEffect *self) {
    float offsetMatrix[4][4], root[4][4], matrix[4][4];
    Vec second, first, center;
    Vec offset;
    float ground;
    float speed;
    if (self->variant == DRIFTBLUR_FRONT) {
        self->work.driver->GetJointTranslation(KARTJOINT_TIRE_FL, &first);
        self->work.driver->GetJointTranslation(KARTJOINT_TIRE_FR, &second);
    } else {
        self->work.driver->GetJointTranslation(KARTJOINT_TIRE_RL, &first);
        self->work.driver->GetJointTranslation(KARTJOINT_TIRE_RR, &second);
    }
    Vec3_Lerp(&center, first, second, 0.5f);
    center.y -= 2.0f;
    if (self->variant != DRIFTBLUR_FRONT) {
        Vec translation;
        self->work.driver->GetRootMatrix44(offsetMatrix, &translation);
        Vec offset = { 0.0f, 0.0f, -7.0f };
        Mtx44_TransformVec3(&offset, offsetMatrix, offset);
        Vec3_Subtract_DestFirst(&offset, &offset, &translation);
        Vec3_Add_DestFirst(&center, &center, &offset);
    }
    if (self->state == DRAWEFFECT_STATE_SETUP) {
        self->work.driver->GetRootMatrix44(root);
        self->rot.x = Mtx44_GetPitchOfPosZ(root);
        self->rot.y = Mtx44_GetYawOfPosZ(root);
        self->rot.z = Mtx44_GetPitchOfNegX(root);
    }
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        self->slot.BindResource(FXMODEL_DRIFT_BLUR);
        self->slot.SetMatrixSourceEnabled(1);
        Vec3_Copy(&self->pos, &center);
        self->work.blur.t = 0.0f;
        int character = KartFx_GetCharacter(self->work.driver);
        self->work.blur.charScale = character < 0 ? 1.0f : g_driftBlurCharScales[character];
        Vec3_Copy(&self->work.offset, &center);
        if (KartFx_GetCharacter(self->work.driver) >= 0) self->work.driftBlur.kartColors = 1;
        else self->work.driftBlur.kartColors = 0;
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->variant != DRIFTBLUR_FRONT) speed = 5.0f * (4.0f * self->work.blur.t);
    else speed = 5.0f * (4.0f * self->work.blur.t);
    Vec delta;
    Vec3_Subtract_DestFirst(&delta, &self->work.offset, &center);
    float distance = Vec3_Magnitude(&delta);
    if (speed < distance) {
        Vec3_Scale((1.0f / distance) * speed, &delta, &delta);
        Vec3_Add_DestFirst(&self->work.offset, &center, &delta);
    }
    if (ItemObject_GetGroundTypeAt(self->work.offset, &ground) != 0) {
        ground += 1.0f;
        if (self->work.offset.y < ground) {
            self->work.offset.y = ground;
            self->rot.x = Item_ProbeForwardGroundPitch(self->work.offset, self->rot.y, 5.0f, 1.0f);
            self->rot.z = Item_ProbeLateralGroundPitch(self->work.offset, self->rot.y, 5.0f, 1.0f);
        }
    }
    Vec3_Copy(&self->pos, &self->work.offset);
    self->scale = self->work.blur.charScale;
    float opacity = 2.0f * (1.0f - self->work.blur.t);
    KeepAtMost(opacity, 1.0f);
    if (self->variant == DRIFTBLUR_FRONT) self->slot.alpha = opacity;
    else self->slot.alpha = opacity;
    self->slot.alpha *= self->work.blur.strength;
    static RayColors s_rayColors[2] = {
        { { { 0.5f, 1.5f, 0.5f }, { 0.0f, 0.0f, 1.0f } } },
        { { g_driftBlurKartColors.entries[0], g_driftBlurKartColors.entries[1] } }
    };
    RayColors *colors = &s_rayColors[self->work.driftBlur.kartColors];
    Vec3_Lerp(&self->slot.color, colors->entries[1], colors->entries[0], self->work.blur.t);
    self->HideInFirstPerson();
    if (self->variant == DRIFTBLUR_FRONT) self->work.blur.t += 0.2f;
    else self->work.blur.t += 0.2f;
    if (1.0f < self->work.blur.t) { self->Free(); return; }
    Matrix4_Identity(matrix);
    Mtx44_Scale_PerAxis(matrix, matrix, 2.0f * self->scale, 2.0f * self->scale, self->scale);
    Matrix4_PreMultiplyRotY(DEG_TO_RAD(180.0f), matrix, matrix);
    Matrix4_PreMultiplyRotX(DEG_TO_RAD(90.0f), matrix, matrix);
    Matrix4_PreMultiplyRotX(self->rot.x, matrix, matrix);
    Matrix4_PreMultiplyRotZ(self->rot.z, matrix, matrix);
    Matrix4_PreMultiplyRotY(self->rot.y, matrix, matrix);
    Mtx44_Translate(matrix, matrix, self->pos);
    self->slot.SetMatrix(matrix);
    self->TickTimers();
}

/* KartFx_Shield_Update's states: the turn it opens with, then held until
 * ITEMFX_HIT_BLOCKED shows that it stopped a hit. */
enum ShieldState { SHIELD_OPENING = 1, SHIELD_HELD, SHIELD_BLOCKING };

/* Its `work.children`: the kart effect that owns it, then its parts. The
 * arrow, glow and wave belong to the shield, the other arrow to the reflect
 * shield. */
enum ShieldPart { SHIELD_CONTROLLER, SHIELD_ARROW, SHIELD_GLOW, SHIELD_REFLECT_ARROW, SHIELD_WAVE };

/* Fades a part of the shield by step, up to 1 or down to 0. */
static inline void Shield_FadeIn(DrawEffect *&part, float step) {
    part->slot.alpha += step;
    KeepAtMost(part->slot.alpha, 1.0f);
}

static inline void Shield_FadeOut(DrawEffect *&part, float step) {
    part->slot.alpha -= step;
    KeepAtLeast(part->slot.alpha, 0.0f);
}

/* A part of its own model, hidden at first. */
static inline void Shield_SpawnPart(DrawEffect *&part, int model) {
    part = DrawEffect_SpawnDirect(Effect_Noop_Update);
    if (part) {
        part->slot.BindResourceEx(model);
        part->slot.visible = 0;
    }
}

/* The parts that may not be there are passed in anyway. */
static inline void Shield_HidePart(DrawEffect *&part) {
    if (part) part->slot.visible = 0;
}

static inline void Shield_ShowPart(DrawEffect *&part) {
    if (part) {
        part->slot.visible = 1;
        part->slot.alpha = 1.0f;
    }
}

/* An arrow at rest: pointing up, seen only while the shield is on. */
static inline void Shield_HoldArrow(DrawEffect *&arrow, int active) {
    if (arrow) {
        arrow->slot.visible = 1;
        if (active)
            arrow->slot.alpha = 1.0f;
        else
            arrow->slot.alpha = 0.0f;
        arrow->rot.z = DEG_TO_RAD(-45.0f);
    }
}

/* An arrow going round once as `t` goes from 0 to 1. */
static inline void Shield_TurnArrow(DrawEffect *&arrow, float &t) {
    if (arrow) arrow->rot.z = Angle_Wrap(DEG_TO_RAD(360.0f) * t + -DEG_TO_RAD(45.0f));
}

/* Hides a part of the shield from the player who looks out of the kart; its
 * own visible switch stays as it is. */
static inline void Shield_HideInFirstPerson(DrawEffect *&part, KartDriver *&kart) {
    if (kart->IsFirstPersonViewer()) {
        part->slot.flags |= SPRITE_HIDDEN;
    } else {
        part->slot.flags &= ~SPRITE_HIDDEN;
    }
}

/* Turns the arrows once around in half a second, then holds the shield or, if
 * it is already ending, starts blocking. */
static inline void Shield_Open(DrawEffect *self, int ending) {
    switch (self->step) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->rot.z = 0.0f;
        Shield_ShowPart(self->work.children[SHIELD_ARROW]);
        Shield_HidePart(self->work.children[SHIELD_GLOW]);
        Shield_ShowPart(self->work.children[SHIELD_REFLECT_ARROW]);
        Shield_HidePart(self->work.children[SHIELD_WAVE]);
        self->work.charge.scale = 1.0f;
        self->work.charge.t = 0.0f;
        ++self->step;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->variant == SHIELDFX_PLAIN) {
        float open = 3.0f * self->work.charge.t - 1.0f;
        KeepWithin(open, 0.0f, 1.0f);
        self->rot.z = Angle_Wrap(DEG_TO_RAD(360.0f) * -open);
    }
    Shield_TurnArrow(self->work.children[SHIELD_ARROW], self->work.charge.t);
    Shield_TurnArrow(self->work.children[SHIELD_REFLECT_ARROW], self->work.charge.t);
    self->work.charge.t += 1.0f / 30.0f;
    if (1.0f < self->work.charge.t) {
        self->GoTo(SHIELD_HELD);
    } else if (self->work.shield.opened && ending) {
        self->GoTo(SHIELD_BLOCKING);
    }
}

/* Picks the model of the shield and makes the parts its kind has. */
static inline void Shield_Setup(DrawEffect *self) {
    if (self->variant == SHIELDFX_PLAIN)
        self->slot.BindResourceEx(FXMODEL_SIELD_CUP);
    else self->slot.BindResourceEx(FXMODEL_IT_G_01_REFLECT_SHIELD);
    self->slot.visible = 0;
    if (self->variant == SHIELDFX_PLAIN) {
        Shield_SpawnPart(self->work.children[SHIELD_ARROW], FXMODEL_SIELD_ARROW);
    }
    if (self->variant == SHIELDFX_PLAIN) {
        Shield_SpawnPart(self->work.children[SHIELD_GLOW], FXMODEL_SIELD_GLOW);
    }
    if (self->variant != SHIELDFX_PLAIN) {
        Shield_SpawnPart(self->work.children[SHIELD_REFLECT_ARROW], FXMODEL_IT_G_01_REFLECT_SHIELD_ARROW);
    }
    if (self->variant == SHIELDFX_PLAIN) {
        self->work.children[SHIELD_WAVE] = DrawEffect_SpawnDirect(Effect_Noop_Update);
        if (self->work.children[SHIELD_WAVE]) {
            self->work.children[SHIELD_WAVE]->slot.BindResource(FXMODEL_SIELD_WAVE);
            self->work.children[SHIELD_WAVE]->slot.visible = 0;
            self->work.children[SHIELD_WAVE]->slot.SetMatrixSourceEnabled(1);
        }
    }
    self->work.charge.scale = 1.0f;
    self->work.shield.opened = 0;
    self->work.shield.seChannel = -1;
    self->GoTo(SHIELD_HELD);
}

/* The open shield's parts at the start of its hold. */
static inline void Shield_StartHold(DrawEffect *self, int active) {
    self->slot.visible = 1;
    if (active)
        self->slot.alpha = 1.0f;
    else
        self->slot.alpha = 0.0f;
    self->rot.z = 0.0f;
    Shield_HoldArrow(self->work.children[SHIELD_ARROW], active);
    Shield_HidePart(self->work.children[SHIELD_GLOW]);
    Shield_HoldArrow(self->work.children[SHIELD_REFLECT_ARROW], active);
    if (self->work.children[SHIELD_WAVE]) {
        self->work.children[SHIELD_WAVE]->slot.visible = 1;
        self->work.children[SHIELD_WAVE]->slot.alpha = 0.0f;
    }
    self->work.charge.scale = 1.0f;
    self->work.charge.t = 0.0f;
    ++self->step;
}

/* Frees the parts with the shield. */
static inline void Shield_FreeParts(DrawEffect *self) {
    self->work.children[SHIELD_ARROW]->Free();
    self->work.children[SHIELD_GLOW]->Free();
    self->work.children[SHIELD_REFLECT_ARROW]->Free();
    self->work.children[SHIELD_WAVE]->Free();
    self->work.children[SHIELD_ARROW] = 0;
    self->work.children[SHIELD_GLOW] = 0;
    self->work.children[SHIELD_REFLECT_ARROW] = 0;
    self->work.children[SHIELD_WAVE] = 0;
}

/* The reflecting shield's pattern runs with the kart's speed. */
static inline void Shield_Scroll(DrawEffect *self, KartFxState *owner) {
    float scroll = Vec3_Magnitude(&owner->travel) / 100.0f;
    KeepAtMost(scroll, 1.0f / 30.0f);
    KeepAtLeast(scroll, 0.001f);
    self->slot.SetUVScroll(scroll, 0.0f);
}

/* The size goes by the character and the size of the kart. */
static inline void Shield_Resize(DrawEffect *self) {
    int character = KartFx_GetCharacter(self->work.driver);
    float factor = character < 0 ? 1.0f : g_shieldCharacterScales[character];
    float scale = 1.3f * self->work.driver->GetFxSizeFactor();
    scale = self->work.charge.scale * scale;
    scale *= factor;
    self->scale = scale;
}

/* The wave shows while the tires slip hard. */
static inline void Shield_FadeWave(DrawEffect *self, KartFxState *owner, int active) {
    if (active && 0.5f <= owner->tireStrength) {
        Shield_FadeIn(self->work.children[SHIELD_WAVE], 0.1f);
    } else {
        self->work.children[SHIELD_WAVE]->slot.alpha -= 0.05f;
        KeepAtLeast(self->work.children[SHIELD_WAVE]->slot.alpha, 0.0f);
    }
}

/* The shield around the kart while ITEMFX_SHIELD is set (variant 0:
 * FXMODEL_SIELD_ARROW.._SIELD_WAVE) or the reflect shield while
 * ITEMFX_HANSYA_SHIELD is set (variant 1: FXMODEL_IT_G_01_REFLECT_SHIELD and
 * _ARROW). It opens over 30 frames and pulses when it has blocked a hit; its
 * size comes from g_shieldCharacterScales. */
void KartFx_Shield_Update(DrawEffect *self) {
    float root[4][4], matrix[4][4];
    Vec rotated, offset, world;
    KartFxState *owner = &self->work.children[SHIELD_CONTROLLER]->kartFx;
    int active = 0;
    Vec *camera;
    ShieldChildCursor *cursor;
    ItemEffectBus *motion = self->work.driver->itemBus;
    if (self->variant == SHIELDFX_PLAIN && motion->HasFlag(ITEMFX_SHIELD)) active = 1;
    if (self->variant == SHIELDFX_PLAIN && motion->HasFlag(ITEMFX_HANSYA_SHIELD)) active = 0;
    if (self->variant != SHIELDFX_PLAIN && motion->HasFlag(ITEMFX_HANSYA_SHIELD)) active = 1;
    int ending = 0;
    if (motion->HasFlag(ITEMFX_HIT_BLOCKED)) ending = 1;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        Shield_Setup(self);
        break;
    case SHIELD_OPENING:
        Shield_Open(self, ending);
        break;
    case SHIELD_HELD:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            Shield_StartHold(self, active);
            break;
        case DRAWEFFECT_STATE_RUN: break;
        }
        if (active) {
            if (!self->work.shield.opened) {
                self->slot.alpha = 1.0f;
                self->work.shield.opened = 1;
                self->GoTo(SHIELD_OPENING);
                break;
            }
        } else {
            /* The sound is let go of, not stopped. */
            if (self->variant == SHIELDFX_PLAIN && self->work.shield.seChannel >= 0) self->work.shield.seChannel = -1;
            self->FadeOut(0.05f);
            self->work.shield.opened = 0;
        }
        self->work.charge.t = Angle_Wrap(DEG_TO_RAD(5.0f) + self->work.charge.t);
        if (self->variant == SHIELDFX_PLAIN) self->work.charge.scale = 0.02f * sinf(self->work.charge.t) + 1.0f;
        if (self->variant == SHIELDFX_PLAIN) {
            if (0.5f <= owner->tireStrength) {
                Vec2_RotateY(&rotated, &owner->travel, -Mtx_GetYawOfPosZ(self->work.driver->GetKartRootMtx()));
                float lean = rotated.x / 10.0f;
                KeepWithin(lean, -1.0f, 1.0f);
                self->rot.z = DEG_TO_RAD(90.0f) * lean;
                if (self->work.children[SHIELD_WAVE]) {
                    float yaw;
                    if (0.0f < lean)
                        yaw = DEG_TO_RAD(90.0f);
                    else
                        yaw = DEG_TO_RAD(-90.0f);
                    if (yaw != self->work.children[SHIELD_WAVE]->rot.y)
                        self->work.children[SHIELD_WAVE]->slot.alpha = 0.0f;
                    self->work.children[SHIELD_WAVE]->rot.y = yaw;
                }
            } else
                self->rot.z *= 0.95f;
        }
        if (self->work.children[SHIELD_ARROW]) {
            Shield_FadeOut(self->work.children[SHIELD_ARROW], 0.1f);
        }
        if (self->work.children[SHIELD_REFLECT_ARROW]) {
            Shield_FadeOut(self->work.children[SHIELD_REFLECT_ARROW], 0.1f);
        }
        if (self->work.children[SHIELD_WAVE]) {
            Shield_FadeWave(self, owner, active);
        }
        if (self->work.shield.opened && ending) {
            self->GoTo(SHIELD_BLOCKING);
        }
        break;
    case SHIELD_BLOCKING:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            if (self->variant == SHIELDFX_PLAIN)
                self->slot.visible = 0;
            else {
                self->slot.visible = 1;
                self->slot.alpha = 1.0f;
                self->rot.z = 0.0f;
            }
            Shield_HidePart(self->work.children[SHIELD_ARROW]);
            Shield_ShowPart(self->work.children[SHIELD_GLOW]);
            if (self->work.children[SHIELD_REFLECT_ARROW]) {
                self->work.children[SHIELD_REFLECT_ARROW]->slot.visible = 1;
                self->work.children[SHIELD_REFLECT_ARROW]->slot.alpha = 1.0f;
                self->work.children[SHIELD_REFLECT_ARROW]->rot.z = 0.0f;
            }
            Shield_HidePart(self->work.children[SHIELD_WAVE]);
            self->work.charge.scale = 1.0f;
            self->work.charge.t = 0.0f;
            if (self->variant != SHIELDFX_PLAIN) SoundMgr_PlaySE_Positional(SE_HANSYA_SHIELD, self->pos);
            ++self->step;
            break;
        case DRAWEFFECT_STATE_RUN: break;
        }
        if (self->variant == SHIELDFX_PLAIN)
            self->work.charge.scale = 0.2f *
                Math_FAbs(sinf(DEG_TO_RAD(270.0f) * self->work.charge.t)) + 1.0f;
        Shield_TurnArrow(self->work.children[SHIELD_REFLECT_ARROW], self->work.charge.t);
        self->work.charge.t += 0.125f;
        if (1.0f < self->work.charge.t) {
            self->GoTo(SHIELD_OPENING);
        } else if (self->work.shield.opened && ending) {
            self->GoTo(SHIELD_BLOCKING);
        }
        break;
    }
    if (self->finished) {
        Shield_FreeParts(self);
        if (self->work.shield.seChannel >= 0) self->work.shield.seChannel = -1;
        self->Free();
        return;
    }
    self->work.driver->GetRootMatrix44(root);
    Vec3_Set(&offset, 0.0f, 7.0f, 0.0f);
    Vec3_Scale(self->work.driver->GetFxSizeFactor(), &offset, &offset);
    Mtx44_TransformVec3(&world, root, offset);
    camera = &g_drawEffectCamera.eye;
    Vec3_Subtract_DestFirst(&offset, &world, camera);
    Vec3_SetLength(&offset, &offset, -8.0f, self->scale);
    Vec3_Add_DestFirst(&self->pos, &world, &offset);
    Shield_Resize(self);
    if (self->variant != SHIELDFX_PLAIN) {
        Shield_Scroll(self, owner);
    }
    self->slot.SetPositionFromVec(self->pos);
    self->UpdateSlotRotScale();
    Shield_HideInFirstPerson(self, self->work.driver);
    /* fakematch (cast): a byte cursor walks the effect's children[1..4].
     * natural: `work->children[i]` with `work = &self->work`, which only puts
     * the `i = 1` one instruction too early (12-27; the same with do / while
     * loops, an inline accessor or `work` used in the whole function).
     * Lane 1, 12-27: self->work.children[i] at every use, no `work`, is 30
     * lines off (the walker is based at self, not at self->work); `work` in a block
     * of its own, with or without `i` declared there, gives the early `i = 1`
     * again; i from 0 with children[i + 1] is 40 lines off.
     * 12-28: a pointer to children (at [0] or [1], indexed or stepped) is 13
     * to 18 off; a reference to the slot, `work` set in the loop header after
     * `i = 1`, `i` counted from a variable: the early `i = 1` every time.
     * Later 12-28: 370 generated forms (while and do loops, a second index,
     * every integer type for i, a local for the child): 2 at best.
     * 12-29: the whole loop or its body as an inline (56 forms): 48 at best.
     * Lane 1, later 12-29: with `work`, `work` set in the loop header before
     * `i = 1` or just above the loop, `i = 1` as a statement of its own, i++:
     * 2 off (the early `i = 1`); `i != 5` 3, `i <= 4` 4.
     * Fakematch thread, 12-29: `work` as a reference, a reference local for
     * the child, 24 forms on top of Shield_HideInFirstPerson: 4 at best.
     * 12-30: an inline that takes `&self->work` and i and returns the child
     * by reference, alone or mixed with other accesses (200), and 100 loop
     * forms: again only the early `i = 1`. A loop whose counter starts at 0
     * (`for (int i = 0; ++i < 5;)`) puts the two in the target's order, but
     * keeps the jump to the condition. */
    cursor = (ShieldChildCursor *)((unsigned char *)self + 0xD0);
    for (int i = 1; i < 5; ++i, cursor = (ShieldChildCursor *)((unsigned char *)cursor + 4)) {
        if (cursor->child) {
            Shield_HideInFirstPerson(cursor->child, self->work.driver);
            Vec3_Copy(&cursor->child->pos, &self->pos);
            cursor->child->scale = self->scale;
            if (i == SHIELD_WAVE) cursor->child->scale *= 0.9f;
            if (i != SHIELD_WAVE) {
                cursor->child->slot.SetPositionFromVec(cursor->child->pos);
                cursor->child->slot.SetRotationZ(cursor->child->rot.z);
                cursor->child->slot.SetScaleUniform(cursor->child->scale);
            } else {
                float pitch = Mtx_GetPitchOfPosZ(self->work.driver->GetKartRootMtx());
                float yaw = Vec3_HorizontalYawTo(camera, &cursor->child->pos);
                float roll = Mtx_GetPitchOfNegX(self->work.driver->GetKartRootMtx());
                Matrix4_Identity(matrix);
                Mtx44_Scale_Uniform(self->work.children[SHIELD_WAVE]->scale, matrix, matrix);
                Matrix4_PreMultiplyRotY(cursor->child->rot.y, matrix, matrix);
                Matrix4_PreMultiplyRotX(pitch, matrix, matrix);
                Matrix4_PreMultiplyRotZ(roll, matrix, matrix);
                Matrix4_PreMultiplyRotY(yaw, matrix, matrix);
                Mtx44_Translate(matrix, matrix, self->work.children[SHIELD_WAVE]->pos);
                self->work.children[SHIELD_WAVE]->slot.SetMatrix(matrix);
            }
        }
    }
    if (self->variant == SHIELDFX_PLAIN) {
        if (self->work.shield.seChannel < 0) {
            if (self->work.shield.opened) {
                self->work.shield.seChannel = SoundMgr_FindFreeSEChannel(SE_SHIELD_LOOP);
                if (self->work.shield.seChannel >= 0)
                    SoundMgr_PlaySE_Positional(SE_SHIELD_LOOP, self->pos, self->work.shield.seChannel);
            }
        } else
            SoundMgr_SetPos_WithChannel(SE_SHIELD_LOOP, self->pos, self->work.shield.seChannel);
    }
    self->TickTimers();
}

const Vec g_dashLineColors[7] = {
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

const SwingPlacement g_swingPlacements[11] = {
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
 * (KartDriver::swingPending), placed per character; Waluigi and Mametchi have
 * no place of their own and take Mario's. */
void KartFx_Swing_Update(DrawEffect *self) {
    float base[4][4], local[4][4];
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_SWING_EFFECT);
        self->slot.SetMatrixSourceEnabled(1);
        self->slot.SetAnimFrame(0.0f);
        self->slot.SetAnimSpeed(1.0f);
        self->scale = 1.0f;
        switch (self->work.driver->chara) {
        case CHARA_MARIO: self->work.swing.placement = 0; break;
        case CHARA_LUIGI: self->work.swing.placement = 1; break;
        case CHARA_WARIO: self->work.swing.placement = 2; break;
        case CHARA_PEACH: self->work.swing.placement = 3; break;
        case CHARA_BOWSER: self->work.swing.placement = 4; break;
        case CHARA_TOAD: self->work.swing.placement = 5; break;
        case CHARA_DK: self->work.swing.placement = 6; break;
        case CHARA_YOSHI: self->work.swing.placement = 7; break;
        case CHARA_PACMAN: self->work.swing.placement = 8; break;
        case CHARA_MSPACMAN: self->work.swing.placement = 9; break;
        case CHARA_BLINKY: self->work.swing.placement = 10; break;
        }
        Vec3_Copy(&self->work.offset, &g_swingPlacements[self->work.swing.placement].offset);
        Vec3_Copy(&self->work.origin, &g_swingPlacements[self->work.swing.placement].scale);
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    self->HideInFirstPerson();
    if (self->slot.AnimState() == SPRITE_ANIM_DONE) {
        self->Free();
        return;
    }
    self->work.driver->GetRootMatrix44(base);
    Matrix4_Identity(local);
    Matrix4_PreMultiplyTranslation(self->work.offset.x, self->work.offset.y, self->work.offset.z, local, local);
    Matrix4_Multiply(base, local, base);
    Matrix4_Identity(local);
    Mtx44_Scale_PerAxis(local, local, self->work.origin.x, self->work.origin.y, self->work.origin.z);
    Matrix4_Multiply(base, local, base);
    FollowMatrix(self, base);
}

/* One speed line (FXMODEL_LINE_DASH_W) in front of the camera while the
 * kart dashes faster than 5; KartFx_Master_Update spawns more with speed. */
void KartFx_DashLine_Update(DrawEffect *self) {
    float matrix[4][4];
    Vec screen, cameraOffset, kartOffset;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_LINE_DASH_W);
        self->slot.flags = SPRITE_ALWAYS_VISIBLE;
        Vec3_Set(&cameraOffset, 0.0f, 0.0f, 50.0f);
        Mtx44_TransformVec3(&cameraOffset, g_drawEffectCamera.world, cameraOffset);
        Vec3_Subtract_DestFirst(&cameraOffset, &cameraOffset, &g_drawEffectCamera.eye);
        Vec3_Set(&kartOffset, 0.0f, 20.0f, 0.0f);
        self->work.driver->GetRootMatrix44(matrix);
        Mtx44_TransformVec3(&kartOffset, matrix, kartOffset);
        Vec3_Add_DestFirst(&self->pos, &kartOffset, &cameraOffset);
        Mtx44_TransformVec3(&screen, g_drawEffectCamera.view, self->pos);
        Vec3_Scale(1.0f / screen.z, &screen, &screen);
        self->pos.x = 1.7f * screen.x;
        self->pos.y = 1.7f * screen.y;
        self->pos.z = 0.0f;
        self->TiltAtRandom(180.0f);
        Vec3_Set(&self->vel, 0.0f, -0.1f, 0.0f);
        Vec2_RotateZ(&self->vel, &self->vel, self->rot.z);
        self->vel.y *= -1.0f;
        self->slot.alpha = 0.0f;
        self->work.glow.peak = Rand_RangeFloat(0.4f, 0.8f);
        self->slot.SetRotationZ(self->rot.z);
        self->scale = 1.0f;
        if (Rand_RangeIntMax(15) < 12) {
            self->slot.SetScaleVec3((0.25f * self->scale) * Rand_RangeFloat(0.8f, 1.2f), self->scale, self->scale);
        } else {
            self->slot.SetScaleVec3(self->scale * Rand_RangeFloat(0.8f, 1.2f), self->scale, self->scale);
        }
        Vec3_Copy(&self->slot.color, &g_dashLineColors[Rand_RangeIntMax(31) % 7]);
        ++self->state;
    case DRAWEFFECT_STATE_RUN:
        self->slot.alpha += 0.2f * self->work.glow.peak;
        if (self->work.glow.peak < self->slot.alpha) {
            self->slot.alpha = self->work.glow.peak;
            ++self->state;
        }
        break;
    case DRAWEFFECT_STATE_OUT:
        self->slot.alpha -= 0.2f * self->work.glow.peak;
        if (self->slot.alpha < 0.0f) {
            self->Free();
            return;
        }
        break;
    }
    if (self->pos.x < -1.1f || 1.1f < self->pos.x ||
        self->pos.y < -1.1f || 1.1f < self->pos.y) {
        self->Free();
        return;
    }
    self->Move();
    screen.x = 13.58f * self->pos.x;
    screen.y = 10.955f * self->pos.y;
    screen.z = 20.0f;
    Mtx44_TransformVec3(&screen, g_drawEffectCamera.world, screen);
    self->slot.SetPositionFromVec(screen);
    if (self->work.driver->effectsEnabled == 0) self->slot.visible = 0;
    else self->slot.visible = 1;
    self->TickTimers();
}

/* The wheels that are flat. */
static inline void PickFlatTires(ItemEffectBus *bus, unsigned char (&flat)[2]) {
    if (bus->HasFlag(ITEMFX_PUNCTURE)) {
        switch (bus->actionMode) {
        case PUNCTURE_BOTH: flat[0] = 1; flat[1] = 1; break;
        case PUNCTURE_LEFT: flat[0] = 1; break;
        case PUNCTURE_RIGHT: flat[1] = 1; break;
        }
    }
}

/* One flame of the fire effect every 10 frames. */
static inline void SpawnFlame(KartFxState *fx) {
    DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Fire_Update);
    if (effect) {
        effect->work.driver = fx->kart;
        effect->variant = fx->flamePlace;
        fx->flamePlace = (fx->flamePlace + 1) % 4;
    }
    fx->flameDelay = 10;
}

/* The kart effect controller (KartFxState) spawns the effects for the kart's
 * item effect bus flags. The flags and latches are independent: callbacks can
 * mutate kart state, so later dispatches deliberately reload their flags. */
void DrawEffect::DispatchBusFlagFx(KartFxState *fx, ItemEffectBus *bus, int active) {
    if (active && Math_FAbs(bus->slipYawRate) && !fx->spin) {
        StartAtKart(fx->spin, KartFx_Spin_Update, fx);
    }
    if (active && (bus->HasFlag(ITEMFX_DENGEKI_STICK) ||
                    bus->HasFlag(ITEMFX_THUNDER_SHOCK)) && !fx->elec) {
        StartAtKart(fx->elec, KartFx_ElecAura_Update, fx);
    }
    if (active && bus->HasFlag(ITEMFX_FIRE) && fx->flameDelay == 0) {
        SpawnFlame(fx);
    }
    if (fx->flameDelay) --fx->flameDelay;
    if (bus->HasFlag(ITEMFX_FIRE)) fx->smolderTime = 30;
    else if (fx->smolderTime && active && fx->kart->effectsEnabled) {
        SpawnAtKart(KartFx_SmokePieceSpawner_Update, fx);
    }
    if (fx->smolderTime) --fx->smolderTime;
    if (active) {
        unsigned char flat[2] = { 0, 0 };
        PickFlatTires(bus, flat);
        for (int i = 0; i < 2; ++i) {
            if (fx->flatPrevious[i] == 0 && flat[i] != 0) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_TireCrash_Update);
                if (effect) {
                    effect->work.driver = fx->kart;
                    effect->variant = i;
                }
            }
        }
        fx->flatPrevious[0] = flat[0];
        fx->flatPrevious[1] = flat[1];
    }
    if (active && bus->HasFlag(ITEMFX_DIZZY) && !fx->dizzyStars) {
        StartAtKart(fx->dizzyStars, KartFx_Star_Update, fx);
    }
    if (active && bus->HasFlag(ITEMFX_KLAXON_HIT)) {
        SpawnAtKart(KartFx_KlaxonWave_Update, fx);
    }
    if (bus->HasFlag(ITEMFX_KLAXON_HIT) && fx->kart->effectsEnabled) {
        SpawnAtKart(KartFx_KlaxonNoteSpawner_Update, fx);
    }
    if (bus->HasFlag(ITEMFX_PIE) && fx->kart->effectsEnabled) {
        SpawnAtKart(KartFx_CreamSpawner_Update, fx);
    }
    if ((bus->HasFlag(ITEMFX_ENRAKU) || bus->HasFlag(ITEMFX_ONARA) ||
         bus->HasFlag(ITEMFX_BIKUURI_BALL)) && fx->kart->effectsEnabled && !fx->tint) {
        fx->tint = DrawEffect_SpawnDirect(KartFx_ScreenTint_Update);
        if (fx->tint) {
            fx->tint->work.driver = fx->kart;
            KartFx_ScreenTint_Update(fx->tint);
        }
    }
    if (active && fx->drawSpecial && fx->curseDelay == 0) {
        SpawnAtKart(KartFx_Curse_Update, fx);
        fx->curseDelay = 15;
    }
    if (fx->curseDelay) --fx->curseDelay;
    if (active && (bus->HasFlag(ITEMFX_DEKATIBI_TIYA) || bus->HasFlag(ITEMFX_KAKUKAKU_TIYA)) && !fx->kakukaku) {
        StartAtKart(fx->kakukaku, Effect_KakukakuSpawner_Update, fx);
    }
    if (active) {
        signed char edge = 0;
        if (bus->HasFlag(ITEMFX_DEKATIBI_TIYA) || bus->HasFlag(ITEMFX_KAKUKAKU_TIYA)) edge = 1;
        if (fx->tiyaPrevious == 0 && edge) {
            SpawnAtKart(Effect_CurseSmokeSpawner_Update, fx);
        }
        fx->tiyaPrevious = edge;
    }
    if (active && bus->HasFlag(ITEMFX_OIL) &&
        2.0f <= fx->speed && fx->oilDelay == 0) {
        for (int i = 0; i < 2; ++i) {
            SpawnSide(Effect_OilSplash_Update, fx, i);
            fx->oilDelay = 3;
        }
    }
    if (fx->oilDelay) --fx->oilDelay;
    if (bus->HasFlag(ITEMFX_MEMAI_KIN) && !fx->guruSwirl) {
        StartAtKart(fx->guruSwirl, Effect_GuruSwirl_Update, fx);
    }
    if (bus->HasFlag(ITEMFX_YUKI_GUMO) && !fx->freeze) {
        StartAtKart(fx->freeze, Effect_FreezeKart_Update, fx);
    }
    if (active && bus->HasFlag(ITEMFX_ITEM_FUUIN) && !fx->itemSeal) {
        StartAtKart(fx->itemSeal, Effect_ItemSeal_Update, fx);
    }
    if (bus->HasFlag(ITEMFX_ONCHI_HIT) && !fx->onchiSound) {
        StartAtKart(fx->onchiSound, Effect_OnchiSound_Update, fx);
    }
    if ((bus->HasFlag(ITEMFX_ENRAKU) || bus->HasFlag(ITEMFX_ONARA) ||
         bus->HasFlag(ITEMFX_KINOKO_NO_KONA)) && fx->kart->effectsEnabled == 0) {
        DrawEffect *effect = DrawEffect_SpawnDirect(Effect_SmokePieceSpawner_Update);
        if (effect) {
            effect->work.driver = fx->kart;
            if (bus->HasFlag(ITEMFX_ENRAKU)) effect->variant = SMOKEBURST_PINK;
            else if (bus->HasFlag(ITEMFX_ONARA)) effect->variant = SMOKEBURST_YELLOW;
            else effect->variant = SMOKEBURST_PURPLE;
        }
    }
}

/* The spin swirl (FXMODEL_KART_SPIN) while the kart slides
 * (ItemEffectBus::slipYawRate), with its SE_KART_SPIN. */
void KartFx_Spin_Update(DrawEffect *self) {
    float base[4][4], rotation[4][4];
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_KART_SPIN);
        self->slot.SetMatrixSourceEnabled(1);
        self->slot.visible = 1;
        self->slot.alpha = 0.0f;
        self->scale = 1.0f;
        self->work.steer.spin = 0.0f;
        self->work.timers[0] = 0;
        self->work.loopSe.channel = -1;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->finished) {
        SoundMgr_EndSE(SE_KART_SPIN, self->work.loopSe.channel);
        self->Free();
        return;
    }
    self->work.steer.yawRate = self->work.driver->itemBus->slipYawRate;
    if (DEG_TO_RAD(4.0f) < Math_FAbs(self->work.steer.yawRate)) {
        self->FadeIn(0.2f);
        self->work.steer.spin = self->work.steer.yawRate;
        if (self->work.loopSe.channel < 0) {
            self->work.loopSe.channel = SoundMgr_FindFreeSEChannel(SE_KART_SPIN);
            if (self->work.loopSe.channel >= 0)
                SoundMgr_PlaySE_Positional(SE_KART_SPIN, self->pos, self->work.loopSe.channel);
        }
        self->work.timers[0] = 10;
    } else {
        if (self->work.timers[0] == 0 && self->FadeStep(0.1f)) {
            self->slot.alpha = 0.0f;
            SoundMgr_EndSE(SE_KART_SPIN, self->work.loopSe.channel);
        }
        Angle_Turn(self->rot.y, self->work.steer.spin);
    }
    self->work.driver->GetRootMatrix44(base);
    Matrix4_Identity(rotation);
    Matrix4_PreMultiplyRotY(self->rot.y, rotation, rotation);
    Matrix4_Multiply(base, rotation, base);
    FollowMatrix(self, base);
    if (self->work.loopSe.channel >= 0) SoundMgr_SetPos_WithChannel(SE_KART_SPIN, self->pos, self->work.loopSe.channel);
    self->HideInFirstPerson();
    self->TickTimers();
}

/* Sparks now and then; the aura ends with the animation in which the item's
 * effect ran out, and begins again with the effect. */
static inline void TickAura(DrawEffect *self, ItemEffectBus *kartState) {
    if (self->work.gate.on) {
        if (self->work.timers[0] == 0) {
            DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_ElecSpark_Update);
            if (piece) piece->work.driver = self->work.driver;
            self->work.timers[0] = Rand_RangeInt(10, 30);
        }
        if (self->slot.AnimState() == SPRITE_ANIM_WRAP) {
            if (kartState->HasFlag(ITEMFX_DENGEKI_STICK) == 0 &&
                !kartState->HasFlag(ITEMFX_THUNDER_SHOCK))
                self->work.gate.on = 0;
        }
    } else {
        if (kartState->HasFlag(ITEMFX_DENGEKI_STICK) != 0 || kartState->HasFlag(ITEMFX_THUNDER_SHOCK))
            self->work.gate.on = 1;
    }
}

/* The shock around a kart hit by the dengeki stick or the thunder
 * (ITEMFX_DENGEKI_STICK, ITEMFX_THUNDER_SHOCK), eff_kart_elec.dat facing the
 * camera, with a KartFx_ElecSpark_Update every 10 to 30 frames while it
 * lasts. */
void KartFx_ElecAura_Update(DrawEffect *self) {
    ItemEffectBus *kartState = self->work.driver->itemBus;
    float transform[4][4], base[4][4];
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_KART_ELEC);
        self->slot.SetMatrixSourceEnabled(1);
        self->slot.SetAnimSpeed(0.5f);
        self->slot.visible = 0;
        self->work.gate.on = 0;
        self->scale = 1.0f;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->finished) { self->Free(); return; }
    TickAura(self, kartState);
    if (self->work.gate.on) {
        self->HideInFirstPerson();
    } else self->slot.visible = 0;
    self->work.driver->GetRootMatrix44(base);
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
        Matrix4_PreMultiplyRotY(Angle_Wrap(atan2f(camera.x, camera.z)), transform, transform);
        Matrix4_Multiply(base, transform, base);
    }
    FollowMatrix(self, base);
    self->TickTimers();
}

/* One spark (electric.dat) at a random spot around the kart; it grows,
 * shrinks and frees itself. */
/* Puts a spark somewhere above and around the kart. MWCC works out call
 * arguments from the last to the first: z is drawn before y. */
static inline void PlaceSpark(DrawEffect *self) {
    float z = Rand_RangeFloat(10.0f, 15.0f);
    Vec3_Set(&self->work.offset, 0.0f, Rand_RangeFloat(5.0f, 15.0f), z);
}

void KartFx_ElecSpark_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        self->slot.BindResourceEx(FXMODEL_ELECTRIC);
        self->slot.alpha = 1.0f;
        PlaceSpark(self);
        Vec2_RotateY(&self->work.offset, &self->work.offset, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
        self->TiltAtRandom(180.0f);
        self->work.scaled.base = Rand_RangeFloat(0.5f, 1.0f);
        self->work.scaled.grow = 0.0f;
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: {
        self->work.scaled.grow += 0.4f;
        if (1.0f < self->work.scaled.grow) { self->work.scaled.grow = 1.0f; ++self->state; }
        break;
    }
    case DRAWEFFECT_STATE_OUT:
        self->work.scaled.grow -= 0.4f;
        if (self->work.scaled.grow < 0.0f) {
            self->slot.visible = 1;
            self->Free();
            return;
        }
        break;
    }
    self->StandByKart(self->pos);
    self->UpdateGrownScale();
    self->HideInFirstPerson();
    self->PlaceSlot();
    self->TickTimers();
}

const float g_kartFireSideOffsets[4] = { 0.3f, -0.3f, -1.0f, 1.0f };

/* One flame (FXMODEL_FIRE) on the burning kart (ITEMFX_FIRE), one of four
 * places side by side as the camera sees it (variant); it rises for 40
 * frames. */
void KartFx_Fire_Update(DrawEffect *self) {
    Vec displacement;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_FIRE);
        self->work.ramp.t = 0.0f;
        self->work.offset.x = 2.0f * g_kartFireSideOffsets[self->variant]
            + Rand_RangeFloat(-1.0f, 1.0f);
        self->work.offset.y = Rand_RangeFloat(-1.0f, 1.0f) - 3.0f;
        self->work.offset.z = 0.1f * Rand_RangeFloat(-1.0f, 1.0f);
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    self->work.ramp.t += 0.025f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
        return;
    }
    self->work.offset.y += 1.0f / 6.0f;
    if (self->work.ramp.t < 0.75f)
        self->slot.alpha = self->work.ramp.t / 0.75;
    else
        self->slot.alpha = 1.0 - (self->work.ramp.t - 0.75) / 0.25;
    self->slot.alpha *= 0.6f;
    self->scale = self->work.driver->GetFxSizeFactor();
    self->slot.SetScaleVec3(self->scale * (2.0f * (0.25f * self->work.ramp.t + 0.75f)),
                            self->scale * (1.5f * (0.625f * self->work.ramp.t + 0.375f)), self->scale);
    self->work.driver->GetRootPosition(&self->pos);
    Vec *camera = &g_drawEffectCamera.eye;
    Vec3_Subtract_DestFirst(&displacement, &self->pos, camera);
    Vec3_SetLength(&displacement, &displacement, -12.0f, self->scale);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &displacement);
    Vec3_Scale(self->scale, &displacement, &self->work.offset);
    Mtx44_TransformVec3(&displacement, g_drawEffectCamera.world, displacement);
    Vec3_Subtract_DestFirst(&displacement, &displacement, camera);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &displacement);
    self->slot.SetPositionFromVec(self->pos);
    self->HideInFirstPerson();
}

/* After the fire goes out: five smoke puffs, one every three frames. */
void KartFx_SmokePieceSpawner_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        Vec3_Set(&self->work.offset, 0.0f, 5.0f, 6.0f);
        Vec2_RotateX(&self->work.offset, &self->work.offset,
            DEG_TO_RAD(Rand_RangeFloat(-60.0f, 0.0f)));
        if (Rand_RangeIntMax(16) % 2) {
            Vec2_RotateY(&self->work.offset, &self->work.offset,
                DEG_TO_RAD(180.0f + Rand_RangeFloat(-90.0f, -15.0f)));
        } else {
            Vec2_RotateY(&self->work.offset, &self->work.offset,
                DEG_TO_RAD(180.0f + Rand_RangeFloat(15.0f, 90.0f)));
        }
        self->work.timers[0] = 0;
        self->work.spawner.count = 0;
        ++self->state;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            DrawEffect *child = DrawEffect_SpawnDirect(KartFx_SmokePiece_Update);
            if (child) {
                Vec3_Copy(&child->work.offset, &self->work.offset);
                child->work.driver = self->work.driver;
            }
            ++self->work.spawner.count;
            if (self->work.spawner.count >= 5) {
                self->Free();
                return;
            }
            self->work.timers[0] = 3;
        }
        break;
    }
    self->TickTimers();
}

/* One smoke puff (FXMODEL_SMOKE_NORMAL_W) that grows and fades. */
void KartFx_SmokePiece_Update(DrawEffect *self) {
    float matrix[4][4];
    Vec root, translation;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        self->slot.BindResourceEx(FXMODEL_SMOKE_NORMAL_W);
        Vec3_Set(&self->slot.color, 0.5f, 0.5f, 0.5f);
        self->TiltAtRandom(180.0f);
        self->work.driver->GetRootMatrix44(matrix);
        Mtx44_TransformVec3(&self->pos, matrix, self->work.offset);
        Mtx44_GetTranslation_ColMajor(&translation, matrix);
        self->KeepOffsetFrom(translation);
        Vec3_Set(&self->vel, 0.0f, 0.5f, 0.0f);
        self->work.piece.grow = 0.2f;
        self->work.piece.size = Rand_RangeFloat(0.8f, 1.2f);
        self->slot.alpha = 0.3f;
        self->work.timers[0] = 10;
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->work.timers[0] == 0 && self->FadeStepToZero(0.3f / 20.0f)) {
        self->Free();
        return;
    }
    self->MoveOffset();
    self->StandByKart(root);
    if (self->work.timers[0]) self->work.piece.grow += 0.05f;
    else self->work.piece.grow -= 0.02f;
    self->scale = self->work.piece.grow * self->work.piece.size;
    self->PlaceSlot();
    self->TickTimers();
    self->HideInFirstPerson();
}

/* The burst tire (FXMODEL_TIRE_CRASH) on the left (DRAWFXSIDE_LEFT) or
 * right side when ITEMFX_PUNCTURE starts. */
void KartFx_TireCrash_Update(DrawEffect *self) {
    Vec position;
    Vec direction;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_TIRE_CRASH);
        self->work.ramp.t = 0.0f;
        if (self->variant == DRAWFXSIDE_LEFT) self->rot.z = DEG_TO_RAD(-45.0f);
        else self->rot.z = DEG_TO_RAD(135.0f);
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    self->work.ramp.t += 0.1f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
        return;
    }
    if (self->variant == DRAWFXSIDE_LEFT)
        self->work.driver->GetJointTranslation(KARTJOINT_GROUND_RL, &position);
    else self->work.driver->GetJointTranslation(KARTJOINT_GROUND_RR, &position);
    Vec3_Subtract_DestFirst(&direction, &position, &g_drawEffectCamera.eye);
    Vec3_SetLength(&direction, &direction, -6.0f);
    Vec3_Add_DestFirst(&position, &position, &direction);
    Vec3_Copy(&self->pos, &position);
    self->scale = self->work.ramp.t * self->work.driver->GetKartSizeFactor();
    self->slot.alpha = 2.0f * (1.0f - self->work.ramp.t);
    KeepAtMost(self->slot.alpha, 1.0f);
    self->PlaceSlot();
    self->HideInFirstPerson();
}

/* Three stars (FXMODEL_STAR1) circling the dizzy driver's head
 * (ITEMFX_DIZZY). */
void KartFx_Star_Update(DrawEffect *self) {
    int i;
    DrawEffectWork *payload = &self->work;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        for (i = 0; i < 3; ++i) {
            payload->children[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (payload->children[i])
                payload->children[i]->slot.BindResourceEx(FXMODEL_STAR1);
        }
        payload->turn.yaw = 0.0f;
        self->slot.alpha = 0.0f;
        self->slot.visible = 0;
        payload->timers[0] = 0;
        ++self->state;
        break;
    }
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->finished) {
        for (i = 0; i < 3; ++i) {
            DrawEffect_FreeAndClear(&payload->children[i]);
        }
        self->Free();
        return;
    }
    if (payload->driver->itemBus->HasFlag(ITEMFX_DIZZY))
        payload->timers[0] = 120;
    if (payload->timers[0]) self->slot.alpha = 1.0f;
    else {
        self->FadeOut(0.05f);
    }
    if (self->slot.alpha) {
        self->HideInFirstPerson(payload->driver);
    } else self->slot.visible = 0;
    self->scale = payload->driver->GetKartSizeFactor();
    self->rot.y = Mtx_GetYawOfPosZ(payload->driver->GetKartRootMtx());
    Angle_TurnBy(payload->turn.yaw, 8.0f);
    for (i = 0; i < 3; ++i) {
        float yaw[3] = { 0.0f, DEG_TO_RAD(120.0f), DEG_TO_RAD(240.0f) };
        float pitch[3] = { DEG_TO_RAD(-10.0f), 0.0f, DEG_TO_RAD(10.0f) };
        /* Per character; the last two have no entry
         * (docs/notes/original_bugs.md). */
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
        Vec3_Scale(self->scale, &position, &position);
        Vec2_RotateY(&position, &position,
            Angle_Wrap(payload->turn.yaw + self->rot.y + yaw[i]));
        Vec2_RotateX(&position, &position, pitch[i]);
        position.y += offset.y;
        payload->driver->GetJointMatrix44(KARTJOINT_HEAD, matrix);
        Mtx44_TransformVec3(&payload->children[i]->pos, matrix, position);
        payload->children[i]->scale = 0.35f;
        payload->children[i]->slot.alpha = self->slot.alpha;
        payload->children[i]->slot.visible = self->slot.visible;
        DrawEffect_PlaceChildUnturned(payload->children[i]);
    }
    Timers_Tick(payload->timers);
}

/* The klaxon's sound wave (FXMODEL_KLAXON_WAVE) on a kart it hit
 * (ITEMFX_KLAXON_HIT): shrinks in five frames, then leaves a spark and, on a
 * kart that is not this cabinet's, four notes. */
void KartFx_KlaxonWave_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KLAXON_WAVE);
        self->slot.alpha = 1.0f;
        self->work.fade.level = 1.0f;
        self->GoTo(DRAWEFFECT_STATE_RUN);
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (Decay(&self->work.fade.level, 0.2f)) {
        self->slot.visible = 0;
        if (self->work.driver->effectsEnabled == 0) {
            float yaw = Mtx_GetYawOfPosZ(self->work.driver->GetKartRootMtx());
            for (int i = 0; i < 4; ++i) {
                DrawEffect *spark = DrawEffect_SpawnDirect(KartFx_KlaxonWaveNote_Update);
                if (spark) {
                    spark->work.driver = self->work.driver;
                    spark->rot.y = Angle_Wrap(DEG_TO_RAD(Rand_RangeFloat(-15.0f, 15.0f)) + yaw);
                }
                Angle_TurnBy(yaw, 90.0f);
            }
        }
        DrawEffect *spark = DrawEffect_SpawnDirect(KartFx_KlaxonWaveSpark_Update);
        if (spark) spark->work.driver = self->work.driver;
        self->Free();
        return;
    }
    self->work.driver->GetJointTranslation(KARTJOINT_HEAD, &self->pos);
    self->MoveTowardCamera(10.0f);
    self->scale = 4.0f * self->work.fade.level;
    self->PlaceSlotUnturned();
    self->HideInFirstPerson();
    self->TickTimers();
}

/* One note (FXMODEL_KLAXON_NOTE1..3) of KartFx_KlaxonWave_Update. */
void KartFx_KlaxonWaveNote_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->BindNote();
        Vec3_Set(&self->work.offset, 0.0f, 0.0f, 0.0f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 3.0f);
        Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(-45.0f));
        Vec2_RotateY(&self->vel, &self->vel, self->rot.y);
        self->work.timers[0] = 5;
        self->TiltAtRandom(45.0f);
        self->scale = 0.5f;
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->GoTo(DRAWEFFECT_STATE_RUN);
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) { self->GoTo(DRAWEFFECT_STATE_OUT); }
        break;
    case DRAWEFFECT_STATE_OUT:
        if (self->FadeStep(0.2f)) {
            self->slot.visible = 0;
            self->GoTo(DRAWEFFECT_STATE_END);
        }
        break;
    case DRAWEFFECT_STATE_END:
        self->Free();
        return;
    }
    self->vel.y -= 0.4f;
    self->MoveOffset();
    self->work.driver->GetJointTranslation(KARTJOINT_HEAD, &self->pos);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &self->work.offset);
    self->PlaceSlot();
    self->HideInFirstPerson();
    self->TickTimers();
}

/* The spark (FXMODEL_KLAXON_SPARK) of KartFx_KlaxonWave_Update. */
void KartFx_KlaxonWaveSpark_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KLAXON_SPARK);
        self->slot.alpha = 1.0f;
        self->work.ramp.t = 0.0f;
        self->GoTo(DRAWEFFECT_STATE_RUN);
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    Float_StepUp(&self->work.ramp.t, 0.3f, 1.0f);
    if (self->FadeStep(0.1f)) {
        self->HideAndFree();
        return;
    }
    self->work.driver->GetJointTranslation(KARTJOINT_HEAD, &self->pos);
    self->MoveTowardCamera(10.0f);
    self->scale = 3.0f * self->work.ramp.t;
    self->PlaceSlotUnturned();
    self->HideInFirstPerson();
    self->TickTimers();
}

/* Spawns an effect at position for the kart of self. */
static inline void SpawnAt(DrawEffectCallback callback, DrawEffect *self, Vec &position) {
    DrawEffect *child = DrawEffect_SpawnDirect(callback);
    if (child) {
        child->work.driver = self->work.driver;
        Vec3_Copy(&child->pos, &position);
    }
}

/* Spawns one note and one spark at a random place on the screen of a kart the
 * klaxon hit, then frees itself. */
void KartFx_KlaxonNoteSpawner_Update(DrawEffect *self) {
    Vec position;
    position.x = 13.58f * Rand_RangeFloat(-1.0f, 1.0f);
    position.y = 10.955f * Rand_RangeFloat(-1.0f, 1.0f);
    position.z = 20.0f;
    SpawnAt(KartFx_KlaxonNote_Update, self, position);
    SpawnAt(KartFx_KlaxonSpark_Update, self, position);
    self->Free();
}

/* One note (FXMODEL_KLAXON_NOTE1..3) of KartFx_KlaxonNoteSpawner_Update. */
void KartFx_KlaxonNote_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->BindNote();
        self->slot.flags = SPRITE_ALWAYS_VISIBLE;
        self->slot.SetRotationZ(DEG_TO_RAD(Rand_RangeFloat(-45.0f, 45.0f)));
        self->slot.alpha = 1.0f;
        self->scale = 0.0f;
        ++self->state;
    case DRAWEFFECT_STATE_RUN: {
        self->scale += 0.1f;
        if (1.0f < self->scale) {
            self->scale = 1.0f;
            ++self->state;
        }
        break;
    }
    case DRAWEFFECT_STATE_OUT: {
        self->scale -= 0.065f;
        if (self->scale < 0.0f) {
            self->Free();
            return;
        }
        self->slot.alpha = self->scale;
        break;
    }
    }
    Vec transformed;
    Mtx44_TransformVec3(&transformed, g_drawEffectCamera.world, self->pos);
    self->slot.SetPositionFromVec(transformed);
    self->slot.SetScaleUniform(self->scale);
    if (self->work.driver->effectsEnabled == 0) self->slot.visible = 0;
    else self->slot.visible = 1;
}

/* The spark (FXMODEL_KLAXON_SPARK) of KartFx_KlaxonNoteSpawner_Update. */
void KartFx_KlaxonSpark_Update(DrawEffect *self) {
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_KLAXON_SPARK);
        self->slot.flags = SPRITE_ALWAYS_VISIBLE;
        self->slot.alpha = 1.0f;
        self->scale = 0.0f;
        self->GoTo(DRAWEFFECT_STATE_RUN);
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->FadeStep(0.1f)) {
        self->Free();
        return;
    }
    Vec transformed;
    Mtx44_TransformVec3(&transformed, g_drawEffectCamera.world, self->pos);
    self->slot.SetPositionFromVec(transformed);
    Float_StepUp(&self->scale, 0.1f, 1.0f);
    self->slot.SetScaleUniform(3.0f * self->scale);
    if (self->work.driver->effectsEnabled == 0) self->slot.visible = 0;
    else self->slot.visible = 1;
}

/* Spawns the seven pie blots (KartFx_Cream_Update, variants 0-6) on the
 * driver and ends. */
void KartFx_CreamSpawner_Update(DrawEffect *self)
{
    for (int i = 0; i < 7; ++i) {
        DrawEffect *piece = DrawEffect_SpawnDirect(KartFx_Cream_Update);
        if (piece) {
            piece->variant = (unsigned char)i;
            piece->work.driver = self->work.driver;
        }
    }
    self->Free();
}

/* KartFx_Cream_Update's steps while it runs. */
enum CreamStep { CREAM_START, CREAM_GROW, CREAM_STICK, CREAM_SLIDE };

/* One of the seven blots of cream on the screen of a kart hit by the pie
 * (variant 0 the big one in the middle, 1..6 small ones at a random angle
 * and size around it). Each splats in after a random wait, stays, then
 * slides down and is gone below the screen, the big one stretching as it
 * goes. When the kart is struck again (ITEMFX_ITEM_STRUCK, after the first
 * 3 frames) the blots swell and fade at once. Hidden while the
 * driver's effects are off. */
void KartFx_Cream_Update(DrawEffect *self)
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
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        if (self->variant == CREAM_BIG) self->slot.BindResourceEx(FXMODEL_CREAM_L);
        else self->slot.BindResourceEx(FXMODEL_PLATE_CREAM_S);
        self->slot.flags = SPRITE_ALWAYS_VISIBLE;
        Vec3_Copy(&self->pos, &positions[self->variant]);
        if (self->variant != CREAM_BIG)
            self->slot.SetRotationZ(DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
        self->scale = 1.0f;
        if (self->variant == CREAM_BIG) self->scale *= 1.2f;
        else self->scale *= Rand_RangeFloat(0.6f, 1.0f);
        self->work.streamer.grow = 0.0f;
        self->work.streamer.stretchY = 1.0f;
        self->slot.alpha = 1.0f;
        self->GoTo(DRAWEFFECT_STATE_RUN);
        /* Initialization continues immediately into the growth state. */
    case DRAWEFFECT_STATE_RUN:
        switch (self->step) {
        case CREAM_START:
            self->work.timers[0] = 0;
            if (self->variant != CREAM_BIG) self->work.timers[0] = Rand_RangeInt(5, 10);
            self->work.timers[1] = 3;
            ++self->step;
        case CREAM_GROW:
            if (self->work.timers[0] == 0) {
                self->work.streamer.grow += 0.3f;
                if (1.0f < self->work.streamer.grow) {
                    self->work.streamer.grow = 1.0f;
                    self->work.timers[0] = 10;
                    ++self->step;
                }
            }
            break;
        case CREAM_STICK:
            if (self->work.timers[0] == 0) {
                self->work.timers[0] = 0;
                if (self->variant != CREAM_BIG) self->work.timers[0] = Rand_RangeInt(10, 30);
                ++self->step;
            }
            break;
        case CREAM_SLIDE:
            if (self->work.timers[0] == 0) {
                if (self->variant == CREAM_BIG) self->vel.y -= 0.001f;
                else self->vel.y -= 0.0015f;
                if (self->variant == CREAM_BIG) self->work.streamer.stretchY += 0.015f;
                if (self->pos.y < -3.0f) {
                    self->Free();
                    return;
                }
            }
            break;
        }
        {
            ItemEffectBus *state = self->work.driver->itemBus;
            if (self->work.timers[1] == 0 && state->HasFlag(ITEMFX_ITEM_STRUCK)) {
                self->GoTo(DRAWEFFECT_STATE_OUT);
            }
        }
        break;
    case DRAWEFFECT_STATE_OUT:
        switch (self->step) {
        case DRAWEFFECT_STATE_SETUP:
            Vec3_Set(&self->vel, 0.0f, 0.0f, 0.0f);
            ++self->step;
        case DRAWEFFECT_STATE_RUN:
            self->work.streamer.grow += 0.2f;
            if (self->FadeStep(0.1f)) {
                self->Free();
                return;
            }
            break;
        }
        break;
    }
    self->Move();
    transformed.x = 13.58f * self->pos.x;
    transformed.y = 10.955f * self->pos.y;
    transformed.z = 20.0f + self->pos.z;
    Mtx44_TransformVec3(&transformed, g_drawEffectCamera.world, transformed);
    self->slot.SetPositionFromVec(transformed);
    float scale = self->scale * self->work.streamer.grow;
    if (self->variant == CREAM_BIG)
        self->slot.SetScaleVec3(scale, scale * self->work.streamer.stretchY, scale);
    else self->slot.SetScaleUniform(scale);
    if (self->work.driver->effectsEnabled == 0) self->slot.visible = 0;
    else self->slot.visible = 1;
    self->TickTimers();
}

/* The colour that KartFx_ScreenTint_Update moves toward. */
enum ScreenTintColor { SCREENTINT_NONE, SCREENTINT_PINK, SCREENTINT_YELLOW, SCREENTINT_WHITE };

static inline void PickColor(DrawEffect *self, int red, int green, int blue) {
    if (red) self->work.screenTint.color = SCREENTINT_PINK;
    if (green) self->work.screenTint.color = SCREENTINT_YELLOW;
    if (blue) self->work.screenTint.color = SCREENTINT_WHITE;
}

static inline void SetTint(DrawEffect *self, int red, int green, int blue) {
    self->work.tint.pink = 0.0f;
    self->work.tint.yellow = 0.0f;
    self->work.tint.white = 0.0f;
    if (red) self->work.tint.pink = 1.0f;
    if (green) self->work.tint.yellow = 1.0f;
    if (blue) self->work.tint.white = 1.0f;
}

/* KartFx_ScreenTint_Update's third state (in the second it waits for one of
 * its flags) and that state's steps. */
enum { SCREENTINT_SHOWN = 2 };
enum ScreenTintStep { SCREENTINT_START, SCREENTINT_HOLD, SCREENTINT_FADE };

/* Colours the whole screen of a kart that was hit: pink (ITEMFX_ENRAKU),
 * yellow (ITEMFX_ONARA) or white (ITEMFX_BIKUURI_BALL), fading in and out,
 * and clears it at the end. */
void KartFx_ScreenTint_Update(DrawEffect *self) {
    ItemEffectBus *items = self->work.driver->itemBus;
    int red = 0;
    if (items->HasFlag(ITEMFX_ENRAKU)) red = 1;
    int green = 0;
    if (items->HasFlag(ITEMFX_ONARA)) green = 1;
    int blue = 0;
    if (items->HasFlag(ITEMFX_BIKUURI_BALL)) blue = 1;
    int interrupt = 0;
    if (items->HasFlag(ITEMFX_ITEM_STRUCK)) interrupt = 1;
    if (self->finished) { self->ResetScreenTint(); self->Free(); return; }
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.tint.alpha = 0.0f;
        SetTint(self, red, green, blue);
        PickColor(self, red, green, blue);
        self->work.screenTint.covering = 0;
        ++self->state;
        self->step = 0;
    case DRAWEFFECT_STATE_RUN:
        if (red || green || blue) {
            SetTint(self, red, green, blue);
            PickColor(self, red, green, blue);
            self->work.timers[3] = 0;
            ++self->state;
            self->step = 0;
        }
        break;
    case SCREENTINT_SHOWN:
        if (self->work.timers[3] == 0 && (red || green || blue)) {
            PickColor(self, red, green, blue);
            self->step = 0;
            self->work.timers[3] = 60;
        }
        switch (self->step) {
        case SCREENTINT_START:
            if (self->work.screenTint.color == SCREENTINT_NONE) self->work.timers[0] = 120;
            else self->work.timers[0] = 60;
            self->work.timers[1] = 10;
            self->work.timers[2] = 3;
            self->work.screenTint.covering = 1;
            ++self->step;
        case SCREENTINT_HOLD:
            if (self->work.timers[1] != 0) {
                Float_StepUp(&self->work.tint.alpha, 0.2f, 1.0f);
            } else {
                Float_StepDown(&self->work.tint.alpha, 0.01f, 0.9f);
            }
            if (self->work.timers[2] == 0 && interrupt) self->work.timers[0] = 0;
            if (self->work.timers[0] == 0) ++self->step;
            break;
        case SCREENTINT_FADE:
            if (Decay(&self->work.tint.alpha, 0.01f)) {
                self->work.tint.alpha = 0.0f;
                self->ResetScreenTint();
                self->GoTo(DRAWEFFECT_STATE_RUN);
                return;
            }
            break;
        }
        switch (self->work.screenTint.color) {
        case SCREENTINT_PINK: self->work.tint.pink += 0.05f; self->work.tint.yellow -= 0.05f; self->work.tint.white -= 0.05f; break;
        case SCREENTINT_YELLOW: self->work.tint.pink -= 0.05f; self->work.tint.yellow += 0.05f; self->work.tint.white -= 0.05f; break;
        case SCREENTINT_WHITE: self->work.tint.pink -= 0.05f; self->work.tint.yellow -= 0.05f; self->work.tint.white += 0.05f; break;
        }
        KeepAtLeast(self->work.tint.pink, 0.0f);
        KeepAtLeast(self->work.tint.yellow, 0.0f);
        KeepAtLeast(self->work.tint.white, 0.0f);
        KeepAtMost(self->work.tint.pink, 1.0f);
        KeepAtMost(self->work.tint.yellow, 1.0f);
        KeepAtMost(self->work.tint.white, 1.0f);
        {
            Vec red = { 1.0f, 0.3f, 0.5f }, yellow = { 1.0f, 0.8f, 0.0f }, white = { 1.0f, 1.0f, 1.0f };
            Vec3_Set(&self->slot.color, 0.0f, 0.0f, 0.0f);
            Vec3_Lerp(&self->slot.color, red, self->slot.color, self->work.tint.pink);
            Vec3_Lerp(&self->slot.color, yellow, self->slot.color, self->work.tint.yellow);
            Vec3_Lerp(&self->slot.color, white, self->slot.color, self->work.tint.white);
        }
        self->slot.alpha = self->work.tint.alpha;
        if (self->work.driver->effectsEnabled == 0) self->ResetScreenTint();
        else {
            teSingleton<clScreenEffect>::GetInstance()->SetQuadColor(SCREENFX_QUAD,
                self->slot.color.x, self->slot.color.y, self->slot.color.z, self->slot.alpha);
            self->work.screenTint.covering = 1;
        }
        break;
    }
    self->TickTimers();
}

/* Flies off to a side; without Teresa mostly to the back. */
static inline void Curse_Scatter(DrawEffect *self) {
    if (self->work.driver->itemBus->HasFlag(ITEMFX_TERESA)) {
        Vec2_RotateY(&self->vel, &self->vel,
            DEG_TO_RAD(Rand_RangeFloat(-90.0f, 90.0f)));
        self->work.curse.wide = 0;
    } else if (self->work.curse.wide == 0) {
        Vec2_RotateY(&self->vel, &self->vel,
            DEG_TO_RAD(Rand_RangeFloat(-90.0f, 90.0f)));
    } else if (Rand_RangeIntMax(15) % 2 != 0) {
        Vec2_RotateY(&self->vel, &self->vel,
            DEG_TO_RAD(Rand_RangeFloat(90.0f, 180.0f)));
    } else {
        Vec2_RotateY(&self->vel, &self->vel,
            DEG_TO_RAD(Rand_RangeFloat(-180.0f, -90.0f)));
    }
}

/* One curse wisp (FXMODEL_NOROI) rising from the kart, every 15 frames
 * while KartFxState::drawSpecial is set. */
void KartFx_Curse_Update(DrawEffect *self) {
    Vec root, joint, displacement, currentRoot;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_NOROI);
        self->slot.alpha = 0.3f;
        self->work.curse.wide = Rand_RangeIntMax(15) % 2;
        Vec3_Set(&self->vel, 0.0f, 0.0f, 1.0f);
        Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(-45.0f));
        Curse_Scatter(self);
        Vec3_Scale(3.0f, &self->work.offset, &self->vel);
        self->work.driver->GetRootPosition(&root);
        self->work.driver->GetJointTranslation(KARTJOINT_HEAD, &joint);
        Vec3_Subtract_DestFirst(&displacement, &joint, &root);
        Vec3_Add_DestFirst(&self->work.offset, &self->work.offset, &displacement);
        Vec3_Scale(0.2f, &self->vel, &self->vel);
        self->TiltAtRandom(180.0f);
        if (self->work.curse.wide == 0)
            self->work.scaled.base = Rand_RangeFloat(0.1f, 0.2f);
        else
            self->work.scaled.base = Rand_RangeFloat(0.2f, 0.4f);
        self->work.scaled.grow = 0.2f;
        self->UpdateGrownScale();
        self->work.timers[0] = 60;
        ++self->state;
        break;
    case DRAWEFFECT_STATE_RUN: break;
    }
    if (self->work.timers[0] == 0) {
        if (self->FadeStep(0.05f)) {
            self->HideAndFree();
            return;
        }
    } else {
        if (self->work.curse.wide == 0) self->slot.alpha += 0.02f;
        else self->slot.alpha += 0.05f;
        KeepAtMost(self->slot.alpha, 1.0f);
    }
    Angle_TurnBackBy(self->rot.z, 5.0f);
    Float_StepUp(&self->work.scaled.grow, 0.05f, 1.0f);
    Vec3_Scale(0.95f, &self->vel, &self->vel);
    self->vel.y += 0.003f;
    self->MoveOffset();
    self->StandByKart(currentRoot);
    self->scale = 1.5f * (self->work.scaled.base * self->work.scaled.grow);
    self->HideInFirstPerson();
    self->PlaceSlot();
    self->TickTimers();
}

/* Parent of two wheel children (Effect_Kakukaku_SpawnChildren), one per rear
 * wheel. It fades in while the driver has ITEMFX_DEKATIBI_TIYA or
 * ITEMFX_KAKUKAKU_TIYA, lets the two pulse out of step at a speed picked anew
 * every 30 to 60 frames, and drives both each frame. */
void Effect_KakukakuSpawner_Update(DrawEffect *self)
{
    DrawEffectWork *group = &self->work;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        group->children[0] = DrawEffect_SpawnDirect(Effect_Kakukaku_SpawnChildren);
        group->children[1] = DrawEffect_SpawnDirect(Effect_Kakukaku_SpawnChildren);
        self->slot.alpha = 0.0f;
        group->kakukaku.angle = 0.0f;
        group->kakukaku.speed = 0.0f;
        group->timers[0] = 0;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        if (group->children[0] != 0) {
            group->children[0]->finished = 1;
        }
        if (group->children[1] != 0) {
            group->children[1]->finished = 1;
        }
        group->children[0] = 0;
        group->children[1] = 0;
        self->Free();
        return;
    }
    ItemEffectBus *items = group->driver->itemBus;
    int active = 0;
    if (items->HasFlag(ITEMFX_DEKATIBI_TIYA)) {
        active = 1;
    }
    if (items->HasFlag(ITEMFX_KAKUKAKU_TIYA)) {
        active = 1;
    }
    if (active != 0) {
        self->FadeIn(0.1f);
    } else if (self->FadeStep(0.1f)) {
        self->slot.alpha = 0.0f;
    }
    if (group->timers[0] == 0) {
        group->kakukaku.speed = DEG_TO_RAD(Rand_RangeFloat(1.0f, 6.0f));
        group->timers[0] = Rand_RangeInt(30, 60);
    }
    Angle_Turn(group->kakukaku.angle, group->kakukaku.speed);
    self->HideInFirstPerson(group->driver);
    for (int i = 0; i < 2; i++) {
        if (group->children[i] != 0) {
            Vec wheel;
            if (i == 0) {
                group->driver->GetJointTranslation(KARTJOINT_TIRE_RL, &wheel);
            } else {
                group->driver->GetJointTranslation(KARTJOINT_TIRE_RR, &wheel);
            }
            float offs[4] = { 0.0f, DEG_TO_RAD(270.0f), DEG_TO_RAD(90.0f), DEG_TO_RAD(180.0f) };
            float pulse = 0.8f * ((1.0f + sinf(Angle_Wrap(group->kakukaku.angle + offs[i]))) / 2.0f) + 0.2f;
            if (self->slot.visible) {
                group->children[i]->Kakukaku_FollowItem(wheel, 0.9f, self->slot.alpha * pulse);
            } else {
                group->children[i]->Kakukaku_FollowItem(wheel, 0.9f, 0.0f);
            }
            group->children[i]->work.ramp.t += 1.0f / 140.0f;
            if (1.0f < group->children[i]->work.ramp.t) {
                group->children[i]->work.ramp.t -= 1.0f;
            }
        }
    }
    Timers_Tick(group->timers);
}

/* Spawns four curse puffs (Effect_CurseSmoke_Update) at each rear wheel
 * and ends. */
void Effect_CurseSmokeSpawner_Update(DrawEffect *self)
{
    for (int side = 0; side < 2; side++) {
        for (int i = 0; i < 4; i++) {
            DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_CurseSmoke_Update);
            if (smoke != 0) {
                smoke->variant = (unsigned char)side;
                smoke->work.driver = self->work.driver;
            }
        }
    }
    self->Free();
}

/* Puff (FXMODEL_SMOKE_CURSE_PURPLE) thrown off one rear wheel (self->variant
 * picks the side), drifting in the kart's local frame. Phase 1 fades it in,
 * phase 2 fades it out. */
void Effect_CurseSmoke_Update(DrawEffect *self)
{
    float root[4][4];
    float inv[4][4];
    float m[4][4];
    Vec trans;
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_SMOKE_CURSE_PURPLE);
        if (self->variant == DRAWFXSIDE_LEFT) {
            self->work.driver->GetJointTranslation(KARTJOINT_TIRE_RL, &self->pos);
        } else {
            self->work.driver->GetJointTranslation(KARTJOINT_TIRE_RR, &self->pos);
        }
        self->work.piece.grow = 1.0f;
        self->work.piece.size = 0.2f * Rand_RangeFloat(0.5f, 1.5f);
        self->work.piece.alpha = 0.0f;
        self->TiltAtRandom(180.0f);
        self->work.piece.spin = DEG_TO_RAD(Rand_RangeFloat(-2.0f, 2.0f));
        Vec3_Set(&self->vel, 0.0f, 0.0f, 0.2f * Rand_RangeFloat(0.5f, 1.5f));
        Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(Rand_RangeFloat(-90.0f, 0.0f)));
        Vec2_RotateY(&self->vel, &self->vel, DEG_TO_RAD(Rand_RangeFloat(90.0f, 180.0f)));
        if (self->variant != DRAWFXSIDE_LEFT) {
            self->vel.x *= -1.0f;
        }
        self->work.driver->GetRootMatrix44(root, &trans);
        self->work.driver->GetRootMatrix44(inv, inv);
        Mtx44_TransformVec3(&self->work.offset, inv, self->pos);
        self->work.offset.z -= 3.0f;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        Float_GrowTo(&self->work.piece.grow, 0.3f, 1.0f);
        Float_GrowTo(&self->work.piece.alpha, 0.3f, 1.0f);
        if (1.0f <= self->work.piece.grow && 1.0f <= self->work.piece.alpha) {
            self->state++;
        }
        break;
    case DRAWEFFECT_STATE_OUT:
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
    self->MoveOffset();
    self->work.driver->GetRootMatrix44(m);
    Mtx44_TransformVec3(&self->pos, m, self->work.offset);
    Angle_Turn(self->rot.z, self->work.piece.spin);
    self->scale = 3.0f * (self->work.piece.grow * self->work.piece.size);
    self->slot.alpha = self->work.piece.alpha;
    self->PlaceSlot();
    self->HideInFirstPerson();
}

/* An oil splash (FXMODEL_OIL_HANE) shot out behind a rear wheel (by variant)
 * in kart space, with a little random drift; it sinks and shrinks away after
 * 10 frames. */
void Effect_OilSplash_Update(DrawEffect *self)
{
    float m[4][4];
    Vec origin;
    Vec wheel;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP: {
        self->slot.BindResourceEx(FXMODEL_OIL_HANE);
        self->work.fadeOut.level = 1.0f;
        self->work.fadeOut.size = 0.25f * Rand_RangeFloat(0.5f, 1.5f);
        Vec3_Set(&self->vel, 0.0f, 0.0f, 0.6f * Rand_RangeFloat(0.8f, 1.2f));
        Vec2_RotateX(&self->vel, &self->vel, DEG_TO_RAD(Rand_RangeFloat(-50.0f, -45.0f)));
        Vec2_RotateY(&self->vel, &self->vel, DEG_TO_RAD(180.0f + Rand_RangeFloat(-10.0f, 10.0f)));
        self->work.driver->GetRootMatrix44(m);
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
    self->MoveOffset();
    int joints[2] = { KARTJOINT_TIRE_RL, KARTJOINT_TIRE_RR };
    self->work.driver->GetJointTranslation(joints[self->variant], &wheel);
    self->StayByAnchor(wheel);
    self->scale = self->work.fadeOut.level * self->work.fadeOut.size;
    self->slot.SetPosV(self->pos);
    self->slot.SetScaleUniform(self->scale);
    self->TickTimers();
}

/* The dizzy swirl of a stuck memai kin. It keeps a two-child swirl
 * (Effect_GuruSwirl_Init, ef_guru2 and ef_k_guru2.dat) on the driver's head,
 * pulled toward the camera, and loops SE_GURU_SWIRL while the kart has
 * ITEMFX_MEMAI_KIN. */
void Effect_GuruSwirl_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.children[0] = DrawEffect_SpawnDirect(Effect_GuruSwirl_Init);
        if (self->work.children[0] != 0) {
            Effect_GuruSwirl_Init(self->work.children[0]);
        }
        self->work.loopSe.channel = -1;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        SoundMgr_EndSE(SE_GURU_SWIRL, self->work.loopSe.channel);
        DrawEffect_FinishAndClear(&self->work.children[0]);
        self->Free();
        return;
    }

    int on = 0;
    if (self->work.driver->itemBus->mask & ITEMFX_MEMAI_KIN) {
        on = 1;
    }
    self->HideInFirstPerson();
    if (self->work.children[0] != 0) {
        Vec pos;
        Vec toEye;

        self->work.children[0]->work.gate.on = on;
        self->work.driver->GetJointTranslation(KARTJOINT_HEAD, &pos);
        Vec3_Subtract_DestFirst(&toEye, &g_drawEffectCamera.eye, &pos);
        Vec3_SetLength(&toEye, &toEye, 10.0f);
        Vec3_Add_DestFirst(&pos, &pos, &toEye);
        float size = self->work.driver->GetFxSizeFactor();
        if (self->slot.visible) {
            self->work.children[0]->GuruSwirl_FollowItem(pos, size, 1.0f);
        } else {
            self->work.children[0]->GuruSwirl_FollowItem(pos, size, 0.0f);
        }
        Vec3_Copy(&self->pos, &pos);
    }
    if (on) {
        SoundMgr_LoopSE(SE_GURU_SWIRL, self->pos, self->work.loopSe.channel);
    } else SoundMgr_EndSE(SE_GURU_SWIRL, self->work.loopSe.channel);
}

Vec g_freezeKartScales[11] = {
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

/* A glint runs over the ice every 1 to 5 seconds. */
static inline void FreezeKart_Glint(DrawEffect *self) {
    if (self->work.timers[0] == 0) {
        if (1.0f <= self->work.ramp.t) {
            self->slot.SetUVScroll(0.0f, 0.0f);
            self->work.ramp.t = 0.0f;
            self->work.timers[0] = Rand_RangeInt(1, 5) * 60;
        } else {
            self->work.ramp.t += 1.0f / 15.0f;
            self->slot.SetUVScroll(-(1.0f / 15.0f), -(1.0f / 15.0f));
        }
        float glint = 0.6f * sinf(DEG_TO_RAD(180.0f * self->work.ramp.t)) + 1.0f;
        Vec3_Set(&self->slot.color, glint, glint, glint);
    }
}

/* Picks the size of the ice by character. */
static inline void FreezeKart_Setup(DrawEffect *self) {
    self->slot.BindResource(FXMODEL_FREEZE_KART);
    self->slot.SetMatrixSourceEnabled(1);
    self->slot.alpha = 0.0f;
    switch (self->work.driver->chara) {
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
}

/* The frozen-kart overlay (FXMODEL_FREEZE_KART) on the kart's root matrix. It
 * scrolls its UVs in bursts with random pauses and fades in while the
 * driver has ITEMFX_YUKI_GUMO (the snow cloud). */
void Effect_FreezeKart_Update(DrawEffect *self)
{
    float root[4][4];
    float scale[4][4];

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        FreezeKart_Setup(self);
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        self->Free();
        return;
    }
    FreezeKart_Glint(self);
    if (self->work.driver->itemBus->HasFlag(ITEMFX_YUKI_GUMO)) {
        self->FadeIn(0.05f);
    } else if (self->FadeStep(0.05f)) {
        self->slot.alpha = 0.0f;
    }
    self->work.driver->GetRootMatrix44(root);
    Matrix4_Identity(scale);
    Mtx44_Scale_PerAxis(scale, scale, g_freezeKartScales[self->variant].x, g_freezeKartScales[self->variant].y,
                        g_freezeKartScales[self->variant].z);
    Matrix4_Multiply(root, scale, root);
    FollowMatrix(self, root);
    self->scale = 1.0f;
    self->TickTimers();
    self->HideInFirstPerson();
}

/* The item seal (FXMODEL_IT_E_00_ITEM_SEAL) on the kart's root matrix,
 * fading in while the driver has ITEMFX_ITEM_FUUIN and out otherwise; the
 * kart's effect state frees it with `finished`. */
void Effect_ItemSeal_Update(DrawEffect *self)
{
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
    if (self->work.driver->itemBus->HasFlag(ITEMFX_ITEM_FUUIN)) {
        self->FadeIn(0.1f);
    } else if (self->FadeStep(0.1f)) {
        self->slot.alpha = 0.0f;
    }
    if (self->slot.alpha) {
        self->slot.visible = 1;
    } else {
        self->slot.visible = 0;
    }
    if (self->slot.visible) {
        float root[4][4];
        self->work.driver->GetRootMatrix44(root);
        FollowMatrix(self, root);
    }
    self->HideInFirstPerson();
}

/* The Onchi Speaker's scrolling sound waves (FXMODEL_IT_J_02_ONCHI_SOUND) on
 * the kart's KARTJOINT_HEAD. It fades in while ITEMFX_ONCHI_HIT is set and
 * fades out otherwise. It is pulled 10 units towards the camera. */
void Effect_OnchiSound_Update(DrawEffect *self)
{

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_IT_J_02_ONCHI_SOUND);
        self->slot.SetUVScroll(0.0f, -(1.0f / 30.0f));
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

    if (self->work.driver->itemBus->HasFlag(ITEMFX_ONCHI_HIT)) {
        self->FadeIn(0.05f);
    } else if (self->FadeStep(0.05f)) {
        self->slot.alpha = 0.0f;
    }

    self->scale = 2.0f * self->work.driver->GetFxSizeFactor();
    self->work.driver->GetJointTranslation(KARTJOINT_HEAD, &self->pos);
    self->MoveTowardCamera(10.0f);
    self->HideInFirstPerson();
    self->PlaceSlotUnturned();
}

/* For 30 frames, puts smoke puffs at the kart's KARTJOINT_HEAD every 5 frames
 * (four at first, then one), coloured by variant. */
void Effect_SmokePieceSpawner_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.timers[0] = 30;
        self->work.timers[1] = 0;
        self->work.spawner.count = 0;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->work.timers[0] == 0) {
        self->Free();
        return;
    }
    if (self->work.timers[1] == 0) {
        int count = 4;

        if (self->work.spawner.count) {
            count = 1;
        }
        for (int i = 0; i < count; i++) {
            DrawEffect *smoke = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (smoke == 0) {
                continue;
            }
            self->work.driver->GetJointTranslation(KARTJOINT_HEAD, &smoke->pos);
            smoke->pos.x += Rand_RangeFloat(-1.0f, 1.0f);
            smoke->pos.y += Rand_RangeFloat(-1.0f, 1.0f);
            smoke->pos.z += Rand_RangeFloat(-1.0f, 1.0f);
            Vec3_Set(&smoke->vel, 0.0f, 0.0f, 0.5f);
            smoke->Scatter(-180.0f, 180.0f);
            smoke->work.smoke.grows = 0;
            smoke->work.smoke.size = SMOKE_NORMAL;
            smoke->work.smoke.kind = SMOKE_WHITE;
            smoke->work.smoke.shade = SMOKE_FULL;
            smoke->work.driver = self->work.driver;
            switch (self->variant) {
            case SMOKEBURST_PINK:
                Vec3_Copy(&smoke->work.offset, &s_burstPink);
                break;
            case SMOKEBURST_YELLOW:
                Vec3_Copy(&smoke->work.offset, &s_burstYellow);
                break;
            case SMOKEBURST_PURPLE:
                Vec3_Copy(&smoke->work.offset, &s_burstPurple);
                break;
            }
        }
        self->work.spawner.count = 1;
        self->work.timers[1] = 5;
    }
    self->TickTimers();
}

/* Spawns the kart's own item effects for the flags of its item effect bus:
 * the change smoke, the stars of the invincible kart, the refresh, the
 * magnet's absorbing rings and the two shields. */
void DrawEffect::DispatchStateBitFx(KartFxState *fx, ItemEffectBus *bus, int active)
{
    if (active && (bus->HasFlag(ITEMFX_CHANGE_SMOKE_1) || bus->HasFlag(ITEMFX_CHANGE_SMOKE_2))) {
        SpawnAtKart(Effect_ChangeSmoke_Update, fx);
    }
    if (active && bus->HasFlag(ITEMFX_INVINCIBLE) && fx->mutekiCooldown == 0) {
        for (int i = 0; i < 2; i++) {
            DrawEffect *effect;
            if (i != 0) {
                effect = DrawEffect_SpawnDirect(Effect_MutekiStarTrail_Update);
            } else {
                effect = DrawEffect_SpawnDirect(Effect_MutekiStarOrbit_Update);
            }
            if (effect != 0) {
                effect->work.driver = fx->kart;
            }
        }
        fx->mutekiCooldown = 5;
    }
    if (fx->mutekiCooldown != 0) {
        fx->mutekiCooldown--;
    }
    if (active && bus->HasFlag(ITEMFX_REFRESH)) {
        SpawnAtKart(Effect_RefreshSpawner_Update, fx);
    }
    if (bus->HasFlag(ITEMFX_MAGNET) && fx->kyuusyuu == 0) {
        StartAtKart(fx->kyuusyuu, KartFx_Kyuusyuu_Update, fx);
    }
    if (bus->HasFlag(ITEMFX_SHIELD) && fx->shield == 0) {
        StartFollowing(fx->shield, KartFx_Shield_Update, fx, this);
    }
    if (bus->HasFlag(ITEMFX_HANSYA_SHIELD) && fx->reflectShield == 0) {
        fx->reflectShield = DrawEffect_SpawnDirect(KartFx_Shield_Update);
        if (fx->reflectShield != 0) {
            fx->reflectShield->variant = SHIELDFX_REFLECT;
            fx->reflectShield->work.driver = fx->kart;
            fx->reflectShield->work.children[0] = this;
        }
    }
}

/* Kart-attached smoke billboard (FXMODEL_CHANGE_SMOKE) floated 5 units above
 * the kart root and pulled 2.5*scale towards the camera. */
void Effect_ChangeSmoke_Update(DrawEffect *self)
{
    float m[4][4];
    Vec off;
    Vec world;
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResourceEx(FXMODEL_CHANGE_SMOKE);
        self->slot.visible = 1;
        self->slot.alpha = 1.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->slot.AnimState() == SPRITE_ANIM_DONE) {
        self->HideAndFree();
        return;
    }

    self->scale = 4.0f * self->work.driver->GetItemSizeFactor();
    self->work.driver->GetRootMatrix44(m);
    Vec3_Set(&off, 0.0f, 5.0f, 0.0f);
    Mtx44_TransformVec3(&world, m, off);
    Vec3_Subtract_DestFirst(&off, &world, &g_drawEffectCamera.eye);
    Vec3_SetLength(&off, &off, -2.5f, self->scale);
    Vec3_Add_DestFirst(&self->pos, &world, &off);
    self->PlaceSlotUnturned();
    self->TickTimers();
}

/* Puts a star of the invincible kart somewhere around it, tilted at random. */
static inline void PlaceStar(DrawEffect *self) {
    /* the arguments are worked out last first: z is drawn before y */
    float z = Rand_RangeFloat(8.0f, 10.0f);
    Vec3_Set(&self->work.offset, 0.0f, Rand_RangeFloat(0.0f, 5.0f), z);
    Vec2_RotateY(&self->work.offset, &self->work.offset, DEG_TO_RAD(Rand_RangeFloat(-180.0f, 180.0f)));
    self->TiltAtRandom(180.0f);
}

/* One of the three star models. */
static inline void PickStar(DrawEffect *self) {
    self->slot.BindResourceEx(FXMODEL_MUTEKI);
    self->slot.ResolveJoint(g_mutekiStarJointNames[Rand_RangeIntMax(15) % 3]);
}

/* A star of the invincible kart that goes half round it in a random direction
 * while rising, wider in the middle of its 20 frames. */
void Effect_MutekiStarOrbit_Update(DrawEffect *self)
{
    float root[4][4];
    Vec around;
    Vec pos;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        PickStar(self);
        self->work.flash.t = 0.0f;
        PlaceStar(self);
        self->work.flash.size = Rand_RangeFloat(0.5f, 1.2f);
        self->work.orbitStar.reverse = Rand_RangeIntMax(15) % 2;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->work.flash.t += 0.05f;
    if (1.0f < self->work.flash.t) {
        self->Free();
        return;
    }
    self->work.driver->GetRootMatrix44(root);
    if (self->work.orbitStar.reverse) {
        Vec2_RotateY(&around, &self->work.offset, DEG_TO_RAD(180.0f * self->work.flash.t));
    } else {
        Vec2_RotateY(&around, &self->work.offset, DEG_TO_RAD(-1.0f * (180.0f * self->work.flash.t)));
    }
    float swell = sinf(DEG_TO_RAD(180.0f * self->work.flash.t));
    Vec3_ScaleXZ(&around, &around, 0.5f * swell + 0.5f);
    around.y += 10.0f * self->work.flash.t;
    Mtx44_TransformVec3(&self->pos, root, around);
    Angle_TurnBy(self->rot.z, 2.0f);
    float t = self->work.flash.t;
    if (t < 0.2f) {
        swell = t / 0.2f;
    } else if (t < 0.8f) {
        swell = 1.0f;
    } else {
        swell = (1.0f - t) / 0.2f;
    }
    self->scale = 0.8f * (self->work.flash.size * swell);
    self->HideInFirstPerson();
    self->PlaceSlot();
    self->TickTimers();
}

/* A star of the invincible kart (FXMODEL_MUTEKI, one of its three) that falls
 * behind the kart: it rises from an anchor that chases the kart, turning, and
 * grows and shrinks within its 20 frames. */
void Effect_MutekiStarTrail_Update(DrawEffect *self)
{
    float root[4][4];
    Vec trans;
    Vec follow;
    Vec pos;
    float size;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        PickStar(self);
        self->work.starTrail.t = 0.0f;
        PlaceStar(self);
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
    self->work.driver->GetRootMatrix44(root, &trans);
    if (self->work.starTrail.reach == 0.0f) {
        Vec3_Copy(&follow, &trans);
    } else {
        Vec diff;
        Vec3_Subtract_DestFirst(&diff, &self->work.origin, &trans);
        float len = Vec3_Magnitude(&diff);
        if (self->work.starTrail.reach < len) {
            Vec3_Scale(1.0f / len * self->work.starTrail.reach, &diff, &diff);
            Vec3_Add_DestFirst(&follow, &trans, &diff);
        } else {
            Vec3_Copy(&follow, &self->work.origin);
        }
    }
    Vec3_Copy(&self->work.origin, &follow);
    self->work.starTrail.reach += 2.0f;
    self->StayByAnchor(follow);
    Angle_TurnBy(self->rot.z, 2.0f);
    float t = self->work.starTrail.t;
    if (t < 0.2f) {
        size = 0.8f * (t / 0.2f);
    } else if (t < 0.8f) {
        size = 0.8f;
    } else {
        size = 0.8f * ((1.0f - t) / 0.2f);
    }
    self->scale = 0.8f * (0.8f * (self->work.starTrail.size * size));
    self->HideInFirstPerson();
    self->PlaceSlot();
    self->TickTimers();
}

/* The refresh effect (ITEMFX_REFRESH): the band at once, then after 14 frames
 * the two refresh effects (variants 0 and 1), and it frees itself. */
void Effect_RefreshSpawner_Update(DrawEffect *self)
{
    DrawEffect *child;

    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        child = DrawEffect_SpawnDirect(Effect_RefreshBand_Update);
        if (child != 0) {
            child->work.driver = self->work.driver;
        }
        self->work.timers[0] = 14;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        if (self->work.timers[0] == 0) {
            for (int i = 0; i < 2; i++) {
                child = DrawEffect_SpawnDirect(Effect_Refresh_Update);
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
    self->TickTimers();
}

/* The refresh effects' fade: in over the first tenth of their time, out over
 * the last three. */
static inline void Refresh_FadeInOut(DrawEffect *self)
{
    if (self->work.ramp.t < 0.1f) {
        self->slot.alpha = self->work.ramp.t / 0.1f;
    } else if (0.7f < self->work.ramp.t) {
        self->slot.alpha = (1.0f - self->work.ramp.t) / 0.3f;
    } else {
        self->slot.alpha = 1.0f;
    }
}

/* A short refresh flash (FXMODEL_REFRESH1 or _REFRESH2 by variant) that fades
 * in/out over 21 frames and sits slightly in front of the kart toward the
 * camera. */
void Effect_Refresh_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        switch (self->variant) {
        case REFRESHFX_GLOW:
            self->slot.BindResourceEx(FXMODEL_REFRESH1);
            break;
        case REFRESHFX_RISE:
            self->slot.BindResourceEx(FXMODEL_REFRESH2);
            break;
        }
        self->work.ramp.t = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->HideInFirstPerson();
    self->work.ramp.t += 1.0f / 21.0f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
        return;
    }
    Refresh_FadeInOut(self);
    if (self->variant == REFRESHFX_GLOW) {
        self->slot.alpha *= 0.5f;
    }
    self->scale = 0.8f * self->work.driver->GetItemSizeFactor();
    if (self->variant == REFRESHFX_GLOW) {
        self->slot.SetScaleUniform(self->scale);
    } else {
        self->slot.SetScaleVec3(self->scale * (1.0f - 0.5f * self->work.ramp.t),
                                self->scale * ((1.8f - 0.2f) * self->work.ramp.t + 0.2f), self->scale);
    }
    self->work.driver->GetRootPosition(&self->pos);
    Vec fromEye;
    Vec3_Subtract_DestFirst(&fromEye, &self->pos, &g_drawEffectCamera.eye);
    Vec3_Scale(-10.0f * (self->scale * (1.0f / Vec3_Magnitude(&fromEye))), &fromEye, &fromEye);
    Vec3_Add_DestFirst(&self->pos, &self->pos, &fromEye);
    self->pos.y -= 4.0f;
    self->slot.SetPositionFromVec(self->pos);
}

/* The one-shot refresh band (FXMODEL_REFRESH_OBI) that grows, spins around
 * the kart yaw and rises over 45 frames, fading in over the first 10% and out
 * over the last 30%. */
void Effect_RefreshBand_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->slot.BindResource(FXMODEL_REFRESH_OBI);
        self->work.ramp.t = 0.0f;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    self->HideInFirstPerson();

    self->work.ramp.t += 1.0f / 45.0f;
    if (1.0f < self->work.ramp.t) {
        self->Free();
        return;
    }
    Refresh_FadeInOut(self);

    self->scale = 0.6f * self->work.driver->GetItemSizeFactor();
    float width = self->scale * (0.5f * self->work.ramp.t + 1.0f);
    self->slot.SetScaleVec3(width, self->scale, width);

    self->rot.y = Angle_Wrap(
        DEG_TO_RAD(960.0f) * self->work.ramp.t + Mtx_GetYawOfPosZ(self->work.driver->GetKartRootMtx()));
    self->slot.SetRotationXYZFromVec(self->rot);

    self->work.driver->GetRootPosition(&self->pos);
    self->pos.y += (10.0f * (1.0f - self->work.ramp.t) + 5.0f) * self->scale;
    self->slot.SetPositionFromVec(self->pos);
}

/* Drives the kyuusyuu (absorb) rings (ef_9syu_ring/_uzu/_wind.dat,
 * KyuusyuuFx_*) on the kart's teresa joint (KARTJOINT_TERESA) while the kart
 * has the magnet (ITEMFX_MAGNET), fading them in and out with a looping
 * SE_KYUUSYUU. */
void KartFx_Kyuusyuu_Update(DrawEffect *self)
{
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        self->work.children[0] = DrawEffect_SpawnDirect(Effect_Kyuusyuu_Init);
        if (self->work.children[0] != 0) {
            self->work.children[0]->variant = KYUUSYUUFX_KART;
        }
        self->slot.alpha = 0.0f;
        self->work.loopSe.channel = -1;
        self->state++;
    case DRAWEFFECT_STATE_RUN:
        break;
    }

    if (self->finished) {
        DrawEffect_FinishAndClear(&self->work.children[0]);
        SoundMgr_EndSE(SE_KYUUSYUU, self->work.loopSe.channel);
        self->Free();
        return;
    }

    if (self->work.driver->itemBus->HasFlag(ITEMFX_MAGNET)) {
        self->FadeIn(0.05f);
        if (self->work.loopSe.channel < 0) {
            self->work.loopSe.channel = SoundMgr_FindFreeSEChannel(SE_KYUUSYUU);
            if (self->work.loopSe.channel >= 0) {
                SoundMgr_PlaySE_Positional(SE_KYUUSYUU, self->pos, self->work.loopSe.channel);
            }
        } else {
            SoundMgr_SetPos_WithChannel(SE_KYUUSYUU, self->pos, self->work.loopSe.channel);
        }
    } else {
        if (self->FadeStep(0.05f)) {
            self->slot.alpha = 0.0f;
        }
        SoundMgr_EndSE(SE_KYUUSYUU, self->work.loopSe.channel);
    }

    KartDriver_GetTeresaJointPos(&self->pos, self->work.driver);
    self->scale = 0.6f * self->work.driver->GetItemSizeFactor();
    self->HideInFirstPerson();
    if (self->slot.visible) {
        self->work.children[0]->Kyuusyuu_FollowItem(self->pos, self->scale, self->slot.alpha);
    } else {
        self->work.children[0]->Kyuusyuu_FollowItem(self->pos, self->scale, 0.0f);
    }
}

/* Flags every child effect held by a kart effect controller as finished (1,
 * or 2 for the tyre mark slots) and frees the controller. */
void DrawEffect::ReleaseCallbackResources()
{
    if (this == 0) {
        return;
    }
    KartFxState *fx = &kartFx;
    DrawEffect_FinishAndClear(&fx->spin);
    DrawEffect_FinishAndClear(&fx->elec);
    DrawEffect_FinishAndClear(&fx->dizzyStars);
    DrawEffect_FinishAndClear(&fx->tint);
    DrawEffect_FinishAndClear(&fx->kakukaku);
    DrawEffect_FinishAndClear(&fx->guruSwirl);
    DrawEffect_FinishAndClear(&fx->freeze);
    DrawEffect_FinishAndClear(&fx->itemSeal);
    DrawEffect_FinishAndClear(&fx->onchiSound);
    DrawEffect_FinishAndClear(&fx->kyuusyuu);
    DrawEffect_FinishAndClear(&fx->unusedEffect);
    DrawEffect_FinishAndClear(&fx->shield);
    DrawEffect_FinishAndClear(&fx->reflectShield);
    fx->ReleaseTrailGroup();
    DrawEffect_FinishAndClear(&fx->sideWater);
    DrawEffect_FinishAndClear(&fx->grassAhead);
    DrawEffect_FinishAndClear(&fx->driftGlow);
    Free();
}

DrawEffect *DrawEffect::SetTarget(KartDriver *kart)
{
    if (this != 0) {
        work.target = kart;
    }
    return this;
}

void DrawEffect::SetAverageTireStrength(float left, float right)
{
    if (this != 0) {
        left += right;
        kartFx.tireStrength = left / 2.0f;
    }
}

void DrawEffect::SetTerrainTypes(signed char left, signed char right)
{
    if (this != 0) {
        kartFx.terrain[0] = left;
        kartFx.terrain[1] = right;
    }
}

void DrawEffect::SetDrawSpecialEffect(unsigned char value)
{
    if (this != 0) {
        kartFx.drawSpecial = value;
    }
}

void DrawEffect::SetDashFx(unsigned char value)
{
    if (this != 0) {
        kartFx.dashFx = value;
    }
}

void DrawEffect::SetPendingTireStrength(float value)
{
    if (this != 0) {
        kartFx.pendingTireStrength = value;
    }
}

/* Dash lines: one for every 5 units the kart moves. */
static inline void Master_SpawnDashLines(KartFxState *fx) {
    if (5.0f < fx->speed && fx->dashFx != 0) {
        if (fx->kart->effectsEnabled != 0) {
            fx->dashLineAccum += 0.2f * fx->speed;
            while (1.0f <= fx->dashLineAccum) {
                fx->dashLineAccum -= 1.0f;
                SpawnAtKart(KartFx_DashLine_Update, fx);
            }
        }
    } else {
        fx->dashLineAccum = 0.0f;
    }
}

/* Runs a kart's effects (KartFxState). Notes where the kart was at first,
 * then each frame finds how far it is from the camera and how far it has
 * gone, spawns the swing effect and the dash lines and runs the five groups
 * of effects, each only near enough to the camera. */
void KartFx_Master_Update(DrawEffect *self)
{
    float mtx[4][4];
    KartFxState *fx;
    ItemEffectBus *bus;
    DrawEffect *effect;

    fx = &self->kartFx;
    switch (self->state) {
    case DRAWEFFECT_STATE_SETUP:
        fx->kart->GetRootPosition(&fx->prevRoot);
        fx->terrain[0] = 0;
        fx->terrain[1] = 0;
        self->state++;
        break;
    case DRAWEFFECT_STATE_RUN:
        bus = fx->kart->itemBus;
        fx->kart->GetRootPosition(&self->pos);
        Mtx44_Inverse_GaussJordan(mtx, g_drawEffectCamera.world);
        Mtx44_TransformVec3(&fx->viewPos, mtx, self->pos);
        fx->viewDist = Vec3_Magnitude(&fx->viewPos);
        Vec3_Subtract_DestFirst(&fx->travel, &self->pos, &fx->prevRoot);
        fx->speed = Vec3_Magnitude(&fx->travel);
        KeepAtMost(fx->speed, 15.0f);
        Vec3_Copy(&fx->prevRoot, &self->pos);
        if (fx->terrain[0] == TERRAIN_NONE || fx->terrain[1] == TERRAIN_NONE) {
            fx->tireStrength = 0.0f;
        }
        if (bus->slipYawRate) {
            fx->tireStrength = 0.0f;
        }
        int enabled = 1;
        if (500.0f < fx->viewDist) {
            enabled = 0;
        }
        if (fx->viewPos.z < -20.0f) {
            enabled = 0;
        }
        if (enabled && fx->kart->swingPending != 0) {
            fx->kart->swingPending = 0;
            SpawnAtKart(KartFx_Swing_Update, fx);
        }
        Master_SpawnDashLines(fx);
        self->DispatchBusFlagFx(fx, bus, enabled);
        self->DispatchDashFx(fx, bus, enabled);
        self->DispatchStateBitFx(fx, bus, enabled);
        self->DispatchLandingFx(fx, bus, enabled);
        self->DispatchTerrainFx(fx, bus, enabled);
        break;
    }
}

const char *g_mutekiStarJointNames[3] = {
    "muteki_muteki_b_joint",
    "muteki_muteki_p_joint",
    "muteki_muteki_y_joint"
};

/* ASSUMED: a function the linker dropped. The file's pool starts with 2.0f,
 * 0.0f, 1.0f, 0.1f, 5.0f, 3.0f, 0.2f and 0.05f, in that order, ahead of the
 * constants of the code that survives. Under -inline deferred the last
 * function of the file is generated first, so something here used those
 * eight first; no surviving function uses them in that order, and its name
 * and body are not known. With it the unit owns its whole pool instead of
 * reading 129 literals from two data-only units. */
void KartFx_Unused(float *params) {
    params[0] = 2.0f;
    params[1] = 0.0f;
    params[2] = 1.0f;
    params[3] = 0.1f;
    params[4] = 5.0f;
    params[5] = 3.0f;
    params[6] = 0.2f;
    params[7] = 0.05f;
}
