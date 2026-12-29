#ifndef GAME_SPRITE_OPTIONALSPRITE_H
#define GAME_SPRITE_OPTIONALSPRITE_H

#include "game/sprite/Sprite.h"

/* Draws a sprite, if there is one. */
static inline void DrawSprite(Sprite *sprite) {
    if (sprite != 0) {
        sprite->Draw();
    }
}

/* Runs a sprite's animation for a frame (0.0165 s), if there is one. */
static inline void AdvanceSprite(Sprite *sprite) {
    if (sprite != 0) {
        sprite->AdvanceAnim(0.0165f);
    }
}

#endif /* GAME_SPRITE_OPTIONALSPRITE_H */
