extern char *g_dbgConsoleBuf;
extern void HSD_Free(void *);

void DbgConsole_Free(void) {
    if (g_dbgConsoleBuf != 0) {
        HSD_Free(g_dbgConsoleBuf);
        g_dbgConsoleBuf = 0;
    }
}
