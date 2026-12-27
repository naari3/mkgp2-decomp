#ifndef GAME_ITEMALIAS_H
#define GAME_ITEMALIAS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;

#ifdef __cplusplus
extern "C" {
#endif

int ItemAlias_DestToSource(int destId, signed char *foundOut);
int ItemAlias_HitRemapLookup(int id);
signed char ItemClass_GetCategory(int idx);
void ItemObject_NullTick(struct ItemObject *self);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int ItemAliasTable_LookupSlotIndex(int id);
int ItemAlias_SourceToDest(int srcId);
unsigned char ItemClass_IsSelectable(int id);
void ItemTable_PopulateAliasedSlots(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMALIAS_H */
