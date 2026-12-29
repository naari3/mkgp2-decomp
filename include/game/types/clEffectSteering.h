#ifndef GAME_TYPES_CLEFFECTSTEERING_H
#define GAME_TYPES_CLEFFECTSTEERING_H

#include "game/types/FrameCounter.h"

/* The kart's steering-wheel effect (its debug text names the class),
 * owned by clCarObject (car.cpp); members in game/EffectSteering.cpp. One
 * clAction per effect type; `input` is the one running, picked by
 * initStandard from `inputMode`. */
extern "C++" {
#include <memory>
class clCarObject;
}
extern "C++" { /* car.cpp includes it inside an extern "C" block */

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

/* clEffectSteering::inputMode: which action initStandard binds to `input`.
 * VIBRATE runs for its own frame count, VIBRATE_UNTIMED for the whole
 * effect (clEffectSteering::InitForVibrate_Untimed). No Init function sets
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

struct clEffectSteering {
    clCarObject *owner;
    unsigned char mode;
    FrameCounter counter;              /* 0x08 frames the effect runs */
    int inputMode;                  /* 0x1C ESInputMode */
    nsEffectSteering::clAction *input;                /* 0x20 */
    std::auto_ptr<nsEffectSteering::clActionLock> lock;       /* 0x24 ESINPUT_LOCK */
    std::auto_ptr<nsEffectSteering::clActionVibrate> vibrate; /* 0x28 ESINPUT_VIBRATE, _UNTIMED */
    std::auto_ptr<nsEffectSteering::clActionViscosity> viscosity; /* 0x2C ESINPUT_VISCOSITY */
    std::auto_ptr<nsEffectSteering::clActionSplit> split;     /* 0x30 ESINPUT_SPLIT */
    std::auto_ptr<nsEffectSteering::clActionShake> shake;     /* 0x34 ESINPUT_SHAKE */
    std::auto_ptr<nsEffectSteering::clActionInputViscosity> inputViscosity; /* 0x38 ESINPUT_INPUT_VISCOSITY */
    std::auto_ptr<nsEffectSteering::clActionScale> scale;     /* 0x3C ESINPUT_SCALE */
    std::auto_ptr<nsEffectSteering::clActionDelay> delay;     /* 0x40 ESINPUT_DELAY */
    float steer;                    /* 0x44 the steering the running action hands back (TickAndGet) */
    float force;                    /* 0x48 */
    clEffectSteering(clCarObject *, unsigned char);
    ~clEffectSteering();
    inline float KartSteer();       /* the kart's own steering input */
    inline void ResetWheel();       /* no wheel feedback, no force */

    void ReleaseAndClear();
    unsigned char HasContent();
    float TickAndGet();
    int InitForDelay(int sample_count, float duration);
    int InitForScale(float duration, float value);
    int InitForShake(float duration, float value, float cycle, float final_value);
    int InitForSplit(int value, float duration);
    void SetInputViscosityTarget(float value);
    int InitForViscosity(float duration, float value, float lo, float hi, float vel, float out);
    int InitForViscosity_Uniform(float duration, float value, float out);
    int InitForVibrate_Untimed(float duration, float value);
    int InitForVibrate(float duration, float value, float input_duration);
    int InitForLock(float duration, float value);
    void SetForce(float v);
    void SetDamper(float v);
    void SetVibration(float v);
    unsigned char initStandard(ESInputMode mode, float duration);
};

} /* extern "C++" */
#endif /* GAME_TYPES_CLEFFECTSTEERING_H */
