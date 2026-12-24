#define MENU_DTOR_OUTLINE
#include "game/miyazakiconsole/miyazakiconsole.h"
#include "game/miyazakiconsole/console_draw_private.h"

/* Debug menu stack (Miyazaki's console): a chain of menus from the root to
 * the top one, plus one optional popup.
 * Built with deferred inlining, which emits the functions in reverse source
 * order: the file reads from DbgMenu_Push down to DbgMenu_DeleteChildren. */

#include "game/types/clInputInterface.h"

extern "C" {
unsigned char g_dbgMenuPopupAtCursor = 1;
unsigned char g_dbgMenuActive = 1;
Menu *g_dbgMenuRoot;
Menu *g_dbgMenuTop;
Menu *g_dbgMenuPopup;
int g_dbgMenuBlinkTimer;
unsigned int g_dbgMenuRepeatTimer;
int g_dbgMenuX;
int g_dbgMenuY;
char *strncat(char *, const char *, unsigned long);
void DbgConsole_Printf(int, int, const char *, ...);
struct InputManager;
struct InputManager *GetInputManager(void);
clInputInterface *InputMgr_GetPlayer(struct InputManager *, int);

}

extern "C" Menu *DbgMenu_Push(const char *name) {
    Menu *m = new Menu(name);
    if (g_dbgMenuRoot != 0) {
        g_dbgMenuTop->child = m;
        m->parent = g_dbgMenuTop;
        g_dbgMenuTop = m;
    } else {
        g_dbgMenuRoot = m;
        g_dbgMenuTop = m;
    }
    return m;
}

extern "C" void DbgMenu_Pop(void) {
    if (g_dbgMenuPopup != 0) {
        delete g_dbgMenuPopup;
        g_dbgMenuPopup = 0;
    }
    if (g_dbgMenuTop != g_dbgMenuRoot) {
        g_dbgMenuTop = g_dbgMenuTop->parent;
        delete g_dbgMenuTop->child;
        g_dbgMenuTop->child = 0;
    } else {
        g_dbgMenuRoot->DeleteChildren();
        delete g_dbgMenuRoot;
        g_dbgMenuRoot = 0;
        g_dbgMenuTop = 0;
    }
}

extern "C" void DbgMenu_CloseAll(void) {
    if (g_dbgMenuPopup != 0) {
        delete g_dbgMenuPopup;
        g_dbgMenuPopup = 0;
    }
    if (g_dbgMenuRoot != 0) {
        g_dbgMenuRoot->DeleteChildren();
        delete g_dbgMenuRoot;
        g_dbgMenuRoot = 0;
        g_dbgMenuTop = 0;
    }
}

