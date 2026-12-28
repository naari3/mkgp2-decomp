#ifndef GAME_CLENEMYFACE_H
#define GAME_CLENEMYFACE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clEnemyFace;
#include "game/types/KartDriver.h"
#include "game/types/PathManager.h"

clEnemyFace *EnemyFace_Create(PathManager *path, int prio);
void EnemyFace_Preload();
void EnemyFace_Request(KartDriver *kart, int resource);

#endif /* GAME_CLENEMYFACE_H */
