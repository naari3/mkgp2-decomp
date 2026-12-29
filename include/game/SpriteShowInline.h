#ifndef GAME_SPRITESHOWINLINE_H
#define GAME_SPRITESHOWINLINE_H

#include "game/SpriteHandle.h"

/* Showing and hiding a sprite by its handle (passed as the variable that
 * holds it). */

static inline void SpriteHandle_Hide(const int &sprite) {
    SpriteHandle_SetActiveFlag(sprite, 0);
    SpriteHandle_RecomputeCull(sprite);
}

static inline void SpriteHandle_Show(const int &sprite) {
    SpriteHandle_SetActiveFlag(sprite, 1);
    SpriteHandle_RecomputeCull(sprite);
}

#endif
