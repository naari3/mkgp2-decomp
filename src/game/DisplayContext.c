#include "game/DisplayContext.h"
#include <game/DebugTextPrivate.h>
#include <game/DisplayContextFlushPrivate.h>
#include "game/types/va_list.h"
#include "game/types/DisplayContext.h"

static const unsigned short sDebugColors[] = {
    0x000F, 0x00FF, 0x0F0F, 0x0FFF, 0xF00F, 0xF0FF, 0xFF0F, 0xFFFF, 0x888F
};
static const DebugVtxDesc sDebugVtxDesc[] = {
    {9, 1}, {11, 2}, {13, 1}, {255, 1}
};
static const DebugVtxFmt sDebugVtxFmt[] = {
    {9, 0, 3, 0}, {11, 1, 3, 0}, {13, 1, 3, 0}, {255, 1, 3, 0}
};

typedef struct DebugTexObj { unsigned int words[8]; } DebugTexObj;
extern char *OSGetFontTexture(const char *, void **, int *, int *, int *);
extern void GXInitTexObj(void *, void *, unsigned short, unsigned short, int, int, int, unsigned char);
extern void GXInitTexObjLOD(void *, int, int, float, float, float, unsigned char, unsigned char, int);
extern void GXLoadTexObj(void *, int);
extern void GXBegin(int, int, unsigned short);

static inline void EmitTextVertex(short x, short y, unsigned char color, short s, short t)
{
    *(volatile short *)0xCC008000 = x;
    *(volatile short *)0xCC008000 = y;
    *(volatile unsigned char *)0xCC008000 = color;
    *(volatile short *)0xCC008000 = s;
    *(volatile short *)0xCC008000 = t;
}

void TextRenderer_DrawEntry(DisplayContext *self, TextEntry *entry)
{
    DebugTexObj texture;
    void *image;
    short y1, y0, x1, x0;
    short t1, t0, s1, s0;
    unsigned char color;
    int s, t, width;
    char *text;
    int dx;
    int dy;
    int height;
    void *loaded;

    DebugFontHeader *font = self->font;
    if (entry->color > 8) entry->color = 8;
    height = font->cellHeight;
    text = entry->text;
    dx = 0;
    dy = 0;
    loaded = 0;
    while (*text) {
        switch (*text) {
        case '\n':
            dx = 0;
            dy = height * entry->scale + dy;
            text++;
            break;
        case ' ':
        case 0x8140:
            text = OSGetFontTexture(text, &image, &s, &t, &width);
            dx = width * entry->scale + dx;
            break;
        default:
            text = OSGetFontTexture(text, &image, &s, &t, &width);
            if (loaded != image) {
                GXInitTexObj(&texture, image, self->font->sheetWidth, self->font->sheetHeight,
                             self->font->sheetFormat, 0, 0, 0);
                GXInitTexObjLOD(&texture, 1, 1, lbl_806DA278, lbl_806DA278, lbl_806DA278, 0, 0, 0);
                GXLoadTexObj(&texture, 7);
                loaded = image;
            }
            {
                unsigned int cellHeight;
                unsigned int cellWidth;
                cellWidth = self->font->cellWidth;
                s0 = s;
                cellHeight = self->font->cellHeight;
                x0 = entry->x + dx;
                y0 = entry->y + dy;
                s1 = s + cellWidth;
                t0 = t;
                color = entry->color;
                x1 = cellWidth * entry->scale + x0;
                t1 = t + cellHeight;
                y1 = cellHeight * entry->scale + y0;
                GXBegin(0x80, 0, 4);
                EmitTextVertex(x0, y0, color, s0, t0);
                EmitTextVertex(x1, y0, color, s1, t0);
                EmitTextVertex(x1, y1, color, s1, t1);
                EmitTextVertex(x0, y1, color, s0, t1);
            }
            dx = width * entry->scale + dx;
            break;
        }
    }
}

extern void C_MTXOrtho(Mtx44 m, float t, float b, float l, float r, float n, float f);
extern void GXSetViewport(float left, float top, float width, float height, float nearZ, float farZ);
extern void PSMTXScale(Mtx m, float x, float y, float z);

