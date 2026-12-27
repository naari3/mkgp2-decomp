/* Release the large or the normal resource of every glyph the text
 * manager holds (the list ends at 0xFFFF), then empty the list. */
#include "game/TextDraw801F.h"
#include "game/SpriteHandle.h"

static inline void ReleaseLargeGlyph(unsigned short id) {
    CharEntry *glyph = &g_glyphTable[id];
    ReleaseResource(glyph->largeResource);
}

static inline void ReleaseNormalGlyph(unsigned short id) {
    CharEntry *glyph = &g_glyphTable[id];
    ReleaseResource(glyph->normalResource);
}

extern "C" void TextDraw_ReleaseLargeGlyphs(void *object) {
    TextManager *self = (TextManager *)object;
    for (int i = 0; i < 256; ++i) {
        unsigned short id = self->glyphs[i];
        if (id == 0xFFFF) {
            break;
        }
        ReleaseLargeGlyph(id);
    }
    self->glyphs[0] = 0xFFFF;
}

extern "C" void TextDraw_ReleaseNormalGlyphs(void *object) {
    TextManager *self = (TextManager *)object;
    for (int i = 0; i < 256; ++i) {
        unsigned short id = self->glyphs[i];
        if (id == 0xFFFF) {
            break;
        }
        ReleaseNormalGlyph(id);
    }
    self->glyphs[0] = 0xFFFF;
}
