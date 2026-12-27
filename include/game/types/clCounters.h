#ifndef GAME_TYPES_CLCOUNTERS_H
#define GAME_TYPES_CLCOUNTERS_H

#include "game/MemoryManager_Alloc.h"

/*
 * The frame counters of the menu and flow tasks: clCounterInterface (a
 * duration and the frames run so far) and its float / int tweens
 * (clFloatCounter: Tween_Set / Tween_GetValue).
 *
 * All destructors are inline, so every unit that constructs a counter writes
 * weak tables and destructors and the linker keeps the first ones
 * (HitMessageOverlay.cpp, clEzMenu.cpp). Knobs:
 *   GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE  clFloatCounter() declared only;
 *   GAME_FLOWFADERI_CTOR_OUT_OF_LINE          clIntCounter() declared only.
 * The base class is types/clCounterInterface.h: under -sym on a weak
 * destructor's .text is filed under the header that defines it, and the
 * base's must stay apart from the float / int counters'.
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
    virtual ~clFloatCounter() {}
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
    virtual ~clIntCounter() {}
    int Value();
    void Set(int from, int to, short dur);
};

#endif /* GAME_TYPES_CLCOUNTERS_H */
