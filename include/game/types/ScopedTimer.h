#ifndef GAME_TYPES_SCOPEDTIMER_H
#define GAME_TYPES_SCOPEDTIMER_H

#include "game/types/MetricSlot.h"

/* Profiles the enclosing block: adds the elapsed time in seconds to
 * profiler slot `slot` (a MetricId) when it goes out of scope. */
extern "C" {
unsigned long OSGetTick(void);
void Profiler_RecordFrame(int slot, float seconds);
}

class ScopedTimer {
public:
    ScopedTimer(int slot) {
        m_slot = slot;
        m_startTick = OSGetTick();
    }
    ~ScopedTimer() {
        Profiler_RecordFrame(m_slot,
            (float)(((OSGetTick() - m_startTick) * 8) /
                ((*(unsigned int *)0x800000F8 / 4) / 125000)) / 1000000.0f);
    }

private:
    unsigned int m_startTick;
    int m_slot;
};

#endif /* GAME_TYPES_SCOPEDTIMER_H */
