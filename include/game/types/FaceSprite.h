#ifndef GAME_TYPES_FACESPRITE_H
#define GAME_TYPES_FACESPRITE_H

/* What clEnemyFace's FaceHolder owns. The holder is only ever built with
 * a null pointer, so nothing but the virtual destructor is known. */
struct FaceSprite {
    virtual ~FaceSprite();
    char pad04[0x14 - 4];
    float scale;
};

#endif /* GAME_TYPES_FACESPRITE_H */
