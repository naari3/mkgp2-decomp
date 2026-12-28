/* clEffectSteering and its actions, 0x8005B118..0x8005D954: the effects a
 * kart's clEffectSteering (types/clEffectSteering.h) plays on the cabinet's
 * steering wheel. Each clAction drives the wheel's force, damper or vibration
 * through clCarObject (scaled by StrPcbDevice's intensity), or reshapes the
 * steering input the kart reads (delay, scale, split, lock).
 *
 * clEffectSteering owns one action per effect type through AIOwn<T>; each
 * action takes the steering wheel over in its own way while it is `input`.
 *
 * The actions are written wholly in their classes. That is why their
 * functions stand where they do in the image: each is generated behind the
 * first function that needs it (Reset behind the Init* that calls it, the
 * destructors behind the owner's), the rest with the tables behind the
 * owner's constructor. Built with -sym on, the holders' destructors sit in
 * AIOwn.h's .text after this file's functions.
 */
#include "game/Clamp.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/nsEffectSteering_clAction.h"
#include "game/types/clCarObject.h"
#include "game/StrPcbDevice.h"
#include "game/types/clEffectSteering.h"
#include "game/Debug.h"
struct ESRing {
    ESRing(int n) : count(n)
    {
        if (count < 3) count = 3;
        count++;
        samples = 0;
        samples = new float[count];
        writeIndex = 0;
        readIndex = 0;
        remaining = 0;
    }
    ~ESRing() { delete[] samples; samples = 0; }
    int count;
    float *samples;
    int writeIndex, readIndex, remaining;

    int Next(int i) { int n = i + 1; if (n >= count) n = 0; return n; }
    unsigned char IsFull() { return Next(writeIndex) == readIndex; }
    unsigned char IsEmpty() { return readIndex == writeIndex; }

    void Pop(float *out)
    {
        if (IsFull() == 1 && IsEmpty() != 1) {
            *out = samples[readIndex++];
            if (readIndex >= count) {
                readIndex = 0;
            }
            remaining--;
        }
    }

    void Push(float in)
    {
        if (IsFull() != 1) {
            samples[writeIndex++] = in;
            if (writeIndex >= count) {
                writeIndex = 0;
            }
            remaining++;
        }
    }
};
extern "C" int abs(int v);

inline void clEffectSteering::SetForce(float v) {
    owner->SetWheelForce(v * StrPcb_GetInstance()->GetIntensityScale());
}

inline void clEffectSteering::SetDamper(float v) {
    owner->SetWheelDamper(v * StrPcb_GetInstance()->GetIntensityScale());
}

inline void clEffectSteering::SetVibration(float v) {
    owner->SetWheelVibration(v * StrPcb_GetInstance()->GetIntensityScale());
}

