#ifndef GAME_ITEMOBJECTACCESS_H
#define GAME_ITEMOBJECTACCESS_H

#include "game/ItemTracker.h"

struct ItemObject;
struct KartDriver;
struct Vec;

extern "C" {
void ItemObject_SetWorkByte(struct ItemObject *item, int index, unsigned char value);
void ItemObject_SetOwner(struct ItemObject *item, int ownerSlot, struct KartDriver *owner);
void ItemObject_WritePositionTo(struct ItemObject *item, Vec position);
struct Vec *ItemObject_GetPositionPtr(struct ItemObject *item);
}

#endif /* GAME_ITEMOBJECTACCESS_H */
