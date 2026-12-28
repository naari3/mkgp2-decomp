#ifndef GAME_AIITEMSLOT_H
#define GAME_AIITEMSLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

struct AIItemSlot;
struct AIItemSlot *AIItemSlot_GetEntry(int idx);
void AIItemSlot_SetPosition(int idx, const void *src);
int AIItemSlot_GetGrantedItem(int idx);
int AIItemSlot_GetItemTarget(int idx);
int AIItemSlot_GetItemUse(int idx);
void AIItemSlot_SetGrantedItem(int idx, int v);
void AIItemSlot_SetItemTarget(int idx, int v);
void AIItemSlot_SetItemUse(int idx, int v);
void AIItemSlot_ResetAll(void);
void AIItemSlot_UpdateAll(void);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

int AI_GetLapBonusSet(void);
void AI_SetLapBonusSet(int variant);

}

#endif /* GAME_AIITEMSLOT_H */
