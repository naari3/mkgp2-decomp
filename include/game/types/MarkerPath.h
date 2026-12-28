#ifndef GAME_TYPES_MARKERPATH_H
#define GAME_TYPES_MARKERPATH_H

#include "game/types/Vec.h"

/* One flight of clDKBirdB's birds: where it starts, the point a kart must
 * come near to set it off, and where it ends (sPaths). */
typedef struct MarkerPath {
    Vec start;
    Vec trigger;
    Vec end;
} MarkerPath;

#endif /* GAME_TYPES_MARKERPATH_H */
