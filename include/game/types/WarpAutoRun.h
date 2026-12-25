#ifndef GAME_TYPES_WARPAUTORUN_H
#define GAME_TYPES_WARPAUTORUN_H

#include "game/types/Vec3f.h"

/* The drive after a warp (WarpDashMgr.cpp); one per kart, owned by
 * clCarObject (car.cpp). The name is from the unit's own error message,
 * "error clWarpAutoRun::getParam". */
/* clWarpAutoRun::state and what ProcessAutoRun returns: OnEnter starts the
 * drive; the frame it runs out ProcessAutoRun reports ENDED once, then
 * IDLE. */
enum WarpAutoRunState {
    WARPRUN_IDLE = 0,
    WARPRUN_DRIVING = 1,
    WARPRUN_ENDED = 2
};

typedef struct clWarpAutoRun {
#ifdef __cplusplus
    clWarpAutoRun(bool);
    ~clWarpAutoRun();
    int ProcessAutoRun(float x, float y, float z, float yaw);
    int getParam(float *vx, float *vy, float *vz, float *yaw);
    void OnEnter(float x, float y, float z, float yaw, float vx, float vy, float vz);
    unsigned char CheckEntry(float x, float y, float z);
    unsigned char HasZone();
#endif
    int state;           /* 0x00 */
    int zone;            /* 0x04 */
    float timer;         /* 0x08 */
    float yaw;           /* 0x0C */
    float yawTarget;     /* 0x10 */
    Vec3f vel;           /* 0x14 */
    unsigned char mgrId; /* 0x20 */
} clWarpAutoRun;

#endif
