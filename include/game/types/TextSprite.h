#ifndef GAME_TYPES_TEXTSPRITE_H
#define GAME_TYPES_TEXTSPRITE_H

/* A TextManager (types/TextManager.h) under its own name, as the scenes that
 * own one as a member see it: the separate name keeps the weak constructor
 * and destructor (TexMgr_Init, TextManager_Dtor) where the original has them. */
struct TextManager;

struct TextSprite {
    char pad000[8];
    float cursorX;      /* 0x008 TextManager.cursorX */
    char pad00C[0x18 - 0xC];
    int font;           /* 0x018 TextManager.font */
    char pad01C[4];
    unsigned int color; /* 0x020 */
    char pad024[0x22C - 0x24];
    float advance;      /* 0x22C */
    TextSprite();
    ~TextSprite() {}
    TextManager *tm() { return (TextManager *)this; }
};

#endif /* GAME_TYPES_TEXTSPRITE_H */
