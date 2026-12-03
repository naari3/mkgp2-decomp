
extern "C" void DebugPrintf(const char *fmt, ...);
extern "C" void OSFreeToHeap(void *heap, void *ptr);
extern "C" int snprintf(char *, unsigned long, const char *, ...);

extern "C" unsigned char lbl_806D0FA1;
extern "C" void *__OSCurrHeap;
extern "C" char lbl_802E9DB0[];
extern "C" char lbl_802E9DD0[];

#include "game/types/ScopedTimer.h"

extern "C" void MemoryManager_TimedFree(void *ptr) throw()
{
    ScopedTimer timer(0x13);

    char buf[0x200];

    if (lbl_806D0FA1 == 0) {
        snprintf(buf, 0x200, lbl_802E9DD0);
        DebugPrintf(buf);
        DebugPrintf(lbl_802E9DB0);
        for (;;) {}
    }

    if (ptr == 0) {
        return;
    }

    OSFreeToHeap(__OSCurrHeap, ptr);
}
