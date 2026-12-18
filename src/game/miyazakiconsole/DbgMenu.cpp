#define MENU_DTOR_OUTLINE
#include "game/miyazakiconsole/miyazakiconsole.h"
#include "game/miyazakiconsole/console_draw_private.h"

/* Debug menu stack (Miyazaki's console): a chain of menus from the root to
 * the top one, plus one optional popup.
 * Built with deferred inlining, which emits the functions in reverse source
 * order: the file reads from DbgMenu_Push down to DbgMenu_DeleteChildren. */

#include "game/types/clInputInterface.h"

extern "C" {
extern Menu *g_dbgMenuRoot;
extern Menu *g_dbgMenuTop;
extern Menu *g_dbgMenuPopup;
extern unsigned char g_dbgMenuPopupAtCursor;
extern unsigned char g_dbgMenuActive;
extern int g_dbgMenuBlinkTimer;
extern unsigned int g_dbgMenuRepeatTimer;
extern int g_dbgMenuX;
extern int g_dbgMenuY;
extern const TextBuffer lbl_80376E38;
char *strncat(char *, const char *, unsigned long);
void DbgConsole_Printf(int, int, const char *, ...);
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);

void DbgMenu_DeleteChildren(Menu *m);
void DbgMenu_Draw(Menu *m, int x, int y, unsigned char dim);
unsigned int DbgMenu_ReadInput(Menu *m);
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
        DbgMenu_DeleteChildren(g_dbgMenuRoot);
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
        DbgMenu_DeleteChildren(g_dbgMenuRoot);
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
            switch (DbgMenu_ReadInput(g_dbgMenuPopup)) {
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
        unsigned int key = DbgMenu_ReadInput(g_dbgMenuTop);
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

extern "C" unsigned int DbgMenu_ReadInput(Menu *m) {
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
        if (m->count != 0) {
            if (m->cursor != 0) {
                m->cursor--;
            } else {
                m->cursor = m->count - 1;
            }
            g_dbgMenuBlinkTimer = 0;
            g_dbgMenuRepeatTimer = 0;
            return 7;
        }
    } else if (in->IsHeld(0x40)) {
        if (m->count != 0 && REPEAT()) {
            if (m->cursor != 0) {
                m->cursor--;
            } else {
                m->cursor = m->count - 1;
            }
            g_dbgMenuBlinkTimer = 0;
            return 7;
        }
    } else if (in->IsPressed(0x80)) {
        if (m->count != 0) {
            if (m->cursor < m->count - 1) {
                m->cursor++;
            } else {
                m->cursor = 0;
            }
            g_dbgMenuBlinkTimer = 0;
            g_dbgMenuRepeatTimer = 0;
            return 8;
        }
    } else if (in->IsHeld(0x80)) {
        if (m->count != 0 && REPEAT()) {
            if (m->cursor < m->count - 1) {
                m->cursor++;
            } else {
                m->cursor = 0;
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
            DbgMenu_Draw(g_dbgMenuTop, g_dbgMenuX, g_dbgMenuY, 0);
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
                DbgMenu_Draw(g_dbgMenuPopup, g_dbgMenuX + 2, g_dbgMenuY + line + 3, 1);
            } else {
                DbgMenu_Draw(g_dbgMenuPopup, g_dbgMenuX + 2, g_dbgMenuY + 2, 1);
            }
        } else {
            DbgMenu_Draw(g_dbgMenuTop, g_dbgMenuX, g_dbgMenuY, 1);
        }
    }
    for (m = g_dbgMenuRoot; m != 0; m = m->child) {
        if (m->callback != 0) {
            m->callback(4, m->user, m->cursor, (unsigned char)(m == g_dbgMenuTop), 0);
        }
    }
}

