#ifndef GAME_TYPES_RRPATHFOLLOWER_H
#define GAME_TYPES_RRPATHFOLLOWER_H

#include "game/types/Vec.h"

/* A rival's path follower (0x2C bytes, clCGameRB.cpp): the constructor sets
 * it up, Update fills in target, dir and endDist. */
typedef struct RRPathFollower {
    unsigned char needsSearch; /* 0x00: request a waypoint search */
    int lane;                  /* 0x04 (row of g_rivalRoutes) */
    int route;                 /* 0x08 (0/1, toggled by warp zones) */
    int seg;                   /* 0x0C */
    Vec target;             /* 0x10 */
    Vec dir;                /* 0x1C */
    float endDist;             /* 0x28 */
    RRPathFollower(const Vec *pos);
    void Update(const Vec *pos);
    float CalcDistance(const Vec *from, const Vec *to);
    void Follow(const Vec *pts, int last, const Vec *pos, Vec *relp);
} RRPathFollower;

#endif /* GAME_TYPES_RRPATHFOLLOWER_H */
