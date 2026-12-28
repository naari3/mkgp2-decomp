#ifndef GAME_CLNORMAL3DWRAP_H
#define GAME_CLNORMAL3DWRAP_H

#include "game/types/cLNormal3DWrap_Slot.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

extern "C" {

struct cLNormal3DWrap_Slot;

int cLNormal3DWrap_Mgr_GetPeakActiveCount(void);

struct clNormal3DNodeManager;
}

#endif /* GAME_CLNORMAL3DWRAP_H */
