#include "game/miyazakiconsole/miyazakiconsole.h"

extern "C" {
extern Menu *g_dbgMenuRoot;
extern Menu *g_dbgMenuTop;
extern Menu *g_dbgMenuPopup;
void DbgMenu_DeleteChildren(Menu *m);
}

extern "C" void DbgMenu_CloseAll(void) {
    if (g_dbgMenuPopup != 0) {
        delete g_dbgMenuPopup;
        g_dbgMenuPopup = 0;
    }
    if (g_dbgMenuRoot != 0) {
        DbgMenu_DeleteChildren(g_dbgMenuRoot);
        delete g_dbgMenuRoot;
        g_dbgMenuRoot = 0;
        g_dbgMenuTop = 0;
    }
}
