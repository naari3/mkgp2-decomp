#ifndef GAME_CLENEMYFACE_H
#define GAME_CLENEMYFACE_H

struct clEnemyFace;
#include "game/types/KartDriver.h"
#include "game/PathManager.h"

clEnemyFace *EnemyFace_Create(PathManager *path, int prio);
void EnemyFace_Preload();
void EnemyFace_Request(KartDriver *kart, int resource);

#endif /* GAME_CLENEMYFACE_H */
