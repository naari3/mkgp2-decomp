#ifndef GAME_CLCOINDISP_H
#define GAME_CLCOINDISP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/HudPart.h"

#ifdef __cplusplus
extern "C" {
#endif

HudPart *clCoinDisp_Create(int layer);
void clCoinDisp_Load(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCOINDISP_H */
