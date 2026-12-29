#ifndef GAME_ITEMOBJECTMANAGER_H
#define GAME_ITEMOBJECTMANAGER_H

struct ItemObject;
#include "game/types/Vec.h"

void ItemObjectManager_Render();
void ItemObjectManager_Reset();
void ItemObjectManager_Update();
ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
signed char ItemObject_GetGroundTypeAt(Vec position, float *height, Vec *normal = 0);
ItemObject *ItemObject_SpawnWithAlias(int id, int aliasKind = 0xFF);
void ItemObjectManager_Init();
extern "C" {


}

struct Vec;

unsigned char ItemObject_RaycastWall(Vec from, Vec to, Vec *outPos, Vec *outNormal);
extern "C" {


}

#endif /* GAME_ITEMOBJECTMANAGER_H */