extern "C" void DbgMenu_Update(void) {
    if (g_dbgMenuRoot == 0) {
        return;
    }
    if (++g_dbgMenuBlinkTimer > 30) {
        g_dbgMenuBlinkTimer = 0;
    }
    if (g_dbgMenuActive != 0) {
        if (g_dbgMenuPopup != 0) {
            switch (g_dbgMenuPopup->ReadInput()) {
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
        unsigned int key = g_dbgMenuTop->ReadInput();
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

#define REPEAT() (++g_dbgMenuRepeatTimer > 15 && g_dbgMenuRepeatTimer % 5 == 0)

unsigned int Menu::ReadInput() {
    clInputInterface *in = InputMgr_GetPlayer(GetInputManager(), 0);

    if (in->IsPressed(0x10)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 5;
    } else if (in->IsHeld(0x10)) {
        if (REPEAT()) {
            g_dbgMenuBlinkTimer = 0;
            return 5;
        }
    } else if (in->IsPressed(0x20)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 6;
    } else if (in->IsHeld(0x20)) {
        if (REPEAT()) {
            g_dbgMenuBlinkTimer = 0;
            return 6;
        }
    } else if (in->IsPressed(0x40)) {
        if (this->count != 0) {
            if (this->cursor != 0) {
                this->cursor--;
            } else {
                this->cursor = this->count - 1;
            }
            g_dbgMenuBlinkTimer = 0;
            g_dbgMenuRepeatTimer = 0;
            return 7;
        }
    } else if (in->IsHeld(0x40)) {
        if (this->count != 0 && REPEAT()) {
            if (this->cursor != 0) {
                this->cursor--;
            } else {
                this->cursor = this->count - 1;
            }
            g_dbgMenuBlinkTimer = 0;
            return 7;
        }
    } else if (in->IsPressed(0x80)) {
        if (this->count != 0) {
            if (this->cursor < this->count - 1) {
                this->cursor++;
            } else {
                this->cursor = 0;
            }
            g_dbgMenuBlinkTimer = 0;
            g_dbgMenuRepeatTimer = 0;
            return 8;
        }
    } else if (in->IsHeld(0x80)) {
        if (this->count != 0 && REPEAT()) {
            if (this->cursor < this->count - 1) {
                this->cursor++;
            } else {
                this->cursor = 0;
            }
            g_dbgMenuBlinkTimer = 0;
            return 8;
        }
    } else if (in->IsPressed(0x1)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 1;
    } else if (in->IsPressed(0x2)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 2;
    } else if (in->IsPressed(0x4)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 3;
    } else if (in->IsPressed(0x8)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 4;
    } else if (in->IsPressed(0x100)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 9;
    } else if (in->IsPressed(0x200)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 10;
    } else if (in->IsPressed(0x400)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return 11;
    } else {
        g_dbgMenuRepeatTimer = 0;
    }
    return 0;
}

extern "C" void DbgMenu_DrawAll(void) {
    Menu *m;
    if (g_dbgMenuRoot == 0) {
        return;
    }
    if (g_dbgMenuActive != 0) {
        if (g_dbgMenuPopup != 0) {
            g_dbgMenuTop->Draw(g_dbgMenuX, g_dbgMenuY, 0);
            if (g_dbgMenuPopupAtCursor != 0) {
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
                g_dbgMenuPopup->Draw(g_dbgMenuX + 2, g_dbgMenuY + line + 3, 1);
            } else {
                g_dbgMenuPopup->Draw(g_dbgMenuX + 2, g_dbgMenuY + 2, 1);
            }
        } else {
            g_dbgMenuTop->Draw(g_dbgMenuX, g_dbgMenuY, 1);
        }
    }
    for (m = g_dbgMenuRoot; m != 0; m = m->child) {
        if (m->callback != 0) {
            m->callback(4, m->user, m->cursor, (unsigned char)(m == g_dbgMenuTop), 0);
        }
    }
}

#pragma push
static inline void DrawBorderFrame(int x, int y, int lines) {
    TextBuffer buf = {0};
    int col;
    int row;
    for (row = 0; row < lines; row++) {
        buf.Clear();
        col = 0;
        do {
            if (row == 0 || row == lines - 1) {
                if (col == 0 || col == 34) strncat(buf.text, "+", 1);
                else strncat(buf.text, "-", 1);
            } else {
                if (col == 0 || col == 34) strncat(buf.text, "|", 1);
                else strncat(buf.text, " ", 1);
            }
        } while (++col < 35);
        DbgConsole_Printf(x, y + row, buf.text);
    }
}
void Menu::Draw(int x, int y, unsigned char dim) {
    if (this->count == 0) {
        DrawBorderFrame(x, y, 4);
        DbgConsole_Printf(x+22, y, "[0000/0000]");
        DbgConsole_Printf(x+1, y+1, this->title);
        DbgConsole_Printf(x+2, y+2, "None Item...");
    } else {
        unsigned int start = 0;
        int lines;
        lines = (this->count < 9 ? this->count : 9) + 3;
        DrawBorderFrame(x, y, lines);
        DbgConsole_Printf(x+22, y, "[%04d/%04d]", this->cursor+1, this->count);
        if (this->count > 9) {
            if (this->cursor < 4) start=0;
            else if (this->cursor+4 >= this->count) start=this->count-9;
            else start=this->cursor-4;
        }
        DbgConsole_Printf(x+1, y+1, this->title);
        int top;
        int i;
        MenuItem *item;
        item=this->head;
        top=y+2;
        for (i=0; i<this->count; i++) {
            if (item != 0) {
                if (i>=start && i<start+9) {
                    if (i==this->cursor) {
                        if (g_dbgMenuBlinkTimer<=15 || !dim) DbgConsole_Printf(x+1, top+i-start, ">");
                    }
                    DbgConsole_Printf(x+2, top+i-start, item->name);
                }
                item=item->next;
            }
        }
    }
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
    g_dbgMenuPopupAtCursor = flag;
    return g_dbgMenuPopup;
}

Menu::~Menu() {
    if (callback != 0) {
        callback(2, user, cursor, 1, 0);
    }
    Clear();
}

extern "C" void DbgMenu_SetCallback(Menu *m, MenuCallback callback) {
    m->callback = callback;
}

extern "C" void DbgMenu_AddItem(Menu *m, const char *name) {
    MenuItem *it = new MenuItem;
    unsigned long i;
    if (it == 0) {
        return;
    }
    i = 0;
    if (name != 0) {
        unsigned long len = strlen(name);
        for (i = 0; i < len && i < 0x20; i++) {
            it->name[i] = name[i];
        }
    }
    it->name[i] = 0;
    if (m->count == 0) {
        m->head = it;
        m->tail = it;
    } else {
        m->tail->next = it;
        m->tail = it;
    }
    m->count++;
}

void Menu::Clear() {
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

MenuItem::~MenuItem() {}

#pragma push
void Menu::DeleteChildren() {
    if (this->child != 0) {
        this->child->DeleteChildren();
        delete this->child;
        this->child = 0;
    }
}
