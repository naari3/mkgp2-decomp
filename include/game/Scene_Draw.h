#ifndef GAME_SCENE_DRAW_H
#define GAME_SCENE_DRAW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/clJobRunner.h"

#ifdef __cplusplus
extern "C" {
#endif

void Scene_Draw(struct clJobRunner *scene);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENE_DRAW_H */
