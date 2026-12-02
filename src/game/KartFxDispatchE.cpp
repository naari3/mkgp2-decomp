/* KartFx_DispatchGroupE_StateByte: the kart effect controller (KartFxState)
 * spawns the smoke, chain indicator, boost spark, star and drift effects for
 * the kart's state bytes. Aggregate resources remain external and are copied
 * once per loop iteration.
 */
#include "game/types/KartFxState.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/StatePair.h"
union StateTriple {
    struct { StatePair pair; signed char last; } parts;
    signed char value[3];
};
extern "C" {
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
DrawEffect *DrawEffect_SpawnDirect(void (*)(DrawEffect *));
const float *KartDriver_GetKartRootMtx(KartDriver *);
void Mtx44_GetTranslation_RowMajor(Vec *, const float *);
void Vec3_Copy(Vec *, const Vec *);
int Rand_RangeIntMax(int);

void KartFx_DispatchGroupE_StateByte(void *owner, KartFxState *payload,
                                    ItemEffectBus *motion, int enabled) {
    if (enabled) {
        for (int i = 0; i < 2; ++i) {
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
        }
    }
    if (payload->smokeCooldown) --payload->smokeCooldown;
    for (int kind = 0; kind < 3; ++kind) {
        for (int side = 0; side < 2; ++side) {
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
        }
    }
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
        for (int kind = 0; kind < 2; ++kind) {
            for (int side = 0; side < 2; ++side) {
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
            }
        }
    }
    if (enabled) {
        for (int side = 0; side < 2; ++side) {
            if (payload->state[side] == 5 && lbl_806D51BC <= payload->speed && !payload->mushroomCooldown) {
                DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx13or14_MushroomDust_Tick);
                if (effect) {
                    effect->variant = (unsigned char)side;
                    effect->driver = payload->kart;
                }
                payload->mushroomCooldown = 3;
            }
        }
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
        for (int side = 0; side < 2; ++side) {
            DrawEffect *effect = DrawEffect_SpawnDirect(KartFx_BoostExhaustRayTick);
            if (effect) {
                effect->variant = (unsigned char)side;
                effect->driver = payload->kart;
                effect->param[0] = payload->exhaustGrowth;
            }
        }
    }
}
}