namespace nsEffectSteering {

struct clActionDelay : clAction {
    clActionDelay(clEffectSteering *p, int n) : owner(p), ring(n) {}
    virtual ~clActionDelay() {}
    virtual void Reset() {
        clEffectSteering *s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
        ring.writeIndex = 0;
        ring.readIndex = 0;
        ring.remaining = 0;
    }
    virtual void Step() {
        /* The pointer local is what keeps `out` in memory: with `ring.Pop(&out)`
         * the inlined Pop holds it in a register (260 bytes for 280). */
        float out = 0.0f;
        float *p = &out;

        ring.Pop(p);
        ring.Push(owner->owner->steerInput);
        owner->steer = out;
    }
    clEffectSteering *owner;
    ESRing ring;
    int sampleCount;
};

struct clActionScale : clAction {
    clActionScale(clEffectSteering *p) : owner(p) {}
    virtual ~clActionScale() {}
    virtual void Reset() {
        clEffectSteering *s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
    }
    virtual void Step() {
        owner->steer = scale * owner->KartSteer();
    }
    clEffectSteering *owner;
    float scale;
};

struct clActionInputViscosity : clAction {
    clActionInputViscosity(clEffectSteering *p) : owner(p) {}
    virtual ~clActionInputViscosity() {}
    virtual void Reset() {
        clEffectSteering *s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
    }
    virtual void Step() {
        value = Saturate<float>(value + (target > value ? 0.01f : -0.01f), lo, hi);
        owner->SetDamper(value);
        owner->steer = owner->owner->steerInput;
        owner->force = 0.0f;
        owner->SetForce(out);
    }
    clEffectSteering *owner;
    float value, target, hi, lo, out;
};

struct clActionShake : clAction {
    clActionShake(clEffectSteering *p) : owner(p) {}
    virtual ~clActionShake() {}
    virtual void Reset() {
        clEffectSteering *s;
        /* The shared zero literal can be loaded in the function prologue. */
        amp = 0.0f;
        period = 0;
        accum = 0.0f;
        s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
    }
    virtual void Step() {
        if (!counter.Tick()) {
            int period = this->period;
            counter.Restart(period);
            amp = -amp;
        }
        accum += amp;
        owner->owner->SetWheelPosition(accum);
        owner->steer = owner->owner->steerInput;
        owner->force = accum;
        owner->SetForce(out);
    }
    clEffectSteering *owner;
    float amp;
    int period;
    FrameCounter counter;
    float accum, out;
};

struct clActionSplit : clAction {
    clActionSplit(clEffectSteering *p) : owner(p) {}
    virtual ~clActionSplit() {}
    virtual void Reset() {
        clEffectSteering *s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
        value = 0;
        timer = 0;
    }
    virtual void Step() {
        clEffectSteering *s = owner;
        float speed = s->owner->steerInput;
        int t = 1000.0f * speed;

        if (t != 0) {
            int q = 1000 / steps;
            int n = t / q;
            s->steer = (float)(n * q) / 1000.0f;
        } else {
            s->steer = 0.0f;
        }
        if (SetValue(Clamp<int>(speed * steps, -steps, steps)) == 1) {
            timer = 2;
            owner->SetDamper(0.0f);
            owner->force = 0.0f;
            owner->SetForce(0.0f);
        }
        if (timer > 0) {
            timer--;
            if (timer <= 0) {
                timer = 0;
                s = owner;
                s->owner->ResetWheel();
                s->force = 0.0f;
                owner->SetForce(0.7f);
                owner->SetDamper(1.0f);
            }
        }
    }
    clEffectSteering *owner;
    int steps, value, timer;
    unsigned char SetValue(int v) {
        unsigned char grew = 0;
        if (abs(v) > abs(value)) {
            grew = 1;
        }
        value = v;
        return grew;
    }
};

struct clActionViscosity : clAction {
    clActionViscosity(clEffectSteering *p) : owner(p) {}
    virtual ~clActionViscosity() {}
    virtual void Reset() {
        clEffectSteering *s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
    }
    virtual void Step() {
        float v = value + vel;

        if (v > hi) {
            value = hi;
            vel = -vel;
        } else if (v < lo) {
            value = lo;
            vel = -vel;
        } else {
            value = v;
        }
        owner->SetDamper(value);
        owner->steer = owner->owner->steerInput;
        owner->force = 0.0f;
        owner->SetForce(out);
    }
    clEffectSteering *owner;
    float value, hi, lo, vel, out;
};

struct clActionVibrate : clAction {
    clActionVibrate(clEffectSteering *p) : owner(p) {}
    virtual ~clActionVibrate() {}
    virtual void Reset() {
        clEffectSteering *s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
    }
    virtual void Step() {
        if (!counter.Tick()) {
            amp = -amp;
            counter.cur = counter.start;
            counter.active = 1;
        }
        owner->steer = owner->owner->steerInput;
        owner->SetVibration(amp);
        owner->force = amp;
        owner->SetForce(0.0f);
    }
    clEffectSteering *owner;
    FrameCounter counter;
    float amp;
    int frames;
};

struct clActionLock : clAction {
    clActionLock(clEffectSteering *p) : owner(p) {}
    virtual ~clActionLock() {}
    virtual void Reset() {
        clEffectSteering *s = owner;
        s->owner->ResetWheel();
        s->force = 0.0f;
    }
    virtual void Step() {
        owner->steer = owner->owner->steerInput - offset;
        owner->force = owner->owner->steerInput - offset;
        owner->owner->SetWheelPosition(-offset);
    }
    clEffectSteering *owner;
    float offset;
};
}
using namespace nsEffectSteering;

inline nsEffectSteering::clAction::~clAction() {}

inline float clEffectSteering::KartSteer() {
    return owner->steerInput;
}

clEffectSteering::clEffectSteering(clCarObject *p, unsigned char m) :
    owner(p), mode(m), inputMode(ESINPUT_NONE), input(0), lock(new clActionLock(this)),
    vibrate(new clActionVibrate(this)), viscosity(new clActionViscosity(this)),
    split(new clActionSplit(this)), shake(new clActionShake(this)),
    inputViscosity(new clActionInputViscosity(this)), scale(new clActionScale(this)),
    delay(new clActionDelay(this, 13)) {
    steer = 0.0f;
}

clEffectSteering::~clEffectSteering() {
    if (inputMode != ESINPUT_NONE) {
        input->Reset();
    }
}

/* clEffectSteering::initStandard, inlined into every Init* below: restart
   the frame counter if it has run out, then pick the input for the mode. */
inline unsigned char clEffectSteering::InitStandard(ESInputMode mode,
                                                        float duration) {
    if (inputMode != ESINPUT_NONE) {
        input->Reset();
    }
    inputMode = mode;
    counter.Restart((int)(60.0f * duration));
    switch (inputMode) {
    case ESINPUT_LOCK:
        input = lock.p;
        break;
    case ESINPUT_VIBRATE:
    case ESINPUT_VIBRATE_UNTIMED:
        input = vibrate.p;
        break;
    case ESINPUT_VISCOSITY:
        input = viscosity.p;
        break;
    case ESINPUT_SPLIT:
        input = split.p;
        break;
    case ESINPUT_SHAKE:
        input = shake.p;
        break;
    case ESINPUT_INPUT_VISCOSITY:
        input = inputViscosity.p;
        break;
    case ESINPUT_SCALE:
        input = scale.p;
        break;
    case ESINPUT_DELAY:
        input = delay.p;
        break;
    default:
        DebugPrintf("clEffectSteering::initStandard type err\n");
        return 0;
    }
    return 1;
}

