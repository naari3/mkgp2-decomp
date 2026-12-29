#ifndef GAME_TESTMENUPAGE_H
#define GAME_TESTMENUPAGE_H

#include "game/types/clInputInterface.h"
#include "game/clTestMode.h"
#include "game/InputMgr.h"
#include "game/DisplayContext.h"

/* Shared declarations for the operator test-menu pages. Each page handler
 * is called by UI_PageDispatcher as Page(self, phase, -1): phase 0 enters
 * the page, 1 handles input, 2 draws. */

typedef clInputInterface InputPlayer;

/* Draws a menu table; entry `sel` blinks (hidden while blink is past
 * 30, BLINK_SHOWN in clTestMode.cpp). Callers pass their cursor plus the
 * number of title rows above the first choice. */
inline void clTestMode::DrawLines(TestMenuLine *lines, int sel)
{
    for (int i = 0; lines[i].text != 0; i++) {
        if (i != sel || blink <= 0x1E) {
            if (text != 0) {
                DrawText(text, lines[i].x * 14, lines[i].y * 24, 7, 1.0f, lines[i].text);
            }
        }
    }
}

#endif
