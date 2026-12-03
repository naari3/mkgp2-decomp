#ifndef GAME_TYPES_FADETRACK_H
#define GAME_TYPES_FADETRACK_H

/*
 * One animated value of an nsMenuUtil::clMenuNode (alpha, scale, x, y...):
 * value runs from `from` to `to` while t goes 0 -> 1 in steps of speed.
 * 0x18 bytes; a node has five.
 *
 * Every unit that builds menu nodes has its own copy of the constructor
 * (json-renamed: FadeTrack_ctor, RankingTween_ctor, GpTween_ctor ...) and
 * reads 0.0f / 1.0f from the shared .sdata2 labels it was matched with, so
 * a unit may define before the include:
 *   FADETRACK_ZERO, FADETRACK_ONE  the two constants (default literals);
 *   FADETRACK_EXTERN_CTOR          declare the constructor only. The unit
 *                                  defines it out of line (clFlowCard), or
 *                                  inline in its own header when -sym on must
 *                                  place it in that header's .text
 *                                  (FlowGpPleaseNodes.h).
 */
#ifndef FADETRACK_ZERO
#define FADETRACK_ZERO 0.0f
#endif
#ifndef FADETRACK_ONE
#define FADETRACK_ONE 1.0f
#endif

struct FadeTrack {
    unsigned char active;
    float from;
    float to;
    float speed;
    float t;
    float value;
#ifdef FADETRACK_EXTERN_CTOR
    FadeTrack();
#else
    FadeTrack() : speed(FADETRACK_ZERO), t(FADETRACK_ZERO) {}
#endif
    float Get() { return value; }
    /* Start from f towards e; t restarts at 0. */
    void Set(float f, float e, float s) {
        from = f;
        to = e;
        speed = s;
        t = FADETRACK_ZERO;
        value = f;
        active = 1;
    }
    /* Start with every field given (t0 may resume mid-way). */
    void SetAll(float f, float e, float s, float t0, float v) {
        from = f;
        to = e;
        speed = s;
        t = t0;
        value = v;
        active = 1;
    }
    void Step() {
        if (active == 1) {
            value = from * (FADETRACK_ONE - t) + to * t;
            t += speed;
            if (t > FADETRACK_ONE) {
                t = FADETRACK_ONE;
            }
        }
    }
};

#endif /* GAME_TYPES_FADETRACK_H */
