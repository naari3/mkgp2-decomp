#ifndef GAME_TYPES_CLCOUNTERS_H
#define GAME_TYPES_CLCOUNTERS_H

extern "C" void MemoryManager_TimedFree(void *p);

/*
 * The frame counters of the menu and flow tasks: clCounterInterface (a
 * duration and the frames run so far) and its float / int tweens
 * (clFloatCounter: Tween_Set / Tween_GetValue).
 *
 * The destructors and a `_key2` slot are declared out of line so that the
 * units including this emit no tables; the tables and weak copies come
 * from the units that construct them. Knobs:
 *   GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE  clFloatCounter() declared only;
 *   GAME_FLOWFADERI_CTOR_OUT_OF_LINE          clIntCounter() declared only;
 *   CLCOUNTERS_INLINE_BASE_DTOR               ~clCounterInterface() inline;
 *   CLINTCOUNTER_DTOR_KEY                     ~clIntCounter() is the key
 *       function instead of _key2 (game/clEzMenu.cpp defines it).
 * The base class is types/clCounterInterface.h. game/NamCamCounters.h and
 * types/clFloatCounter.h are still separate variants with inline
 * destructors: their units build with -sym on, which files each weak
 * destructor's .text under the header that defines it.
 */
#include "game/types/clCounterInterface.h"

/* Fade helper variant with three floats (vtable __vt__14clFloatCounter). */
struct clFloatCounter : clCounterInterface {
    float x;
    float y;
    float z;
    clFloatCounter(float v) : x(v), y(v), z(v) {}
#ifdef GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
    clFloatCounter();
#else
    clFloatCounter() : x(0.0f), y(0.0f), z(0.0f) {}
#endif
    virtual void _key2();
    float Value();                       /* Tween_GetValue */
    void Set(float from, float to, short dur); /* Tween_Set */
};

struct clIntCounter : clCounterInterface {
    int x;
    int y;
    int z;
#ifdef GAME_FLOWFADERI_CTOR_OUT_OF_LINE
    clIntCounter();                        /* FlowFaderI_ctor */
#else
    clIntCounter() : x(0), y(0), z(0) {}
#endif
#ifdef CLINTCOUNTER_DTOR_KEY
    virtual ~clIntCounter();
    static void operator delete(void *p) { MemoryManager_TimedFree(p); }
#else
    virtual void _key2();
#endif
    int Value();
    void Set(int from, int to, short dur);
};

#endif /* GAME_TYPES_CLCOUNTERS_H */
