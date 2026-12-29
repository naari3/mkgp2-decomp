/* The game's random numbers: rand() and the seed set at each race start
 * (Rand_SetSeedDebug, which the attract demo turns off while it plays), and
 * the cursor that hands the enemy karts their items in a fixed rotation
 * (ReplayRandCursor_*, reset with the seed). */
#include "libc/stdlib.h"
#include "game/Rand.h"
#include "game/Debug.h"
extern "C" void srand(unsigned int seed);

/* Rand_SetSeedDebug reseeds only while this is set (.sdata). */
unsigned char g_randSeedDebugEnable = 1;

unsigned int g_replayRandCursor;

void ReplayRandCursor_Reset() {
    g_replayRandCursor = 0;
}

/* The next index into a list of `count` items; the list itself and the last
 * argument are not used. */
int ReplayRandCursor_Advance(void *items, int count, int unused) {
    int result = g_replayRandCursor % count;
    ++g_replayRandCursor;
    return result;
}

extern "C" unsigned char RandSeedDebug_SetEnable(unsigned char enable) {
    unsigned char prev = g_randSeedDebugEnable;

    if (enable != prev) {
        g_randSeedDebugEnable = enable;
        DebugPrintf("***** SetRandSeedEnable( %d ) *****\n", enable);
    }
    return prev;
}

void Rand_SetSeedDebug(unsigned int seed) {
    if (g_randSeedDebugEnable != 0) {
        srand(seed);
        DebugPrintf("***** RandSeed( %d ) *****\n", seed);
    }
}

int Rand15() {
    return rand();
}
