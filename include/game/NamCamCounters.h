#ifndef GAME_NAMCAMCOUNTERS_H
#define GAME_NAMCAMCOUNTERS_H
/* The counters (clIntCounter / clFloatCounter of game/FlowScene.h) under their
 * real names. Every unit that constructs one emits weak tables for all
 * three; mwld keeps the earlier copies (fn_801F0CBC.cpp, HitMessageOverlay.cpp)
 * and zero-fills these, the nine zero words at 0x804E529C. */
class clCounterInterface {
public:
    virtual ~clCounterInterface() {}
    short a;
    short b;
    clCounterInterface() : a(0), b(0) {}
    void Step() {
        b++;
        short lim = a;
        if (b >= lim) {
            b = lim;
        }
    }
    bool Done() { return b >= a; }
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
