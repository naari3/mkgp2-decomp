#ifndef GAME_GLYPHLOOKUP_H
#define GAME_GLYPHLOOKUP_H

/* The glyph lookups of TextRenderer_Draw.cpp, for units that cannot take
 * game/TextRenderer_Draw.h (they declare its functions with types of their
 * own). */


#ifdef __cplusplus
extern "C" {
#endif

int Glyph_GetAltResource(unsigned short ch);
int Glyph_GetLargeResource(unsigned short ch);
int Glyph_GetNormalResource(unsigned short ch);

#ifdef __cplusplus
}
#endif

#endif /* GAME_GLYPHLOOKUP_H */
