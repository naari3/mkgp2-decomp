#ifndef GAME_BYVALUE_ITEM_RENDERHANDHELDBYCHARACTER_H
#define GAME_BYVALUE_ITEM_RENDERHANDHELDBYCHARACTER_H
/*
 * Item_RenderHandheldByCharacter as its callers use it: the vector goes by value. The
 * definition takes it by address (docs/notes/port_abi.md); the helper
 * copies the argument and passes the copy on. Include this only in units
 * that call the function, never in the one that defines it.
 */
#include "game/types/Vec.h"

struct ItemObject;
struct KartDriver;
struct SpriteSlot;
struct VfxSlot;
#ifdef __cplusplus
extern "C" {
#endif
void Item_RenderHandheldByCharacter(struct ItemObject *self, const Vec *offset, const Vec *rotation, int mode, float baseScale);
#ifdef __cplusplus
}
#endif

static inline void Item_RenderHandheldByCharacter_ByValue(struct ItemObject *self, Vec offset, Vec rotation, int mode, float baseScale)
{
    Item_RenderHandheldByCharacter(self, &offset, &rotation, mode, baseScale);
}

#define Item_RenderHandheldByCharacter Item_RenderHandheldByCharacter_ByValue

#endif
