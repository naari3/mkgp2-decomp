/*
 * Cancel the held item and queue the default animation, 0x8003F668..0x8003F77C.
 */

#include "game/types/CancelFlag.h"

#include "game/types/CancelKart.h"

extern const float lbl_806D256C;
extern const float lbl_806D2570;
extern const float lbl_806D25B8;

void ISESlot_Deactivate(void *slot);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);
void SetAnimState(CancelKart *self, int anim_id, int unk_zero, int trigger_flag,
                  float f1, float f2, float f3, float f4);

static inline void CancelCurrentItem(CancelKart *kart) {
    int slot = kart->currentISESlot;

    if (slot != -1) {
        if (kart->iseActive == 1) {
            ISESlot_Deactivate(kart->iseSlots[slot]);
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
    SetAnimState(kart, -1, 0, 1, lbl_806D2570, lbl_806D2570, lbl_806D25B8, lbl_806D256C);
    kart->hitDir = 0;
}

#pragma exceptions on

int KartItem_CancelAndQueueDefault(CancelKart *kart) {
    if (kart->hitDir == 0) {
        return 0;
    }
    CancelCurrentItem(kart);
    return 1;
}

