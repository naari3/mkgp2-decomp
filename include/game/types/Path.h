#ifndef GAME_TYPES_PATH_H
#define GAME_TYPES_PATH_H

#include "game/types/Vec.h"

/* One of clMRPukupuku's jump arcs (g_pukupukuArcs): start, top and end point.
 * */
struct Path {
    Vec p0;
    Vec p1;
    Vec p2;
};

#endif /* GAME_TYPES_PATH_H */
