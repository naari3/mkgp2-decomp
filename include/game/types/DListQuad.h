#ifndef GAME_TYPES_DLISTQUAD_H
#define GAME_TYPES_DLISTQUAD_H

#include "game/types/Vec.h"

/* One world-space quad of a display list (DList_GetPObjWorldQuads), corner
 * by corner in the list's order (a strip's third vertex is corner3). Every
 * user names the corners one by one, never by a counted index. */
typedef struct DListQuad {
    Vec corner0;
    Vec corner1;
    Vec corner2;
    Vec corner3;
} DListQuad;

#endif /* GAME_TYPES_DLISTQUAD_H */
