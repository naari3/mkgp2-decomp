/* Compiled as C++ (the debug text console is a class); the drawing
 * functions keep C names. */
#pragma cplusplus on
extern "C" {
#include "game/DisplayContext.h"
#include <game/DebugTextPrivate.h>
#include <dolphin/gx.h>
#include "game/types/DisplayContext.h"

/* The boot code's console (BootDispatcher, PCBCheck, the card screens use
 * it); defined here although this file does not read it, the .sbss slot
 * behind clButtonLamp's lies between this unit's neighbours. */
DisplayContext *g_displayContext;

static const unsigned short sDebugColors[] = {
    0x000F, 0x00FF, 0x0F0F, 0x0FFF, 0xF00F, 0xF0FF, 0xFF0F, 0xFFFF, 0x888F
};
/* Glyph vertices: s16 position, a colour index into sDebugColors, s16
 * texture coordinates. */
static const GXVtxDescList sDebugVtxDesc[] = {
    {GX_VA_POS, GX_DIRECT}, {GX_VA_CLR0, GX_INDEX8}, {GX_VA_TEX0, GX_DIRECT}, {GX_VA_NULL, GX_DIRECT}
};
static const GXVtxAttrFmtList sDebugVtxFmt[] = {
    {GX_VA_POS, GX_POS_XY, GX_S16, 0},
    {GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0},
    {GX_VA_TEX0, GX_TEX_ST, GX_S16, 0},
    {GX_VA_NULL, GX_POS_XYZ, GX_S16, 0}
};

static inline void EmitTextVertex(short x, short y, unsigned char color, short s, short t)
{
    GXPosition2s16(x, y);
    GXColor1x8(color);
    GXTexCoord2s16(s, t);
}

/* One glyph as a textured quad. An ordinary function that its caller expands:
 * its own copy, which the linker drops, puts the two conversion constants in
 * front of the pool. */
void DrawGlyph(DisplayContext *self, TextEntry *entry, int s, int t, int dx, int dy)
{
    unsigned char color = entry->color;
    short s0 = s;
    short s1 = s + self->font->cellWidth;
    short t0 = t;
    short t1 = t + self->font->cellHeight;
    short x0 = entry->x + dx;
    short x1 = self->font->cellWidth * entry->scale + x0;
    short y0 = entry->y + dy;
    short y1 = self->font->cellHeight * entry->scale + y0;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    EmitTextVertex(x0, y0, color, s0, t0);
    EmitTextVertex(x1, y0, color, s1, t0);
    EmitTextVertex(x1, y1, color, s1, t1);
    EmitTextVertex(x0, y1, color, s0, t1);
}

void TextRenderer_DrawEntry(DisplayContext *self, TextEntry *entry)
{
    GXTexObj texture;
    void *image;
    int s, t, width;
    char *text;
    int dx;
    int dy;
    int height;
    void *loaded;

    OSFontHeader *font = self->font;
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
            /* The int * arguments: this code is C at heart, where they pass
             * for s32 * (long *); s32 locals change the register use. */
            text = OSGetFontTexture(text, &image, (s32 *)&s, (s32 *)&t, (s32 *)&width);
            dx = width * entry->scale + dx;
            break;
        default:
            text = OSGetFontTexture(text, &image, (s32 *)&s, (s32 *)&t, (s32 *)&width);
            if (loaded != image) {
                GXInitTexObj(&texture, image, self->font->sheetWidth, self->font->sheetHeight,
                             (GXTexFmt)self->font->sheetFormat, GX_CLAMP, GX_CLAMP, GX_FALSE);
                GXInitTexObjLOD(&texture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                GXLoadTexObj(&texture, GX_TEXMAP7);
                loaded = image;
            }
            DrawGlyph(self, entry, s, t, dx, dy);
            dx = width * entry->scale + dx;
            break;
        }
    }
}

#include "game/types/mtx_fns.h"
/* An accessor: read straight into `count`, the member takes the register the
 * target gives the loop's offset. */
