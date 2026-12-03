#include "game/types/AIItemSlot.h"

extern int g_tableVariant;
extern AIItemSlot lbl_806792D8[8];
extern const float lbl_806DA298;

void fn_801DC774(void) {
}

void AIItemSlot_ResetAll(void) {
    int i;

    for (i = 0; i < 8; i++) {
        lbl_806792D8[i].pos[0] = lbl_806DA298;
        lbl_806792D8[i].pos[1] = lbl_806DA298;
        lbl_806792D8[i].pos[2] = lbl_806DA298;
        lbl_806792D8[i].speed = lbl_806DA298;
        lbl_806792D8[i].grantedItem = -1;
        lbl_806792D8[i].itemTarget = -1;
        lbl_806792D8[i].itemUse = -1;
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
