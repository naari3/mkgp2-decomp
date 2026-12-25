#ifndef GAME_MIYAZAKICONSOLE_DBGMENU_H
#define GAME_MIYAZAKICONSOLE_DBGMENU_H

/* The console's menu stack (DbgMenu.cpp). */
#include "game/miyazakiconsole/miyazakiconsole.h"

extern "C" {
extern Menu *g_dbgMenuTop;
extern int g_dbgMenuX;
extern int g_dbgMenuY;
extern unsigned char g_dbgMenuActive;

Menu *DbgMenu_Push(const char *name);
void DbgMenu_Pop(void);
void DbgMenu_CloseAll(void);
void DbgMenu_Update(void);
void DbgMenu_DrawAll(void);
Menu *DbgMenu_OpenPopup(const char *name, unsigned char flag);
void DbgMenu_SetCallback(Menu *m, MenuCallback callback);
void DbgMenu_AddItem(Menu *m, const char *name);
}

#endif /* GAME_MIYAZAKICONSOLE_DBGMENU_H */
