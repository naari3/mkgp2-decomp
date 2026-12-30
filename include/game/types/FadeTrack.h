#ifndef GAME_TYPES_FADETRACK_H
#define GAME_TYPES_FADETRACK_H

/*
 * One animated value of an nsMenuUtil::clMenuNode (alpha, scale, x, y...):
 * value runs from `from` to `to` while t goes 0 -> 1 in steps of speed.
 * 0x18 bytes; a node has five.
 *
 * The class has no constructor of its own. The one that zeroes speed and t is
 * the compiler's: under -sym on it has no header section, it lands in the
 * .text of whichever file the function made just before it is from (behind
 * NameEntry's constructor in clFlowCard, in the main .text of
 * clCSPartsTARanking). So the two fields are ASSUMED to be a member with a
 * written constructor; `Pace` and its name are not seen anywhere.
 * The target has six copies of the constructor, one per unit that builds
 * rows: the class is in an unnamed namespace, so each file has its own.
 */
namespace {
struct FadeTrack {
    unsigned char active;
    float from;
    float to;
    struct Pace {
        float speed;
        float t;
        Pace() : speed(0.0f), t(0.0f) {}
    } pace;
    float value;
    float Get() { return value; }
    /* Start from start towards end; t restarts at 0. */
    void Set(float start, float end, float speed) {
        from = start;
        to = end;
        pace.speed = speed;
        pace.t = 0.0f;
        value = start;
        active = 1;
    }
    /* Start with every field given (t0 may resume mid-way). */
    void SetAll(float start, float end, float speed, float t0, float current) {
        from = start;
        to = end;
        pace.speed = speed;
        pace.t = t0;
        value = current;
        active = 1;
    }
    void Step() {
        if (active == 1) {
            value = from * (1.0f - pace.t) + to * pace.t;
            pace.t += pace.speed;
            if (pace.t > 1.0f) {
                pace.t = 1.0f;
            }
        }
    }
    void SetTrack(float from, float to, float speed);
};
}

#endif /* GAME_TYPES_FADETRACK_H */
