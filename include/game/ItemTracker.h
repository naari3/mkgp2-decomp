#ifndef GAME_ITEMTRACKER_H
#define GAME_ITEMTRACKER_H

#include "game/types/Vec.h"

struct ItemObject;
struct KartDriver;

unsigned char ItemObject_GetWorkByte(ItemObject *self, int index);
void ItemObject_SetLaunch(ItemObject *self, int value);
void ItemObject_SetHomingTarget(ItemObject *self, KartDriver *target);
void ItemObject_SetDirection(ItemObject *self, Vec direction);
void ItemTracker_AcquireLock(ItemObject *self);
KartDriver *ItemTracker_GetTargetKart(ItemObject *self);
void ItemTracker_ReleaseLock(ItemObject *self);
void ItemTracker_SetTrackPhase(ItemObject *self, int enable);

#endif /* GAME_ITEMTRACKER_H */
