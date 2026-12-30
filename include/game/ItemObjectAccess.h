#ifndef GAME_ITEMOBJECTACCESS_H
#define GAME_ITEMOBJECTACCESS_H

#include "game/ItemTracker.h"

struct ItemObject;
struct KartDriver;
struct Vec;

void ItemObject_SetWorkByte(struct ItemObject *self, int index, unsigned char value);
void ItemObject_SetOwner(struct ItemObject *self, int ownerSlot, struct KartDriver *owner);
void ItemObject_WritePositionTo(struct ItemObject *self, Vec position);
struct Vec *ItemObject_GetPositionPtr(struct ItemObject *self);

#endif /* GAME_ITEMOBJECTACCESS_H */
