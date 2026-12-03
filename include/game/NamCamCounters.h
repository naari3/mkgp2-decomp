#ifndef GAME_NAMCAMCOUNTERS_H
#define GAME_NAMCAMCOUNTERS_H
/* The counters of types/clCounters.h with inline destructors. Every unit
 * that constructs one emits weak tables for all three; mwld keeps the earlier copies (fn_801F0CBC.cpp, HitMessageOverlay.cpp)
 * and zero-fills these, the nine zero words at 0x804E529C. */
class clCounterInterface {
public:
    virtual ~clCounterInterface() {}
    short duration;
    short frame;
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
class clFloatCounter : public clCounterInterface {
public:
    float x;
    float y;
    float z;
    clFloatCounter(float v) : x(v), y(v), z(v) {}
    virtual ~clFloatCounter() {}
    float Value();                       /* Tween_GetValue */
    void Set(float from, float to, short dur); /* Tween_Set */
};
class clIntCounter : public clCounterInterface {
public:
    int x;
    int y;
    int z;
    clIntCounter() : x(0), y(0), z(0) {}
    virtual ~clIntCounter() {}
    int Value();                         /* TweenI_GetValue */
    void Set(int from, int to, short dur); /* TweenI_Set */
};
#endif
