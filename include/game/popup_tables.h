#ifndef GAME_POPUP_TABLES_H
#define GAME_POPUP_TABLES_H

#include "game/types/PopupInfo.h"

/* The yes/no popup tables some shared header defined as static consts: the
 * title-result sprite rows, then the popup texts in Japanese and English.
 * Every unit that included it carries its own copy in .rodata (their texts
 * pooled with the unit's other literals, the short ones in .sdata2), and only
 * resultscene_nm1.cpp reads them; that unit names its copy
 * (g_titlePopupAnims, g_popupInfoJP, g_popupInfoEN). */
static const PopupAnim sTitlePopupAnims[4] = {
    {137, 135, 134, 136, 106, 436, 105},
    {141, 139, 138, 140, 108, 437, 107},
    {145, 143, 142, 144, 110, 438, 109},
    {149, 147, 146, 148, 112, 439, 111},
};
static const PopupInfo sPopupInfoJP[12] = {
    {0, 0x1CFB, " ", " ", 0, 0x1D05, " ", " "},
    {2, 0x1CFD, "カードを", "入れてください", 1, 0x1D05, "持っていない", " "},
    {2, 0x1CFE, "コインを%d枚", "入れてください", 1, 0x1D05, "作らない", " "},
    {2, 0x1CFE, "%d00円", "入れてください", 1, 0x1D05, "作らない", " "},
    {1, 0x1CFB, "作る", " ", 1, 0x1D05, "作らない", " "},
    {1, 0x1D03, "更新する", " ", 1, 0x1D05, "更新しない", " "},
    {1, 0x1D03, "書きかえる", " ", 1, 0x1D05, "書きかえない", " "},
    {2, 0x1D02, "コンティニュー", "する", 2, 0x1D05, "コンティニュー", "しない"},
    {1, 0x1D02, "対戦する", " ", 1, 0x1D05, "対戦しない", " "},
    {0, 0x1D01, " ", " ", 0, 0x1D07, " ", " "},
    {1, 0x1D03, "書きかえる", " ", 1, 0x1D05, "書きかえない", " "},
    {1, 0x1CFF, "記録する", " ", 1, 0x1D05, "記録しない", " "},
};
static const PopupInfo sPopupInfoEN[12] = {
    {0, 0x1CFB, " ", " ", 0, 0x1D05, " ", " "},
    {2, 0x1CFD, "Please", "insert card", 0, 0x1D05, " ", " "},
    {2, 0x1CFE, "Please insert", "%d coin(s)", 0, 0x1D05, " ", " "},
    {2, 0x1CFE, "Please insert", "%d coin(s)", 0, 0x1D05, " ", " "},
    {0, 0x1CFB, " ", " ", 0, 0x1D05, " ", " "},
    {0, 0x1D03, " ", " ", 0, 0x1D05, " ", " "},
    {0, 0x1D03, " ", " ", 0, 0x1D05, " ", " "},
    {0, 0x1D02, " ", " ", 0, 0x1D05, " ", " "},
    {0, 0x1D02, " ", " ", 0, 0x1D05, " ", " "},
    {0, 0x1D01, " ", " ", 0, 0x1D07, " ", " "},
    {0, 0x1D03, " ", " ", 0, 0x1D05, " ", " "},
    {0, 0x1CFF, " ", " ", 0, 0x1D05, " ", " "},
};

#endif
