#ifndef GAME_TYPES_DLISTQUAD_H
#define GAME_TYPES_DLISTQUAD_H

#include "game/types/Vec.h"

/* One world-space quad of a display list (DList_GetPObjWorldQuads). */
typedef struct DListQuad {
    Vec vertex[4];
} DListQuad;

#endif /* GAME_TYPES_DLISTQUAD_H */
