#ifndef GAME_TYPES_RACECONTEXTARRAY_H
#define GAME_TYPES_RACECONTEXTARRAY_H

#include "game/types/RaceContextSlot.h"

/* The 128 race context slots are one global object, g_raceContexts
 * (clGame.cpp); RaceContext.cpp has its constructor and destructor. C++ only. */
struct RaceContextArray {
    RaceContextSlot slots[128];
    RaceContextArray();
    ~RaceContextArray();
};

#endif /* GAME_TYPES_RACECONTEXTARRAY_H */
