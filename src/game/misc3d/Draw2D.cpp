#include "game/types/text_word.h"
#include "game/types/va_list.h"
#include "game/types/Buf256.h"
#include "game/types/TextManager.h"
#include "game/types/ResCtrl.h"
#include "game/FlowScene.h"

/* Immediate-mode 2D helpers: clock digits, a screen fill, sprites and printf-style text. */

extern "C" {
int vsprintf(char *, const char *, va_list);
int vswprintf(unsigned short *, unsigned int, const unsigned short *, va_list);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *ctx, TextManager *tex, void *dst);
void TexMgr_SetPos(TextManager *tex, float x, float y);
void TexMgr_SetScale(TextManager *tex, float x, float y);
void TexMgr_SetTexture(TextManager *tex, const char *str, ...);
void TexMgr_SetTextureW(TextManager *tex, const unsigned short *str, ...);
void SpriteHandle_DrawOnce(ResCtrl *r, void *dst);
void Draw2D_TextF1RGBA(void *, const char *, float, float, float, float, float, float, ...);

/* The zeroed templates of the 256-character buffers, one per text function (narrow 0x100
 * bytes, wide 0x200). They are local initialisers of this TU's .rodata, which runs from
 * 0x8036A390 to 0x8036C8B0 against the function order (so the file was compiled with
 * deferred inlining, last function first). Between them lie zero blocks nothing refers to,
 * most likely the buffers of text functions the linker removed, so the block cannot be
 * written as locals yet and stays in autodata up to 0x8036BF90. */
extern const char lbl_8036A390[0x100];
extern const char lbl_8036A590[0x100];
extern const char lbl_8036A690[0x100];
extern const char lbl_8036A990[0x100];
extern const char lbl_8036AA90[0x100];
extern const char lbl_8036AB90[0x100];
extern const char lbl_8036AC90[0x100];
extern const char lbl_8036AD90[0x100];
extern const char lbl_8036AE90[0x100];
extern const unsigned short lbl_8036AF90[0x100];
extern const unsigned short lbl_8036B390[0x100];
extern const unsigned short lbl_8036BB90[0x100];
}

/* RGBA colour word from four channel values. */
static inline unsigned int PackColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

/* ASSUMED: a function the linker dropped. The unit's literal pool starts
 * with 640.0f and 480.0f (DrawScreenFill's sprite size) ahead of the
 * clock-digit constants, so something that sized a ResCtrl to the screen
 * was generated in front of Time_GetClockDigit. Its name and exact body are
 * not known. */
void Draw2D_SetScreenSize(ResCtrl *r) {
    r->SetSize(640.0f, 480.0f);
}

extern "C" {

int Time_GetClockDigit(unsigned int digit, float t) {
    switch (digit) {
    case 0: return (int)(1000.0f * t) % 10;
    case 1: return (int)(100.0f * t) % 10;
    case 2: return (int)(10.0f * t) % 10;
    case 4: return (int)t % 10;
    case 5: return (int)(t / 10.0f) % 6;
    case 7: return (int)(t / 60.0f) % 10;
    case 8: return (int)(t / 600.0f) % 6;
    case 3: return 0xb;
    case 6: return 0xa;
    }
    return 0;
}
}

extern "C" {
void DrawScreenFill(void *dst, float red, float green, float blue, float alpha) {
    ResCtrl r;
    r.mode = 2;
    r.SetSize(640.0f, 480.0f);
    r.Show(320.0f, 240.0f, 1.0f);
    r.SetColor(((unsigned char)(int)(255.0f * red) << 24) |
               ((unsigned char)(int)(255.0f * green) << 16) |
               ((unsigned char)(int)(255.0f * blue) << 8) |
               (unsigned char)(int)(255.0f * alpha));
    SpriteHandle_DrawOnce(&r, dst);
}
}

