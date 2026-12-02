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

typedef struct Buf256 {
    char c[0x100];
} Buf256;

#include "game/types/TextManager.h"

extern "C" {
extern int vsprintf(char *, const char *, va_list);
extern void TexMgr_SetTexture(TextManager *tex, const char *str, ...);
extern void TexMgr_SetPos(TextManager *tex, float x, float y);
extern void TexMgr_SetScale(TextManager *tex, float x, float y);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *ctx, TextManager *tex, void *dst);
extern const char lbl_8036AA90[0x100];
}

extern "C" void Draw2D_TextF1Scaled(void *dst, const char *fmt, float x, float y, float sx, float sy, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036AA90;

    va_start(args, sy);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, sx, sy);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}
