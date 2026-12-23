#ifndef GAME_TYPES_WARPAUTORUN_H
#define GAME_TYPES_WARPAUTORUN_H

#include "game/types/Vec3f.h"

/* The drive after a warp (WarpDashMgr.cpp); one per kart, owned by
 * clCarObject (car.cpp). */
typedef struct WarpAutoRun {
#ifdef __cplusplus
    WarpAutoRun(bool);
    ~WarpAutoRun();
#endif
    int state;           /* 0x00 */
    int zone;            /* 0x04 */
    float timer;         /* 0x08 */
    float yaw;           /* 0x0C */
    float yawTarget;     /* 0x10 */
    Vec3f vel;           /* 0x14 */
    unsigned char mgrId; /* 0x20 */
} WarpAutoRun;

#endif
