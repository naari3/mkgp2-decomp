#ifndef GAME_TYPES_DLISTPOBJ_H
#define GAME_TYPES_DLISTPOBJ_H

#include "game/types/DListVtxDesc.h"

/* The HSD_PObj fields the display-list extractors use: vertex
 * descriptors, flags and the display list. */
typedef struct DListPObj {
    unsigned char pad00[8];
    DListVtxDesc *verts;
    unsigned short flags;
    unsigned short n_display;
    unsigned char *display;
} DListPObj;

#endif /* GAME_TYPES_DLISTPOBJ_H */
