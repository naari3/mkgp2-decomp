/* miyazakiconsole.cpp (the name its OSPanic reports), 0x8017FF10..0x801801CC:
 * Miyazaki's debug console, a character grid that DbgMenu prints into and
 * that is flushed to the overlay text each frame. */

#include "game/types/va_list.h"
#include "game/types/Sci2Card.h"

extern "C" {

unsigned int g_dbgConsoleCols = 50;
unsigned int g_dbgConsoleRows = 30;
char g_dbgConsolePrintBuf[0x100];
char *g_dbgConsoleBuf;
/* MSL's <stdio.h> is not on the game units' include path */
extern int vsprintf(char *buf, const char *fmt, va_list ap);
#include "game/Debug.h"

/* MSL's <string.h> is not on the game units' include path */
extern char *strncat(char *, const char *, unsigned long);
#include "game/Profiler.h"
#include "sysdolphin/baselib/memory.h"

/* Under the unit's -inline deferred the functions are generated last
 * to first: Printf, Flush, Clear, Free, Init in .text. */

void DbgConsole_Clear(void);
/* The debug console: a grid of g_dbgConsoleCols x g_dbgConsoleRows
 * characters, drawn with the overlay text by DbgConsole_Flush. Init makes the
 * grid once and blanks it. */
void DbgConsole_Init(void) {
    if (g_dbgConsoleBuf == 0) {
        g_dbgConsoleBuf = (char *)HSD_MemAlloc(g_dbgConsoleCols * g_dbgConsoleRows);
    }
    DbgConsole_Clear();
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

/* Draws the grid, one overlay text row a line. */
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

/* Writes n characters at column x of row, clipped to the grid. It never moves
 * on in s, so the row gets n copies of the first character. */
static inline void Console_PutRow(char *row, int x, const char *s, int n) {
    int i;
    const char *p = s;
    for (i = 0; i < n; i++) {
        int c = i + x;
        if (c >= 0 && (unsigned int)c < g_dbgConsoleCols) {
            row[c] = *p;
        }
        p++;
    }
}

/* printf into the grid at (x, y); characters outside the grid are clipped. */
void DbgConsole_Printf(int x, int y, const char *fmt, ...) {
    va_list ap;
    int n;
    if (g_dbgConsoleBuf == 0) {
        return;
    }
    if (y < 0 || (unsigned int)y >= g_dbgConsoleRows) {
        return;
    }
    va_start(ap, fmt);
    n = vsprintf(g_dbgConsolePrintBuf, fmt, ap);
    if (n >= 0x100) {
        OSPanic("miyazakiconsole.cpp", 0x4c, "buffer over!!\n");
    }
    Console_PutRow(g_dbgConsoleBuf + y * g_dbgConsoleCols, x, g_dbgConsolePrintBuf, n);
}
}
