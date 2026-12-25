#ifndef GAME_DISPLAYBUFFER_H
#define GAME_DISPLAYBUFFER_H

/* Declarations of this unit's functions that other units call (the
 * definitions' types; typedefs written as the builtins they name). */

#ifdef __cplusplus
extern "C" {
#endif
void DisplayBuffers_Reset(void);
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TEXPalette.h"

#ifdef __cplusplus
extern "C" {
#endif

TEXPalette *DisplayBuffer_GetByIndex(int index);

#ifdef __cplusplus
}
#endif

#endif /* GAME_DISPLAYBUFFER_H */
