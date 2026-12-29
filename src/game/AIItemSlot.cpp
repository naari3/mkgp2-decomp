/* The CPU drivers' item slots (item to use, target, granted item, position
 * and speed for each kart) and the enemy parameter table variant. */
#include "game/ThinkBoxCreate.h"
#include "game/AIItemSlot.h"
#include "game/types/AIItemSlot.h"
#include "game/types/mem_fns.h"
#include "game/clEnemyParam.h"

void AI_SetLapBonusSet(int variant) {
    g_aiLapBonusSet = variant;
    if (variant == 2) {
        g_aiLapBonusSet = 0;
    }
}

/* Which set of AI_CalcLapSpeedBonus's grand prix tables the computer karts
 * use in the next race: the grand prix result (clResultType00) sets 0, or 1
 * when the race did not end with the player's goal, and clCSSceneAccolade sets
 * 1 when a computer kart won; a versus bonus passes 2, which is stored as 0.
 * The debug top menu (clEzTop) offers them as its three enemy levels. */
int AI_GetLapBonusSet(void) { return g_aiLapBonusSet; }

/* Empties the 8 enemy item slots. */
void AIItemSlot_ResetAll(void) {
    for (int i = 0; i < 8; i++) {
        g_aiItemSlots[i].pos[0] = 0.0f;
        g_aiItemSlots[i].pos[1] = 0.0f;
        g_aiItemSlots[i].pos[2] = 0.0f;
        g_aiItemSlots[i].speed = 0.0f;
        g_aiItemSlots[i].grantedItem = -1;
        g_aiItemSlots[i].itemTarget = -1;
        g_aiItemSlots[i].itemUse = -1;
    }
}

void AIItemSlot_UpdateAll(void) {}

void AIItemSlot_SetPosition(int idx, const void *src) { memcpy(&g_aiItemSlots[idx], src, 0xC); }

AIItemSlot *AIItemSlot_GetEntry(int idx) { return &g_aiItemSlots[idx]; }

void AIItemSlot_SetGrantedItem(int idx, int v) { g_aiItemSlots[idx].grantedItem = v; }

int AIItemSlot_GetGrantedItem(int idx) { return g_aiItemSlots[idx].grantedItem; }

void AIItemSlot_SetItemTarget(int idx, int v) { g_aiItemSlots[idx].itemTarget = v; }

int AIItemSlot_GetItemTarget(int idx) { return g_aiItemSlots[idx].itemTarget; }

void AIItemSlot_SetItemUse(int idx, int v) { g_aiItemSlots[idx].itemUse = v; }

int AIItemSlot_GetItemUse(int idx) { return g_aiItemSlots[idx].itemUse; }
