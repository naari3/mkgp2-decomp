#ifndef GAME_TEXTRENDERER_DRAW_H
#define GAME_TEXTRENDERER_DRAW_H

/* The text renderer's functions (TextRenderer_Draw.cpp), as defined there. */

struct TextManager;

#ifdef __cplusplus
extern "C" {
#endif

void TexMgr_Apply(void *mgr);
void TexMgr_ApplyAlign(struct TextManager *label);
void TexMgr_SetAlign(struct TextManager *text, int align);
void TexMgr_SetMode(struct TextManager *text, int mode);
void TexMgr_SetAngle(struct TextManager *text, float angle);
void TexMgr_SetPosZ(struct TextManager *text, float x, float y, float z);
void TexMgr_Init(void *self);
void TexMgr_SetPos(struct TextManager *text, float x, float y);
void TexMgr_SetScale(struct TextManager *text, float sx, float sy);
void TexMgr_SetTexture(struct TextManager *self, const char *format, ...);
void TexMgr_SetTextureW(struct TextManager *self, const unsigned short *format, ...);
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

unsigned short CardChar_ToGlyphCode(unsigned short c);
unsigned short CardChar_ToSjis(unsigned short);
unsigned short wchar_to_card_char(const unsigned short *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TEXTRENDERER_DRAW_H */
