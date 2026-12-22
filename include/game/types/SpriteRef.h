#ifndef GAME_TYPES_SPRITEREF_H
#define GAME_TYPES_SPRITEREF_H

#include "game/types/Sprite.h"

/* An object whose first member is its Sprite (the result effects reach
 * the sprite's alpha through it). */
struct SpriteRef {
    struct Sprite *spr;
};

#endif /* GAME_TYPES_SPRITEREF_H */
