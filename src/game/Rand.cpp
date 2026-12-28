/* ---- Rand.c ---- */
extern "C" int rand(void);
extern "C" void srand(unsigned int seed);
#include "game/Rand.h"
#include "game/Debug.h"

/* Rand_SetSeedDebug reseeds only while this is set (.sdata). */
unsigned char g_randSeedDebugEnable = 1;

int Rand15(void) {
    return rand();
}

void Rand_SetSeedDebug(unsigned int seed) {
    if (g_randSeedDebugEnable != 0) {
        srand(seed);
        DebugPrintf("***** RandSeed( %d ) *****\n", seed);
    }
}

/* ---- RandSeedDebug_SetEnable ---- */
extern unsigned char g_randSeedDebugEnable;

extern "C" unsigned char RandSeedDebug_SetEnable(unsigned char enable) {
    unsigned char prev = g_randSeedDebugEnable;

    if (enable != prev) {
        g_randSeedDebugEnable = enable;
        DebugPrintf("***** SetRandSeedEnable( %d ) *****\n", enable);
    }
    return prev;
}

/* ---- ReplayRandCursor_Reset ---- */
unsigned int g_replayRandCursor;

/* The next index into a list of `count` items; the list itself and the last
 * argument are not used. */
int ReplayRandCursor_Advance(void *items, int count, int unused) {
    int result = g_replayRandCursor % count;
    ++g_replayRandCursor;
    return result;
}

void ReplayRandCursor_Reset(void) {
    g_replayRandCursor = 0;
}
