#ifndef GAME_ITEMOBJECTMANAGER_H
#define GAME_ITEMOBJECTMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

void ItemObjectManager_Init(void);
void ItemObjectManager_Render(void);
void ItemObjectManager_Reset(void);
void ItemObjectManager_Update(void);
struct ItemObject *ItemObject_AllocFromPool(void (*fn)(struct ItemObject *));
#ifdef __MWERKS__
signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes the struct by address; see docs/notes/port_abi.md. */
signed char ItemObject_GetGroundTypeAt(Vec *pos, float *outGroundY, int mode);
#endif
unsigned char *ItemObject_SpawnWithAlias(int id, int alias);
void SpriteSlot_Container_Free(struct ItemObject *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMOBJECTMANAGER_H */
