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

/* EffectSteering::inputMode: which action initStandard binds to `input`.
 * VIBRATE runs for its own frame count, VIBRATE_UNTIMED for the whole
 * effect (EffectSteering::InitForVibrate_Untimed). No Init function sets
 * INPUT_VISCOSITY. */
enum ESInputMode {
    ESINPUT_NONE = 0,
    ESINPUT_LOCK = 1,
    ESINPUT_VIBRATE = 2,
    ESINPUT_VISCOSITY = 3,
    ESINPUT_VIBRATE_UNTIMED = 4,
    ESINPUT_SPLIT = 5,
    ESINPUT_SHAKE = 6,
    ESINPUT_INPUT_VISCOSITY = 7,
    ESINPUT_SCALE = 8,
    ESINPUT_DELAY = 9
};

struct EffectSteering {
    clCarObject *owner;
    unsigned char mode;
    ESCounter counter;              /* 0x08 frames the effect runs */
    int inputMode;                  /* 0x1C ESInputMode */
    nsEffectSteering::clAction *input;                /* 0x20 */
    AIOwn<nsEffectSteering::clActionLock> lock;       /* 0x24 ESINPUT_LOCK */
    AIOwn<nsEffectSteering::clActionVibrate> vibrate; /* 0x28 ESINPUT_VIBRATE, _UNTIMED */
    AIOwn<nsEffectSteering::clActionViscosity> viscosity; /* 0x2C ESINPUT_VISCOSITY */
    AIOwn<nsEffectSteering::clActionSplit> split;     /* 0x30 ESINPUT_SPLIT */
    AIOwn<nsEffectSteering::clActionShake> shake;     /* 0x34 ESINPUT_SHAKE */
    AIOwn<nsEffectSteering::clActionInputViscosity> inputViscosity; /* 0x38 ESINPUT_INPUT_VISCOSITY */
    AIOwn<nsEffectSteering::clActionScale> scale;     /* 0x3C ESINPUT_SCALE */
    AIOwn<nsEffectSteering::clActionDelay> delay;     /* 0x40 ESINPUT_DELAY */
    float speed;                    /* 0x44 the speed the effect hands back */
    float force;                    /* 0x48 */
    EffectSteering(clCarObject *, unsigned char);
    ~EffectSteering();
    inline float Speed();

    void ReleaseAndClear();
    unsigned char HasContent();
    float TickAndGet();
    int InitForDelay(int sample_count, float duration);
    int InitForScale(float duration, float value);
    int InitForShake(float duration, float value, float cycle, float final_value);
    int InitForSplit(int value, float duration);
    void SetInputViscosityTarget(float value);
    int InitForViscosity(float duration, float value8, float value10, float valueC, float value14, float value18);
    int InitForViscosity_Uniform(float duration, float uniform_value, float value18);
    int InitForVibrate_Untimed(float duration, float value);
    int InitForVibrate(float duration, float value, float input_duration);
    int InitForLock(float duration, float value);
};

} /* extern "C++" */
#endif /* GAME_TYPES_EFFECTSTEERING_H */
