#ifndef GAME_ITEMTRACKER_H
#define GAME_ITEMTRACKER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/Vec.h"

struct ItemObject;
struct KartDriver;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char ItemObject_GetWorkByte(struct ItemObject *itemObj, int idx);
void ItemObject_SetLaunch(struct ItemObject *item, int value);
void ItemObject_SetHomingTarget(struct ItemObject *obj, struct KartDriver *target);
void ItemObject_SetDirection(struct ItemObject *obj, Vec v);
void ItemTracker_AcquireLock(struct ItemObject *self);
struct KartDriver *ItemTracker_GetTargetKart(struct ItemObject *self);
void ItemTracker_ReleaseLock(struct ItemObject *self);
void ItemTracker_SetTrackPhase(struct ItemObject *self, int phase);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMTRACKER_H */
