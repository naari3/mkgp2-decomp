#ifndef GAME_KARTITEM_H
#define GAME_KARTITEM_H

#include "game/types/ItemUseStats.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct KartDriver;
struct ISESlot;
struct KartDriver;
struct Vec;
struct clNormal3D;

extern "C" {

float (*KartDriver_GetJointByIdx(struct KartDriver *kart, int idx))[4];

}

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

#endif /* GAME_KARTITEM_H */
