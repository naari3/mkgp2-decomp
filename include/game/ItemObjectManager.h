#ifndef GAME_ITEMOBJECTMANAGER_H
#define GAME_ITEMOBJECTMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
#include "game/types/Vec.h"

extern "C" {

void ItemObjectManager_Init(void);
void ItemObjectManager_Render(void);
void ItemObjectManager_Reset(void);
void ItemObjectManager_Update(void);
struct ItemObject *ItemObject_AllocFromPool(void (*fn)(struct ItemObject *));
signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, Vec *normal);
struct ItemObject *ItemObject_SpawnWithAlias(int id, int alias);
void ItemObject_FreeToPool(struct ItemObject *self);

}

struct Vec;

extern "C" {

unsigned char ItemObject_RaycastWallStub(Vec from, Vec to, struct Vec *outPos, struct Vec *outNormal);

}

#endif /* GAME_ITEMOBJECTMANAGER_H */
