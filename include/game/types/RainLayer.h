#ifndef GAME_TYPES_RAINLAYER_H
#define GAME_TYPES_RAINLAYER_H

/* One layer of the rain overlay (RainScreen.cpp g_rainScreenParams). */
typedef struct RainLayer RainLayer;
struct RainLayer {
    /* 0x000 */ float depth;  /* distance in front of the camera */
    /* 0x004 */ unsigned char s;  /* texture repeat */
    /* 0x005 */ unsigned char t;
    /* 0x006 */ unsigned char pad_006[0x2];
    /* 0x008 */ float u;  /* texture scroll */
    /* 0x00C */ float v;
};

#endif /* GAME_TYPES_RAINLAYER_H */
