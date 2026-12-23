/* nsEffectSteering action family, 0x8005B288..0x8005D954.
 *
 * Nondeferred code generation preserves address-order function definitions.
 * Each derived destructor is the first non-inline virtual (the vtable key).
 * The base destructor becomes inline before the derived destructors are
 * generated: its first vptr reference is therefore lazy. The class-action
 * stack emits Delay/Scale/InputViscosity/Shake/Split/Viscosity/Vibrate/base/Lock.
 * Keep the base definition here and the derived destructors in target order.
 *
 * The constructor's cleanup references emit the weak base destructor after
 * the constructor. ESRing's extra weak destructor and EH are discarded by
 * MWLD. All Reset/Step slots below are real members.
 *
 * EffectSteering owns one action per effect type through AIOwn<T>. Its
 * constructor news each action inside the member's initializer, the delay
 * action last, so the delay holder is the one member the constructor's
 * cleanup never names. Built with -sym on, the holders' destructors follow
 * the constructor in extab and sit in AIOwn.h's .text after this file's
 * functions.
 */
#include "game/types/size_t.h"
void *operator new(size_t); void *operator new[](size_t);
void operator delete(void *); void operator delete[](void *);
#include "game/types/nsEffectSteering_clAction.h"
#include "game/types/clCarObject.h"
#include "game/StrPcbDevice.h"
inline nsEffectSteering::clAction::~clAction() {}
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
namespace nsEffectSteering {

struct clActionDelay : clAction {
    virtual ~clActionDelay();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    ESRing ring;
    int sampleCount;
    clActionDelay(EffectSteering*p,int n):owner(p),ring(n){}
};

struct clActionScale : clAction {
    virtual ~clActionScale();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    float scale;
    clActionScale(EffectSteering*p):owner(p){}
};

struct clActionInputViscosity : clAction {
    virtual ~clActionInputViscosity();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    float value,target,hi,lo,out;
    clActionInputViscosity(EffectSteering*p):owner(p){}
};

struct clActionShake : clAction {
    virtual ~clActionShake();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    float amp;
    int period;
    ESCounter counter;
    float accum,out;
    clActionShake(EffectSteering*p):owner(p){}
};

struct clActionSplit : clAction {
    virtual ~clActionSplit();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    int steps,value,timer;
    clActionSplit(EffectSteering*p):owner(p){} unsigned char SetValue(int v);
};

struct clActionViscosity : clAction {
    virtual ~clActionViscosity();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    float value,hi,lo,vel,out;
    clActionViscosity(EffectSteering*p):owner(p){}
};

struct clActionVibrate : clAction {
    virtual ~clActionVibrate();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    ESCounter counter;
    float amp;
    int frames;
    clActionVibrate(EffectSteering*p):owner(p){}
};

struct clActionLock : clAction {
    virtual ~clActionLock();
    virtual void Reset();
    virtual void Step();
    EffectSteering *owner;
    float offset;
    clActionLock(EffectSteering*p):owner(p){}
};
}
using namespace nsEffectSteering;
/* The kart's steering-wheel effect (clEffectSteering in its debug text).
 * One clAction per effect type; `input` is the one running, picked by
 * initStandard from `inputMode`. */
struct EffectSteering {
    clCarObject *owner;
    unsigned char mode;
    ESCounter counter;              /* 0x08 frames the effect runs */
    int inputMode;                  /* 0x1C */
    clAction *input;                /* 0x20 */
    AIOwn<clActionLock> lock;       /* 0x24 mode 1 */
    AIOwn<clActionVibrate> vibrate; /* 0x28 modes 2 and 4 */
    AIOwn<clActionViscosity> viscosity; /* 0x2C mode 3 */
    AIOwn<clActionSplit> split;     /* 0x30 mode 5 */
    AIOwn<clActionShake> shake;     /* 0x34 mode 6 */
    AIOwn<clActionInputViscosity> inputViscosity; /* 0x38 mode 7 */
    AIOwn<clActionScale> scale;     /* 0x3C mode 8 */
    AIOwn<clActionDelay> delay;     /* 0x40 mode 9 */
    float speed;                    /* 0x44 the speed the effect hands back */
    float force;                    /* 0x48 */
    EffectSteering(clCarObject *, unsigned char);
    ~EffectSteering();
    float Speed() { return owner->steerInput; }
};

