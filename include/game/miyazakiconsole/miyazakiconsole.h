#ifndef MIYAZAKICONSOLE_H
#define MIYAZAKICONSOLE_H

#include "libc/string.h"
#include "game/types/operator_new.h"

extern "C" {
/* miyazakiconsole.cpp: printf-style text at a console cell */
void DbgConsole_Printf(int x, int y, const char *fmt, ...);
void DbgConsole_Init(void);
void DbgConsole_Free(void);
void DbgConsole_Clear(void);
void DbgConsole_Flush(void);
}

/* What a menu's callback is called for (msg), from DbgMenu_Update,
 * DbgMenu_DrawAll and ~Menu. For DBGMENU_MSG_KEY the last argument is the
 * DbgMenuKey that Menu::ReadInput returned, for DBGMENU_MSG_POPUP the line
 * picked in the popup. */
enum DbgMenuMsg {
    DBGMENU_MSG_KEY = 0,
    DBGMENU_MSG_POPUP = 1,
    DBGMENU_MSG_CLOSE = 2,  /* the menu is deleted */
    DBGMENU_MSG_UPDATE = 3, /* every frame, top menu only */
    DBGMENU_MSG_DRAW = 4    /* every frame, every menu in the chain */
};

/* Menu::ReadInput's result: the input that fired this frame. The cursor
 * keys also move the cursor (UP/DOWN) before they are reported. */
enum DbgMenuKey {
    DBGMENU_KEY_NONE = 0,
    DBGMENU_KEY_DECIDE = 1,  /* INPUT_DECIDE; picks the line in a popup */
    DBGMENU_KEY_BUTTON2 = 2, /* INPUT_BUTTON2 */
    DBGMENU_KEY_BUTTON3 = 3, /* INPUT_BUTTON3 */
    DBGMENU_KEY_BUTTON4 = 4, /* INPUT_BUTTON4 */
    DBGMENU_KEY_LEFT = 5,    /* INPUT_STEER_MINUS, repeats while held */
    DBGMENU_KEY_RIGHT = 6,   /* INPUT_STEER_PLUS, repeats while held */
    DBGMENU_KEY_UP = 7,      /* INPUT_UP, repeats while held */
    DBGMENU_KEY_DOWN = 8,    /* INPUT_DOWN, repeats while held */
    DBGMENU_KEY_ACCEL = 9,   /* INPUT_ACCEL */
    DBGMENU_KEY_BRAKE = 10,  /* INPUT_BRAKE */
    DBGMENU_KEY_CANCEL = 11  /* INPUT_CANCEL; closes a popup */
};

/* value: the key (DBGMENU_MSG_KEY) or the line picked in the popup
 * (DBGMENU_MSG_POPUP); onTop: for DBGMENU_MSG_DRAW whether the menu is the
 * top one, else 1. */
typedef int (*MenuCallback)(int msg, void *user, int cursor, int onTop, unsigned int value);

struct MenuItem {
    char name[0x24];
    MenuItem *next;
    MenuItem() {
        name[0] = 0;
        next = 0;
    }
    ~MenuItem();
};

struct Menu {
    Menu *parent;
    Menu *child;
    int x8;
    char title[0x24];
    MenuItem *head;
    MenuItem *tail;
    unsigned int count;
    unsigned int cursor;
    MenuCallback callback;
    void *user;

    void CursorUp();
    void CursorDown();
    Menu(const char *name) {
        unsigned long i = 0;
        if (name != 0) {
            unsigned long len = strlen(name);
            for (i = 0; i < len && i < 0x20; i++) {
                title[i] = name[i];
            }
        }
        title[i] = 0;
        head = 0;
        tail = 0;
        count = 0;
        cursor = 0;
        x8 = 0;
        callback = 0;
        user = 0;
        parent = 0;
        child = 0;
    }
    ~Menu();
    void Clear();
    unsigned int ReadInput();
    void Draw(int x, int y, unsigned char dim);
    void DeleteChildren();
    void SetCallback(MenuCallback newCallback);
    void AddItem(const char *name);
    void AddSoundKinds();
    void AddFxIdItem(char *title,unsigned int id);
};

#endif
