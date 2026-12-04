#include "game/types/AIItemSlot.h"

extern int g_tableVariant;
extern AIItemSlot g_aiItemSlots[8];
extern const float lbl_806DA298;

void AIItemSlot_UpdateAll(void) {
}

void AIItemSlot_ResetAll(void) {
    int i;

    for (i = 0; i < 8; i++) {
        g_aiItemSlots[i].pos[0] = lbl_806DA298;
        g_aiItemSlots[i].pos[1] = lbl_806DA298;
        g_aiItemSlots[i].pos[2] = lbl_806DA298;
        g_aiItemSlots[i].speed = lbl_806DA298;
        g_aiItemSlots[i].grantedItem = -1;
        g_aiItemSlots[i].itemTarget = -1;
        g_aiItemSlots[i].itemUse = -1;
    }
}

int GetTableVariant(void) {
    return g_tableVariant;
}

void SetTableVariant(int variant) {
    g_tableVariant = variant;
    if (variant == 2) {
        g_tableVariant = 0;
    }
}
