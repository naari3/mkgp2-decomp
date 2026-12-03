/* KartItem_TickStunStateMachine @ 0x8003ED8C: steps the stun of the held
 * item effect and clears the item once the stun has run its course. */

#include "game/types/ItemKartFlag.h"

#include "game/types/ItemKart.h"

void ISESlot_Deactivate(void *slot);
void ISESlot_StopEffect(void *slot, int a, int b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

static inline void ClearCurrentItem(ItemKart *kart)
{
    if (kart->iseActive == 1) {
        ISESlot_Deactivate(kart->iseSlots[kart->currentISESlot]);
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
    HomingMarker_SetTarget(kart->accessory, 0);
    HomingMarker_Stop(kart->accessory);
    if (kart->helper35C != 0) {
        kart->helper35C->active = 0;
    }
    if (kart->helper360 != 0) {
        kart->helper360->active = 0;
    }
    HomingMarker_Stop(kart->accessory);
}

extern const float lbl_806D2560;
extern const float lbl_806D2590;
extern const float lbl_806D25A0;
extern const float lbl_806D25A4;
void ISESlot_SetByte18c(void *slot, int value);

int KartItem_TickStunStateMachine(ItemKart *kart)
{
    int slot = kart->currentISESlot;

    if (slot == -1) {
        return 0;
    }
    if (kart->effectPhase == 0 && kart->stunTime >= lbl_806D25A0) {
        ISESlot_StopEffect(kart->iseSlots[slot], 0, 1);
        kart->effectPhase = 1;
    }
    if (kart->counter290 != 0 && kart->stunTime >= lbl_806D25A4) {
        kart->stunTime = lbl_806D2590;
        kart->counter290--;
    }
    if (kart->effectPhase == 1 && kart->stunTime >= lbl_806D2560) {
        ISESlot_SetByte18c(kart->iseSlots[kart->currentISESlot], 1);
        kart->effectPhase = 2;
        ClearCurrentItem(kart);
    }
    return 1;
}
