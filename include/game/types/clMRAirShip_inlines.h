#ifndef GAME_TYPES_CLMRAIRSHIP_INLINES_H
#define GAME_TYPES_CLMRAIRSHIP_INLINES_H

#include "game/Debug.h"
#include "game/types/math_fns.h"
#include "sysdolphin/baselib/debug.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"
#include "game/clNormal3D.h"
#include "game/types/mtx_fns.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/JObjInline.h"

/* This file's inline joint setters pool their assertion strings locally. */
extern "C" {
void HSD_JObjDispAll(HSD_JObj *, float (*)[4], unsigned int, unsigned int);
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
    void BlendEnds();
    void Swing(float swing, float turn);
};

#endif
