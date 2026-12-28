#ifndef GAME_ITEMVIEWER_H
#define GAME_ITEMVIEWER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/clSceneInterface.h"

extern "C" {

clSceneInterface *clItemViewer_Create(void);

}

#endif /* GAME_ITEMVIEWER_H */
