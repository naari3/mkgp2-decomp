#ifndef GAME_TRANSPARENTDRAW_H
#define GAME_TRANSPARENTDRAW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int TransparentDraw_SortAndDispatch(void);
int TransparentDraw_RemoveByOwner(int owner);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TDrawEntry.h"
struct BuiltinLightDesc;

#ifdef __cplusplus
extern "C" {
#endif

void TransparentDraw_DestroyEntry(void*, int);
int TransparentDraw_InitEntry(TDrawEntry *self, BuiltinLightDesc *desc);
int TransparentDraw_RemoveByOwner(int owner);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TRANSPARENTDRAW_H */
