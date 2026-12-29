#ifndef GAME_ITEMOBJECTMANAGER_H
#define GAME_ITEMOBJECTMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
#include "game/types/Vec.h"

extern "C" {

void ItemObjectManager_Init();
void ItemObjectManager_Render();
void ItemObjectManager_Reset();
void ItemObjectManager_Update();
ItemObject *ItemObject_AllocFromPool(void (*fn)(ItemObject *));
signed char ItemObject_GetGroundTypeAt(Vec position, float *height, Vec *normal);
ItemObject *ItemObject_SpawnWithAlias(int id, int aliasKind);
void ItemObject_FreeToPool(ItemObject *item);

}

struct Vec;

extern "C" {

unsigned char ItemObject_RaycastWall(Vec from, Vec to, Vec *outPos, Vec *outNormal);

}

#endif /* GAME_ITEMOBJECTMANAGER_H */
