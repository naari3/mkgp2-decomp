#ifndef GAME_GLYPHLOOKUP_H
#define GAME_GLYPHLOOKUP_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int Glyph_GetAltResource(unsigned short ch);
int Glyph_GetLargeResource(unsigned short part);
int Glyph_GetNormalResource(unsigned short ch);

#ifdef __cplusplus
}
#endif

#endif /* GAME_GLYPHLOOKUP_H */
