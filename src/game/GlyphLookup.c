/* Glyph lookup: the sprite resource of a character code in g_glyphTable, for
 * the normal, large and alt fonts. Two-byte codes (bit 0x8000 set) are in the
 * first GLYPH_WIDE_COUNT entries, one-byte codes in the GLYPH_NARROW_COUNT
 * entries after them. A code not found gets the space glyph's sprite in the
 * normal and large fonts (0x1ECD, 0x23E5) and 0x3F6 in the alt font. */
#include "game/TextRenderer_Draw.h"

enum {
    GLYPH_WIDE_BIT = 0x8000,
    GLYPH_WIDE_COUNT = 0x28E,
    GLYPH_NARROW_COUNT = 0x55
};

int Glyph_GetNormalResource(unsigned short c) {
    int i;
    if ((c & GLYPH_WIDE_BIT) == 0) {
        for (i = GLYPH_WIDE_COUNT; i < GLYPH_WIDE_COUNT + GLYPH_NARROW_COUNT; i++) {
            if (c == g_glyphTable[i].code) {
                return g_glyphTable[i].normalResource;
            }
        }
        return 0x1ECD;
    }
    for (i = 0; i < GLYPH_WIDE_COUNT; i++) {
        if (c == g_glyphTable[i].code) {
            return g_glyphTable[i].normalResource;
        }
    }
    return 0x1ECD;
}

int Glyph_GetLargeResource(unsigned short c) {
    int i;
    if ((c & GLYPH_WIDE_BIT) == 0) {
        for (i = GLYPH_WIDE_COUNT; i < GLYPH_WIDE_COUNT + GLYPH_NARROW_COUNT; i++) {
            if (c == g_glyphTable[i].code) {
                return g_glyphTable[i].largeResource;
            }
        }
        return 0x23E5;
    }
    for (i = 0; i < GLYPH_WIDE_COUNT; i++) {
        if (c == g_glyphTable[i].code) {
            return g_glyphTable[i].largeResource;
        }
    }
    return 0x23E5;
}

int Glyph_GetAltResource(unsigned short c) {
    int i;
    if ((c & GLYPH_WIDE_BIT) == 0) {
        for (i = GLYPH_WIDE_COUNT; i < GLYPH_WIDE_COUNT + GLYPH_NARROW_COUNT; i++) {
            if (c == g_glyphTable[i].code) {
                return g_glyphTable[i].altResource;
            }
        }
        return 0x3F6;
    }
    for (i = 0; i < GLYPH_WIDE_COUNT; i++) {
        if (c == g_glyphTable[i].code) {
            return g_glyphTable[i].altResource;
        }
    }
    return 0x3F6;
}
