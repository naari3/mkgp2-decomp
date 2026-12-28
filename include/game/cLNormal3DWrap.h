#ifndef GAME_CLNORMAL3DWRAP_H
#define GAME_CLNORMAL3DWRAP_H

#include "game/types/cLNormal3DWrap_Slot.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Mtx34;
struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

struct cLNormal3DWrap_Slot;

int cLNormal3DWrap_Mgr_GetPeakActiveCount(void);
void cLNormal3DWrap_Mgr_ReleaseSlot(struct clNormal3DNodeManager *mgr, struct cLNormal3DWrap_Slot *slot);

struct clNormal3DNodeManager;
struct cLNormal3DWrap_Slot *cLNormal3DWrap_Mgr_AcquireSlot(struct clNormal3DNodeManager *mgr, int index, unsigned char flags);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNORMAL3DWRAP_H */
