#ifndef GAME_TEXTRENDERER_DRAW_H
#define GAME_TEXTRENDERER_DRAW_H

/* The text renderer's functions (TextRenderer_Draw.cpp), as defined there. */

#include "game/types/CharEntry.h"
#include "game/GlyphLookup.h"

struct TextManager;

#ifdef __cplusplus
extern "C" {
#endif

void TexMgr_Apply(void *mgr);
void TexMgr_Init(void *self);
void TextRenderer_Draw(void *a, struct TextManager *tm, int layer);
void *TextRenderer_GetInstance(void);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CardName_ReleaseTexture(void);
/* A TextManager *; taken as one, the registers differ from the target. */
void TextDraw_ReleaseLargeGlyphs(void *text);
void TextDraw_ReleaseNormalGlyphs(void *text);
unsigned short CardChar_ToGlyphCode(unsigned short c);
unsigned short CardChar_ToSjis(unsigned short c);
unsigned short wchar_to_card_char(const unsigned short *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TEXTRENDERER_DRAW_H */
