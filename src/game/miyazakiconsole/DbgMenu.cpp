/* 0x801801CC..0x80181790. Debug menu stack (Miyazaki's console): a chain of
 * menus from the root to the top one, plus one optional popup.
 * Built with deferred inlining, which emits the functions in reverse source
 * order: the file reads from DbgMenu_Push down to Menu::DeleteChildren. */
#include "game/miyazakiconsole/miyazakiconsole.h"
#include "game/miyazakiconsole/DbgMenu.h"

#include "game/types/clInputInterface.h"
#include "game/InputButtons.h"
#include "game/InputMgr.h"

struct TextBuffer { char text[256]; void Clear() { text[0]=0; } };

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

}

/* Opens a menu called name on top of the current one (as the root when none
 * is open). */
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

/* Closes the popup and the top menu, going back to its parent; at the
 * root it frees the whole menu. */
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

/* Closes the popup and frees every open menu. */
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
void Menu::CursorUp() {
    if (cursor != 0) {
        cursor--;
    } else {
        cursor = count - 1;
    }
}

void Menu::CursorDown() {
    if (cursor < count - 1) {
        cursor++;
    } else {
        cursor = 0;
    }
}

#define REPEAT() (++g_dbgMenuRepeatTimer > 15 && g_dbgMenuRepeatTimer % 5 == 0)

/* One key a frame, in this order: steering left / right, then INPUT_UP /
 * INPUT_DOWN, which also move the cursor (wrapping); these four repeat
 * while held (every 5th frame from the 20th). INPUT_DECIDE, INPUT_BUTTON2
 * to 4, the pedals and the cancel button count only when pressed. A key restarts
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
    } else if (in->IsPressed(INPUT_UP)) {
        if (count != 0) {
            CursorUp();
            g_dbgMenuBlinkTimer = 0;
            g_dbgMenuRepeatTimer = 0;
            return DBGMENU_KEY_UP;
        }
    } else if (in->IsHeld(INPUT_UP)) {
        if (count != 0 && REPEAT()) {
            CursorUp();
            g_dbgMenuBlinkTimer = 0;
            return DBGMENU_KEY_UP;
        }
    } else if (in->IsPressed(INPUT_DOWN)) {
        if (count != 0) {
            CursorDown();
            g_dbgMenuBlinkTimer = 0;
            g_dbgMenuRepeatTimer = 0;
            return DBGMENU_KEY_DOWN;
        }
    } else if (in->IsHeld(INPUT_DOWN)) {
        if (count != 0 && REPEAT()) {
            CursorDown();
            g_dbgMenuBlinkTimer = 0;
            return DBGMENU_KEY_DOWN;
        }
    } else if (in->IsPressed(INPUT_DECIDE)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_DECIDE;
    } else if (in->IsPressed(INPUT_BUTTON2)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_BUTTON2;
    } else if (in->IsPressed(INPUT_BUTTON3)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_BUTTON3;
    } else if (in->IsPressed(INPUT_BUTTON4)) {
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
    } else if (in->IsPressed(INPUT_CANCEL)) {
        g_dbgMenuBlinkTimer = 0;
        g_dbgMenuRepeatTimer = 0;
        return DBGMENU_KEY_CANCEL;
    } else {
        g_dbgMenuRepeatTimer = 0;
    }
    return DBGMENU_KEY_NONE;
}

/* Draws the top menu (dimmed under a popup) and the popup, beside the
 * cursor line or at the top, then lets each open menu's callback draw. */
extern "C" void DbgMenu_DrawAll(void) {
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
                /* Original slip: Menu::Draw scrolls to the end from
                 * cursor + 4 >= count, this from cursor > n - 4, so on the
                 * fourth line from the end the popup stands one line above
                 * the cursor (original_bugs.md). */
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
    for (Menu *m = g_dbgMenuRoot; m != 0; m = m->child) {
        if (m->callback != 0) {
            m->callback(DBGMENU_MSG_DRAW, m->user, m->cursor, (unsigned char)(m == g_dbgMenuTop), 0);
        }
    }
}

/* A 35 column text frame of lines rows: + at the corners, - and | on the
 * edges. */
static void DrawBorderFrame(int x, int y, int lines) {
    TextBuffer buf = { 0 };
    int col;
    for (int row = 0; row < lines; row++) {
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
/* Draws the menu in a frame: the title, [cursor/count] and up to nine
 * items, scrolled to keep the cursor in the middle, with a > on the cursor
 * (blinking when dim). */
void Menu::Draw(int x, int y, unsigned char dim) {
    if (count == 0) {
        DrawBorderFrame(x, y, 4);
        DbgConsole_Printf(x + 22, y, "[0000/0000]");
        DbgConsole_Printf(x + 1, y + 1, title);
        DbgConsole_Printf(x + 2, y + 2, "None Item...");
    } else {
        unsigned int start = 0;
        int lines = (count < 9 ? count : 9) + 3;
        DrawBorderFrame(x, y, lines);
        DbgConsole_Printf(x + 22, y, "[%04d/%04d]", cursor + 1, count);
        if (count > 9) {
            if (cursor < 4) {
                start = 0;
            } else if (cursor + 4 >= count) {
                start = count - 9;
            } else {
                start = cursor - 4;
            }
        }
        DbgConsole_Printf(x + 1, y + 1, title);
        int top;
        int i;
        MenuItem *item = head;
        top = y + 2;
        for (i = 0; i < count; i++) {
            if (item != 0) {
                if (i >= start && i < start + 9) {
                    if (i == cursor) {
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

/* Replaces the popup with a new one called name, placed at the cursor when
 * atCursor; 0 when no menu is open. */
extern "C" Menu *DbgMenu_OpenPopup(const char *name, unsigned char atCursor) {
    if (g_dbgMenuRoot == 0) {
        return 0;
    }
    if (g_dbgMenuPopup != 0) {
        delete g_dbgMenuPopup;
        g_dbgMenuPopup = 0;
    }
    g_dbgMenuPopup = new Menu(name);
    g_dbgMenuPopupAtCursor = atCursor;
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

/* Appends an item, its name cut to 32 characters. */
void Menu::AddItem(const char *name) {
    MenuItem *it = new MenuItem;
    if (it == 0) {
        return;
    }
    unsigned long i = 0;
    if (name != 0) {
        unsigned long len = strlen(name);
        for (i = 0; i < len && i < 32; i++) {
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

/* Frees the items; the cursor goes back to the top. */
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
    if (child != 0) {
        child->DeleteChildren();
        delete child;
        child = 0;
    }
}
