#include "game/types/CharEntry.h"

#include "game/types/CupRoundParams.h"

extern CharEntry g_glyphTable[];
extern const CupRoundParams CupRoundParamTable[][8];

int Glyph_GetNormalResource(unsigned short c) {
    int i;
    if ((c & 0x8000) == 0) {
        for (i = 0x28E; i < 0x28E + 0x55; i++) {
            if (c == g_glyphTable[i].code) {
                return g_glyphTable[i].normalResource;
            }
        }
        return 0x1ECD;
    }
    for (i = 0; i < 0x28E; i++) {
        if (c == g_glyphTable[i].code) {
            return g_glyphTable[i].normalResource;
        }
    }
    return 0x1ECD;
}

int Glyph_GetLargeResource(unsigned short c) {
    int i;
    if ((c & 0x8000) == 0) {
        for (i = 0x28E; i < 0x28E + 0x55; i++) {
            if (c == g_glyphTable[i].code) {
                return g_glyphTable[i].largeResource;
            }
        }
        return 0x23E5;
    }
    for (i = 0; i < 0x28E; i++) {
        if (c == g_glyphTable[i].code) {
            return g_glyphTable[i].largeResource;
        }
    }
    return 0x23E5;
}

int Glyph_GetAltResource(unsigned short c) {
    int i;
    if ((c & 0x8000) == 0) {
        for (i = 0x28E; i < 0x28E + 0x55; i++) {
            if (c == g_glyphTable[i].code) {
                return g_glyphTable[i].altResource;
            }
        }
        return 0x3F6;
    }
    for (i = 0; i < 0x28E; i++) {
        if (c == g_glyphTable[i].code) {
            return g_glyphTable[i].altResource;
        }
    }
    return 0x3F6;
}

int CupRoundTable_GetRound(void *self, int cup, int roundIndex) {
    cup -= 1;
    return CupRoundParamTable[cup][roundIndex].round;
}

int CupRoundTable_GetVariant(void *self, int cup, int roundIndex) {
    cup -= 1;
    return CupRoundParamTable[cup][roundIndex].variant;
}

int CupRoundTable_GetCourse(void *self, int cup, int roundIndex) {
    cup -= 1;
    return CupRoundParamTable[cup][roundIndex].course;
}
