#ifndef GAME_TYPES_RACECONTEXTARRAY_H
#define GAME_TYPES_RACECONTEXTARRAY_H

#include "game/types/RaceContextSlot.h"

/* The 128 race context slots are one global object, g_raceContexts
 * (clGame.cpp); RaceContext.cpp has its constructor and destructor. C++ only. */
struct RaceContextArray {
    RaceContextSlot slots[128];
    RaceContextArray();
    ~RaceContextArray();

    RaceContextSlot *GetIfAlive(int index);
    void PerFrameUpdate();
    int Free(int index);
    int AllocItem(int id, struct ItemObject *item, int ownerIndex, struct KartDriver *ownerKart);
    int AllocDriver(int type, int id, float (*srcMtx)[3][4], struct KartDriver *ownerKart, int driverIndex);
    void ClearSlots();
};

#endif /* GAME_TYPES_RACECONTEXTARRAY_H */
