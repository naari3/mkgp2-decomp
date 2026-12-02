#include "game/miyazakiconsole/miyazakiconsole.h"

extern "C" void DbgMenu_DeleteChildren(Menu *m) {
    if ((Menu *)m->x4 != 0) {
        DbgMenu_DeleteChildren((Menu *)m->x4);
        delete (Menu *)m->x4;
        m->x4 = 0;
    }
}
