#ifndef GAME_TEXPALETTE_H
#define GAME_TEXPALETTE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct PaletteEntry;
struct PaletteSet;

#ifdef __cplusplus
extern "C" {
#endif

void TEXBindPaletteEntry_CI(void *pal, void *rgb, void *ci, int color, int i);
void TEXBindPaletteEntry_RGB(void *pal, void *rgb, int i);
struct PaletteEntry *TEXGetPaletteEntry(void *pal, int i);
void TEXLoadPalette_Retry(struct PaletteSet *set, char *name);
void TEXReleasePalette(void *pal);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TEXPALETTE_H */
