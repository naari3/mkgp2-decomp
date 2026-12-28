#ifndef GAME_TYPES_FRAMECOUNTER_H
#define GAME_TYPES_FRAMECOUNTER_H

extern "C++" { /* car.cpp includes it inside an extern "C" block */

/* A frame counter: counts from 0 to `end` by `step`. */
struct FrameCounter {
    int start, end, cur, step;
    unsigned char active;

    FrameCounter() : start(0), end(0), step(0), active(0) {}

    unsigned char Tick()
    {
        if (!active) {
            return 0;
        }
        cur += step;
        if (step > 0) {
            if (end < cur) {
                active = 0;
                cur = end;
            }
        } else if (end > cur) {
            active = 0;
            cur = end;
        }
        return active;
    }
    /* Start counting to `frames` again, unless the count is still running. */
    void Restart(int frames)
    {
        if (step > 0) {
            if (end < start) return;
        } else if (end > start) {
            return;
        }
        start = 0;
        cur = start;
        end = frames;
        step = 1;
        active = 1;
    }
};

} /* extern "C++" */
#endif /* GAME_TYPES_FRAMECOUNTER_H */
