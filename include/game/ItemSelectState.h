#ifndef GAME_ITEMSELECTSTATE_H
#define GAME_ITEMSELECTSTATE_H
typedef unsigned int u32;
#include "game/types/RefillChoice.h"
struct ItemSelectState {
    RefillChoice *iconArray;
    struct SpriteAnimHandle *groups[9];
    u32 sprites[5];
    u32 itemSprites[66];
    TextManager *auxBuffer;
    int fadeAlpha,slotIndex,resultCode,phase;
    unsigned char doneFlag,shownFlag,pad15a[2];
    struct Slot { int col, row, item; } slots[3];
    ItemSelectState();
    ~ItemSelectState();
};
#endif
