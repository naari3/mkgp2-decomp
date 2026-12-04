#ifndef GAME_TYPES_WARPZONE_H
#define GAME_TYPES_WARPZONE_H

#include "game/types/WarpCorner.h"
#include "game/types/WarpPlainVector.h"

/* One warp/dash zone (0x50): its course node, the four edge vectors between
 * the node's corners, the plane normal and the exit direction. */
struct WarpNode;

struct WarpZone {
    const WarpNode *node;        /* 0x00 */
    WarpCorner edge[4];          /* 0x04 */
    WarpPlainVector normal;      /* 0x34 */
    WarpPlainVector dir;         /* 0x40 */
    float pad4C;                 /* 0x4C */
    WarpZone(const WarpNode *n);
    ~WarpZone();
};

inline WarpZone::~WarpZone() {}

#endif /* GAME_TYPES_WARPZONE_H */
