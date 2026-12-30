#ifndef GAME_TYPES_DBGPALETTESET_H
#define GAME_TYPES_DBGPALETTESET_H

/* A .tpl loaded by the debug menu, with the texture objects of its entries.
 * Used by DbgMenu.cpp. */
#include "game/texPalette.h"
struct ResCtrl;

struct PaletteSet {
    TEXPalette *pal;
    int count;
    unsigned char *texObjs;  /* a GXTexObj (0x20 bytes) an entry */
    unsigned char *tlutObjs; /* a GXTlutObj (0xC bytes) an entry; set for CI entries */
    int tlut;                /* the TLUT name (kTlutNames) of the last CI entry */
    void NextTlut();

    void DrawTexturedQuad(ResCtrl *r, int idx);
};

#endif /* GAME_TYPES_DBGPALETTESET_H */
