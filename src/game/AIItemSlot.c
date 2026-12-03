#include "game/types/AIItemSlot.h"

extern AIItemSlot g_aiItemSlots[];

int AIItemSlot_GetItemUse(int idx) { return g_aiItemSlots[idx].itemUse; }
void AIItemSlot_SetItemUse(int idx, int v) { g_aiItemSlots[idx].itemUse = v; }
int AIItemSlot_GetItemTarget(int idx) { return g_aiItemSlots[idx].itemTarget; }
void AIItemSlot_SetItemTarget(int idx, int v) { g_aiItemSlots[idx].itemTarget = v; }
int AIItemSlot_GetGrantedItem(int idx) { return g_aiItemSlots[idx].grantedItem; }
void AIItemSlot_SetGrantedItem(int idx, int v) { g_aiItemSlots[idx].grantedItem = v; }
AIItemSlot *AIItemSlot_GetEntry(int idx) { return &g_aiItemSlots[idx]; }
