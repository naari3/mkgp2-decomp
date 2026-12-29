#ifndef GAME_TEXTRENDERER_DRAW_H
#define GAME_TEXTRENDERER_DRAW_H

/* The text renderer's functions (TextRenderer_Draw.cpp), as defined there. */

#include "game/types/CharEntry.h"
#include "game/GlyphLookup.h"

struct TextManager;

/* Draws the lines set up in a TextManager; an object without data. */
class TextRenderer {
public:
    static TextRenderer *GetInstance();
    void Draw(struct TextManager *manager, int layer);
};

extern "C" {

void TexMgr_Apply(struct TextManager *mgr);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

void CardName_ReleaseTexture(void);
void TextDraw_ReleaseLargeGlyphs(struct TextManager *text);
void TextDraw_ReleaseNormalGlyphs(struct TextManager *text);
unsigned short CardChar_ToGlyphCode(unsigned short c);
unsigned short CardChar_ToSjis(unsigned short c);
unsigned short wchar_to_card_char(const unsigned short *);

}

#endif /* GAME_TEXTRENDERER_DRAW_H */