extern "C" {
void KartItem_ResetStrPcbToIdle(void *kart);
void KartItem_SetStrPcbIntensityFromSpeed(void *kart, float value);
void KartItem_SetStrPcbForceLevel(void *kart, float value);
void KartItem_SetStrPcbDamperLevel(void *kart, float value);
void KartItem_SetStrPcbVibrationLevel(void *kart, float value);
float StrPcb_GetIntensityScale(void *pcb);
int abs(int v);

}

/* The owner's three small functions, 0x8005B118..0x8005B288 (they were the
 * units EffectState.cpp and EffectSpeed_TickAndGet.cpp). */

/* Drop the input listener. */
extern "C" void EffectState_ReleaseAndClear(EffectSteering *s)
{
    if (s->input != 0) {
        s->input->Reset();
    }
    s->input = 0;
    s->inputMode = 0;
}

/* No exception table entry in the binary for this one. */
#pragma push
#pragma exceptions off
extern "C" unsigned char EffectState_HasContent(EffectSteering *s)
{
    return s->inputMode != 0;
}
#pragma pop

/* The speed the kart runs at: its own, or `value` while the input listener
 * is set and the counter runs. */
extern "C" float EffectSpeed_TickAndGet(EffectSteering *s)
{
    if (s->inputMode == 0) {
        return s->owner->steerInput;
    }
    s->input->Step();
    if (!s->counter.Tick()) {
        if (s->input != 0) {
            s->input->Reset();
        }
        s->input = 0;
        s->inputMode = 0;
        return s->owner->steerInput;
    }
    return s->speed;
}

