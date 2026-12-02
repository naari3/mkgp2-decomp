extern "C" {
extern char lbl_803BD0A8[];
void DebugPrintf(const char *fmt, ...);
}

struct AISingleton {
    unsigned char dummy;

    AISingleton() {
        DebugPrintf(lbl_803BD0A8);
    }
};

extern "C" AISingleton *g_enemyParam4Player;

extern "C" AISingleton *clEnemyParam4Player_Get(void) {
    if (g_enemyParam4Player == 0) {
        g_enemyParam4Player = new AISingleton;
    }
    return g_enemyParam4Player;
}
