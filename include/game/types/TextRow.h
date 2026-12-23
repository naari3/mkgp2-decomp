#ifndef GAME_TYPES_TEXTROW_H
#define GAME_TYPES_TEXTROW_H

#include "game/types/PtrVec.h"

/* Declare TextManager before including (each user already does). */

struct TextRow {
    PtrVec<TextManager *> sprites;
    int layer;
    int align;
    int font;  /* copied to each TextManager::font */
    unsigned char alpha;
    float x;
    float y;
    float sx;
    float sy;
    unsigned char dirty;
    TextRow();
    ~TextRow();
};

#endif /* GAME_TYPES_TEXTROW_H */
