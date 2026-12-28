#ifndef GAME_GLYPHLOOKUP_H
#define GAME_GLYPHLOOKUP_H

/* The glyph lookups of TextRenderer_Draw.cpp, for units that cannot take
 * game/TextRenderer_Draw.h (they declare its functions with types of their
 * own). */


extern "C" {

int Glyph_GetFont64Resource(unsigned short ch);
int Glyph_GetLargeResource(unsigned short ch);
int Glyph_GetNormalResource(unsigned short ch);

}

#endif /* GAME_GLYPHLOOKUP_H */
