/* Out-of-line timer helpers of SpriteHandle.cpp. Included at two places
 * (SH_LIST_PART 0 and 1) so that each lands in its generation slot; under -sym on
 * they share this file's .text section after the main file's. */
#if SH_LIST_PART == 0
/* The profile accumulator. Its destructor is not inlined into the exception
 * tables, so the weak out-of-line copy (0x80122068) is generated after the
 * first function that uses the class and lands in this file's section. */
class AccumTimer {
public:
    inline AccumTimer(int slot) {
        m_slot = slot;
        m_startTick = OSGetTick();
    }
    inline ~AccumTimer() {
        g_spriteProfileTimes[m_slot] += (float)(((OSGetTick() - m_startTick) * 8) /
            ((*(unsigned int *)0x800000F8 / 4) / 125000)) / 16666.666f;
    }

private:
    volatile int m_slot;
    unsigned int m_startTick;
};

#elif SH_LIST_PART == 1

extern "C" void *EffectSlot_dtor(void *self, short flag) {
    if (self != 0) {
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

#endif
