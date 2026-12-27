#ifndef GAME_TYPES_MARKERPATH_H
#define GAME_TYPES_MARKERPATH_H

#include "game/types/Vec3f.h"

typedef struct MarkerPath {
    Vec start;
    Vec trigger;
    Vec end;
} MarkerPath;

#endif /* GAME_TYPES_MARKERPATH_H */
