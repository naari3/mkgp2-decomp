#ifndef GAME_TYPES_SPRITEANIMDATA_H
#define GAME_TYPES_SPRITEANIMDATA_H

struct SpriteAnimFrame;

/* A loaded sprite animation file. */
typedef struct SpriteAnimData {
    unsigned char pad[0x14];
    float length;
    struct SpriteAnimFrame *frames;
    short *params; /* resource ids, -1 terminated */
} SpriteAnimData;

#endif /* GAME_TYPES_SPRITEANIMDATA_H */