#pragma push
#pragma use_lmw_stmw on
extern "C" {
void Draw2D_TimeRGBA(void *dst, unsigned int flags, float x, float y, float red, float green, float blue, float alpha, float time) {
    struct Digits { int d[7]; };
    Digits init = *(const Digits *)(lbl_8036A390 + 0x24A8);
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF1RGBA(dst, (const char *)lbl_8036A390 + 0x24E0, x,y,red,green,blue,alpha,
          digits[6],digits[5],digits[4],digits[3],digits[2],digits[1],digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF1RGBA(dst, (const char *)lbl_8036A390 + 0x24F4, x,y,red,green,blue,alpha,
              digits[5],digits[4],digits[3],digits[2],digits[1],digits[0]);
        } else {
            Draw2D_TextF1RGBA(dst, (const char *)lbl_8036A390 + 0x24E0, x,y,red,green,blue,alpha,
              digits[6],digits[5],digits[4],digits[3],digits[2],digits[1],digits[0]);
        }
    } else {
        Draw2D_TextF1RGBA(dst, (const char *)lbl_8036A390 + 0x2508, x,y,red,green,blue,alpha,
          digits[5],digits[4],digits[3],digits[2],digits[1],digits[0]);
    }
}
#pragma pop
}

/* --- owned .rodata 0x8036BF90..0x8036C8B0 (tools/own_data.py) --- */
extern "C" const unsigned int lbl_8036BF90[584] = { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, TEXT_WORD('%', 'd', '%', 'd'), TEXT_WORD(0x81, 'f', '%', 'd'), TEXT_WORD('%', 'd', 0x81, 'h'), TEXT_WORD('%', 'd', '%', 'd'), TEXT_WORD('%', 'd', 0, 0), TEXT_WORD(0x81, '@', '%', 'd'), TEXT_WORD(0x81, 'f', '%', 'd'), TEXT_WORD('%', 'd', 0x81, 'h'), TEXT_WORD('%', 'd', '%', 'd'), TEXT_WORD('%', 'd', 0, 0), TEXT_WORD('%', 'd', 0x81, 'f'), TEXT_WORD('%', 'd', '%', 'd'), TEXT_WORD(0x81, 'h', '%', 'd'), TEXT_WORD('%', 'd', '%', 'd'), 0x00000000, 0x00000000 };

