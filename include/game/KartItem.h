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

void KartDriver_Dtor(void *, int);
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
unsigned char JObj_IsForwardDotBelowThreshold(struct KartDriver *render, struct Vec *from, struct Vec *to);
struct clNormal3D *KartDriver_GetJObjRootIfReady(struct KartDriver *);
void KartDriver_GetJointPosition(struct KartDriver *, int, struct Vec *);
float (*KartDriver_GetKartRootMtx(struct KartDriver *kart))[4];
void KartDriver_RenderTimed(struct KartDriver *driver, int mode, int context);
int KartItem_CancelAndQueueDefault(struct KartDriver *kart);
int KartItem_CancelIfNotForced(struct KartDriver *render);
struct ISESlot *KartItem_GetCurrentISESlot(struct KartDriver *obj);
int KartItem_DrawHomingMarker(struct KartDriver *kart);
void KartItem_SetParticipantIndex(struct KartDriver *kart, int slot);
void KartItem_SetRankIcon(struct KartDriver *renderObj, int displayIdx);
void KartItem_SetPlayerName(struct KartDriver *renderObj, unsigned short *name);
void KartItem_UpdateHomingMarker(struct KartDriver *kart);
unsigned char KartMovement_CanReceiveItem(struct KartDriver *km, int checkNoItems);
unsigned char KartMovement_EquipItem(struct KartDriver *obj, int item);
int KartMovement_GetCurrentItemId(struct KartDriver *kart);
float KartMovement_GetVelocityMagnitude(struct KartDriver *kart);
struct Vec *KartMovement_GetVelocityPtr(struct KartDriver *kart);
void KartMovement_ResetOnGoal(struct KartDriver *);
void KartMovement_ResetOnTimeout(struct KartDriver *);
int KartReaction_Rear(struct KartDriver *self);
int RenderObj_ItemStateMachine_Timed(struct KartDriver *obj, int arg, float a, float b);
unsigned char RenderObj_UseItem(struct KartDriver *driver, unsigned char force, unsigned char throwBack);
int SetAnimSpin(struct KartDriver *kart);
int SetAnimWallHitA(struct KartDriver *kart);
int SetAnimWallHitB(struct KartDriver *kart);
int GetAnimState(KartDriver *);
void ItemHit_CommonKnockdown(void *owner, int slot);
void KartDriver_GetJointMatrixTransposed(struct KartDriver *driver, int joint, float m[4][4]);
void KartDriver_Init(void *drv, int a, int kart, float (*mtx)[4], int slot, int b, int c);
void KartDriver_SetUniformScale_4Wheels(struct KartDriver *kart, float s);
void KartItem_BroadcastParamToCarAndISE(struct KartDriver *kart, int param);
int KartDriver_RecordRank(struct KartDriver *kart);
void KartItem_SetVelocity(KartDriver *kart, Vec *vec);
void KartReaction_Front(KartDriver *);
void KartReaction_Side(KartDriver *);
void RenderObj_ToggleLapSegment(KartDriver *obj, int seg);
#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTITEM_H */
