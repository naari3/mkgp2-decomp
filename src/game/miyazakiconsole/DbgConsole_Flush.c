extern char *g_dbgConsoleBuf;
extern unsigned int g_dbgConsoleCols;
extern unsigned int g_dbgConsoleRows;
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
