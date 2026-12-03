/* KartItem_TickStunStateMachine @ 0x8003ED8C: steps the stun of the held
 * item effect and clears the item once the stun has run its course. */


#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
void ISESlot_StopEffect(void *slot, int a, int b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

static inline void ClearCurrentItem(KartDriver *kart)
{
    if (kart->iseActive == 1) {
        ISESlot_Deactivate(kart->seSlots[kart->currentISESlot]);
    }
    kart->refusesItems = 0;
    kart->iseActive = 0;
    kart->effectPhase = 0;
    kart->currentISESlot = -1;
    kart->currentItemId = -1;
    kart->flag205 = 0;
    if (kart->effectState != 0) {
        ItemEffectState_Init(kart->effectState, -1);
    }
    kart->showAccessory = 0;
    HomingMarker_SetTarget(kart->driver_29C, 0);
    HomingMarker_Stop(kart->driver_29C);
    if (kart->fAllDisp != 0) {
        kart->fAllDisp->active = 0;
    }
    if (kart->mslDisp != 0) {
        kart->mslDisp->active = 0;
    }
    HomingMarker_Stop(kart->driver_29C);
}

extern const float lbl_806D2560;
extern const float lbl_806D2590;
extern const float lbl_806D25A0;
extern const float lbl_806D25A4;
void ISESlot_SetByte18c(void *slot, int value);

int KartItem_TickStunStateMachine(KartDriver *kart)
{
    int slot = kart->currentISESlot;

    if (slot == -1) {
        return 0;
    }
    if (kart->effectPhase == 0 && kart->animFrame >= lbl_806D25A0) {
        ISESlot_StopEffect(kart->seSlots[slot], 0, 1);
        kart->effectPhase = 1;
    }
    if (kart->itemResult != 0 && kart->animFrame >= lbl_806D25A4) {
        kart->animFrame = lbl_806D2590;
        kart->itemResult--;
    }
    if (kart->effectPhase == 1 && kart->animFrame >= lbl_806D2560) {
        ISESlot_SetByte18c(kart->seSlots[kart->currentISESlot], 1);
        kart->effectPhase = 2;
        ClearCurrentItem(kart);
    }
    return 1;
}
