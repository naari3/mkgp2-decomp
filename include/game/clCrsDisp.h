#ifndef GAME_CLCRSDISP_H
#define GAME_CLCRSDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/HudPart.h"

#ifdef __cplusplus
extern "C" {
#endif

HudPart *clCrsDisp_Create(int unused, int layer);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCRSDISP_H */
