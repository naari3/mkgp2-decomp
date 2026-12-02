#ifndef GAME_FLOWSCOPEDTIMER_H
#define GAME_FLOWSCOPEDTIMER_H

/* The profiler scope timer with its out-of-line destructor, the copy that
 * the other units' weak copies resolve to (FlowDispatcher_ScopedTimer.c).
 * Under -sym on its .text follows the including file's. Needs OSGetTick,
 * Profiler_RecordFrame and MemoryManager_TimedFree declared. */
class ScopedTimer {
public:
    ~ScopedTimer();
    static void operator delete(void *ptr) { MemoryManager_TimedFree(ptr); }

private:
    unsigned int m_startTick;
    int m_slot;
};

#pragma exceptions on
ScopedTimer::~ScopedTimer()
{
    Profiler_RecordFrame(m_slot, (float)(((OSGetTick() - m_startTick) << 3) /
        ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / 1000000.0f);
}
#pragma exceptions reset

#endif
