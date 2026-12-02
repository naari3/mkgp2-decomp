/*
 * GetEnemyParam @ 0x801DE73C (size 0x74).
 *
 * Lazy-init singleton getter for the global clEnemyParam slot table: on
 * first call it creates the 0x18-byte object (six slots, all -1) and
 * stores it in g_clEnemyParam (.sbss); it returns the slot array.
 *
 * The extab entry (a DELETEPOINTER cleanup with MemoryManager_TimedFree
 * over the constructor) is the compiler's for `new clEnemyParam` (global
 * operator new/delete are Alloc and MemoryManager_TimedFree).
 */
#include "game/types/size_t.h"

void *operator new(size_t size);
void operator delete(void *p);
extern "C" {
void DebugPrintf(const char *fmt, ...);
extern char lbl_803BD0D8[];
}

class clEnemyParam {
public:
    clEnemyParam() {
        DebugPrintf(lbl_803BD0D8);
        items[0] = -1;
        items[1] = -1;
        items[2] = -1;
        items[3] = -1;
        items[4] = -1;
        items[5] = -1;
    }
    int items[6];
};

extern "C" clEnemyParam *g_clEnemyParam;

extern "C" int *GetEnemyParam(void) {
    if (g_clEnemyParam == 0) {
        g_clEnemyParam = new clEnemyParam;
    }
    return g_clEnemyParam->items;
}
