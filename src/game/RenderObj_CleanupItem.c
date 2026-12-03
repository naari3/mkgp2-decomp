/* RenderObj_CleanupItem @ 0x8003F13C: once the held item effect has run
 * long enough, hand it to the ISE cleanup and clear the held item. */

#include "game/types/ItemKartFlag.h"

typedef struct ItemKart {
    unsigned char pad000[0x174];
    unsigned char showAccessory;
    unsigned char pad175[0x1E0 - 0x175];
    float stunTime; /* 0x1E0 */
    unsigned char pad1E4[0x205 - 0x1E4];
    unsigned char flag205;
    unsigned char pad206[0x248 - 0x206];
    void *raceSlot;
    unsigned char pad24C[0x290 - 0x24C];
    int counter290;
    unsigned char pad294[0x29C - 0x294];
    void *accessory;
    unsigned char pad2A0[4];
    int hitDir; /* 0x2A4 */
    unsigned char pad2A8[0x2B0 - 0x2A8];
    unsigned char refusesItems;
    unsigned char pad2B1[2];
    unsigned char iseActive; /* 0x2B3 */
    int effectPhase;
    unsigned char pad2B8[0x2C0 - 0x2B8];
    int currentItemId; /* 0x2C0 */
    signed char itemKind; /* 0x2C4 */
    unsigned char pad2C5[3];
    int currentISESlot; /* 0x2C8 */
    unsigned char pad2CC[0x2DC - 0x2CC];
    void *iseSlots[20]; /* 0x2DC */
    void *effectState;
    unsigned char pad330[0x35C - 0x330];
    ItemKartFlag *helper35C;
    ItemKartFlag *helper360;
} ItemKart;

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

extern const float lbl_806D25B4;
unsigned char HomingMarker_IsLockedOn(void *p);
ItemKart **ItemEffectMgr_GetPickedSlot(void *state);
void ISESlot_TickIfActiveNotBattle6(void *slot, ItemKart *target, ItemKart *kart);
void RaceVoice_SetEntryItemSlot(void *a, void *b);
void ISESlot_StartCleanup(void *slot, void *arg);

int RenderObj_CleanupItem(ItemKart *kart, void *arg)
{
    if (kart->currentISESlot == -1) {
        return 0;
    }
    if (kart->stunTime >= lbl_806D25B4) {
        if (kart->iseActive == 1) {
            if (kart->itemKind == 6 && HomingMarker_IsLockedOn(kart->accessory) && kart->effectState != 0 &&
                ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                ISESlot_TickIfActiveNotBattle6(kart->iseSlots[kart->currentISESlot],
                                               *ItemEffectMgr_GetPickedSlot(kart->effectState), kart);
                RaceVoice_SetEntryItemSlot(kart->raceSlot, (*ItemEffectMgr_GetPickedSlot(kart->effectState))->raceSlot);
            }
            ISESlot_StartCleanup(kart->iseSlots[kart->currentISESlot], arg);
        }
        kart->iseActive = 0;
        ClearCurrentItem(kart);
    }
    return 1;
}
