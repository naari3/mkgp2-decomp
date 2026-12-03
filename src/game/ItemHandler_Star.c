/* ItemHandler_Star @ 0x8003E540: per-frame handler while the kart holds a
 * star; counts the star down and clears the held item when it runs out. */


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

extern const float lbl_806D2570;
unsigned char Input_IsItemButtonPressed(void *input);
void RenderObj_UseItem(KartDriver *kart, int a, int b);

int ItemHandler_Star(KartDriver *kart, void *input)
{
    if (kart->starLocked == 1) {
        return;
    }
    if (Input_IsItemButtonPressed(input)) {
        RenderObj_UseItem(kart, 0, 0);
    }
    if (kart->itemResult > 10000) {
        if (--kart->itemResult == 10000) {
            ISESlot_StopEffect(kart->seSlots[kart->currentISESlot], 0, 1);
        }
    }
    if ((kart->starTime -= lbl_806D2570) < 0.0f) {
        ClearCurrentItem(kart);
        kart->hitDir = 0;
    }
    return 1;
}
