/*
 * ClRomTable_ClearPaths, 0x8003AD4C..0x8003ADFC: forgets the file name of
 * each of the 40 ClRomTable entries (.bss 0x80598678) without destroying
 * the roms (ClRomTable_PurgeAll, just before it, destroys them). The loop
 * is unrolled by the compiler into 40 stores. Its Ghidra name,
 * SoundChannels_ClearAll, and this file's name have nothing to do with
 * sound.
 */

#include "game/ClRomTable_PurgeAll.h"

void ClRomTable_ClearPaths(void) {
    int i;

    for (i = 0; i < 40; i++) g_clRomTable[i].path = (void *)0;
}
