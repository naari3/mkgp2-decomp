#ifndef GAME_TYPES_SPRITEANIMENTRY_H
#define GAME_TYPES_SPRITEANIMENTRY_H

typedef struct SpriteAnimEntry {
    signed char once;  /* 1: stop at the end (SPRITE_ANIM_DONE); 0: start over */
    float start;
    float end;
} SpriteAnimEntry;

#endif /* GAME_TYPES_SPRITEANIMENTRY_H */
