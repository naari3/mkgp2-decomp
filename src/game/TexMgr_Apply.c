/*
 * TexMgr_Apply @ 0x801F947C (size 0x9C).
 *
 * Walks the 256-entry u16 id table at self+0x24 (until 0xFFFF) and preloads
 * one of two resources of each 16-byte g_glyphTable entry, picked by
 * self+0x18 (1 -> +8, else +4).
 */

extern void PreloadResource(void *res);

#include "game/types/CharEntry.h"

typedef struct TexMgr {
    unsigned char pad0[0x18];
    int mode;
    unsigned char pad1C[0x24 - 0x1C];
    unsigned short ids[256];
} TexMgr;

extern CharEntry g_glyphTable[];

#pragma exceptions on
void TexMgr_Apply(void *arg)
{
    TexMgr *self = arg;
    int i;

    for (i = 0; i < 256; i++) {
        if (self->ids[i] == 0xFFFF) {
            break;
        }
        if (self->mode == 1) {
            PreloadResource((void *)g_glyphTable[self->ids[i]].largeResource);
        } else {
            PreloadResource((void *)g_glyphTable[self->ids[i]].normalResource);
        }
    }
}
