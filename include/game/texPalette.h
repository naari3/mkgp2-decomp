#ifndef GAME_TEXPALETTE_H
#define GAME_TEXPALETTE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/TEXPalette.h"
#include "game/types/TEXDescriptor.h"
#include <dolphin/gx/GXStruct.h>

#ifdef __cplusplus
extern "C" {
#endif

void TEXBindPaletteEntry_CI(TEXPalette *pal, GXTexObj *obj, GXTlutObj *tlutObj, unsigned int tlutName, int id);
void TEXBindPaletteEntry_RGB(TEXPalette *pal, GXTexObj *obj, int id);
void TEXReleasePalette(TEXPalette **pal);
TEXDescriptor *TEXGetPaletteEntry(TEXPalette *pal, unsigned int id);
void TEXLoadPalette(TEXPalette **pal, const char *path);
void TEXLoadPalette_Retry(TEXPalette **pal, const char *path);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TEXPALETTE_H */
