#ifndef GAME_ITEMTRACKER_H
#define GAME_ITEMTRACKER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec.h"

struct ItemObject;
struct KartDriver;

extern "C" {

unsigned char ItemObject_GetWorkByte(ItemObject *item, int index);
void ItemObject_SetLaunch(ItemObject *item, int value);
void ItemObject_SetHomingTarget(ItemObject *item, KartDriver *target);
void ItemObject_SetDirection(ItemObject *item, Vec direction);
void ItemTracker_AcquireLock(ItemObject *self);
KartDriver *ItemTracker_GetTargetKart(ItemObject *self);
void ItemTracker_ReleaseLock(ItemObject *self);
void ItemTracker_SetTrackPhase(ItemObject *self, int enable);

}

#endif /* GAME_ITEMTRACKER_H */
