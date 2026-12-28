/* 0x80167744..0x80169978: immediate-mode 2D helpers: clock digits, a screen
 * fill, sprites and printf-style text. */
#include "game/misc3d/Draw2D.h"
#include "game/TextRenderer_Draw.h"
#include <stdarg.h>
#include "game/types/Buf256.h"
#include "game/types/TextManager.h"
#include "game/types/ResCtrl.h"
#include "game/FlowScene.h"


extern "C" {
#include <stdio.h>
/* by hand, not <wchar.h>: the wide texts here are unsigned short, which
 * MSL's vswprintf (wchar_t) does not take */
int vswprintf(unsigned short *, unsigned int, const unsigned short *, va_list);
#include "game/SpriteHandle.h"

}

/* The functions are defined in the reverse of their order in .text: the unit
 * is compiled with -inline deferred, which emits the last function first,
 * while the zeroed buffer templates of the local initialisers go to .rodata in
 * definition order (0x8036A390 up to the clock digits, then the strings). */

/* RGBA colour word from four channel values. */
static inline unsigned int PackColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

extern "C" void Draw2D_Sprite(int layer, float x, float y, int id, unsigned int flags) {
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
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) {
        r.mode = RESCTRL_TEV_TINT;
    }
    r.DrawOnce(layer);
}

extern "C" void Draw2D_SpriteScaled(int layer, float x, float y, float sx, float sy, int id, unsigned int flags) {
    if (id < 0) {
        return;
    }
    ResCtrl r;
    r.resId = id;
    r.flag = 1;
    r.x = x;
    r.y = y;
    r.z = 1.0f;
    r.scaleX = sx;
    r.scaleY = sy;
    if (flags & 1) {
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) {
        r.mode = RESCTRL_TEV_TINT;
    }
    r.DrawOnce(layer);
}

extern "C" void Draw2D_SpriteRotated(int layer, float x, float y, float rotation, int id, unsigned int flags) {
    if (id < 0) {
        return;
    }
    ResCtrl r;
    r.resId = id;
    r.flag = 1;
    r.x = x;
    r.y = y;
    r.z = 1.0f;
    r.rotation = rotation;
    if (flags & 1) {
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) {
        r.mode = RESCTRL_TEV_TINT;
    }
    r.DrawOnce(layer);
}

extern "C" {
void Draw2D_SpriteAlpha(int layer, float x, float y, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetColor(0xFFFFFF00 | (unsigned char)(255.0f * alpha));
    if (flags & 1) {
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) r.mode = RESCTRL_TEV_TINT;
    r.DrawOnce(layer);
}
}

extern "C" {
void Draw2D_SpriteRGBA(int layer, float x, float y, float red, float green, float blue, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetColor(((unsigned char)(255.0f * red) << 24) | ((unsigned char)(255.0f * green) << 16) | ((unsigned char)(255.0f * blue) << 8) | (unsigned char)(255.0f * alpha));
    if (flags & 1) {
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) r.mode = RESCTRL_TEV_TINT;
    r.DrawOnce(layer);
}
}

extern "C" {
void Draw2D_SpriteScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetScaleXY(sx, sy);
    r.SetColor(0xFFFFFF00 | (unsigned char)(255.0f * alpha));
    if (flags & 1) {
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) r.mode = RESCTRL_TEV_TINT;
    r.DrawOnce(layer);
}
}

extern "C" {
void Draw2D_SpriteScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetScaleXY(sx, sy);
    r.SetColor(((unsigned char)(255.0f * red) << 24) | ((unsigned char)(255.0f * green) << 16) | ((unsigned char)(255.0f * blue) << 8) | (unsigned char)(255.0f * alpha));
    if (flags & 1) {
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) r.mode = RESCTRL_TEV_TINT;
    r.DrawOnce(layer);
}
}

extern "C" {
void Draw2D_SpriteScaledRotAlpha(int layer, float x, float y, float sx, float sy, float rotation, float alpha, int id, unsigned int flags) {
    if (id < 0) return;
    ResCtrl r;
    r.resId = id;
    r.Show(x, y, 1.0f);
    r.SetScaleXY(sx, sy);
    r.rotation = rotation;
    r.SetColor(0xFFFFFF00 | (unsigned char)(255.0f * alpha));
    if (flags & 1) {
        r.blendMode = 1; /* GX_BM_BLEND */
        r.blendSrc = 4;  /* GX_BL_SRCALPHA */
        r.blendDst = 1;  /* GX_BL_ONE: added */
    }
    if (flags & 2) r.mode = RESCTRL_TEV_TINT;
    r.DrawOnce(layer);
}
}

