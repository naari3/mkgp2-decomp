#ifndef GAME_RACECONTEXT_H
#define GAME_RACECONTEXT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct RaceContextSlot;

extern "C" {

struct Vec;
int ISE_ScaleColumnDirectionByMagnitude(struct RaceContextSlot *slot, struct RaceContextSlot *target, struct Vec *out, float scale);
void ItemObjectManager_PerFrameUpdate(struct RaceContextSlot *slots);
struct RaceContextSlot *RaceContextSlot_GetIfAlive(struct RaceContextSlot *slots, int idx);
void RaceContext_ClearSlots(struct RaceContextSlot *slots);

}

struct ItemObject;
struct KartDriver;

extern "C" {

int RaceContextSlot_AllocDriver(struct RaceContextSlot *slots, int type, int id,
                                float (*srcMtx)[3][4], struct KartDriver *ownerKart,
                                int driverIndex);
int RaceContextSlot_AllocItem(struct RaceContextSlot *slots, int id, struct ItemObject *item, int ownerIndex, struct KartDriver *ownerKart);
int RaceContextSlot_Free(struct RaceContextSlot *slots, int index);

}

#endif /* GAME_RACECONTEXT_H */
