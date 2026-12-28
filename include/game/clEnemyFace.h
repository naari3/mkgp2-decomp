#ifndef GAME_CLENEMYFACE_H
#define GAME_CLENEMYFACE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clEnemyFace;
#include "game/types/KartDriver.h"
#include "game/types/PathManager.h"

extern "C" {

clEnemyFace *EnemyFace_Create(PathManager *path, int prio);
void EnemyFace_Preload(void);
void EnemyFace_Request(KartDriver *variant, int resource, int value);

}

#endif /* GAME_CLENEMYFACE_H */
