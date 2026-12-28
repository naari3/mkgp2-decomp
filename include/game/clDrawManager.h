#ifndef GAME_CLDRAWMANAGER_H
#define GAME_CLDRAWMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clDrawManager;

extern "C" {

struct clDrawManager *DrawManager_GetOrCreate(void);
void clDrawMan_EndFrame_NoOp(struct clDrawManager *self);

}

#include "game/types/clDrawManager.h"

#endif /* GAME_CLDRAWMANAGER_H */
