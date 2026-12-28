#ifndef GAME_CLNORMAL3D_H
#define GAME_CLNORMAL3D_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HSD_JObj;
struct clNormal3D;
#ifndef _DOLPHIN_MTX_H_
#include "game/types/Vec.h"
#endif

#include "game/types/clNormal3D.h"
extern "C" {
/* Methods of clNormal3D (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
struct HSD_JObj *ResolveJointByName(struct clNormal3D *, const char *);
void JObj_SetScale(void *object, struct HSD_JObj *jobj, float x, float y, float z);
}

#endif /* GAME_CLNORMAL3D_H */
