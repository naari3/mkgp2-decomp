/*
 * SoundChannels @ 0x8003AD4C.
 *
 * Single function in this TU: SoundChannels_ClearAll (size 0xB0).
 * No extab / extabindex (singleton bundle, extab_group_size=1).
 *
 * Iterates the 40-entry global ClRomTable at .bss:0x80598678 and nulls the
 * `path` slot of each entry. Target asm is fully unrolled -- 40 stw at
 * offsets 0x4 + n*8 from r3 (base loaded via lis/subi, NOT sda21, so the
 * symbol must live outside the sda window). Source mirrors that shape:
 * a struct with stride 8 where `.path` sits at +0x4 and 40 explicit
 * assignments.
 *
 * Underlying struct beyond `.path` is unknown; declared as a single u32
 * pad at +0x00 just to fix the 8-byte stride.
 */

#include "game/ClRomTable_PurgeAll.h"

void SoundChannels_ClearAll(void) {
    int i;

    for (i = 0; i < 40; i++) g_clRomTable[i].path = (void *)0;
}
