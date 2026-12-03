#ifndef GAME_FLOWSCOPEDTIMER_H
#define GAME_FLOWSCOPEDTIMER_H

/* The profiler scope timer with its out-of-line destructor, the copy that
 * the other units' weak copies resolve to (emitted by game/FlowDispatcher.cpp, where it is inline).
 * Under -sym on its .text follows the including file's. Needs OSGetTick,
 * Profiler_RecordFrame and MemoryManager_TimedFree declared. */
#define SCOPEDTIMER_OUTOFLINE_DTOR
#include "game/types/ScopedTimer.h"

#pragma exceptions on
ScopedTimer::~ScopedTimer()
{
    Profiler_RecordFrame(m_slot, (float)(((OSGetTick() - m_startTick) << 3) /
        ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / 1000000.0f);
}
#pragma exceptions reset

#endif
