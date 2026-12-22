#ifndef GAME_TEXTRENDERER_DRAW_H
#define GAME_TEXTRENDERER_DRAW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TextManager;

#ifdef __cplusplus
extern "C" {
#endif

unsigned short CardChar_ToGlyphCode(unsigned char);
void TexMgr_Apply(struct TextManager *);
void TexMgr_ApplyAlign(void *tm);
void TexMgr_SetAlign(void *tm, int on);
void TexMgr_SetPos(void *tm, float x, float y);
void TexMgr_SetScale(void *t, float sx, float sy);
void TexMgr_SetTexture(struct TextManager *, const char *, ...);
void TexMgr_SetTextureW(void *tex, const unsigned short *name, ...);
void TextRenderer_Draw(void *a, struct TextManager *tm, int layer);
void *TextRenderer_GetInstance(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TEXTRENDERER_DRAW_H */
