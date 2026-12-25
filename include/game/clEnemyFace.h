#ifndef GAME_CLENEMYFACE_H
#define GAME_CLENEMYFACE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/HudPart.h"
#include "game/types/KartDriver.h"
#include "game/types/PathManager.h"

#ifdef __cplusplus
extern "C" {
#endif

HudPart *EnemyFace_Create(PathManager *path, int layer);
void EnemyFace_Preload(void);
void EnemyFace_Request(KartDriver *variant, int resource, int value);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLENEMYFACE_H */
