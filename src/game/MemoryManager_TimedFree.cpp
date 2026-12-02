
extern "C" unsigned int OSGetTick(void);
extern "C" void Profiler_RecordFrame(int slot, float value);
extern "C" void DebugPrintf(const char *fmt, ...);
extern "C" void OSFreeToHeap(void *heap, void *ptr);
extern "C" int snprintf(char *, unsigned long, const char *, ...);

extern "C" unsigned char lbl_806D0FA1;
extern "C" void *lbl_806CF010;
extern "C" char lbl_802E9DB0[];
extern "C" char lbl_802E9DD0[];

class ScopedTimer {
public:
    inline ScopedTimer(int slot)
    {
        m_slot = slot;
        m_startTick = OSGetTick();
    }

    inline ~ScopedTimer()
    {
        Profiler_RecordFrame(m_slot, (float)(((OSGetTick() - m_startTick) << 3) /
            ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / 1000000.0f);
    }

private:
    unsigned int m_startTick;
    int m_slot;
};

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

    OSFreeToHeap(lbl_806CF010, ptr);
}
