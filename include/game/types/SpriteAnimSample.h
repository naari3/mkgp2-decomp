#ifndef GAME_TYPES_SPRITEANIMSAMPLE_H
#define GAME_TYPES_SPRITEANIMSAMPLE_H

/* What Sprite::Sample writes: one joint of a sprite animation at the
 * current frame (position, scale, rotation, colour). */
struct SpriteAnimSample {
    float x, y, scaleX, scaleY, rotation;
    float red, green, blue, alpha;
    short redOffset, greenOffset, blueOffset, alphaOffset;
};

#endif /* GAME_TYPES_SPRITEANIMSAMPLE_H */
