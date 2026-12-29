#ifndef GAME_TESTMENUPAGE_H
#define GAME_TESTMENUPAGE_H

#include "game/types/clInputInterface.h"
#include "game/types/clTestMode.h"
#include "game/InputMgr.h"
#include "game/DisplayContext.h"

/* Shared declarations for the operator test-menu pages. Each page handler
 * is called by UI_PageDispatcher as Page(self, phase, -1): phase 0 enters
 * the page, 1 handles input, 2 draws. */

typedef clInputInterface InputPlayer;

extern "C" {
struct InputManager;
}

/* Draws a menu table; entry `sel` blinks (hidden while self->blink is past
 * 30, BLINK_SHOWN in clTestMode.cpp). Callers pass their cursor plus the
 * number of title rows above the first choice. */
static inline void TestPage_DrawItems(clTestMode *self, TestMenuLine *it, int sel)
{
    int i;

    for (i = 0; it[i].text != 0; i++) {
        if (i != sel || self->blink <= 0x1E) {
            if (self->text != 0) {
                DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
            }
        }
    }
}

#endif
