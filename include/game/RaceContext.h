#ifndef GAME_RACECONTEXT_H
#define GAME_RACECONTEXT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct RaceContextSlot;

#ifdef __cplusplus
extern "C" {
#endif

struct Vec;
int ISE_ScaleColumnDirectionByMagnitude(struct RaceContextSlot *slot, struct RaceContextSlot *target, struct Vec *out, float scale);
void ItemObjectManager_PerFrameUpdate(struct RaceContextSlot *slots);
struct RaceContextSlot *RaceContextSlot_GetIfAlive(struct RaceContextSlot *slots, int idx);
void RaceContext_ClearSlots(struct RaceContextSlot *slots);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
struct KartDriver;

#ifdef __cplusplus
extern "C" {
#endif

int RaceContextSlot_AllocDriver(struct RaceContextSlot *slots, int type, int id,
                                float (*srcMtx)[3][4], struct KartDriver *ownerKart,
                                int driverIndex);
int RaceContextSlot_AllocItem(struct RaceContextSlot *slots, int id, struct ItemObject *item, int ownerIndex, struct KartDriver *ownerKart);
int RaceContextSlot_Free(struct RaceContextSlot *slots, int index);

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACECONTEXT_H */
