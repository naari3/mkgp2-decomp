/* KartFx_DispatchByStateBits (0x800B6700): spawns the per-kart state
 * effects (damage, star, burst, coin jump, burnout charges) for the state
 * bits set in the kart's 64-bit flag word. */
#include "game/types/DrawEffect.h"
#include "game/types/KartFxState.h"
#include "game/ItemEffectBusPrivate.h"

extern DrawEffect *DrawEffect_SpawnDirect(void *callback);  /* void (*)(DrawEffect *) */

extern void DrawEffect_Cb_KartVfx_Bind1_Damage(unsigned char *e);
extern void DrawEffect_Cb_MutekiStar_VfxA(unsigned char *e);
extern void DrawEffect_Cb_MutekiStar_VfxB(unsigned char *e);
extern void DrawEffect_Cb_BurstSpawner_Bind6Then4or5(unsigned char *e);
extern void FinalLapCoinJump_Tick(unsigned char *e);
extern void KartFx_BurnoutChargeTick(unsigned char *e);

static inline unsigned char KartState_IsDamaged(ItemEffectBus *bus)
{
    if ((bus->mask & 0x4000ULL) == 0) {
        return 0;
    }
    return 1;
}

void KartFx_DispatchByStateBits(DrawEffect *owner, KartFxState *fx, ItemEffectBus *bus, int active)
{
    DrawEffect *e;

    if (active) {
        if (KartState_IsDamaged(bus) || (bus->mask & 0x8000ULL)) {
            e = DrawEffect_SpawnDirect(DrawEffect_Cb_KartVfx_Bind1_Damage);
            if (e != 0) {
                e->driver = fx->kart;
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
                e->driver = fx->kart;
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
            e->driver = fx->kart;
        }
    }
    if ((bus->mask & 0x400000000000ULL) && fx->coinJump == 0) {
        fx->coinJump = DrawEffect_SpawnDirect(FinalLapCoinJump_Tick);
        if (fx->coinJump != 0) {
            fx->coinJump->driver = fx->kart;
        }
    }
    if ((bus->mask & 0x40ULL) && fx->burnoutA == 0) {
        fx->burnoutA = DrawEffect_SpawnDirect(KartFx_BurnoutChargeTick);
        if (fx->burnoutA != 0) {
            fx->burnoutA->driver = fx->kart;
            fx->burnoutA->child = (unsigned char *)owner;
        }
    }
    if ((bus->mask & 0x400ULL) && fx->burnoutB == 0) {
        fx->burnoutB = DrawEffect_SpawnDirect(KartFx_BurnoutChargeTick);
        if (fx->burnoutB != 0) {
            fx->burnoutB->variant = 1;
            fx->burnoutB->driver = fx->kart;
            fx->burnoutB->child = (unsigned char *)owner;
        }
    }
}
