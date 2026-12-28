/*
 * ClRomTable_PurgeAll, 0x8003AC84..0x8003AD4C: force-destroys every rom in
 * the 40-entry ClRomTable (.bss 0x80598678) and returns how many slots were
 * in use.
 */

#include "game/ClRomTable_PurgeAll.h"
#include "game/types/ClRomEntry.h"
#include "game/types/clRom.h"

#include "libc/string.h"
extern "C" {
ClRomEntry g_clRomTable[40];

/* libc/string.h needs MSL's <stddef.h>, which is not on the game units' include path */
}

static inline ClRomEntry *ClRomTable_Find(const char *path) {
    for (int j = 0; j < 40; j++) {
        if (g_clRomTable[j].path != 0 && strcmp(g_clRomTable[j].path, path) == 0) {
            return &g_clRomTable[j];
        }
    }
    return 0;
}

static inline void ClRomTable_Remove(const char *path) {
    ClRomEntry *found = ClRomTable_Find(path);
    if (found != 0) {
        delete found->rom;
        found->rom = 0;
        found->path = 0;
    }
}

extern "C" int ClRomTable_PurgeAll(void)
{
    int count = 0;
    for (int i = 0; i < 40; i++) {
        if (g_clRomTable[i].path != 0) {
            ClRomTable_Remove(g_clRomTable[i].path);
            count++;
        }
    }
    return count;
}
