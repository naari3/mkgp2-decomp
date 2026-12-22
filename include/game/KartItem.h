#ifndef GAME_KARTITEM_H
#define GAME_KARTITEM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct DemoDriver;
struct ISESlotOwner;
struct KartDriver;
struct Vec;
struct Vec3;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char JObj_IsForwardDotBelowThreshold(void *render, struct Vec *a, struct Vec *b);
void KartDriver_Dtor(void *, int);
void *KartDriver_GetJObjRootIfReady(void *);
void *KartDriver_GetJointByIdx(void *kart, int idx);
void KartDriver_GetJointPosition(struct KartDriver *, int, struct Vec3 *);
void *KartDriver_GetKartRootMtx(void *kart);
void KartDriver_RenderTimed(void *, int, int);
void KartDriver_TickAction_79268_AndSetSlot5aEulerZ(void *, float);
void KartItem_CancelAndQueueDefault(struct KartDriver *kart);
void KartItem_CancelIfNotForced(void *render);
struct ISESlotOwner *KartItem_GetCurrentISESlot(void *obj);
void KartItem_IsAtStartSlot(void *kart);
void KartItem_SetField2ac(void *kart, int slot);
void KartItem_SetField358(void *renderObj, int displayIdx);
void KartItem_SetShortArray34a(void *renderObj, unsigned char *playerData);
void KartItem_TriggerStateAction(void *kart);
unsigned char KartMovement_CanReceiveItem(void *, int);
void KartMovement_EquipItem(void *obj, int item);
int KartMovement_GetCurrentItemId(void *kart);
float KartMovement_GetVelocityMagnitude(struct KartDriver *kart);
struct Vec *KartMovement_GetVelocityPtr(struct KartDriver *kart);
void KartMovement_ResetOnGoal(void *);
void KartMovement_ResetOnTimeout(void *);
void KartReaction_Rear(void *obj);
void RenderObj_ItemStateMachine_Timed(void *, void *, float, float);
unsigned char RenderObj_UseItem(struct DemoDriver *driver, unsigned char a, unsigned char b);
void SetAnimSpin(struct DemoDriver *d);
void SetAnimWallHitA(struct KartDriver *);
void SetAnimWallHitB(struct KartDriver *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTITEM_H */
