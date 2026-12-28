/* Triforce pseudo-random seed setter. */
#include <dolphin.h>
#include "triforce/random.h"

extern u32 g_amRandSeed;

/* Restarts the sequence from seed. */
void AmRand_Seed(u32 seed) {
    g_amRandSeed = seed;
}

/* Triforce pseudo-random numbers (LCG). */

u32 g_amRandSeed = 1;

/* The usual C library LCG step (1103515245 n + 12345). */
static inline u32 Step(void) {
    g_amRandSeed = g_amRandSeed * 0x41C64E6D + 12345;
    return g_amRandSeed;
}

/* 32 random bits from three steps: 15 + 15 + 2 of their high halves. */
static inline u32 Next(void) {
    u32 a = Step() >> 16;
    u32 b = Step() >> 16;
    u32 c = Step() >> 16;
    return ((a & 0x7FFF) << 17) | ((b & 0x7FFF) << 2) | (c & 3);
}

/* A number from min to max, both included. */
static inline u32 RandRange(u32 min, u32 max) {
    u64 range = (u64)max - min + 1;
    u64 product = range * Next();
    product >>= 32;
    return (u32)product + min;
}

/* See RandRange. */
u32 AmRand_Range(u32 min, u32 max) {
    return RandRange(min, max);
}

/* TRUE with chance num / den. */
static inline BOOL SampleChance(u32 num, u16 den) {
    BOOL ret = FALSE;
    if (RandRange(0, 0x10000) < (num << 16) / den) {
        ret = TRUE;
    }
    return ret;
}

/* See SampleChance. */
BOOL AmRand_Chance(u32 num, u16 den) {
    return SampleChance(num, den);
}

