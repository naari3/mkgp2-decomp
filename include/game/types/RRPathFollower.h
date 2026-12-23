#ifndef GAME_TYPES_RRPATHFOLLOWER_H
#define GAME_TYPES_RRPATHFOLLOWER_H

typedef struct RRVec3 {
    float x, y, z;
} RRVec3;

/* A rival's path follower (0x2C bytes, RivalRun.cpp): the constructor sets
 * it up, Update fills in target, dir and endDist. */
typedef struct RRPathFollower {
    unsigned char needsSearch; /* 0x00: request a waypoint search */
    int lane;                  /* 0x04 (row of g_rivalRoutes) */
    int route;                 /* 0x08 (0/1, toggled by warp zones) */
    int seg;                   /* 0x0C */
    RRVec3 target;             /* 0x10 */
    RRVec3 dir;                /* 0x1C */
    float endDist;             /* 0x28 */
#ifdef __cplusplus
    RRPathFollower(const RRVec3 *pos);
    void Update(const RRVec3 *pos);
    float CalcDistance(RRVec3 *from, RRVec3 *to);
#endif
} RRPathFollower;

#endif /* GAME_TYPES_RRPATHFOLLOWER_H */
