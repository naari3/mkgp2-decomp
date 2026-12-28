#ifndef GAME_TRANSPARENTDRAW_H
#define GAME_TRANSPARENTDRAW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

int TransparentDraw_SortAndDispatch(void);
int TransparentDraw_RemoveByOwner(int owner);

}

#include "game/types/TDrawEntry.h"
struct BuiltinLightDesc;

extern "C" {

void TransparentDraw_DestroyEntry(void*, int);
int TransparentDraw_InitEntry(TDrawEntry *self, BuiltinLightDesc *desc);
int TransparentDraw_RemoveByOwner(int owner);

}

#endif /* GAME_TRANSPARENTDRAW_H */
