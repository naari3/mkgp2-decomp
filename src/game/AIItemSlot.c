#include "game/types/AIItemSlot.h"

extern AIItemSlot lbl_806792D8[];

int AIItemSlot_GetItemUse(int idx) { return lbl_806792D8[idx].itemUse; }
void AIItemSlot_SetItemUse(int idx, int v) { lbl_806792D8[idx].itemUse = v; }
int AIItemSlot_GetItemTarget(int idx) { return lbl_806792D8[idx].itemTarget; }
void AIItemSlot_SetItemTarget(int idx, int v) { lbl_806792D8[idx].itemTarget = v; }
int AIItemSlot_GetGrantedItem(int idx) { return lbl_806792D8[idx].grantedItem; }
void AIItemSlot_SetGrantedItem(int idx, int v) { lbl_806792D8[idx].grantedItem = v; }
AIItemSlot *AIItemSlot_GetEntry(int idx) { return &lbl_806792D8[idx]; }
