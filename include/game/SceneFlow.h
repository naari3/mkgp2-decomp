#ifndef GAME_SCENEFLOW_H
#define GAME_SCENEFLOW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void SceneFlow_SetCleanupTag(int tag);

void SceneFlow_InitCleanupList();
void SceneFlow_SetPlayDemoActive(unsigned char flag);
int SceneFlow_DefaultGetZero(int unused);

}

#endif /* GAME_SCENEFLOW_H */
