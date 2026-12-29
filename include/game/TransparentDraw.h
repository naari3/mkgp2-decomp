#ifndef GAME_TRANSPARENTDRAW_H
#define GAME_TRANSPARENTDRAW_H

#include "game/types/SceneLightEntry.h"

extern "C" {

int SceneLights_SelectNearest();
int SceneLights_RemoveByOwner(int owner);

}

extern "C" {

int SceneLights_RemoveByOwner(int owner);

}

#endif /* GAME_TRANSPARENTDRAW_H */
