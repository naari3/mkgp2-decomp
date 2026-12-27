#ifndef GAME_CLENEMYRUNINTERFACE_H
#define GAME_CLENEMYRUNINTERFACE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/clEnemyRunInterface.h"

#ifdef __cplusplus
extern "C" {
#endif

struct clEnemyRunInterface;
int EnemyRun_GetWaypointIndex(const struct clEnemyRunInterface *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYRUNINTERFACE_H */
