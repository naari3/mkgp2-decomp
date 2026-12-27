#ifndef GAME_TYPES_EFFECTSTEERING_H
#define GAME_TYPES_EFFECTSTEERING_H

/* The kart's steering-wheel effect (clEffectSteering in its debug text),
 * owned by clCarObject (car.cpp); members in game/EffectSteering.cpp. One
 * clAction per effect type; `input` is the one running, picked by
 * initStandard from `inputMode`. */
#include "game/AIOwn.h"
extern "C++" { /* car.cpp includes it inside an extern "C" block */

/* A frame counter: counts from 0 to `end` by `step`. */
struct ESCounter {
    int start, end, cur, step;
    unsigned char active;

    ESCounter() : start(0), end(0), step(0), active(0) {}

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
namespace nsEffectSteering {
struct clAction;
struct clActionLock;
struct clActionVibrate;
struct clActionViscosity;
struct clActionSplit;
struct clActionShake;
struct clActionInputViscosity;
struct clActionScale;
struct clActionDelay;
}

struct EffectSteering {
    clCarObject *owner;
    unsigned char mode;
    ESCounter counter;              /* 0x08 frames the effect runs */
    int inputMode;                  /* 0x1C */
    nsEffectSteering::clAction *input;                /* 0x20 */
    AIOwn<nsEffectSteering::clActionLock> lock;       /* 0x24 mode 1 */
    AIOwn<nsEffectSteering::clActionVibrate> vibrate; /* 0x28 modes 2 and 4 */
    AIOwn<nsEffectSteering::clActionViscosity> viscosity; /* 0x2C mode 3 */
    AIOwn<nsEffectSteering::clActionSplit> split;     /* 0x30 mode 5 */
    AIOwn<nsEffectSteering::clActionShake> shake;     /* 0x34 mode 6 */
    AIOwn<nsEffectSteering::clActionInputViscosity> inputViscosity; /* 0x38 mode 7 */
    AIOwn<nsEffectSteering::clActionScale> scale;     /* 0x3C mode 8 */
    AIOwn<nsEffectSteering::clActionDelay> delay;     /* 0x40 mode 9 */
    float speed;                    /* 0x44 the speed the effect hands back */
    float force;                    /* 0x48 */
    EffectSteering(clCarObject *, unsigned char);
    ~EffectSteering();
    inline float Speed();
};

} /* extern "C++" */
#endif /* GAME_TYPES_EFFECTSTEERING_H */