/* ASSUMED: the text helpers come in four families (narrow and wide, fonts 0
 * and 1) of six: plain, Scaled, Alpha, RGBA, ScaledAlpha, ScaledRGBA. The
 * linker dropped the ones nothing calls (Draw2D_TextF0Scaled, Draw2D_TextF0ScaledAlpha, Draw2D_TextF0ScaledRGBA, Draw2D_WTextF0Scaled, Draw2D_WTextF0RGBA, Draw2D_WTextF0ScaledAlpha, Draw2D_WTextF0ScaledRGBA, Draw2D_WTextF1Scaled, Draw2D_WTextF1RGBA, Draw2D_WTextF1ScaledAlpha, Draw2D_WTextF1ScaledRGBA), but their buffer
 * templates stayed in .rodata, in this order, between the ones that remain.
 * Their bodies follow the kept members of the same family. */
extern "C" void Draw2D_TextF0(int layer, float x, float y, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF0Scaled(int layer, float x, float y, float sx, float sy, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF0Alpha(int layer, float x, float y, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF0RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF0ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF0ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF1(int layer, float x, float y, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF1Scaled(int layer, float x, float y, float sx, float sy, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF1Alpha(int layer, float x, float y, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF1RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF1ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_TextF1ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const char *fmt, ...) {
    TextManager tex;
    va_list args;
    Buf256 buf = {0};

    va_start(args, fmt);
    vsprintf(buf.c, fmt, args);
    va_end(args);
    tex.SetTexture(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF0(int layer, float x, float y, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF0Scaled(int layer, float x, float y, float sx, float sy, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF0Alpha(int layer, float x, float y, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF0RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF0ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF0ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 0;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF1(int layer, float x, float y, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF1Scaled(int layer, float x, float y, float sx, float sy, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF1Alpha(int layer, float x, float y, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF1RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(1.0f, 1.0f);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF1ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(0xFF, 0xFF, 0xFF, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" void Draw2D_WTextF1ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const unsigned short *fmt, ...) {
    TextManager tex;
    va_list args;
    WBuf256 buf = {0};

    va_start(args, fmt);
    vswprintf(buf.c, 0x100, fmt, args);
    va_end(args);
    tex.SetTextureW(buf.c);
    tex.font = 1;
    tex.SetPos(x, y);
    tex.SetScale(sx, sy);
    tex.color = PackColor(255.0f * red, 255.0f * green, 255.0f * blue, 255.0f * alpha);
    TextRenderer_Draw(TextRenderer_GetInstance(), &tex, layer);
}

extern "C" {
/* ASSUMED: the clock helpers the linker dropped. Their digit templates sit in
 * .rodata six before Draw2D_TimeRGBA's and one after it, so eight helpers were
 * defined here; only Draw2D_TimeRGBA is called. The names and the split by font
 * and colour are guesses that follow the text helpers.
 * The templates are Shift-JIS: \x81\x66 is the minutes mark ('), \x81\x68
 * the seconds mark ("), \x81\x40 a full-width space in place of a leading
 * zero, so the clock reads 01'23"456. */
void Draw2D_TimeF0(int layer, unsigned int flags, float x, float y, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF0(layer, x, y, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5], digits[4],
                      digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF0(layer, x, y, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4],
                          digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF0(layer, x, y, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5], digits[4],
                          digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF0(layer, x, y, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4], digits[3], digits[2],
                      digits[1], digits[0]);
    }
}

void Draw2D_TimeF0Alpha(int layer, unsigned int flags, float x, float y, float alpha, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF0Alpha(layer, x, y, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                           digits[4], digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF0Alpha(layer, x, y, alpha, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d", digits[5],
                               digits[4], digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF0Alpha(layer, x, y, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                               digits[4], digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF0Alpha(layer, x, y, alpha, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4],
                           digits[3], digits[2], digits[1], digits[0]);
    }
}

void Draw2D_TimeF0RGBA(int layer, unsigned int flags, float x, float y, float red, float green, float blue,
                       float alpha, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF0RGBA(layer, x, y, red, green, blue, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6],
                          digits[5], digits[4], digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF0RGBA(layer, x, y, red, green, blue, alpha, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d",
                              digits[5], digits[4], digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF0RGBA(layer, x, y, red, green, blue, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d",
                              digits[6], digits[5], digits[4], digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF0RGBA(layer, x, y, red, green, blue, alpha, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5],
                          digits[4], digits[3], digits[2], digits[1], digits[0]);
    }
}

void Draw2D_TimeF0Scaled(int layer, unsigned int flags, float x, float y, float sx, float sy, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF0Scaled(layer, x, y, sx, sy, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                            digits[4], digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF0Scaled(layer, x, y, sx, sy, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d", digits[5],
                                digits[4], digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF0Scaled(layer, x, y, sx, sy, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                                digits[4], digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF0Scaled(layer, x, y, sx, sy, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4],
                            digits[3], digits[2], digits[1], digits[0]);
    }
}

void Draw2D_Time(int layer, unsigned int flags, float x, float y, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF1(layer, x, y, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5], digits[4],
                      digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF1(layer, x, y, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4],
                          digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF1(layer, x, y, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5], digits[4],
                          digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF1(layer, x, y, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4], digits[3], digits[2],
                      digits[1], digits[0]);
    }
}

void Draw2D_TimeAlpha(int layer, unsigned int flags, float x, float y, float alpha, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF1Alpha(layer, x, y, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                           digits[4], digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF1Alpha(layer, x, y, alpha, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d", digits[5],
                               digits[4], digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF1Alpha(layer, x, y, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                               digits[4], digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF1Alpha(layer, x, y, alpha, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4],
                           digits[3], digits[2], digits[1], digits[0]);
    }
}
void Draw2D_TimeRGBA(int layer, unsigned int flags, float x, float y, float red, float green, float blue,
                     float alpha, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF1RGBA(layer, x, y, red, green, blue, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6],
                          digits[5], digits[4], digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF1RGBA(layer, x, y, red, green, blue, alpha, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d",
                              digits[5], digits[4], digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF1RGBA(layer, x, y, red, green, blue, alpha, "%d%d\x81\x66%d%d\x81\x68%d%d%d",
                              digits[6], digits[5], digits[4], digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF1RGBA(layer, x, y, red, green, blue, alpha, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5],
                          digits[4], digits[3], digits[2], digits[1], digits[0]);
    }
}
void Draw2D_TimeScaled(int layer, unsigned int flags, float x, float y, float sx, float sy, float time) {
    struct Digits {
        int d[7];
    };
    Digits init = { 0 };
    int *digits = init.d;
    digits[0] = Time_GetClockDigit(0, time);
    digits[1] = Time_GetClockDigit(1, time);
    digits[2] = Time_GetClockDigit(2, time);
    digits[3] = Time_GetClockDigit(4, time);
    digits[4] = Time_GetClockDigit(5, time);
    digits[5] = Time_GetClockDigit(7, time);
    digits[6] = Time_GetClockDigit(8, time);
    if (flags & 1) {
        Draw2D_TextF1Scaled(layer, x, y, sx, sy, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                            digits[4], digits[3], digits[2], digits[1], digits[0]);
    } else if (flags & 2) {
        if (digits[6] == 0) {
            Draw2D_TextF1Scaled(layer, x, y, sx, sy, "\x81\x40%d\x81\x66%d%d\x81\x68%d%d%d", digits[5],
                                digits[4], digits[3], digits[2], digits[1], digits[0]);
        } else {
            Draw2D_TextF1Scaled(layer, x, y, sx, sy, "%d%d\x81\x66%d%d\x81\x68%d%d%d", digits[6], digits[5],
                                digits[4], digits[3], digits[2], digits[1], digits[0]);
        }
    } else {
        Draw2D_TextF1Scaled(layer, x, y, sx, sy, "%d\x81\x66%d%d\x81\x68%d%d%d", digits[5], digits[4],
                            digits[3], digits[2], digits[1], digits[0]);
    }
}
}

extern "C" {
void DrawScreenFill(int layer, float red, float green, float blue, float alpha) {
    ResCtrl r;
    r.mode = RESCTRL_TEV_COLOR;
    r.SetSize(640.0f, 480.0f);
    r.Show(320.0f, 240.0f, 1.0f);
    r.SetColor(((unsigned char)(255.0f * red) << 24) |
               ((unsigned char)(255.0f * green) << 16) |
               ((unsigned char)(255.0f * blue) << 8) |
               (unsigned char)(255.0f * alpha));
    r.DrawOnce(layer);
}
}

extern "C" {

/* Digit `digit` of time t (seconds) on the clock, counted from the right:
 * 0 to 2 the thousandths, hundredths and tenths, 4 and 5 the seconds, 7 and
 * 8 the minutes; 3 and 6 give 11 and 10, the seconds and minutes marks. */
int Time_GetClockDigit(unsigned int digit, float t) {
    switch (digit) {
    case 0:
        return (int)(1000.0f * t) % 10;
    case 1:
        return (int)(100.0f * t) % 10;
    case 2:
        return (int)(10.0f * t) % 10;
    case 4:
        return (int)t % 10;
    case 5:
        return (int)(t / 10.0f) % 6;
    case 7:
        return (int)(t / 60.0f) % 10;
    case 8:
        return (int)(t / 600.0f) % 6;
    case 3:
        return 0xb;
    case 6:
        return 0xa;
    }
    return 0;
}
}

/* ASSUMED: a function the linker dropped. The unit's literal pool starts
 * with 640.0f and 480.0f (DrawScreenFill's sprite size) ahead of the
 * clock-digit constants, so something that sized a ResCtrl to the screen
 * was generated in front of Time_GetClockDigit. Its name and exact body are
 * not known. */
void Draw2D_SetScreenSize(ResCtrl *r) {
    r->SetSize(640.0f, 480.0f);
}
