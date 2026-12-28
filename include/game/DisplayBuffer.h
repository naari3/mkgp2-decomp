#ifndef GAME_DISPLAYBUFFER_H
#define GAME_DISPLAYBUFFER_H

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */

extern "C" {
void DisplayBuffers_Reset(void);
}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TEXPalette.h"

extern "C" {

TEXPalette *DisplayBuffer_GetByIndex(int index);

}

#endif /* GAME_DISPLAYBUFFER_H */
