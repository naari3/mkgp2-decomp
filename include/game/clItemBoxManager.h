#ifndef GAME_CLITEMBOXMANAGER_H
#define GAME_CLITEMBOXMANAGER_H

/* clItemBoxManager.cpp's C-linkage functions, as defined there; the class is
 * in game/types/clItemBoxManager.h. */


#include "game/types/clItemBoxManager.h"

extern "C" {

struct clItemBoxManager *clItemBoxManager_GetOrCreate(const struct SpawnRow *table);

}

#endif /* GAME_CLITEMBOXMANAGER_H */
