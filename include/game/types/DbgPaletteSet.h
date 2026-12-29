#ifndef GAME_TYPES_DBGPALETTESET_H
#define GAME_TYPES_DBGPALETTESET_H

/* A .tpl loaded by the debug menu, with the texture objects of its entries.
 * Used by DbgMenu.cpp and DbgScene_InitAnimSlotArray.cpp. */
#include "game/types/TEXPalette.h"
struct ResCtrl;

typedef struct PaletteSet {
    TEXPalette *pal;
    int count;
    unsigned char *rgb;
    unsigned char *ci;
    int color;
    void NextColor();

    void DrawTexturedQuad(ResCtrl *r, int idx);
} PaletteSet;

#endif /* GAME_TYPES_DBGPALETTESET_H */