static inline void ESSetForce(EffectSteering *s, float v)
{
    KartItem_SetStrPcbForceLevel(s->owner, v * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}

static inline void ESSetDamper(EffectSteering *s, float v)
{
    KartItem_SetStrPcbDamperLevel(s->owner, v * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}

static inline void ESSetVibration(EffectSteering *s, float v)
{
    KartItem_SetStrPcbVibrationLevel(s->owner, v * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}



#include "game/Debug.h"
extern "C" void KartItem_ResetStrPcbToIdle(void *owner);
extern "C" float StrPcb_GetIntensityScale(void *pcb);
extern "C" void KartItem_SetStrPcbForceLevel(void *kart, float value);
extern "C" void KartItem_SetStrPcbDamperLevel(void *kart, float value);

/* --- extern decls: sda21-referenced data --- */

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern "C" unsigned int jumptable_803F99E0[];
extern "C" unsigned int jumptable_803F9A08[];


/* clEffectSteering::initStandard, inlined into every Init* below: restart
   the frame counter if it has run out, then pick the input for the mode. */
static inline unsigned char EffectSteering_InitStandard(EffectSteering *self, int mode, float duration) {
    if (self->inputMode != 0) self->input->Reset();
    self->inputMode = mode;
    self->counter.Restart((int)(60.0f * duration));
    switch (self->inputMode) {
    case 1: self->input = self->lock.p; break;
    case 2:
    case 4: self->input = self->vibrate.p; break;
    case 3: self->input = self->viscosity.p; break;
    case 5: self->input = self->split.p; break;
    case 6: self->input = self->shake.p; break;
    case 7: self->input = self->inputViscosity.p; break;
    case 8: self->input = self->scale.p; break;
    case 9: self->input = self->delay.p; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); return 0;
    }
    return 1;
}

/* Initialization methods and Reset slots follow target text order. */
extern "C" int EffectSteering_InitForDelay(EffectSteering *self, int sample_count, float duration) {
    clActionDelay *input;
    if (!EffectSteering_InitStandard(self, 9, duration)) return 0;
    input = self->delay.p;
    input->sampleCount = sample_count;
    if (input->sampleCount >= 13) input->sampleCount = 12;
    input->Reset();
    return 1;
}
void clActionDelay::Reset() { /* 0x8005B43C size:0x54 */
    EffectSteering *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
    ring.writeIndex = 0;
    ring.readIndex = 0;
    ring.remaining = 0;
}



extern "C" int EffectSteering_InitForScale(EffectSteering *self, float duration, float value) {
    if (!EffectSteering_InitStandard(self, 8, duration)) return 0;
    self->scale.p->scale = value;
    return 1;
}

extern "C" int EffectSteering_InitForShake(EffectSteering *self, float duration, float value, float cycle, float final_value) {
    clActionShake *shake;
    if (!EffectSteering_InitStandard(self, 6, duration)) return 0;
    shake = self->shake.p;
    shake->Reset();
    shake->amp = value;
    shake->out = final_value;
    shake->period = (int)(2.0f * (60.0f * cycle));
    shake->counter.Restart(shake->period / 2);
    return 1;
}






void clActionShake::Reset() { /* 0x8005B880 size:0x4C */
    EffectSteering *s;
    /* The shared zero literal can be loaded in the function prologue. */
    float zero = 0.0f;
    amp = zero;
    period = 0;
    accum = zero;
    s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
}


extern "C" int EffectSteering_InitForSplit(EffectSteering *self, int value, float duration) {
    clActionSplit *input;
    if (!EffectSteering_InitStandard(self, 5, duration)) return 0;
    input = self->split.p;
    input->Reset();
    input->steps = value;
    ESSetForce(input->owner, 0.7f);
    ESSetDamper(input->owner, 1.0f);
    return 1;
}






void clActionSplit::Reset() { /* 0x8005BAB0 size:0x50 */
    EffectSteering *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
    value = 0;
    timer = 0;
}




extern "C" void EffectSteering_SetInputViscosityTarget(EffectSteering *self, float value) {
    self->inputViscosity.p->target = value;
}

extern "C" int EffectSteering_InitForViscosity(EffectSteering *self, float duration,
                                                float value8, float value10,
                                                float valueC, float value14,
                                                float value18);

extern "C" int EffectSteering_InitForViscosity(EffectSteering *self, float duration,
                                                float value8, float value10,
                                                float valueC, float value14,
                                                float value18) {
    clActionViscosity *input;
    if (!EffectSteering_InitStandard(self, 3, duration)) return 0;
    input = self->viscosity.p;
    input->value = value8;
    input->hi = valueC;
    input->lo = value10;
    input->vel = value14;
    input->out = value18;
    return 1;
}

extern "C" int EffectSteering_InitForViscosity_Uniform(EffectSteering *self, float duration,
                                                        float uniform_value, float value18);

extern "C" int EffectSteering_InitForViscosity_Uniform(EffectSteering *self, float duration,
                                                        float uniform_value, float value18) {
    clActionViscosity *input;
    float zero;
    if (!EffectSteering_InitStandard(self, 3, duration)) return 0;
    input = self->viscosity.p;
    zero = 0.0f;
    input->value = uniform_value;
    input->hi = uniform_value;
    input->lo = uniform_value;
    input->vel = zero;
    input->out = value18;
    return 1;
}

extern "C" int EffectSteering_InitForVibrate_Sub(EffectSteering *self, float duration, float value);

extern "C" int EffectSteering_InitForVibrate_Sub(EffectSteering *self, float duration, float value) {
    clActionVibrate *input;
    if (!EffectSteering_InitStandard(self, 4, duration)) return 0;
    input = self->vibrate.p;
    input->Reset();
    input->amp = value;
    input->counter.Restart(10000);
    return 1;
}





void clActionVibrate::Reset() { /* 0x8005C0C4 size:0x38 */
    EffectSteering *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
}



extern "C" int EffectSteering_InitForVibrate(EffectSteering *self, float duration,
                                              float value, float input_duration);

extern "C" int EffectSteering_InitForVibrate(EffectSteering *self, float duration,
                                              float value, float input_duration) {
    clActionVibrate *input;
    if (!EffectSteering_InitStandard(self, 2, duration)) return 0;
    input = self->vibrate.p;
    input->Reset();
    input->amp = value;
    input->frames = (int)(60.0f * input_duration);
    input->counter.Restart(input->frames);
    DebugPrintf("%f\n", value);
    return 1;
}

extern "C" int EffectSteering_InitForLock(EffectSteering *self, float duration, float value);

extern "C" int EffectSteering_InitForLock(EffectSteering *self, float duration, float value) {
    clActionLock *input;
    if (!EffectSteering_InitStandard(self, 1, duration)) return 0;
    input = self->lock.p;
    input->Reset();
    input->offset = value;
    return 1;
}

void clActionLock::Reset() {
    EffectSteering *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
}

EffectSteering::~EffectSteering()
{
    if (inputMode != 0) {
        input->Reset();
    }
}

clActionLock::~clActionLock() {}
clActionVibrate::~clActionVibrate() {}
clActionViscosity::~clActionViscosity() {}
clActionSplit::~clActionSplit() {}
clActionShake::~clActionShake() {}
clActionInputViscosity::~clActionInputViscosity() {}
clActionScale::~clActionScale() {}
clActionDelay::~clActionDelay() {}
EffectSteering::EffectSteering(clCarObject *p, unsigned char m)
    : owner(p), mode(m), inputMode(0), input(0),
      lock(new clActionLock(this)), vibrate(new clActionVibrate(this)),
      viscosity(new clActionViscosity(this)), split(new clActionSplit(this)),
      shake(new clActionShake(this)),
      inputViscosity(new clActionInputViscosity(this)),
      scale(new clActionScale(this)), delay(new clActionDelay(this, 13))
{
    speed = 0.0f;
}
inline unsigned char clActionSplit::SetValue(int v)
    {
        unsigned char grew = 0;
        if (abs(v) > abs(value)) {
            grew = 1;
        }
        value = v;
        return grew;
    }
void clActionDelay::Step() {
    /* fakematch (volatile): a volatile out keeps the 0.0f store and the popped
     * value on the stack; plain, the inlined Pop keeps out in a register.
     * natural: float out = 0.0f; ring.Pop(&out);
     * (260 bytes for 280; the same with `Pop(float &out)`, tried 12-23.) */
    volatile float out = 0.0f;

    ring.Pop((float *)&out);
    ring.Push(owner->owner->steerInput);
    owner->speed = out;
}
void clActionScale::Reset() {
    EffectSteering *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
}
void clActionScale::Step() {
    owner->speed = scale * owner->Speed();
}
void clActionInputViscosity::Reset() {
    EffectSteering *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
}
void clActionInputViscosity::Step() {
    value = Saturate_Double(value + (target > value ? 0.01f : -0.01f),
                                  lo, hi);
    ESSetDamper(owner, value);
    owner->speed = owner->owner->steerInput;
    owner->force = 0.0f;
    ESSetForce(owner, out);
}
void clActionShake::Step() {
    if (!counter.Tick()) {
        int period = this->period;
        counter.Restart(period);
        amp = -amp;
    }
    accum += amp;
    KartItem_SetStrPcbIntensityFromSpeed(owner->owner, accum);
    owner->speed = owner->owner->steerInput;
    owner->force = accum;
    ESSetForce(owner, out);
}
void clActionSplit::Step() {
    float k = 1000.0f;
    EffectSteering *s = owner;
    float speed = s->owner->steerInput;
    int t = k * speed;

    if (t != 0) {
        int q = 1000 / steps;
        int n = t / q;
        s->speed = (float)(n * q) / k;
    } else {
        s->speed = 0.0f;
    }
    if (SetValue(Clamp_Int(speed * steps, -steps, steps)) == 1) {
        timer = 2;
        ESSetDamper(owner, 0.0f);
        owner->force = 0.0f;
        ESSetForce(owner, 0.0f);
    }
    if (timer > 0) {
        timer--;
        if (timer <= 0) {
            timer = 0;
            s = owner;
            KartItem_ResetStrPcbToIdle(s->owner);
            s->force = 0.0f;
            ESSetForce(owner, 0.7f);
            ESSetDamper(owner, 1.0f);
        }
    }
}
void clActionViscosity::Reset() {
    EffectSteering *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->force = 0.0f;
}
void clActionViscosity::Step() {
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
    ESSetDamper(owner, value);
    owner->speed = owner->owner->steerInput;
    owner->force = 0.0f;
    ESSetForce(owner, out);
}
void clActionVibrate::Step() {
    if (!counter.Tick()) {
        amp = -amp;
        counter.cur = counter.start;
        counter.active = 1;
    }
    owner->speed = owner->owner->steerInput;
    ESSetVibration(owner, amp);
    owner->force = amp;
    ESSetForce(owner, 0.0f);
}
void clActionLock::Step() {
    owner->speed = owner->owner->steerInput - offset;
    owner->force = owner->owner->steerInput - offset;
    KartItem_SetStrPcbIntensityFromSpeed(owner->owner, -offset);
}
