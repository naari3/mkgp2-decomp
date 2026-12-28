/* 0x801801CC..0x80181790. Debug menu stack (Miyazaki's console): a chain of
 * menus from the root to the top one, plus one optional popup.
 * Built with deferred inlining, which emits the functions in reverse source
 * order: the file reads from DbgMenu_Push down to Menu::DeleteChildren. */
#include "game/miyazakiconsole/miyazakiconsole.h"
#include "game/miyazakiconsole/DbgMenu.h"
#include "game/miyazakiconsole/console_draw_private.h"


#include "game/types/clInputInterface.h"
#include "game/InputButtons.h"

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
#include "game/InputMgr.h"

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

/* Steps the cursor blink. While active, an open popup takes the input
 * alone: decide closes it and reports its line to the top menu's callback
 * (DBGMENU_MSG_POPUP), cancel just closes it, and nothing else runs that
 * frame. Otherwise a key goes to the top menu's callback (DBGMENU_MSG_KEY),
 * and that callback then gets DBGMENU_MSG_UPDATE. */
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
            case DBGMENU_KEY_DECIDE: {
                unsigned int sel = g_dbgMenuPopup->cursor;
                delete g_dbgMenuPopup;
                g_dbgMenuPopup = 0;
                Menu *m = g_dbgMenuTop;
                if (m->callback != 0) {
                    m->callback(DBGMENU_MSG_POPUP, m->user, m->cursor, 1, sel);
                }
                break;
            }
            case DBGMENU_KEY_CANCEL:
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
                m->callback(DBGMENU_MSG_KEY, m->user, m->cursor, 1, key);
            }
        }
    }
    Menu *m = g_dbgMenuTop;
    if (m->callback != 0) {
        m->callback(DBGMENU_MSG_UPDATE, m->user, m->cursor, 1, 0);
    }
}

#define REPEAT() (++g_dbgMenuRepeatTimer > 15 && g_dbgMenuRepeatTimer % 5 == 0)

/* One key a frame, in this order: steering left / right, then buttons 0x40
 * / 0x80 as up / down, which also move the cursor (wrapping); these four
 * repeat while held (every 5th frame from the 20th). Buttons 1, 2, 4 and
 * 8, the pedals and 0x400 (cancel) count only when pressed. A key restarts
 * the blink; no key resets the repeat count. */
unsigned int Menu::ReadInput() {
    clInputInterface *in = GetInputManager()->GetPlayer(0);

    if (in->IsPressed(INPUT_STEER_MINUS)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_LEFT;
    } else if (in->IsHeld(INPUT_STEER_MINUS)) {
        if (REPEAT()) {
            g_dbgMenuBlinkTimer = 0;
            return DBGMENU_KEY_LEFT;
        }
    } else if (in->IsPressed(INPUT_STEER_PLUS)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_RIGHT;
    } else if (in->IsHeld(INPUT_STEER_PLUS)) {
        if (REPEAT()) {
            g_dbgMenuBlinkTimer = 0;
            return DBGMENU_KEY_RIGHT;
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
            return DBGMENU_KEY_UP;
        }
    } else if (in->IsHeld(0x40)) {
        if (this->count != 0 && REPEAT()) {
            if (this->cursor != 0) {
                this->cursor--;
            } else {
                this->cursor = this->count - 1;
            }
            g_dbgMenuBlinkTimer = 0;
            return DBGMENU_KEY_UP;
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
            return DBGMENU_KEY_DOWN;
        }
    } else if (in->IsHeld(0x80)) {
        if (this->count != 0 && REPEAT()) {
            if (this->cursor < this->count - 1) {
                this->cursor++;
            } else {
                this->cursor = 0;
            }
            g_dbgMenuBlinkTimer = 0;
            return DBGMENU_KEY_DOWN;
        }
    } else if (in->IsPressed(0x1)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_DECIDE;
    } else if (in->IsPressed(0x2)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_BUTTON2;
    } else if (in->IsPressed(0x4)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_BUTTON3;
    } else if (in->IsPressed(0x8)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_BUTTON4;
    } else if (in->IsPressed(INPUT_ACCEL)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_ACCEL;
    } else if (in->IsPressed(INPUT_BRAKE)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_BRAKE;
    } else if (in->IsPressed(0x400)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_CANCEL;
    } else {
        g_dbgMenuRepeatTimer = 0;
    }
    return DBGMENU_KEY_NONE;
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
            m->callback(DBGMENU_MSG_DRAW, m->user, m->cursor, (unsigned char)(m == g_dbgMenuTop), 0);
        }
    }
}

static inline void DrawBorderFrame(int x, int y, int lines) {
    TextBuffer buf = { 0 };
    int col;
    int row;
    for (row = 0; row < lines; row++) {
        buf.Clear();
        col = 0;
        do {
            if (row == 0 || row == lines - 1) {
                if (col == 0 || col == 34) {
                    strncat(buf.text, "+", 1);
                } else {
                    strncat(buf.text, "-", 1);
                }
            } else {
                if (col == 0 || col == 34) {
                    strncat(buf.text, "|", 1);
                } else {
                    strncat(buf.text, " ", 1);
                }
            }
        } while (++col < 35);
        DbgConsole_Printf(x, y + row, buf.text);
    }
}
void Menu::Draw(int x, int y, unsigned char dim) {
    if (this->count == 0) {
        DrawBorderFrame(x, y, 4);
        DbgConsole_Printf(x + 22, y, "[0000/0000]");
        DbgConsole_Printf(x + 1, y + 1, this->title);
        DbgConsole_Printf(x + 2, y + 2, "None Item...");
    } else {
        unsigned int start = 0;
        int lines;
        lines = (this->count < 9 ? this->count : 9) + 3;
        DrawBorderFrame(x, y, lines);
        DbgConsole_Printf(x + 22, y, "[%04d/%04d]", this->cursor + 1, this->count);
        if (this->count > 9) {
            if (this->cursor < 4) {
                start = 0;
            } else if (this->cursor + 4 >= this->count) {
                start = this->count - 9;
            } else {
                start = this->cursor - 4;
            }
        }
        DbgConsole_Printf(x + 1, y + 1, this->title);
        int top;
        int i;
        MenuItem *item;
        item = this->head;
        top = y + 2;
        for (i = 0; i < this->count; i++) {
            if (item != 0) {
                if (i >= start && i < start + 9) {
                    if (i == this->cursor) {
                        if (g_dbgMenuBlinkTimer <= 15 || !dim) {
                            DbgConsole_Printf(x + 1, top + i - start, ">");
                        }
                    }
                    DbgConsole_Printf(x + 2, top + i - start, item->name);
                }
                item = item->next;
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
        callback(DBGMENU_MSG_CLOSE, user, cursor, 1, 0);
    }
    Clear();
}

void Menu::SetCallback(MenuCallback newCallback) {
    callback = newCallback;
}

void Menu::AddItem(const char *name) {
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
    if (count == 0) {
        head = it;
        tail = it;
    } else {
        tail->next = it;
        tail = it;
    }
    count++;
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

void Menu::DeleteChildren() {
    if (this->child != 0) {
        this->child->DeleteChildren();
        delete this->child;
        this->child = 0;
    }
}
