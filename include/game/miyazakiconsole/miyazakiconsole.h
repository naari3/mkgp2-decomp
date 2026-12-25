#ifndef MIYAZAKICONSOLE_H
#define MIYAZAKICONSOLE_H

extern "C" {
unsigned long strlen(const char *);
#include "game/MemoryManager_Alloc.h"
/* miyazakiconsole.cpp: printf-style text at a console cell */
void DbgConsole_Printf(int x, int y, const char *fmt, ...);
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
    DBGMENU_KEY_DECIDE = 1,  /* button 0x1; picks the line in a popup */
    DBGMENU_KEY_BUTTON2 = 2, /* button 0x2 */
    DBGMENU_KEY_BUTTON3 = 3, /* button 0x4 */
    DBGMENU_KEY_BUTTON4 = 4, /* button 0x8 */
    DBGMENU_KEY_LEFT = 5,    /* INPUT_STEER_MINUS, repeats while held */
    DBGMENU_KEY_RIGHT = 6,   /* INPUT_STEER_PLUS, repeats while held */
    DBGMENU_KEY_UP = 7,      /* button 0x40, repeats while held */
    DBGMENU_KEY_DOWN = 8,    /* button 0x80, repeats while held */
    DBGMENU_KEY_ACCEL = 9,   /* INPUT_ACCEL */
    DBGMENU_KEY_BRAKE = 10,  /* INPUT_BRAKE */
    DBGMENU_KEY_CANCEL = 11  /* button 0x400; closes a popup */
};

typedef void (*MenuCallback)(int msg, void *user, int cursor, int arg3, int arg4);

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
};

/* The member functions below are ordinary (non-inline) definitions in
 * miyazakiconsole/DbgMenu.cpp, which defines MENU_DTOR_OUTLINE; clMiyazaki.cpp
 * still sees them as inline. */
#ifndef MENU_DTOR_OUTLINE
inline MenuItem::~MenuItem() {}

inline void Menu::Clear() {
    if (head != 0) {
        MenuItem *p = head;
        while (p != 0) {
            MenuItem *next = p->next;
            delete p;
            p = next;
        }
    }
    head = 0;
    tail = 0;
    count = 0;
    cursor = 0;
}

inline Menu::~Menu() {
    if (callback != 0) {
        callback(2, user, cursor, 1, 0);
    }
    Clear();
}
#endif

#endif
