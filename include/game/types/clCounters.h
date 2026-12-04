#ifndef GAME_TYPES_CLCOUNTERS_H
#define GAME_TYPES_CLCOUNTERS_H

/*
 * The frame counters of the menu and flow tasks: clCounterInterface (a
 * duration and the frames run so far) and its float / int tweens
 * (clFloatCounter: Tween_Set / Tween_GetValue, clIntCounter: TweenI_*).
 *
 * The destructors and a `_key2` slot are declared out of line so that the
 * units including this emit no tables; the tables and weak copies come
 * from the units that construct them. Knobs:
 *   GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE  clFloatCounter() declared only;
 *   GAME_FLOWFADERI_CTOR_OUT_OF_LINE          clIntCounter() declared only.
 * game/NamCamCounters.h and types/clCounterInterface.h are the variants with
 * inline destructors, for the units that emit the tables.
 */
/* Fade helper owned by clMnCardT0Interface+0x14 (dtor __dt__23VHolder<12clIntCounter>Fv). */
struct clCounterInterface {
    virtual ~clCounterInterface();
    short duration; /* frames the tween runs */
    short frame;    /* frames run so far */
    clCounterInterface() : duration(0), frame(0) {}
    void Step() {
        frame++;
        short lim = duration;
        if (frame >= lim) {
            frame = lim;
        }
    }
    bool Done() { return frame >= duration; }
};

extern "C" const float lbl_806DA880;

/* Fade helper variant with three floats (vtable __vt__14clFloatCounter). */
struct clFloatCounter : clCounterInterface {
    float x;
    float y;
    float z;
    clFloatCounter(float v) : x(v), y(v), z(v) {}
#ifdef GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
    clFloatCounter();
#else
    clFloatCounter() : x(lbl_806DA880), y(lbl_806DA880), z(lbl_806DA880) {}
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
    virtual void _key2();
    int Value();                         /* TweenI_GetValue */
    void Set(int from, int to, short dur); /* TweenI_Set */
};

#endif /* GAME_TYPES_CLCOUNTERS_H */
