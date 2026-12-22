/* miyazakiconsole.cpp (the name its OSPanic reports): Miyazaki's debug
 * console, a character grid that DbgMenu prints into and that is flushed to
 * the overlay text each frame. */
/* 0x8017FF10: printf into the debug console's character grid at (x, y).
 * Characters outside the grid are clipped. */

#include "game/types/va_list.h"

extern "C" {

unsigned int g_dbgConsoleCols = 50;
unsigned int g_dbgConsoleRows = 30;
char g_dbgConsolePrintBuf[0x100];
char *g_dbgConsoleBuf;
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
    if (n >= 0x100) OSPanic("miyazakiconsole.cpp", 0x4c, "buffer over!!\n");
    Console_PutRow(g_dbgConsoleBuf + y * g_dbgConsoleCols, x, g_dbgConsolePrintBuf, n);
}

}
