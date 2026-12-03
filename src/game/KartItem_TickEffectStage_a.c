/* KartItem_TickEffectStage_a @ 0x8003E694: runs the repeating stage timer
 * of the held item effect, clearing the item when its uses run out. */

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

#include "game/types/ItemPick.h"

extern const float lbl_806D2574;
extern const float lbl_806D2578;
extern const float lbl_806D257C;
extern const float lbl_806D2580;
ItemPick *ItemEffectMgr_GetPickedSlot(void *state);
void ISESlot_TickIfActiveNotBattle6(void *slot, ItemKart *target, ItemKart *kart);

int KartItem_TickEffectStage_a(ItemKart *kart)
{
    if (kart->timer2A0 <= 0.0f) {
        float scale = 0.0f;

        if (kart->stageLength < 0.0f) {
            if (kart->effectState != 0 && ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                scale = ItemEffectMgr_GetPickedSlot(kart->effectState)->index;
                ISESlot_TickIfActiveNotBattle6(kart->iseSlots[kart->currentISESlot],
                                               ItemEffectMgr_GetPickedSlot(kart->effectState)->kart, kart);
            }
        } else {
            scale = kart->stageLength;
        }
        kart->stunTime = lbl_806D2574 * scale + kart->dt;
        ISESlot_StopEffect(kart->iseSlots[kart->currentISESlot], 0, 1);
    }
    kart->timer2A0 = kart->timer2A0 + kart->dt;
    if (kart->timer2A0 >= lbl_806D2578 && kart->stageArmed == 1) {
        kart->stageArmed = 0;
        if (kart->counter290 > 0 && --kart->counter290 == 0) {
            ClearCurrentItem(kart);
            kart->field1E4 = lbl_806D257C + kart->stunTime;
        }
    }
    if (kart->timer2A0 >= lbl_806D2580 && kart->counter290 != 0) {
        kart->stageArmed = 1;
        kart->timer2A0 = 0.0f;
    }
    return 1;
}
