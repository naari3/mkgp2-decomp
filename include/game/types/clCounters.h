#ifndef GAME_TYPES_CLCOUNTERS_H
#define GAME_TYPES_CLCOUNTERS_H

#include "game/types/operator_new.h"

/*
 * The frame counters of the menu and flow tasks: clCounterInterface (a
 * duration and the frames run so far) and its float / int tweens.
 *
 * All destructors are inline, so every unit that constructs a counter writes
 * weak tables and destructors and the linker keeps the first ones
 * (HitMessageOverlay.cpp, clEzMenu.cpp). Neither has a written
 * constructor: for `new clFloatCounter[n]` the compiler makes one itself,
 * which belongs to no file and so lands, under -sym on, in the section of the
 * function made just before it.
 * The base class is types/clCounterInterface.h: under -sym on a weak
 * destructor's .text is filed under the header that defines it, and the
 * base's must stay apart from the float / int counters'.
 */
#include "game/types/clCounterInterface.h"

/* ASSUMED: what a counter runs through. Its own constructor clears it (the
 * counters' constructors are the compiler's); its name is not known. */
extern "C++" { /* includers may wrap this header in extern "C" */
template <class T> struct clCounterRange {
    T from;
    T to;
    T rate; /* per frame, scaled: 1/8 (float), 16.16 (int) */
    clCounterRange() : from(0), to(0), rate(0) {}
};
}

/* Fade helper variant with three floats (vtable __vt__14clFloatCounter). */
struct clFloatCounter : clCounterInterface {
    clCounterRange<float> range;
    virtual ~clFloatCounter() {}
    float Value() const;
    void Set(float from, float to, short dur);
    void TickTween();
};

struct clIntCounter : clCounterInterface {
    clCounterRange<int> range;
    virtual ~clIntCounter() {}
    int Value();
    void Set(int from, int to, short dur);
    void TickFade();
};

#endif /* GAME_TYPES_CLCOUNTERS_H */
