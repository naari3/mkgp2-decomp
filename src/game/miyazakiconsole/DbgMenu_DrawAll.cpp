#include "game/miyazakiconsole/miyazakiconsole.h"

/* 0x80180B34: draw the debug menus. The open submenu is drawn beside the
 * cursor line of its parent, which scrolls in a 9-line window. */

extern "C" {
extern Menu *g_dbgMenuRoot;
extern Menu *g_dbgMenuTop;
extern Menu *g_dbgMenuPopup;
extern int lbl_806D166C;
extern int lbl_806D1670;
extern unsigned char lbl_806CFBA0;
extern unsigned char lbl_806CFBA1;
void DbgMenu_Draw(Menu *m, int x, int y, int dim);
}

extern "C" void DbgMenu_DrawAll(void) {
    Menu *m;
    if (g_dbgMenuRoot == 0) {
        return;
    }
    if (lbl_806CFBA1 != 0) {
        if (g_dbgMenuPopup != 0) {
            DbgMenu_Draw(g_dbgMenuTop, lbl_806D166C, lbl_806D1670, 0);
            if (lbl_806CFBA0 != 0) {
                unsigned int n = g_dbgMenuTop->count;
                int line;
                if (n < 9) {
                    line = g_dbgMenuTop->cursor;
                } else if (g_dbgMenuTop->cursor < 4) {
                    line = g_dbgMenuTop->cursor;
                } else if (g_dbgMenuTop->cursor > n - 4) {
                    line = 9 - (n - g_dbgMenuTop->cursor);
                } else {
                    line = 4;
                }
                DbgMenu_Draw(g_dbgMenuPopup, lbl_806D166C + 2, lbl_806D1670 + line + 3, 1);
            } else {
                DbgMenu_Draw(g_dbgMenuPopup, lbl_806D166C + 2, lbl_806D1670 + 2, 1);
            }
        } else {
            DbgMenu_Draw(g_dbgMenuTop, lbl_806D166C, lbl_806D1670, 1);
        }
    }
    for (m = g_dbgMenuRoot; m != 0; m = (Menu *)m->x4) {
        if (m->callback != 0) {
            m->callback(4, m->user, m->cursor, (unsigned char)(m == g_dbgMenuTop), 0);
        }
    }
}
