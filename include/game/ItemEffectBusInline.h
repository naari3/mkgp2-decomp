#ifndef GAME_ITEMEFFECTBUSINLINE_H
#define GAME_ITEMEFFECTBUSINLINE_H

/* Testing a kart's item effect flags (ItemEffectBus::mask). In its own
 * header so that only its users carry the inline. */

#include "game/ItemEffectBusPrivate.h"

/* 1 when any of `mask`'s effects is on, else 0. */
static inline unsigned char ItemEffectBus_HasFlag(ItemEffectBus *bus, unsigned long long mask)
{
    unsigned char result;

    if ((bus->mask & mask) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}

#endif /* GAME_ITEMEFFECTBUSINLINE_H */
