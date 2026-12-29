#ifndef GAME_KARTITEM_H
#define GAME_KARTITEM_H

#include "game/types/ItemUseStats.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

struct KartDriver;
struct Vec;

extern "C" {

float (*KartDriver_GetJointByIdx(struct KartDriver *kart, int idx))[4];

}

#endif /* GAME_KARTITEM_H */
