#ifndef GAME_CLENEMYTHINK_H
#define GAME_CLENEMYTHINK_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/KartDriver.h"
#include "game/types/clEnemyThink.h"

#ifdef __cplusplus
extern "C" {
#endif

struct clEnemyThink;
unsigned int AI_GetItemType(const struct clEnemyThink *self);
unsigned int AI_GetWaypointIndex(const struct clEnemyThink *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYTHINK_H */
