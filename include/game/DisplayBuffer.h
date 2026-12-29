#ifndef GAME_DISPLAYBUFFER_H
#define GAME_DISPLAYBUFFER_H

#include "game/texPalette.h"

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */

void DisplayBuffers_Reset(void);
TEXPalette *DisplayBuffer_GetByIndex(int index);
extern "C" {


}

#endif /* GAME_DISPLAYBUFFER_H */
