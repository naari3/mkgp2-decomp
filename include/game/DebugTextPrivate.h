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

#endif
