#ifndef GAME_TEXTRENDERER_DRAW_H
#define GAME_TEXTRENDERER_DRAW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TextManager;

#ifdef __cplusplus
extern "C" {
#endif

unsigned short CardChar_ToGlyphCode(unsigned char);
void TexMgr_Apply(void *arg);
void TexMgr_ApplyAlign(struct TextManager *label);
void TexMgr_SetAlign(struct TextManager *text, int align);
void TexMgr_SetPos(struct TextManager *text, float x, float y);
void TexMgr_SetScale(struct TextManager *text, float sx, float sy);
void TexMgr_SetTexture(struct TextManager *, const char *, ...);
void TexMgr_SetTextureW(struct TextManager *self, const unsigned short *format, ...);
void TextRenderer_Draw(void *a, struct TextManager *tm, int layer);
void *TextRenderer_GetInstance(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TEXTRENDERER_DRAW_H */
