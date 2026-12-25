#ifndef GAME_AIITEMSLOT_H
#define GAME_AIITEMSLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int AIItemSlot_GetEntry(int kart);
int AIItemSlot_GetGrantedItem(int kart);
int AIItemSlot_GetItemTarget(int);
int AIItemSlot_GetItemUse(int);
void AIItemSlot_SetGrantedItem(int, int);
void AIItemSlot_SetItemTarget(int, int);
void AIItemSlot_SetItemUse(int, int);
void AIItemSlot_SetPosition(int, int);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void SetTableVariant(int mode);

#ifdef __cplusplus
}
#endif

#endif /* GAME_AIITEMSLOT_H */
