/*
 * TexMgr_Apply @ 0x801F947C (size 0x9C).
 *
 * Walks the glyph ids (until 0xFFFF) and preloads one of two resources of
 * each g_glyphTable entry: the large one for font 1, else the normal one.
 */

extern void PreloadResource(void *res);

#include "game/types/CharEntry.h"

#include "game/types/TextManager.h"

extern CharEntry g_glyphTable[];

#pragma exceptions on
void TexMgr_Apply(void *arg)
{
    TextManager *self = arg;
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
