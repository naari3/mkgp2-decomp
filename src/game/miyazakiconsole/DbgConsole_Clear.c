extern char *g_dbgConsoleBuf;
extern unsigned int g_dbgConsoleCols;
extern unsigned int g_dbgConsoleRows;
extern void *memset(void *, int, unsigned long);

void DbgConsole_Clear(void) {
    if (g_dbgConsoleBuf != 0) {
        memset(g_dbgConsoleBuf, ' ', g_dbgConsoleCols * g_dbgConsoleRows);
    }
}
