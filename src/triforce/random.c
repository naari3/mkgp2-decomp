/* Triforce pseudo-random seed setter. */
#include <dolphin.h>

extern u32 g_amRandSeed;

void AmRand_Seed(u32 seed) {
    g_amRandSeed = seed;
}