extern "C" void Draw2D_WTextF1Alpha(void *dst, const unsigned short *fmt, float x, float y, float alpha, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = *(const WBuf256 *)lbl_8036BF90;

    va_start(args, alpha);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    TexMgr_SetTextureW(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_WTextF1(void *dst, const unsigned short *fmt, float x, float y, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = *(const WBuf256 *)lbl_8036BB90;

    va_start(args, y);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    TexMgr_SetTextureW(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_WTextF0Alpha(void *dst, const unsigned short *fmt, float x, float y, float alpha, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = *(const WBuf256 *)lbl_8036B390;

    va_start(args, alpha);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    TexMgr_SetTextureW(&tex, buf.c);
    tex.font = 0;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_WTextF0(void *dst, const unsigned short *fmt, float x, float y, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = *(const WBuf256 *)lbl_8036AF90;

    va_start(args, y);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    TexMgr_SetTextureW(&tex, buf.c);
    tex.font = 0;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_TextF1ScaledRGBA(void *dst, const char *fmt, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036AE90;

    va_start(args, alpha);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, sx, sy);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_TextF1ScaledAlpha(void *dst, const char *fmt, float x, float y, float sx, float sy, float alpha, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036AD90;

    va_start(args, alpha);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, sx, sy);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_TextF1RGBA(void *dst, const char *fmt, float x, float y, float red, float green, float blue, float alpha, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036AC90;

    va_start(args, alpha);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_TextF1Alpha(void *dst, const char *fmt, float x, float y, float alpha, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036AB90;

    va_start(args, alpha);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 1;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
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
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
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
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_TextF0Alpha(void *dst, const char *fmt, float x, float y, float alpha, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036A590;

    va_start(args, alpha);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 0;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" void Draw2D_TextF0(void *dst, const char *fmt, float x, float y, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = *(const Buf256 *)lbl_8036A390;

    va_start(args, y);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    TexMgr_SetTexture(&tex, buf.c);
    tex.font = 0;
    TexMgr_SetPos(&tex, x, y);
    TexMgr_SetScale(&tex, 1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, dst);
}

extern "C" {
void Draw2D_SpriteScaledRotAlpha(void *dst, float x, float y, float sx, float sy, float rotation, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetScaleXY(sx, sy);
    r.rotation = rotation;
    r.SetColor(0xFFFFFF00 | (unsigned char)(int)(255.0f * alpha));
    if (flags & 1) { r.blendMode = 1; r.blendSrc = 4; r.blendDst = 1; }
    if (flags & 2) r.mode = 3;
    SpriteHandle_DrawOnce(&r, dst);
}
}

extern "C" {
void Draw2D_SpriteScaledRGBA(void *dst, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetScaleXY(sx, sy);
    r.SetColor(((unsigned char)(int)(255.0f * red) << 24) | ((unsigned char)(int)(255.0f * green) << 16) | ((unsigned char)(int)(255.0f * blue) << 8) | (unsigned char)(int)(255.0f * alpha));
    if (flags & 1) { r.blendMode = 1; r.blendSrc = 4; r.blendDst = 1; }
    if (flags & 2) r.mode = 3;
    SpriteHandle_DrawOnce(&r, dst);
}
}

extern "C" {
void Draw2D_SpriteScaledAlpha(void *dst, float x, float y, float sx, float sy, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetScaleXY(sx, sy);
    r.SetColor(0xFFFFFF00 | (unsigned char)(int)(255.0f * alpha));
    if (flags & 1) { r.blendMode = 1; r.blendSrc = 4; r.blendDst = 1; }
    if (flags & 2) r.mode = 3;
    SpriteHandle_DrawOnce(&r, dst);
}
}

extern "C" {
void Draw2D_SpriteRGBA(void *dst, float x, float y, float red, float green, float blue, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetColor(((unsigned char)(int)(255.0f * red) << 24) | ((unsigned char)(int)(255.0f * green) << 16) | ((unsigned char)(int)(255.0f * blue) << 8) | (unsigned char)(int)(255.0f * alpha));
    if (flags & 1) { r.blendMode = 1; r.blendSrc = 4; r.blendDst = 1; }
    if (flags & 2) r.mode = 3;
    SpriteHandle_DrawOnce(&r, dst);
}
}

extern "C" {
void Draw2D_SpriteAlpha(void *dst, float x, float y, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetColor(0xFFFFFF00 | (unsigned char)(int)(255.0f * alpha));
    if (flags & 1) { r.blendMode = 1; r.blendSrc = 4; r.blendDst = 1; }
    if (flags & 2) r.mode = 3;
    SpriteHandle_DrawOnce(&r, dst);
}
}

extern "C" void Draw2D_SpriteRotated(void *dst, float x, float y, float w, int id, unsigned int flags) {
    if (id < 0) {
        return;
    }
    ResCtrl r;
    r.resId = id;
    r.flag = 1;
    r.x = x;
    r.y = y;
    r.z = 1.0f;
    r.rotation = w;
    if (flags & 1) {
        r.blendMode = 1;
        r.blendSrc = 4;
        r.blendDst = 1;
    }
    if (flags & 2) {
        r.mode = 3;
    }
    SpriteHandle_DrawOnce(&r, dst);
}

extern "C" void Draw2D_SpriteScaled(void *dst, float x, float y, float w2, float w3, int id, unsigned int flags) {
    if (id < 0) {
        return;
    }
    ResCtrl r;
    r.resId = id;
    r.flag = 1;
    r.x = x;
    r.y = y;
    r.z = 1.0f;
    r.scaleX = w2;
    r.scaleY = w3;
    if (flags & 1) {
        r.blendMode = 1;
        r.blendSrc = 4;
        r.blendDst = 1;
    }
    if (flags & 2) {
        r.mode = 3;
    }
    SpriteHandle_DrawOnce(&r, dst);
}

extern "C" void Draw2D_Sprite(void *dst, float x, float y, int id, unsigned int flags) {
    if (id < 0) {
        return;
    }
    ResCtrl r;
    r.resId = id;
    r.flag = 1;
    r.x = x;
    r.y = y;
    r.z = 1.0f;
    if (flags & 1) {
        r.blendMode = 1;
        r.blendSrc = 4;
        r.blendDst = 1;
    }
    if (flags & 2) {
        r.mode = 3;
    }
    SpriteHandle_DrawOnce(&r, dst);
}

