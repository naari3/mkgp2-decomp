#include "game/types/CardCharEntry.h"
extern CardCharEntry g_glyphTable[];
unsigned short wchar_to_card_char(const unsigned short *text) {
    unsigned short result = 0;
    int i;
    for (i = 0; i < 0x28E; ++i) {
        if (*text == g_glyphTable[i].code) {
            result = g_glyphTable[i].card;
            break;
        }
    }
    return result;
}
