#include "game/miyazakiconsole/miyazakiconsole.h"

extern "C" {
extern Menu *g_dbgMenuRoot;
extern Menu *g_dbgMenuTop;
extern Menu *g_dbgMenuPopup;
extern int lbl_806D1664;
extern unsigned char lbl_806CFBA1;
int DbgMenu_ReadInput(Menu *m);
}

extern "C" void DbgMenu_Update(void) {
    if (g_dbgMenuRoot == 0) {
        return;
    }
    if (++lbl_806D1664 > 30) {
        lbl_806D1664 = 0;
    }
    if (lbl_806CFBA1 != 0) {
        if (g_dbgMenuPopup != 0) {
            switch (DbgMenu_ReadInput(g_dbgMenuPopup)) {
            case 1: {
                unsigned int sel = g_dbgMenuPopup->cursor;
                delete g_dbgMenuPopup;
                g_dbgMenuPopup = 0;
                Menu *m = g_dbgMenuTop;
                if (m->callback != 0) {
                    m->callback(1, m->user, m->cursor, 1, sel);
                }
                break;
            }
            case 11:
                delete g_dbgMenuPopup;
                g_dbgMenuPopup = 0;
                break;
            }
            return;
        }
        unsigned int key = DbgMenu_ReadInput(g_dbgMenuTop);
        if (key != 0) {
            Menu *m = g_dbgMenuTop;
            if (m->callback != 0) {
                m->callback(0, m->user, m->cursor, 1, key);
            }
        }
    }
    Menu *m = g_dbgMenuTop;
    if (m->callback != 0) {
        m->callback(3, m->user, m->cursor, 1, 0);
    }
}
