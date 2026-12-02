#include "game/miyazakiconsole/miyazakiconsole.h"

extern "C" {
extern unsigned int g_dbgMenuRoot;
extern Menu *g_dbgMenuPopup;
extern unsigned char lbl_806CFBA0;
}

extern "C" Menu *DbgMenu_OpenPopup(const char *name, unsigned char flag) {
    if (g_dbgMenuRoot == 0) {
        return 0;
    }
    if (g_dbgMenuPopup != 0) {
        delete g_dbgMenuPopup;
        g_dbgMenuPopup = 0;
    }
    g_dbgMenuPopup = new Menu(name);
    lbl_806CFBA0 = flag;
    return g_dbgMenuPopup;
}