/* The Init* each start one steering effect for duration seconds. Lock:
 * holds the wheel at value. */
int clEffectSteering::InitForLock(float duration, float value) {
    clActionLock *input;
    if (!InitStandard(ESINPUT_LOCK, duration)) {
        return 0;
    }
    input = this->lock.p;
    input->Reset();
    input->offset = value;
    return 1;
}

/* Vibrate at amplitude value for input_duration seconds. */
int clEffectSteering::InitForVibrate(float duration, float value, float input_duration) {
    clActionVibrate *input;
    if (!InitStandard(ESINPUT_VIBRATE, duration)) {
        return 0;
    }
    input = this->vibrate.p;
    input->Reset();
    input->amp = value;
    input->frames = (int)(60.0f * input_duration);
    input->counter.Restart(input->frames);
    DebugPrintf("%f\n", value);
    return 1;
}

/* Vibrate at amplitude value with no time of its own. */
int clEffectSteering::InitForVibrate_Untimed(float duration, float value) {
    clActionVibrate *input;
    if (!InitStandard(ESINPUT_VIBRATE_UNTIMED, duration)) {
        return 0;
    }
    input = this->vibrate.p;
    input->Reset();
    input->amp = value;
    input->counter.Restart(10000);
    return 1;
}

/* A constant heavy wheel (damper value), with force out. */
int clEffectSteering::InitForViscosity_Uniform(float duration, float value, float out) {
    clActionViscosity *input;
    if (!InitStandard(ESINPUT_VISCOSITY, duration)) {
        return 0;
    }
    input = this->viscosity.p;
    input->value = value;
    input->hi = value;
    input->lo = value;
    input->vel = 0.0f;
    input->out = out;
    return 1;
}

/* A heavy wheel (damper starting at value, kept within lo..hi), with
 * force out. */
int clEffectSteering::InitForViscosity(float duration, float value, float lo, float hi, float vel,
                                       float out) {
    clActionViscosity *input;
    if (!InitStandard(ESINPUT_VISCOSITY, duration)) {
        return 0;
    }
    input = this->viscosity.p;
    input->value = value;
    input->hi = hi;
    input->lo = lo;
    input->vel = vel;
    input->out = out;
    return 1;
}

void clEffectSteering::SetInputViscosityTarget(float value) {
    this->inputViscosity.p->target = value;
}

/* The steering in value steps a side, with a jolt at each new step (force
 * 0.7, damper 1). */
int clEffectSteering::InitForSplit(int value, float duration) {
    clActionSplit *input;
    if (!InitStandard(ESINPUT_SPLIT, duration)) {
        return 0;
    }
    input = this->split.p;
    input->Reset();
    input->steps = value;
    input->owner->SetForce(0.7f);
    input->owner->SetDamper(1.0f);
    return 1;
}

/* Rocks the wheel back and forth by value a frame, turning every 2 x cycle
 * seconds (the first time after cycle), with force final_value. */
int clEffectSteering::InitForShake(float duration, float value, float cycle, float final_value) {
    clActionShake *shake;
    if (!InitStandard(ESINPUT_SHAKE, duration)) {
        return 0;
    }
    shake = this->shake.p;
    shake->Reset();
    shake->amp = value;
    shake->out = final_value;
    shake->period = (int)(2.0f * (60.0f * cycle));
    shake->counter.Restart(shake->period / 2);
    return 1;
}

/* Scales the steering by value. */
int clEffectSteering::InitForScale(float duration, float value) {
    if (!InitStandard(ESINPUT_SCALE, duration)) {
        return 0;
    }
    this->scale.p->scale = value;
    return 1;
}

/* Delays the steering by sample_count frames (at most 12). */
int clEffectSteering::InitForDelay(int sample_count, float duration) {
    clActionDelay *input;
    if (!InitStandard(ESINPUT_DELAY, duration)) {
        return 0;
    }
    input = this->delay.p;
    input->sampleCount = sample_count;
    if (input->sampleCount >= 13) {
        input->sampleCount = 12;
    }
    input->Reset();
    return 1;
}

/* The steering the kart reads (car.cpp's steerInput): its own input, or what
 * the running action made of it (`steer`) until the effect's frames are up. */
float clEffectSteering::TickAndGet() {
    if (this->inputMode == ESINPUT_NONE) {
        return this->owner->steerInput;
    }
    this->input->Step();
    if (!this->counter.Tick()) {
        ReleaseAndClear();
        return this->owner->steerInput;
    }
    return this->steer;
}

unsigned char clEffectSteering::HasContent() {
    return this->inputMode != ESINPUT_NONE;
}


/* Drop the input listener. */
void clEffectSteering::ReleaseAndClear() {
    if (this->input != 0) {
        this->input->Reset();
    }
    this->input = 0;
    this->inputMode = ESINPUT_NONE;
}
