#include "game/types/bitfields.h"
#ifdef __MWERKS__
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;

#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#define va_end(ap)        ((void)0)
#else
#include <stdarg.h>
#endif

struct GXColor {
    BITFIELDS4(unsigned int r:8, unsigned int g:8, unsigned int b:8, unsigned int a:8)
};

#include "game/types/Buf256.h"

#include "game/types/TextManager.h"

extern "C" {
extern int vswprintf(unsigned short *, unsigned int, const unsigned short *, va_list);
extern void TexMgr_SetTextureW(TextManager *tex, const unsigned short *str, ...);
extern void TexMgr_SetTexture(TextManager *tex, const char *str, ...);
extern void TexMgr_SetPos(TextManager *tex, float x, float y);
extern void TexMgr_SetScale(TextManager *tex, float x, float y);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *ctx, TextManager *tex, void *dst);
extern const float lbl_806D8A0C;
extern const float lbl_806D8A10;
extern const unsigned short lbl_8036B390[0x100];
}

extern "C" void Draw2D_WTextF0Alpha(void *dst, const unsigned short *fmt, float x, float y, float alpha, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036B390;

    va_start(args, alpha);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    TexMgr_SetTextureW(&tex, buf.c);
    tex.font = 0;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, lbl_806D8A0C, lbl_806D8A0C);
    tex.color = __rlwimi(-0x100, (unsigned char)(int)(lbl_806D8A10 * alpha), 0, 24, 31);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}
