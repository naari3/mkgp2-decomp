#ifndef GAME_TYPES_ACCUMTIMER_H
#define GAME_TYPES_ACCUMTIMER_H

#include <dolphin/os/OSTime.h>

extern "C" float g_spriteProfileTimes[8]; /* AccumTimer.cpp */

/* Adds the time from its construction to its destruction to a profile slot, in
 * frames. Only SpriteHandle.cpp uses it. */
class AccumTimer {
public:
    inline AccumTimer(int slot) {
        m_slot = slot;
        m_startTick = OSGetTick();
    }
    inline ~AccumTimer() {
        g_spriteProfileTimes[m_slot] += (float)OSTicksToMicroseconds(OSGetTick() - m_startTick) / 16666.666f;
    }

private:
    volatile int m_slot;
    unsigned int m_startTick;
};

#endif /* GAME_TYPES_ACCUMTIMER_H */
