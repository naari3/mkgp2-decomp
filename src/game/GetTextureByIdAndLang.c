#include "game/GetTextureByIdAndLang.h"
#include "game/BootDispatcher.h"
/*
 * GetTextureByIdAndLang @ 0x8013C2D4 (size 0x60).
 *
 * 2D table lookup keyed by (id, lang). When id is out of range (>= 0xA0)
 * a sdata fallback pointer is returned. When lang is negative the auto
 * language is resolved via isJapanese() (0 = JP, 1 = EN).
 *
 * Table layout: g_langTexts = const char *[0xA0][2] (size 0x500).
 */

#include "game/CourseTables.h"

const char *GetTextureByIdAndLang(unsigned int id, int lang) {
    if (id >= 0xA0) {
        return g_langTextFallback;
    }
    if (lang < 0) {
        lang = isJapanese();
    }
    return g_langTexts[id][lang];
}
