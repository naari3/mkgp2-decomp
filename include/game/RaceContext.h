#ifndef GAME_RACECONTEXT_H
#define GAME_RACECONTEXT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct RaceContextSlot;

#include "game/types/RaceContextArray.h"

extern "C" {

struct Vec;
int ISE_ScaleColumnDirectionByMagnitude(struct RaceContextSlot *slot, struct RaceContextSlot *target, struct Vec *out, float scale);

}

struct ItemObject;
struct KartDriver;

extern "C" {


}

#endif /* GAME_RACECONTEXT_H */
