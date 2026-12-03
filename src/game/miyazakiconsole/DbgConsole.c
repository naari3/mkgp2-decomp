/* 0x8017FF10: printf into the debug console's character grid at (x, y).
 * Characters outside the grid are clipped. */

#ifdef __MWERKS__
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;

#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#else
#include <stdarg.h>
#endif

extern char *g_dbgConsoleBuf;
extern unsigned int g_dbgConsoleCols;
extern unsigned int g_dbgConsoleRows;
extern char lbl_80677D18[0x100];
extern const char lbl_80376E10[];
extern const char lbl_80376E24[];
extern int vsprintf(char *buf, const char *fmt, va_list ap);
extern void OSPanic(const char *file, int line, const char *msg, ...);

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
    n = vsprintf(lbl_80677D18, fmt, ap);
    if (n >= 0x100) OSPanic(lbl_80376E10, 0x4c, lbl_80376E24);
    Console_PutRow(g_dbgConsoleBuf + y * g_dbgConsoleCols, x, lbl_80677D18, n);
}

extern char *strncat(char *, const char *, unsigned long);
extern void OverlayText(int, int, int, const char *, ...);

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

extern void *memset(void *, int, unsigned long);

void DbgConsole_Clear(void) {
    if (g_dbgConsoleBuf != 0) {
        memset(g_dbgConsoleBuf, ' ', g_dbgConsoleCols * g_dbgConsoleRows);
    }
}

extern void HSD_Free(void *);

void DbgConsole_Free(void) {
    if (g_dbgConsoleBuf != 0) {
        HSD_Free(g_dbgConsoleBuf);
        g_dbgConsoleBuf = 0;
    }
}

extern void *HSD_MemAlloc(unsigned long);

static inline void Clear(void) {
    if (g_dbgConsoleBuf != 0) {
        memset(g_dbgConsoleBuf, ' ', g_dbgConsoleCols * g_dbgConsoleRows);
    }
}

void DbgConsole_Init(void) {
    if (g_dbgConsoleBuf == 0) {
        g_dbgConsoleBuf = HSD_MemAlloc(g_dbgConsoleCols * g_dbgConsoleRows);
    }
    Clear();
}