static inline int DisplayContext_EntryCount(DisplayContext *self) { return self->count; }
void DisplayContext_Flush(DisplayContext *self)
{
    Mtx texture;
    Mtx position;
    Mtx44 projection;
    OSFontHeader *font;
    int count;
    int i;

    if (self->count > 0) {
        /* DisplayContext.h keeps cull and scissor as int / unsigned int: the
         * GX enum header there would bring the SDK's libc into every unit
         * that includes it, and some of them build with MSL's. */
        GXGetCullMode((GXCullMode *)&self->cull);
        GXGetProjectionv(self->projection);
        GXGetViewportv(self->viewport);
        GXGetScissor((u32 *)&self->scissor[0], (u32 *)&self->scissor[1], (u32 *)&self->scissor[2], (u32 *)&self->scissor[3]);
        font = self->font;
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        C_MTXOrtho(projection, 0.0f, 480.0f, 0.0f,
                   640.0f, 0.0f, -100.0f);
        GXSetProjection(projection, GX_ORTHOGRAPHIC);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f,
                      0.0f, 1.0f);
        GXSetScissor(0, 0, 640, 480);
        PSMTXIdentity(position);
        GXLoadPosMtxImm(position, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        PSMTXScale(texture, 1.0f / font->sheetWidth,
                   1.0f / font->sheetHeight, 1.0f);
        GXLoadTexMtxImm(texture, GX_TEXMTX0, GX_MTX2x4);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
        GXSetCullMode(GX_CULL_BACK);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetNumChans(1);
        GXSetNumTevStages(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP7, GX_COLOR0A0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXClearVtxDesc();
        GXSetVtxDescv(sDebugVtxDesc);
        GXSetVtxAttrFmtv(GX_VTXFMT0, sDebugVtxFmt);
        GXSetArray(GX_VA_CLR0, (void *)sDebugColors, sizeof(sDebugColors[0]));
        count = DisplayContext_EntryCount(self);
        for (i = 0; i < count; i++) {
            TextRenderer_DrawEntry(self, &self->entries[i]);
        }
        GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
        GXSetScissor(self->scissor[0], self->scissor[1], self->scissor[2], self->scissor[3]);
        GXSetViewport(self->viewport[0], self->viewport[1], self->viewport[2],
                      self->viewport[3], self->viewport[4], self->viewport[5]);
        GXSetProjectionv(self->projection);
        GXSetCullMode((GXCullMode)self->cull);
        self->count = 0;
    }
}


#include <dolphin/os.h>

void DrawText(DisplayContext *ctx, int x, int y, int color, float scale, const char *fmt, ...) {
    char buf[sizeof(ctx->current.text)];
    va_list args;
    int enabled;

    if (ctx->count < DISPLAY_TEXT_ENTRIES - 1) {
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
#include "game/MemoryManager_Alloc.h"

}
/* The destructor frees the entry table and the font buffer; `delete` is
 * MemoryManager_TimedFree. */
DisplayContext::~DisplayContext() { /* DisplayContext_Dtor */
    if (this->entries != 0) {
        OSFreeToHeap(__OSCurrHeap, this->entries);
        this->entries = 0;
    }
    if (this->font != 0) {
        OSFreeToHeap(__OSCurrHeap, this->font);
        this->font = 0;
    }
}

#include "game/types/mem_fns.h"

DisplayContext::DisplayContext() { /* DisplayContext_Init */
    this->font = 0;
    this->current.x = 0;
    this->current.y = 0;
    this->current.color = 0xFF;
    this->current.scale = 1.0f;
    memset(this->current.text, 0, sizeof(this->current.text));
    this->count = 0;
    if (this->font == 0) {
        if (OSGetFontEncode() == 1) {
            this->font = (OSFontHeader *)OSAllocFromHeap(__OSCurrHeap, OS_FONT_SIZE_SJIS);
        } else {
            this->font = (OSFontHeader *)OSAllocFromHeap(__OSCurrHeap, OS_FONT_SIZE_ANSI);
        }
        if (OSInitFont(this->font) == 0) {
            OSFreeToHeap(__OSCurrHeap, this->font);
            this->font = 0;
        }
    }
    memset(&this->current, 0, sizeof(this->current));
    this->entries = (TextEntry *)OSAllocFromHeap(__OSCurrHeap, DISPLAY_TEXT_ENTRIES * sizeof(TextEntry));

}

