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

#ifdef __cplusplus
extern "C" {
#endif

float (*KartDriver_GetJointByIdx(struct KartDriver *kart, int idx))[4];

#ifdef __cplusplus
}
#endif

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
/* Methods of KartDriver (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
int SetAnimSpin(struct KartDriver *kart);
int SetAnimWallHitA(struct KartDriver *kart);
int SetAnimWallHitB(struct KartDriver *kart);
int GetAnimState(KartDriver *);
void KartDriver_Init(void *drv, int a, int kart, float (*mtx)[4], int slot, int b, int c);
#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTITEM_H */
