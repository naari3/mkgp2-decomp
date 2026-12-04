#ifndef GAME_TYPES_STOPWATCH_H
#define GAME_TYPES_STOPWATCH_H

/* A tick stopwatch (C++ only; the includer declares OSGetTick). ElapsedMs
 * converts the ticks since Start with the bus clock at 0x800000F8.
 *
 * The destructor is inline and empty. Sci2Card_BuildRetryReceiptLine.c
 * defines STOPWATCH_DTOR_EXTERN so that it emits no second copy with its
 * own exception table entry (its globals are stopwatches, registered for
 * destruction by its static initializer). */
class Stopwatch {
public:
    Stopwatch() {}
    void Start() { m_start = OSGetTick(); }
#ifdef STOPWATCH_DTOR_EXTERN
    ~Stopwatch();
#else
    ~Stopwatch() {}
#endif
    float ElapsedMs()
    {
        return (float)(((OSGetTick() - m_start) << 3) / ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / 1000000.0f;
    }

    unsigned int m_start;
};

#endif /* GAME_TYPES_STOPWATCH_H */
