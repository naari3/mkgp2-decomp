/* ---- AIItemSlot.c ---- */
#include "game/ThinkBoxCreate.h"


int AIItemSlot_GetItemUse(int idx) { return g_aiItemSlots[idx].itemUse; }
void AIItemSlot_SetItemUse(int idx, int v) { g_aiItemSlots[idx].itemUse = v; }
int AIItemSlot_GetItemTarget(int idx) { return g_aiItemSlots[idx].itemTarget; }
void AIItemSlot_SetItemTarget(int idx, int v) { g_aiItemSlots[idx].itemTarget = v; }
int AIItemSlot_GetGrantedItem(int idx) { return g_aiItemSlots[idx].grantedItem; }
void AIItemSlot_SetGrantedItem(int idx, int v) { g_aiItemSlots[idx].grantedItem = v; }
AIItemSlot *AIItemSlot_GetEntry(int idx) { return &g_aiItemSlots[idx]; }

/* ---- AIItemSlot_SetPosition.c ---- */
#include "game/types/AIItemSlot.h"

/* SDK, C library and sysdolphin functions as this unit calls them: the SDK headers need MSL's <stdarg.h>, which game units do not see, and the sysdolphin ones are declared with other types (docs/open_work.md). */
extern void *memcpy(void *dst, const void *src, unsigned long n);

void AIItemSlot_SetPosition(int idx, const void *src) {
    memcpy(&g_aiItemSlots[idx], src, 0xC);
}

/* ---- AIItemSlot_ResetAll.c ---- */
#include "game/types/AIItemSlot.h"

#include "game/clEnemyParam.h"

void AIItemSlot_UpdateAll(void) {
}

void AIItemSlot_ResetAll(void) {
    int i;

    for (i = 0; i < 8; i++) {
        g_aiItemSlots[i].pos[0] = 0.0f;
        g_aiItemSlots[i].pos[1] = 0.0f;
        g_aiItemSlots[i].pos[2] = 0.0f;
        g_aiItemSlots[i].speed = 0.0f;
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
