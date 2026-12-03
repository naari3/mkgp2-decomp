#include "game/types/va_list.h"

#include "game/types/Buf256.h"

#include "game/types/TextManager.h"

extern "C" {
extern int vsprintf(char *, const char *, va_list);
extern void TexMgr_SetTexture(TextManager *tex, const char *str, ...);
extern void TexMgr_SetPos(TextManager *tex, float x, float y);
extern void TexMgr_SetScale(TextManager *tex, float x, float y);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *ctx, TextManager *tex, void *dst);
extern const float lbl_806D8A0C;
extern const float lbl_806D8A10;
extern const char lbl_8036A690[0x100];
}

static inline unsigned int PackColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

extern "C" void Draw2D_TextF0RGBA(void *dst, const char *fmt, float x, float y, float red, float green, float blue, float alpha, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036A690;

    va_start(args, alpha);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 0;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, lbl_806D8A0C, lbl_806D8A0C);
    tex.color = PackColor(lbl_806D8A10 * red, lbl_806D8A10 * green, lbl_806D8A10 * blue, lbl_806D8A10 * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}
