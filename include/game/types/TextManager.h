#ifndef GAME_TYPES_TEXTMANAGER_H
#define GAME_TYPES_TEXTMANAGER_H

struct TextManager {
    TextManager();
    ~TextManager() {}
    unsigned char pad0[0x18];
    int font; /* 0 or 1: selects the glyph advance table in TextRenderer_Draw */
    unsigned char pad1c[4];
    unsigned int color;
    unsigned char pad24[0x234 - 0x24];
};

#endif /* GAME_TYPES_TEXTMANAGER_H */
