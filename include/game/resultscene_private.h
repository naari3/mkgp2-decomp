#ifndef GAME_RESULTSCENE_PRIVATE_H
#define GAME_RESULTSCENE_PRIVATE_H

/* Private ABI views for resultscene.cpp constructor-owned objects. */
#include "game/types/Sprite.h"
/* The popup labels are TextManager lines. */
#include "game/types/TextManager.h"


#include "game/types/clMenuInput.h"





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
