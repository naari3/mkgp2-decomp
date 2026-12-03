#ifndef GAME_HEAPSTATSDTORS_H
#define GAME_HEAPSTATSDTORS_H
/* dtor_8002F910 / dtor_8002F978, defined in a header in the original:
 * HeapStats.c (-sym on) generates them first and places them after its
 * own functions. */
extern "C" void *dtor_8002F910(void *self, short flag)
{
    if (self) {
        if (g_displayContext == 0) {
            DisplayContext_Dtor(g_displayContext, 1);
            g_displayContext = 0;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void *dtor_8002F978(void *self, short flag)
{
    if (self && flag > 0) {
        MemoryManager_TimedFree(self);
    }
    return self;
}
#endif
