/* KartFx_DispatchGroupA: the kart effect controller (KartFxState) spawns
 * the effects for the kart's item effect bus flags. The flags and latches are independent: callbacks
 * can mutate kart state, so later dispatches deliberately reload their flags.
 */
#include "game/types/KartFxState.h"
#include "game/ItemEffectBusPrivate.h"
struct DispatchFlames { unsigned char side[2]; };
extern "C" {
extern const DispatchFlames lbl_806DCF30;
extern const float lbl_806D51C0, lbl_806D51BC;
double FAbs_FloatAsDouble(float);
DrawEffect *DrawEffect_SpawnDirect(void (*)(DrawEffect *));
void KartFx_HornBlastTick(DrawEffect *);
void KartFx_DriftPuffTick(DrawEffect *);
void KartFx_FlashOrbitTick(DrawEffect *);
void KartFx_JumpLandPuffTick(DrawEffect *);
void KartFx_Slot57_BoostFlameTick(DrawEffect *);
void KartFx_Slot5C_TripleStreakTick(DrawEffect *);
void KartFx_Slot50_RingExplodeTick(DrawEffect *);
void KartFx_Slot68_JumpDustSpawner(DrawEffect *);
void KartFx_DustStreamerSpawnerTick(DrawEffect *);
void KartFx_Slot60_DriftSparkTick(DrawEffect *);
void KartFx_Slot4C_AuxAccelBurstTick(DrawEffect *);
void DrawEffect_Cb_KartWheel_DualSpawn(DrawEffect *);
void DrawEffect_Cb_DualBurstSpawner_2x4(DrawEffect *);
void DrawEffect_Cb_WheelSpark_Bind4D(DrawEffect *);
void DrawEffect_Cb_KartFire_WithSE99(DrawEffect *);
void DrawEffect_Cb_KartItemStatus_Bind0C(DrawEffect *);
void DrawEffect_Cb_MatrixSourced_Bind63(DrawEffect *);
void DrawEffect_Cb_KartTrail_Bind3E(DrawEffect *);
void DrawEffect_Cb_BurstSpawner_30Frame(DrawEffect *);
}

static inline unsigned char Flag(ItemEffectBus *motion, unsigned long long mask) {
    unsigned char result;
    if ((motion->mask & mask) == 0) result = 0;
    else result = 1;
    return result;
}

extern "C" void KartFx_DispatchGroupA(void *, KartFxState *payload,
                                      ItemEffectBus *motion, int enabled) {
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
        for (int i = 0; i < 2; ++i) {
            if (payload->boostPrevious[i] == 0 && flames.side[i] != 0) {
                DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_Slot57_BoostFlameTick);
                if (effect) {
                    effect->driver = payload->kart;
                    effect->variant = i;
                }
            }
        }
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
        for (int i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(DrawEffect_Cb_WheelSpark_Bind4D);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->driver = payload->kart;
            }
            payload->wheelDelay = 3;
        }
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
