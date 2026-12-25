#ifndef GAME_SPRITEPOSINLINE_H
#define GAME_SPRITEPOSINLINE_H

/* Placing a menu sprite at (x, y). */

#include "game/types/Sprite.h"

static inline void Sprite_SetPos(Sprite *spr, float x, float y)
{
    spr->x = x;
    spr->y = y;
}

#endif /* GAME_SPRITEPOSINLINE_H */
