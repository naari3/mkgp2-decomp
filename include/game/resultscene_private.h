#ifndef GAME_RESULTSCENE_PRIVATE_H
#define GAME_RESULTSCENE_PRIVATE_H

/* Private ABI views for resultscene.cpp constructor-owned objects. */
struct ResultPopupSprite {
    int field0, layer, pad_8;
    float x, y, sx, sy, angle, alpha;
    char pad24[0x30 - 0x24];
    ResultPopupSprite(int resource, int mode, int flags);
};
struct ResultPopupText {
    float x, y, cursorX, scaleX, scaleY, angle;
    int font;
    int pad_1c;
    unsigned int color;
    unsigned short glyphs[256];
    float z;
    int mode;
    float advance;
    ResultPopupText();
    ~ResultPopupText() {}
};


#include "game/types/InputState.h"

struct PopupCursorSprite {
    char pad[0x1c];
    float y;
};



/* 24-byte staff-roll records: text, cached length, scroll y, colour and
 * a "large font" flag. The table ends with a null text. */
struct ResultMessageRecord {
    const char *text;
    unsigned int length;
    float y;
    int padc;
    int color;
    unsigned char big;
    char pad15[3];
};

#endif
