#ifndef GAME_CLNAMEDISP_H
#define GAME_CLNAMEDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/HudPart.h"

#ifdef __cplusplus
extern "C" {
#endif

HudPart *clNameDisp_Create(int layer);
HudPart *clNoDisp_Create(int layer);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLNAMEDISP_H */