void DisplayContext_Flush(DisplayContext *self)
{
    Mtx texture;
    Mtx position;
    Mtx44 projection;
    DebugFontHeader *font;
    int offset;
    int count;
    int i;

    if (self->count > 0) {
        GXGetCullMode(&self->cull);
        GXGetProjectionv(self->projection);
        GXGetViewportv(self->viewport);
        GXGetScissor(&self->scissor[0], &self->scissor[1], &self->scissor[2], &self->scissor[3]);
        font = self->font;
        GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
        C_MTXOrtho(projection, lbl_806DA278, lbl_806DA27C, lbl_806DA278,
                   lbl_806DA280, lbl_806DA278, lbl_806DA284);
        GXSetProjection(projection, 1);
        GXSetViewport(lbl_806DA278, lbl_806DA278, lbl_806DA280, lbl_806DA27C,
                      lbl_806DA278, lbl_806DA288);
        GXSetScissor(0, 0, 640, 480);
        PSMTXIdentity(position);
        GXLoadPosMtxImm(position, 0);
        GXSetCurrentMtx(0);
        PSMTXScale(texture, lbl_806DA288 / font->sheetWidth,
                   lbl_806DA288 / font->sheetHeight, lbl_806DA288);
        GXLoadTexMtxImm(texture, 30, 1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 30, 0, 125);
        GXSetCullMode(2);
        GXSetChanCtrl(4, 0, 1, 1, 1, 0, 2);
        GXSetZMode(0, 7, 0);
        GXSetNumChans(1);
        GXSetNumTevStages(1);
        GXSetTevOp(0, 0);
        GXSetTevOrder(0, 0, 7, 4);
        GXSetBlendMode(1, 4, 5, 0);
        GXClearVtxDesc();
        GXSetVtxDescv(sDebugVtxDesc);
        GXSetVtxAttrFmtv(0, sDebugVtxFmt);
        GXSetArray(11, (void *)sDebugColors, 2);
        count = self->count;
        for (i = 0, offset = 0; i < count; offset += sizeof(TextEntry), i++) {
            TextRenderer_DrawEntry(self, (TextEntry *)((char *)self->entries + offset));
        }
        GXSetChanCtrl(4, 1, 1, 1, 1, 2, 2);
        GXSetScissor(self->scissor[0], self->scissor[1], self->scissor[2], self->scissor[3]);
        GXSetViewport(self->viewport[0], self->viewport[1], self->viewport[2],
                      self->viewport[3], self->viewport[4], self->viewport[5]);
        GXSetProjectionv(self->projection);
        GXSetCullMode(self->cull);
        self->count = 0;
    }
}


extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
extern int vsprintf(char *, const char *, va_list);
extern char *strncpy(char *, const char *, unsigned long);

void DrawText(DisplayContext *ctx, int x, int y, int color, float scale, const char *fmt, ...) {
    char buf[0x74];
    va_list args;
    int enabled;

    if (ctx->count < 0x7F) {
        enabled = OSDisableInterrupts();
        va_start(args, fmt);
        vsprintf(buf, fmt, args);
        va_end(args);
        OSRestoreInterrupts(enabled);
        ctx->entries[ctx->count].x = x;
        ctx->entries[ctx->count].y = y;
        ctx->entries[ctx->count].color = color;
        ctx->entries[ctx->count].scale = scale;
        strncpy(ctx->entries[ctx->count].text, buf, sizeof(buf));
        ctx->count++;
    }
}

#include "game/OSAlloc_Game.h"
extern void OSFreeToHeap(void *heap, void *p);
#include "game/MemoryManager_Alloc.h"

/* DisplayContext destructor: frees the entry table and the font buffer. */
DisplayContext *DisplayContext_Dtor(DisplayContext *self, short flag) {
    if (self != 0) {
        if (self->entries != 0) {
            OSFreeToHeap(__OSCurrHeap, self->entries);
            self->entries = 0;
        }
        if (self->font != 0) {
            OSFreeToHeap(__OSCurrHeap, self->font);
            self->font = 0;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern const float lbl_806DA288;
extern void *memset(void *dst, int c, unsigned long n);
extern unsigned short OSGetFontEncode(void);
extern void *OSAllocFromHeap(void *heap, unsigned long size);
extern int OSInitFont(void *fifo);

DisplayContext *DisplayContext_Init(DisplayContext *self) {
    self->font = 0;
    self->current.x = 0;
    self->current.y = 0;
    self->current.color = 0xFF;
    self->current.scale = lbl_806DA288;
    memset(self->current.text, 0, 0x74);
    self->count = 0;
    if (self->font == 0) {
        if (OSGetFontEncode() == 1) {
            self->font = OSAllocFromHeap(__OSCurrHeap, 0x120F00);
        } else {
            self->font = OSAllocFromHeap(__OSCurrHeap, 0x20120);
        }
        if (OSInitFont(self->font) == 0) {
            OSFreeToHeap(__OSCurrHeap, self->font);
            self->font = 0;
        }
    }
    memset(&self->current, 0, 0x84);
    self->entries = OSAllocFromHeap(__OSCurrHeap, 0x4200);
    return self;
}

