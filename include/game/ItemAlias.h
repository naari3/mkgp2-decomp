#ifndef GAME_ITEMALIAS_H
#define GAME_ITEMALIAS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;

#ifdef __cplusplus
extern "C" {
#endif

int ItemAlias_DestToSource(int, unsigned char *);
short ItemAlias_HitRemapLookup(int id);
signed char ItemClass_GetFlagByte1(int idx);
void ItemObject_NullTick(struct ItemObject *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMALIAS_H */
