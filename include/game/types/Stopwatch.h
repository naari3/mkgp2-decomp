#ifndef GAME_TYPES_STOPWATCH_H
#define GAME_TYPES_STOPWATCH_H

#include "dolphin/os/OSTime.h"

/* A tick stopwatch (C++ only; the includer declares OSGetTick).
 * ElapsedSeconds converts the ticks since Start with the bus clock at
 * 0x800000F8, as OSTicksToMicroseconds / 1e6 does, but reads the clock
 * through a volatile pointer. */
class Stopwatch {
public:
    Stopwatch() {}
    void Start() { m_start = OSGetTick(); }
    ~Stopwatch() {}
    float ElapsedSeconds()
    {
        return (float)(((OSGetTick() - m_start) << 3) / ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / 1000000.0f;
    }

    unsigned int m_start;
};

#endif /* GAME_TYPES_STOPWATCH_H */
