#ifndef GAME_TYPES_CLMRAIRSHIP_INLINES_H
#define GAME_TYPES_CLMRAIRSHIP_INLINES_H

#include "sysdolphin/baselib/debug.h"
#include "game/miyazakishare/DListUtil.h"

#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"

/* This file's inline joint setters pool their assertion strings locally. */
extern "C" {
#include "game/clNormal3D.h"
void DebugPrintf(const char *, ...);
#include "game/types/mtx_fns.h"
double atan2(double, double);
void HSD_JObjDispAll(HSD_JObj *, float (*)[4], unsigned int, unsigned int);
#include "sysdolphin/baselib/jobj.h"
}

/* One airship of clMRAirShip flying its closed Bezier path: its joints, the
 * path points and the current segment, and where it is and faces now. */
struct AirShipPathState {
    HSD_JObj *joint[4];
    const Vec *points;
    int count, index;
    Vec control[3];
    float time;
    Vec position;
    float yaw;
    const Vec *CyclicPoint(int count, int index);
    void Swing(float swing, float turn);
};

#include "game/JObjInline.h"

#endif
