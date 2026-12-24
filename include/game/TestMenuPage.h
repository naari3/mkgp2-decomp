#ifndef GAME_TESTMENUPAGE_H
#define GAME_TESTMENUPAGE_H

/* Shared declarations for the operator test-menu pages. Each page handler
 * is called by UI_PageDispatcher as Page(self, phase, -1): phase 0 enters
 * the page, 1 handles input, 2 draws. */

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;

#include "game/types/TestPage.h"

extern "C" {
/* Shared test-menu string pool in .rodata. */
extern char lbl_8030E598[];
struct InputManager;
struct InputManager *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(struct InputManager *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}

/* Draws a menu table; entry `sel` blinks. */
static inline void TestPage_DrawItems(TestPage *self, MenuItem *it, int sel)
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
