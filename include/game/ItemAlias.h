#ifndef GAME_ITEMALIAS_H
#define GAME_ITEMALIAS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;

extern "C" {

int ItemAlias_DestToSource(int destId, signed char *foundOut);
int ItemAlias_HitRemapLookup(int id);
signed char ItemClass_GetCategory(int idx);
void ItemObject_NullTick(struct ItemObject *self);

int ItemAliasTable_LookupSlotIndex(int id);
int ItemAlias_SourceToDest(int srcId);
unsigned char ItemClass_IsSelectable(int id);
void ItemTable_PopulateAliasedSlots(void);

}

#endif /* GAME_ITEMALIAS_H */
