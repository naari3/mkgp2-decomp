/*
 * The TextManager setters, 0x801F8E90..0x801F9518 (types/TextManager.h):
 * TexMgr_ApplyAlign (lays the glyphs out for the alignment), align and mode, the printf-style glyph setters (SJIS: wide glyphs below
 * index 654, narrow ones from 654), angle, scale and position, TexMgr_Init
 * (the inline constructor's body) and TexMgr_Apply (preloads the glyphs'
 * resources). One C++ file built with -Cpp_exceptions on; joined 12-04 from
 * TexMgr_SetAlign.c, TexMgr_SetTextureW.cpp, TexMgr_SetTexture.cpp,
 * TexMgr_SetAngle.c, TexMgr_Init.c, TexMgr_Apply.c and TexMgr_ApplyAlign.c.
 */
#include "game/types/TextManager.h"
#include "game/TextDraw801F.h"
#include "game/types/CharEntry.h"
#include "libc/stdarg.h"

extern "C" {
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
unsigned short *wcscpy(unsigned short *, const unsigned short *);
int vsprintf(char *, const char *, va_list);
void *memset(void *dst, int c, unsigned int n);
void PreloadResource(void *res);
extern const float lbl_806DA76C;  /* = 0.0f */
extern const float lbl_806DA770;  /* = 1.0f */
}

extern "C" {
int isJapanese(void);


/* Lays the glyphs out for the alignment: cursorX from the line width. */
void TexMgr_ApplyAlign(TextManager *label) {
    float width = 0.0f;
    float spacing = label->advance;
    float narrow;
    float full;
    int i;

    if (isJapanese() == 0) {
        narrow = 12.0f;
        full = 16.0f;
        if (label->font == 1) {
            full = 24.0f;
            narrow = lbl_806DA768 * full;
        }
    } else {
        narrow = 10.0f;
        full = lbl_806DA758[0];
        if (label->font == 1) {
            full = 20.0f;
            narrow = lbl_806DA768 * full;
        }
    }
    for (i = 0; label->glyphs[i] != 0xFFFF && i < 0x100; i++) {
        width += full;
        width += spacing;
    }
    if (label->glyphs[i - 1] < 0x28E) {
        width -= full;
    } else {
        width -= narrow;
    }
    width -= 2.0f * spacing;
    switch (label->align) {
    case 1:
        label->cursorX = 0.5f * -width;
        break;
    case 2:
        label->cursorX = -width;
        break;
    default:
        label->cursorX = 0.0f;
        break;
    }
}

/* 0 left, 1 centre, 2 right; anything else is left. */
void TexMgr_SetAlign(TextManager *text, int align) {
    if (align < 1 || align > 2) {
        text->align = 0;
        return;
    }
    text->align = align;
}

/* 1 draws at text->z (TexMgr_SetPosZ); anything else is 0. */
void TexMgr_SetMode(TextManager *text, int mode) {
    if (mode != 0 && mode != 1) {
        text->mode = 0;
        return;
    }
    text->mode = mode;
}

}

static inline unsigned short LookupWide(const char *cursor) {
    int glyph = 0;
    int i;
    for (i = 0; i < 654; ++i) {
        if (*(const unsigned short *)cursor == g_glyphTable[i].code) {
            glyph = g_glyphTable[i].card;
            break;
        }
    }
    return glyph;
}

static inline unsigned short LookupNarrow(const char *cursor) {
    int glyph = 654;
    int i;
    for (i = 654; i < 739; ++i) {
        if (*cursor == g_glyphTable[i].code) {
            glyph = g_glyphTable[i].card;
            break;
        }
    }
    return glyph;
}

static inline void DecodeText(TextManager *self, char *cursor) {
    unsigned short *out = self->glyphs;
    int count = 0;
    for (; *cursor && count < 255; ++count, ++out, ++cursor) {
        if (*(unsigned short *)cursor & 0x8000) {
            *out = LookupWide(cursor);
            ++cursor;
        } else if (*cursor == '\n') {
            *out = 0xC000;
        } else {
            *out = LookupNarrow(cursor);
        }
    }
    if (count < 255) {
        *out = 0xFFFF;
    } else {
        self->glyphs[255] = 0xFFFF;
    }
}

extern "C" void TexMgr_SetTextureW(TextManager *self, const unsigned short *format, ...) {
    unsigned short narrowFormat[0x200];
    char buffer[0x200];
    va_list args;
    wcscpy(narrowFormat, format);
    int enabled = OSDisableInterrupts();
    va_start(args, format);
    vsprintf(buffer, (const char *)narrowFormat, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    DecodeText((TextManager *)self, buffer);
}

extern "C" void TexMgr_SetTexture(TextManager *self, const char *format, ...) {
    char buffer[0x200];
    va_list args;
    int enabled = OSDisableInterrupts();
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    OSRestoreInterrupts(enabled);
    DecodeText((TextManager *)self, buffer);
}

extern "C" {

void TexMgr_SetAngle(TextManager *text, float angle) {
    text->angle = angle;
}

void TexMgr_SetScale(TextManager *text, float sx, float sy) {
    text->scaleX = sx;
    text->scaleY = sy;
}

void TexMgr_SetPosZ(TextManager *text, float x, float y, float z) {
    text->x = x;
    text->y = y;
    text->z = z;
}

void TexMgr_SetPos(TextManager *text, float x, float y) {
    text->x = x;
    text->y = y;
}

void TexMgr_Init(void *self) {
    TextManager *t = (TextManager *)self;

    t->x = lbl_806DA76C;
    t->y = lbl_806DA76C;
    t->cursorX = lbl_806DA76C;
    t->scaleX = lbl_806DA770;
    t->scaleY = lbl_806DA770;
    t->font = 0;
    t->angle = lbl_806DA76C;
    t->align = 0;
    t->color = -1;
    memset(t->glyphs, 0xFFFF, 0x200);
    t->z = lbl_806DA76C;
    t->mode = 0;
    t->advance = lbl_806DA76C;
}

void TexMgr_Apply(void *arg)
{
    TextManager *self = (TextManager *)arg;
    int i;

    for (i = 0; i < 256; i++) {
        if (self->glyphs[i] == 0xFFFF) {
            break;
        }
        if (self->font == 1) {
            PreloadResource((void *)g_glyphTable[self->glyphs[i]].largeResource);
        } else {
            PreloadResource((void *)g_glyphTable[self->glyphs[i]].normalResource);
        }
    }
}

}
