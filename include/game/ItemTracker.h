#ifndef GAME_ITEMTRACKER_H
#define GAME_ITEMTRACKER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;

#ifdef __cplusplus
extern "C" {
#endif

int ItemObject_GetWorkByte(void *itemObj, int idx);
void ItemObject_SetHomingTarget(struct ItemObject *obj, int v);
void ItemObject_WriteVec3At0x190To(struct ItemObject *obj, Vec v);
void ItemTracker_AcquireLock(struct ItemObject *self);
void *ItemTracker_GetTargetKart(struct ItemObject *self);
void ItemTracker_ReleaseLock(struct ItemObject *self);
void ItemTracker_SetTrackPhase(struct ItemObject *self, int phase);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMTRACKER_H */
