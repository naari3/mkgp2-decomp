#ifndef GAME_TYPES_WARPZONE_H
#define GAME_TYPES_WARPZONE_H

#include "game/types/Vec3c.h"
#include "game/types/Vec3c.h"

/* One warp/dash zone (0x50): its course node, the four edge vectors between
 * the node's corners, the plane normal and the exit direction. */
struct WarpNode;

struct WarpZone {
    const WarpNode *node;        /* 0x00 */
    Vec3c edge[4];          /* 0x04 */
    Vec3c normal;      /* 0x34 */
    Vec3c dir;         /* 0x40 */
    float pad4C;                 /* 0x4C */
    WarpZone(const WarpNode *n);
    WarpZone &operator=(const WarpZone &rhs);
    ~WarpZone();
    bool WarpZone_Contains(const Vec3c &p) const;
    float PlaneDistance(float x, float y, float z) const;
};


inline WarpZone::~WarpZone() {}

#endif /* GAME_TYPES_WARPZONE_H */
