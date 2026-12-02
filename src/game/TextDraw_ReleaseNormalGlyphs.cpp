#include "game/TextDraw801F.h"

extern "C" void ReleaseResource(int);

static inline void ReleaseGlyph(unsigned short id) {
    GlyphDraw801F *glyph = &g_glyphTable[id];
    ReleaseResource(glyph->normalResource);
}

extern "C" void TextDraw_ReleaseNormalGlyphs(void *object) {
    TextDraw801F *self = (TextDraw801F *)object;
    for (int i = 0; i < 256; ++i) {
        unsigned short id = self->glyphs[i];
        if (id == 0xFFFF) break;
        ReleaseGlyph(id);
    }
    self->glyphs[0] = 0xFFFF;
}
