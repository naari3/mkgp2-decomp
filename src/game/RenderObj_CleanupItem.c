/* RenderObj_CleanupItem @ 0x8003F13C: once the held item effect has run
 * long enough, hand it to the ISE cleanup and clear the held item. */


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

extern const float lbl_806D25B4;
unsigned char HomingMarker_IsLockedOn(void *p);
KartDriver **ItemEffectMgr_GetPickedSlot(void *state);
void ISESlot_TickIfActiveNotBattle6(void *slot, KartDriver *target, KartDriver *kart);
void RaceVoice_SetEntryItemSlot(void *a, void *b);
void ISESlot_StartCleanup(void *slot, void *arg);

int RenderObj_CleanupItem(KartDriver *kart, void *arg)
{
    if (kart->currentISESlot == -1) {
        return 0;
    }
    if (kart->animFrame >= lbl_806D25B4) {
        if (kart->iseActive == 1) {
            if (kart->itemKind == 6 && HomingMarker_IsLockedOn(kart->driver_29C) && kart->effectState != 0 &&
                ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                ISESlot_TickIfActiveNotBattle6(kart->seSlots[kart->currentISESlot],
                                               *ItemEffectMgr_GetPickedSlot(kart->effectState), kart);
                RaceVoice_SetEntryItemSlot(kart->raceSlot, (*ItemEffectMgr_GetPickedSlot(kart->effectState))->raceSlot);
            }
            ISESlot_StartCleanup(kart->seSlots[kart->currentISESlot], arg);
        }
        kart->iseActive = 0;
        ClearCurrentItem(kart);
    }
    return 1;
}
