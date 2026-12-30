#ifndef GAME_TYPES_SWINGPLACEMENT_H
#define GAME_TYPES_SWINGPLACEMENT_H

#include "game/types/Vec.h"

/* Where a character's swing effect sits on the kart, and its size
 * (KartFx_Swing_Update). */
struct SwingPlacement {
    Vec offset;
    Vec scale;
};

#endif /* GAME_TYPES_SWINGPLACEMENT_H */
