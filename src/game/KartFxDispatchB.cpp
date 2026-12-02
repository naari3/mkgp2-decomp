/* KartFx_DispatchGroupB_AuxStarBurst: star aura, wing burst and horn blast
 * effects of the kart effect controller (KartFxState). The timer only enables the star variant; a zero timer does not clear it.
 */
#include "game/types/KartFxState.h"
#include "game/ItemEffectBusPrivate.h"
extern "C" {
extern int g_gameMode;
void EffectVfx72_ItemStarAura_Tick(DrawEffect *);
void EffectVfx83_ItemWingBurst_Tick(DrawEffect *);
void EffectVfx55_HornBlastTrio_Tick(DrawEffect *);
DrawEffect *DrawEffect_SpawnDirect(void (*)(DrawEffect *));

void KartFx_DispatchGroupB_AuxStarBurst(void *, KartFxState *payload, void *, int enabled) {
    int edge = 0;
    if (payload->previousActive == 0 && payload->active != 0) edge = 1;
    payload->previousActive = payload->active;
    if (payload->timer != 0) --payload->timer;
    if (enabled && payload->active) {
        for (int i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx72_ItemStarAura_Tick);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->driver = payload->kart;
                if (payload->timer) effect->flags[0] = 1;
            }
        }
    }
    if (g_gameMode == 2 && payload->kart->forceDraw == 0) return;
    if (enabled && edge) {
        for (int variant = 0; variant < 2; ++variant) {
            if (variant != 0 && payload->kart->visible_238 == 0) continue;
            for (int side = 0; side < 2; ++side) {
                for (int count = 0; count < 8; ++count) {
                    DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx83_ItemWingBurst_Tick);
                    if (effect) {
                        effect->variant = (unsigned char)side;
                        effect->driver = payload->kart;
                        effect->flags[0] = variant;
                    }
                }
            }
        }
    }
    if (enabled && edge) {
        for (int i = 0; i < 2; ++i) {
            DrawEffect *effect = DrawEffect_SpawnDirect(EffectVfx55_HornBlastTrio_Tick);
            if (effect) {
                effect->variant = (unsigned char)i;
                effect->driver = payload->kart;
            }
        }
    }
}
}
