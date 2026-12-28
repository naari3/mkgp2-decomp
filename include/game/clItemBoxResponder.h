#ifndef GAME_CLITEMBOXRESPONDER_H
#define GAME_CLITEMBOXRESPONDER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/clItemBoxResponder.h"

extern "C" {

void clItemBoxResponder_CmdGetWorldPos(struct clItemBoxResponder *self, float *x, float *y, float *z);

}

#endif /* GAME_CLITEMBOXRESPONDER_H */
