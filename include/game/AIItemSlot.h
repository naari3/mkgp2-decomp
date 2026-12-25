#ifndef GAME_AIITEMSLOT_H
#define GAME_AIITEMSLOT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct AIItemSlot;
#ifdef AIITEMSLOT_POSITION_AS_INT
/* ThinkBoxCreate gets the position from AI_GetPosition and hands it to
 * AI_SetPosition as an int (game/clEnemyThink.h), so it sees the address
 * as an int too. */
int AIItemSlot_GetEntry(int idx);
void AIItemSlot_SetPosition(int idx, int src);
#else
struct AIItemSlot *AIItemSlot_GetEntry(int idx);
void AIItemSlot_SetPosition(int idx, const void *src);
#endif
int AIItemSlot_GetGrantedItem(int idx);
int AIItemSlot_GetItemTarget(int idx);
int AIItemSlot_GetItemUse(int idx);
void AIItemSlot_SetGrantedItem(int idx, int v);
void AIItemSlot_SetItemTarget(int idx, int v);
void AIItemSlot_SetItemUse(int idx, int v);
void AIItemSlot_ResetAll(void);
void AIItemSlot_UpdateAll(void);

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
