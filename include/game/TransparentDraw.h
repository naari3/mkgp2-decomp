#ifndef GAME_TRANSPARENTDRAW_H
#define GAME_TRANSPARENTDRAW_H

#include "game/types/SceneLightEntry.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

int SceneLights_SelectNearest();
int SceneLights_RemoveByOwner(int owner);

}

struct BuiltinLightDesc;

extern "C" {

int SceneLights_RemoveByOwner(int owner);

}

#endif /* GAME_TRANSPARENTDRAW_H */
