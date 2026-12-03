#ifndef GAME_TYPES_SCOPEDTIMER_H
#define GAME_TYPES_SCOPEDTIMER_H

/* Profiles the enclosing block: records the elapsed time in milliseconds
 * into profiler slot `slot` when it goes out of scope.
 * SCOPEDTIMER_DIVISOR: a unit whose 1e+06f sits in another unit's .sdata2
 * pool (its own pool was split off as autodata) names that constant. */
#ifndef SCOPEDTIMER_DIVISOR
#define SCOPEDTIMER_DIVISOR 1e+06f
#endif

extern "C" {
unsigned long OSGetTick(void);
void Profiler_RecordFrame(int slot, float ms);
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
                ((*(unsigned int *)0x800000F8 / 4) / 125000)) / SCOPEDTIMER_DIVISOR);
    }

private:
    unsigned int m_startTick;
    int m_slot;
};

#endif /* GAME_TYPES_SCOPEDTIMER_H */
