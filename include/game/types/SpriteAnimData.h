#ifndef GAME_TYPES_SPRITEANIMDATA_H
#define GAME_TYPES_SPRITEANIMDATA_H

/* One key of a layer; a frame list ends at flags bit 0. */
typedef struct SpriteAnimFrame {
    unsigned char flags;
    signed char layer;
    signed char count;
    unsigned char reserved3;
    short resource;
    short reserved6;
    struct SpriteAnimFrame *child;
    float time;
    float x, y, scaleX, scaleY, rotation;
    float red, green, blue, alpha;
    short redOffset, greenOffset, blueOffset, alphaOffset;
    float matrix[6];
} SpriteAnimFrame;

/* A loaded sprite animation file. */
typedef struct SpriteAnimData {
    unsigned char pad[0x14];
    float length;
    struct SpriteAnimFrame *frames;
    short *params; /* resource ids, -1 terminated */
} SpriteAnimData;

#endif /* GAME_TYPES_SPRITEANIMDATA_H */
