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
extern const char lbl_8036A990[0x100];
}

extern "C" void Draw2D_TextF1(void *dst, const char *fmt, float x, float y, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036A990;

    va_start(args, y);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, lbl_806D8A0C, lbl_806D8A0C);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}
