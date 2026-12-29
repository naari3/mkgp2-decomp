#ifndef GAME_BAZOOKABLASTCURVES_H
#define GAME_BAZOOKABLASTCURVES_H

#include "game/types/BazookaBlastCurve.h"

/* The flash, the small and the large explosion of a bazooka shot. A static
 * table of the header: DrawEffectKartFx and DrawEffectItemFx each have a
 * copy. */
static BazookaBlastCurve kBazookaBlastCurves[3] = {
    { { 0.0f, 2.0f, 4.0f }, { 0.0f, 1.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 2.0f, 3.0f, 4.0f }, { 0.0f, 0.5f, 1.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 4.0f, 5.5f, 7.0f }, { 1.0f, 1.5f, 2.0f }, { 1.0f, 0.5f, 0.0f } }
};

#endif
