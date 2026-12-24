#ifndef GAME_DEBUGTEXTPRIVATE_H
#define GAME_DEBUGTEXTPRIVATE_H
/* OSFontHeader layout from dolphin/os/OSFont.h, restricted to used fields.
 * dolphin/types.h currently includes libc headers unavailable to this TU. */
typedef struct DebugFontHeader {
    unsigned short fontType, firstChar, lastChar, invalChar;
    unsigned short ascent, descent, width, leading, cellWidth, cellHeight;
    unsigned int sheetSize;
    unsigned short sheetFormat, sheetColumn, sheetRow, sheetWidth, sheetHeight;
} DebugFontHeader;
typedef float Mtx[3][4];
typedef float Mtx44[4][4];

#include "game/types/DisplayContext.h"

extern const float lbl_806DA278, lbl_806DA27C, lbl_806DA280;
extern const float lbl_806DA284, lbl_806DA288;
#endif
