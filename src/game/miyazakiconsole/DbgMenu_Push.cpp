#include "game/miyazakiconsole/miyazakiconsole.h"

extern "C" {
extern Menu *g_dbgMenuRoot;
extern Menu *g_dbgMenuTop;
}

extern "C" Menu *DbgMenu_Push(const char *name) {
    Menu *m = new Menu(name);
    if (g_dbgMenuRoot != 0) {
        g_dbgMenuTop->x4 = (int)m;
        m->x0 = (int)g_dbgMenuTop;
        g_dbgMenuTop = m;
    } else {
        g_dbgMenuRoot = m;
        g_dbgMenuTop = m;
    }
    return m;
}
