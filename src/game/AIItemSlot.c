/* ---- AIItemSlot.c ---- */
#include "game/types/AIItemSlot.h"

extern AIItemSlot g_aiItemSlots[];

int AIItemSlot_GetItemUse(int idx) { return g_aiItemSlots[idx].itemUse; }
void AIItemSlot_SetItemUse(int idx, int v) { g_aiItemSlots[idx].itemUse = v; }
int AIItemSlot_GetItemTarget(int idx) { return g_aiItemSlots[idx].itemTarget; }
void AIItemSlot_SetItemTarget(int idx, int v) { g_aiItemSlots[idx].itemTarget = v; }
int AIItemSlot_GetGrantedItem(int idx) { return g_aiItemSlots[idx].grantedItem; }
void AIItemSlot_SetGrantedItem(int idx, int v) { g_aiItemSlots[idx].grantedItem = v; }
AIItemSlot *AIItemSlot_GetEntry(int idx) { return &g_aiItemSlots[idx]; }

/* ---- AIItemSlot_SetPosition.c ---- */
#pragma push
#pragma exceptions on
#include "game/types/AIItemSlot.h"

extern AIItemSlot g_aiItemSlots[];
extern void *memcpy(void *dst, const void *src, unsigned long n);

void AIItemSlot_SetPosition(int idx, const void *src) {
    memcpy(&g_aiItemSlots[idx], src, 0xC);
}
#pragma pop

/* ---- AIItemSlot_ResetAll.c ---- */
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
