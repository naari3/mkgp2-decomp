/* ---- Rand.c ---- */
extern unsigned short rand(void);
extern void srand(int seed);
extern void DebugPrintf(const char *fmt, ...);

/* Rand_SetSeedDebug reseeds only while this is set (.sdata). */
unsigned char g_randSeedDebugEnable = 1;
const char lbl_80321178[] = "***** RandSeed( %d ) *****\n";
const char lbl_80321194[] = "***** SetRandSeedEnable( %d ) *****\n";

#pragma exceptions on
unsigned short Rand15(void) {
    return rand();
}

void Rand_SetSeedDebug(int seed) {
    if (g_randSeedDebugEnable != 0) {
        srand(seed);
        DebugPrintf(lbl_80321178, seed);
    }
}

/* ---- RandSeedDebug_SetEnable.c ---- */
extern unsigned char g_randSeedDebugEnable;
extern void DebugPrintf(const char *, ...);

unsigned char RandSeedDebug_SetEnable(unsigned char enable) {
    unsigned char prev = g_randSeedDebugEnable;

    if (enable != prev) {
        g_randSeedDebugEnable = enable;
        DebugPrintf(lbl_80321194, enable);
    }
    return prev;
}

/* ---- ReplayRandCursor.c ---- */
#pragma push
#pragma exceptions off
extern unsigned int g_replayRandCursor;

unsigned int ReplayRandCursor_Advance(void* self, unsigned int bound) {
    unsigned int result = g_replayRandCursor % bound;
    ++g_replayRandCursor;
    return result;
}

void ReplayRandCursor_Reset(void* self) {
    g_replayRandCursor = 0;
}
#pragma pop