#pragma push
#pragma use_lmw_stmw on
static inline void DrawBorderFrame(TextBuffer &buf, int x, int y, int lines) {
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
extern "C" void DbgMenu_Draw(Menu *m, int x, int y, unsigned char dim) {
    const char *strings = lbl_80376E38.text;
    if (m->count == 0) {
        TextBuffer buf = lbl_80376E38;
        DrawBorderFrame(buf, x, y, 4);
        DbgConsole_Printf(x+22, y, strings+0x100);
        DbgConsole_Printf(x+1, y+1, m->title);
        DbgConsole_Printf(x+2, y+2, strings+0x10c);
    } else {
        unsigned int start = 0;
        int lines;
        lines = (m->count < 9 ? m->count : 9) + 3;
        TextBuffer buf = *(const TextBuffer *)strings;
        DrawBorderFrame(buf, x, y, lines);
        DbgConsole_Printf(x+22, y, strings+0x11c, m->cursor+1, m->count);
        if (m->count > 9) {
            if (m->cursor < 4) start=0;
            else if (m->cursor+4 >= m->count) start=m->count-9;
            else start=m->cursor-4;
        }
        DbgConsole_Printf(x+1, y+1, m->title);
        int top;
        int i;
        MenuItem *item;
        item=m->head;
        top=y+2;
        for (i=0; i<m->count; i++) {
            if (item != 0) {
                if (i>=start && i<start+9) {
                    if (i==m->cursor) {
                        if (g_dbgMenuBlinkTimer<=15 || !dim) DbgConsole_Printf(x+1, top+i-start, ">");
                    }
                    DbgConsole_Printf(x+2, top+i-start, item->name);
                }
                item=item->next;
            }
        }
    }
}
#pragma pop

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
#pragma use_lmw_stmw on
extern "C" void DbgMenu_DeleteChildren(Menu *m) {
    if (m->child != 0) {
        DbgMenu_DeleteChildren(m->child);
        delete m->child;
        m->child = 0;
    }
}
#pragma pop

/* ---- DbgConsole.cpp ---- */
/* 0x8017FF10: printf into the debug console's character grid at (x, y).
 * Characters outside the grid are clipped. */

#include "game/types/va_list.h"

extern "C" {

extern char *g_dbgConsoleBuf;
extern unsigned int g_dbgConsoleCols;
extern unsigned int g_dbgConsoleRows;
extern char g_dbgConsolePrintBuf[0x100];
extern const char lbl_80376E10[];
extern const char lbl_80376E24[];
extern int vsprintf(char *buf, const char *fmt, va_list ap);
extern void OSPanic(const char *file, int line, const char *msg, ...);

extern char *strncat(char *, const char *, unsigned long);
extern void OverlayText(int, int, int, const char *, ...);
extern void *memset(void *, int, unsigned long);
extern void HSD_Free(void *);
extern void *HSD_MemAlloc(unsigned long);

/* Under the unit's -inline deferred the functions are generated last
 * to first: Printf, Flush, Clear, Free, Init in .text. */

static inline void Clear(void) {
    if (g_dbgConsoleBuf != 0) {
        memset(g_dbgConsoleBuf, ' ', g_dbgConsoleCols * g_dbgConsoleRows);
    }
}

void DbgConsole_Init(void) {
    if (g_dbgConsoleBuf == 0) {
        g_dbgConsoleBuf = (char *)HSD_MemAlloc(g_dbgConsoleCols * g_dbgConsoleRows);
    }
    Clear();
}

void DbgConsole_Free(void) {
    if (g_dbgConsoleBuf != 0) {
        HSD_Free(g_dbgConsoleBuf);
        g_dbgConsoleBuf = 0;
    }
}

void DbgConsole_Clear(void) {
    if (g_dbgConsoleBuf != 0) {
        memset(g_dbgConsoleBuf, ' ', g_dbgConsoleCols * g_dbgConsoleRows);
    }
}

void DbgConsole_Flush(void) {
    unsigned int x;
    unsigned int y;
    char line[256];
    if (g_dbgConsoleBuf == 0) {
        return;
    }
    for (y = 0; y < g_dbgConsoleRows; y++) {
        line[0] = 0;
        for (x = 0; x < g_dbgConsoleCols; x++) {
            strncat(line, &g_dbgConsoleBuf[y * g_dbgConsoleCols + x], 1);
        }
        OverlayText(1, 0, y, line);
    }
}

static inline void Console_PutRow(char *row, int x, const char *s, int n) {
    int i;
    const char *p = s;
    for (i = 0; i < n; i++) {
        int c = i + x;
        if (c >= 0 && (unsigned int)c < g_dbgConsoleCols) row[c] = *p;
        p++;
    }
}

void DbgConsole_Printf(int x, int y, const char *fmt, ...) {
    va_list ap;
    int n;
    if (g_dbgConsoleBuf == 0) return;
    if (y < 0 || (unsigned int)y >= g_dbgConsoleRows) return;
    va_start(ap, fmt);
    n = vsprintf(g_dbgConsolePrintBuf, fmt, ap);
    if (n >= 0x100) OSPanic(lbl_80376E10, 0x4c, lbl_80376E24);
    Console_PutRow(g_dbgConsoleBuf + y * g_dbgConsoleCols, x, g_dbgConsolePrintBuf, n);
}

}
