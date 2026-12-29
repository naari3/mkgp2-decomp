#ifndef GAME_SCENEFLOW_H
#define GAME_SCENEFLOW_H

void SceneFlow_SetPlayDemoActive(unsigned char flag);
int SceneFlow_DefaultGetZero(int unused);
extern "C" {

void SceneFlow_SetCleanupTag(int tag);

void SceneFlow_InitCleanupList();

}

#endif /* GAME_SCENEFLOW_H */
