#ifndef GAME_KARTITEM_H
#define GAME_KARTITEM_H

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

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/KartDriver.h"
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

void ItemUseStats_DecrementForItem(struct ItemUseStats *budget, int category);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/KartDriver.h"
extern "C" {
#endif
/* Methods of KartDriver (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
float (*KartDriver_GetKartRootMtx(struct KartDriver *kart))[4];
int KartMovement_GetCurrentItemId(struct KartDriver *kart);
int SetAnimSpin(struct KartDriver *kart);
int SetAnimWallHitA(struct KartDriver *kart);
int SetAnimWallHitB(struct KartDriver *kart);
int GetAnimState(KartDriver *);
void ItemHit_CommonKnockdown(void *owner, int slot);
void KartDriver_GetJointMatrixTransposed(struct KartDriver *driver, int joint, float m[4][4]);
void KartDriver_Init(void *drv, int a, int kart, float (*mtx)[4], int slot, int b, int c);
void KartDriver_SetUniformScale_4Wheels(struct KartDriver *kart, float s);
void KartItem_BroadcastParamToCarAndISE(struct KartDriver *kart, int param);
#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTITEM_H */
