extern char *g_dbgConsoleBuf;
extern unsigned int g_dbgConsoleCols;
extern unsigned int g_dbgConsoleRows;
extern void *memset(void *, int, unsigned long);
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
