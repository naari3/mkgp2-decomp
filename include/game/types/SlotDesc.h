#ifndef GAME_TYPES_SLOTDESC_H
#define GAME_TYPES_SLOTDESC_H

#include "game/types/G2DSprite.h"

/* One homing marker sprite: its texture rectangle and which TPLHolder. */
typedef struct SlotDesc {
    G2DRect rect;
    int obj;
} SlotDesc;

#endif /* GAME_TYPES_SLOTDESC_H */
