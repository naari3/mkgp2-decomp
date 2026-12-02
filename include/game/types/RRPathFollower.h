#ifndef GAME_TYPES_RRPATHFOLLOWER_H
#define GAME_TYPES_RRPATHFOLLOWER_H

typedef struct RRVec3 {
    float x, y, z;
} RRVec3;

/* A rival's path follower context (0x2C bytes): RivalRun_PathFollowerInit
 * sets it up, RivalRun_UpdatePathFollower fills in target, dir and endDist. */
typedef struct RRPathFollower {
    unsigned char needsSearch; /* 0x00: request a waypoint search */
    int lane;                  /* 0x04 (row of RivalRun_rodata_8035C1E4) */
    int route;                 /* 0x08 (0/1, toggled by warp zones) */
    int seg;                   /* 0x0C */
    RRVec3 target;             /* 0x10 */
    RRVec3 dir;                /* 0x1C */
    float endDist;             /* 0x28 */
} RRPathFollower;

#endif /* GAME_TYPES_RRPATHFOLLOWER_H */
