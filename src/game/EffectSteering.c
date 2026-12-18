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
 * The constructor/destructor views of the enclosing steering owner (ESCtor,
 * ESDtor) share the ESOwn<T> holder template of game/types/ESOwn.h. Built
 * with -sym on, its destructors follow the constructor in extab and sit in
 * the header's .text after this file's functions.
 */
#include "game/types/size_t.h"
void *operator new(size_t); void *operator new[](size_t);
void operator delete(void *); void operator delete[](void *);
#include "game/types/nsEffectSteering_clAction.h"
#include "game/types/ESOwn.h"
inline nsEffectSteering::clAction::~clAction() {}
struct ESKart { char pad0[0x9C]; float speed; };
struct ESCtor;
struct ESCounter {
    int start, end, cur, step;
    unsigned char active;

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
    ESCtor *owner;
    ESRing ring;
    int pad_1C;
    clActionDelay(ESCtor*p,int n):owner(p),ring(n){}
};

struct clActionScale : clAction {
    virtual ~clActionScale();
    virtual void Reset();
    virtual void Step();
    ESCtor *owner;
    float scale;
    clActionScale(ESCtor*p):owner(p){}
};

struct clActionInputViscosity : clAction {
    virtual ~clActionInputViscosity();
    virtual void Reset();
    virtual void Step();
    ESCtor *owner;
    float value,target,hi,lo,out;
    clActionInputViscosity(ESCtor*p):owner(p){}
};

struct clActionShake : clAction {
    virtual ~clActionShake();
    virtual void Reset();
    virtual void Step();
    ESCtor *owner;
    float amp;
    int period;
    ESCounter counter;
    float accum,out;
    clActionShake(ESCtor*p):owner(p){counter.start=0;counter.end=0;counter.step=0;counter.active=0;}
};

struct clActionSplit : clAction {
    virtual ~clActionSplit();
    virtual void Reset();
    virtual void Step();
    ESCtor *owner;
    int steps,value,timer;
    clActionSplit(ESCtor*p):owner(p){} unsigned char SetValue(int v);
};

struct clActionViscosity : clAction {
    virtual ~clActionViscosity();
    virtual void Reset();
    virtual void Step();
    ESCtor *owner;
    float value,hi,lo,vel,out;
    clActionViscosity(ESCtor*p):owner(p){}
};

struct clActionVibrate : clAction {
    virtual ~clActionVibrate();
    virtual void Reset();
    virtual void Step();
    ESCtor *owner;
    ESCounter counter;
    float amp;
    int frames;
    clActionVibrate(ESCtor*p):owner(p) {counter.start=0;counter.end=0;counter.step=0;counter.active=0;}
};

struct clActionLock : clAction {
    virtual ~clActionLock();
    virtual void Reset();
    virtual void Step();
    ESCtor *owner;
    float offset;
    clActionLock(ESCtor*p):owner(p){}
};
}
using namespace nsEffectSteering;
struct ESCtor {
ESKart *owner; unsigned char mode; char pad5[3]; int start,end,cur,step;
unsigned char active; char pad19[3]; int inputMode,input;
ESOwn<clActionLock> scale;ESOwn<clActionVibrate> shake;ESOwn<clActionViscosity> split;ESOwn<clActionSplit> viscosity;
ESOwn<clActionShake> vibrate;ESOwn<clActionInputViscosity> lock;ESOwn<clActionScale> range;
clActionDelay *delay; float out44,out48;
ESCtor(void*,unsigned char); float Speed(){return owner->speed;}
};

struct ESListener {
    virtual void f0();
    virtual void Release();
    virtual void Update();
};

struct ESDtor {
    void *owner; unsigned char mode; char pad5[3];
    int start, end, cur, step;
    unsigned char active; char pad19[3]; int inputMode; ESListener *input;
    ESOwn<clActionLock> scale; ESOwn<clActionVibrate> shake; ESOwn<clActionViscosity> split; ESOwn<clActionSplit> viscosity;
    ESOwn<clActionShake> vibrate; ESOwn<clActionInputViscosity> lock; ESOwn<clActionScale> range; ESOwn<clActionDelay> delay;
    float value;
    ~ESDtor();
};

extern "C" {
void KartItem_ResetStrPcbToIdle(void *kart);
void KartItem_SetStrPcbIntensityFromSpeed(void *kart, float value);
void KartItem_SetStrPcbCmd2dFromFloat(void *kart, float value);
void KartItem_SetStrPcbCmd2eFromFloat(void *kart, float value);
void KartItem_SetStrPcbCmd2fFromFloat(void *kart, float value);
void *StrPcb_GetInstance(void);
float StrPcb_GetIntensityScale(void *pcb);
float Saturate_Double(float v, float lo, float hi);
int Clamp_Int(int v, int lo, int hi);
int abs(int v);

extern const float lbl_806D297C; /* 0.0f */
extern const float lbl_806D2984; /* 0.7f */
extern const float lbl_806D2988; /* 1.0f */
extern const float lbl_806D2990; /* 0.01f */
extern const float lbl_806D2994; /* -0.01f */
extern const float lbl_806D2998; /* 1000.0f */
}

/* The owner's three small functions, 0x8005B118..0x8005B288 (they were the
 * units EffectState.cpp and EffectSpeed_TickAndGet.cpp). */

/* Drop the input listener. */
extern "C" void EffectState_ReleaseAndClear(ESDtor *s)
{
    if (s->input != 0) {
        s->input->Release();
    }
    s->input = 0;
    s->inputMode = 0;
}

/* No exception table entry in the binary for this one. */
#pragma push
#pragma exceptions off
extern "C" unsigned char EffectState_HasContent(ESDtor *s)
{
    return s->inputMode != 0;
}
#pragma pop

static inline unsigned char ESRamp(ESDtor *s)
{
    if (s->active == 0) {
        return 0;
    }
    s->cur += s->step;
    if (s->step > 0) {
        if (s->end < s->cur) {
            s->active = 0;
            s->cur = s->end;
        }
    } else {
        if (s->end > s->cur) {
            s->active = 0;
            s->cur = s->end;
        }
    }
    return s->active;
}

/* The speed the kart runs at: its own, or `value` while the input listener
 * is set and the counter runs. */
extern "C" float EffectSpeed_TickAndGet(ESDtor *s)
{
    if (s->inputMode == 0) {
        return ((ESKart *)s->owner)->speed;
    }
    s->input->Update();
    if (!ESRamp(s)) {
        if (s->input != 0) {
            s->input->Release();
        }
        s->input = 0;
        s->inputMode = 0;
        return ((ESKart *)s->owner)->speed;
    }
    return s->value;
}

static inline void ESCmd2d(ESCtor *s, float v)
{
    KartItem_SetStrPcbCmd2dFromFloat(s->owner, v * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}

static inline void ESCmd2e(ESCtor *s, float v)
{
    KartItem_SetStrPcbCmd2eFromFloat(s->owner, v * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}

static inline void ESCmd2f(ESCtor *s, float v)
{
    KartItem_SetStrPcbCmd2fFromFloat(s->owner, v * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}



extern "C" void DebugPrintf(const char *, ...);
extern "C" void KartItem_ResetStrPcbToIdle(void *owner);
extern "C" void *StrPcb_GetInstance(void);
extern "C" float StrPcb_GetIntensityScale(void *pcb);
extern "C" void KartItem_SetStrPcbCmd2dFromFloat(void *kart, float value);
extern "C" void KartItem_SetStrPcbCmd2eFromFloat(void *kart, float value);
extern "C" const float lbl_806D2984;
extern "C" const float lbl_806D2988;

/* --- extern decls: sda21-referenced data --- */
extern "C" const float lbl_806D2978;
extern "C" const float lbl_806D297C;
extern "C" char lbl_806D298C;
extern "C" const float lbl_806D2980;

/* --- extern decls: large-data refs (@ha/@l pairs) --- */
/* Open array (`[]`) avoids sda21 strict-mode link errors when a future */
/* promote rewrites the asm_fn to C and references the symbol as `arr[i]`. */
extern "C" unsigned int jumptable_803F99E0[];
extern "C" unsigned int jumptable_803F9A08[];


/* Reset callbacks use the enclosing steering state and its output at +0x48. */
typedef struct EffectSteeringResetState {
    void *owner;
    unsigned char pad4[0x44];
    float output;
} EffectSteeringResetState;

typedef struct EffectActionResetState {
    void *vtable;
    EffectSteeringResetState *owner;
    unsigned char pad8[8];
    int pad_10;
    int pad_14;
    int pad_18;
} EffectActionResetState;

struct EffectInputDelay {
    /* As with Scale/Shake, reset is the second virtual slot (+0x0C). */
    virtual void v0();
    virtual void reset();
    unsigned char pad4[0x18];
    int sample_count;
};
struct EffectInputScale {
    virtual void v0();
    virtual void reset();
    unsigned char pad4[4];
    float scale;
};
struct EffectSteeringScale {
    void *owner; unsigned char pad4[4]; int start; int end; int current; int step;
    unsigned char active; unsigned char pad19[3]; volatile int mode;
    EffectInputScale *input; EffectInputScale *inputs[8]; float output;
};
struct EffectInputShake {
    virtual void v0();
    virtual void reset();
    unsigned char pad4[4];
    float amp;
    int period;
    int start;    /* the half-period counter (ESCounter in clActionShake) */
    int end;
    int cur;
    int step;
    unsigned char active;
    unsigned char pad21[3];
    float accum;
    float out;
};
struct EffectInputViscosity {
    virtual void v0();
    virtual void reset();
    unsigned char pad4[4];
    float value;  /* clActionViscosity */
    float hi;
    float lo;
    float vel;
    float out;
};
struct EffectInputVibrate {
    virtual void v0();
    virtual void reset();
    void *owner;
    int start;
    int end;
    int current;
    int step;
    unsigned char active;
    unsigned char pad19[3];
    float amp;
    int frames;
};
extern "C" int EffectSteering_InitForDelay(EffectSteeringScale *self, int sample_count, float duration);
extern "C" int EffectSteering_InitForScale(EffectSteeringScale *self, float duration, float value);
extern "C" int EffectSteering_InitForShake(EffectSteeringScale *self, float duration, float value, float cycle, float final_value);









/* Initialization methods and Reset slots follow target text order. */
extern "C" int EffectSteering_InitForDelay(EffectSteeringScale *self, int sample_count, float duration) {
    unsigned char ok;
    EffectInputDelay *input;
    if (self->mode != 0) self->input->reset();
    self->mode = 9;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset_delay;
        goto no_reset_delay;
    } else if (self->end > self->start) goto no_reset_delay;
reset_delay:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset_delay:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected_delay;
    }
    ok = 1;
selected_delay:
    if (!ok) return 0;
    input = (EffectInputDelay *)self->inputs[7];
    input->sample_count = sample_count;
    if (input->sample_count >= 13) input->sample_count = 12;
    input->reset();
    return 1;
}
void clActionDelay::Reset() { /* 0x8005B43C size:0x54 */
    ESCtor *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = *(float *)&lbl_806D297C;
    ring.writeIndex = 0;
    ring.readIndex = 0;
    ring.remaining = 0;
}



extern "C" int EffectSteering_InitForScale(EffectSteeringScale *self, float duration, float value) {
    unsigned char ok;
    if (self->mode != 0) {
        self->input->reset();
    }
    self->mode = 8;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset;
        goto no_reset;
    } else {
        if (self->end > self->start) goto no_reset;
    }
reset:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected;
    }
    ok = 1;
selected:
    if (!ok) return 0;
    self->inputs[6]->scale = value;
    return 1;
}

extern "C" int EffectSteering_InitForShake(EffectSteeringScale *self, float duration, float value, float cycle, float final_value) {
    unsigned char ok;
    EffectInputShake *shake;
    int half;
    if (self->mode != 0) {
        self->input->reset();
    }
    self->mode = 6;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset;
        goto no_reset;
    } else {
        if (self->end > self->start) goto no_reset;
    }
reset:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected;
    }
    ok = 1;
selected:
    if (!ok) return 0;
    shake = (EffectInputShake *)self->inputs[4];
    shake->reset();
    shake->amp = value;
    shake->out = final_value;
    shake->period = (int)(lbl_806D2980 * (lbl_806D2978 * cycle));
    half = shake->period / 2;
    if (shake->step > 0) {
        if (shake->end >= shake->start) goto shake_reset;
        goto done;
    } else {
        if (shake->end > shake->start) goto done;
    }
shake_reset:
    shake->start = 0;
    shake->cur = shake->start;
    shake->end = half;
    shake->step = 1;
    shake->active = 1;
done:
    return 1;
}

/* Exact asm_fn bridges for the contiguous partial-matching range. */
typedef struct ActionShakeResetState {
    void *vtable;
    EffectSteeringResetState *owner;
    float amp;
    int period;
    unsigned char pad10[0x14];
    float accum;
} ActionShakeResetState;





void clActionShake::Reset() { /* 0x8005B880 size:0x4C */
    ESCtor *s;
    /* The shared zero literal can be loaded in the function prologue. */
    float zero = 0.0f;
    amp = zero;
    period = 0;
    accum = zero;
    s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = *(float *)&lbl_806D297C;
}


struct EffectInputSplit {
    virtual void v0();
    virtual void reset();
    EffectSteeringResetState *owner;
    int value;
};
static inline void SplitCmd2d(EffectSteeringResetState *owner, float value) {
    KartItem_SetStrPcbCmd2dFromFloat(owner->owner,
        value * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}
static inline void SplitCmd2e(EffectSteeringResetState *owner, float value) {
    KartItem_SetStrPcbCmd2eFromFloat(owner->owner,
        value * StrPcb_GetIntensityScale(StrPcb_GetInstance()));
}
extern "C" int EffectSteering_InitForSplit(EffectSteeringScale *self, int value, float duration) {
    unsigned char ok;
    EffectInputSplit *input;
    if (self->mode != 0) self->input->reset();
    self->mode = 5;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset_split;
        goto no_reset_split;
    } else if (self->end > self->start) goto no_reset_split;
reset_split:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset_split:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected_split;
    }
    ok = 1;
selected_split:
    if (!ok) return 0;
    input = (EffectInputSplit *)self->inputs[3];
    input->reset();
    input->value = value;
    SplitCmd2d(input->owner, 0.7f);
    SplitCmd2e(input->owner, 1.0f);
    return 1;
}

typedef struct ActionSplitResetState {
    void *vtable;
    EffectSteeringResetState *owner;
    unsigned char pad8[4];
    int pad_C;
    int pad_10;
} ActionSplitResetState;





void clActionSplit::Reset() { /* 0x8005BAB0 size:0x50 */
    ESCtor *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = *(float *)&lbl_806D297C;
    value = 0;
    timer = 0;
}




extern "C" void EffectSteering_InputViscosity_SetFieldC(EffectSteeringScale *self, float value) {
    ((clActionInputViscosity *)self->inputs[5])->target = value;
}

extern "C" int EffectSteering_InitForViscosity(EffectSteeringScale *self, float duration,
                                                float value8, float value10,
                                                float valueC, float value14,
                                                float value18);

extern "C" int EffectSteering_InitForViscosity(EffectSteeringScale *self, float duration,
                                                float value8, float value10,
                                                float valueC, float value14,
                                                float value18) {
    unsigned char ok;
    EffectInputViscosity *input;
    if (self->mode != 0) self->input->reset();
    self->mode = 3;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset_viscosity;
        goto no_reset_viscosity;
    } else if (self->end > self->start) goto no_reset_viscosity;
reset_viscosity:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset_viscosity:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected_viscosity;
    }
    ok = 1;
selected_viscosity:
    if (!ok) return 0;
    input = (EffectInputViscosity *)self->inputs[2];
    input->value = value8;
    input->hi = valueC;
    input->lo = value10;
    input->vel = value14;
    input->out = value18;
    return 1;
}

extern "C" int EffectSteering_InitForViscosity_Uniform(EffectSteeringScale *self, float duration,
                                                        float uniform_value, float value18);

extern "C" int EffectSteering_InitForViscosity_Uniform(EffectSteeringScale *self, float duration,
                                                        float uniform_value, float value18) {
    unsigned char ok;
    EffectInputViscosity *input;
    float zero;
    if (self->mode != 0) self->input->reset();
    self->mode = 3;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset_uniform;
        goto no_reset_uniform;
    } else if (self->end > self->start) goto no_reset_uniform;
reset_uniform:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset_uniform:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected_uniform;
    }
    ok = 1;
selected_uniform:
    if (!ok) return 0;
    input = (EffectInputViscosity *)self->inputs[2];
    zero = *(float *)&lbl_806D297C;
    input->value = uniform_value;
    input->hi = uniform_value;
    input->lo = uniform_value;
    input->vel = zero;
    input->out = value18;
    return 1;
}

extern "C" int EffectSteering_InitForVibrate_Sub(EffectSteeringScale *self, float duration, float value);

extern "C" int EffectSteering_InitForVibrate_Sub(EffectSteeringScale *self, float duration, float value) {
    unsigned char ok;
    EffectInputVibrate *input;
    if (self->mode != 0) self->input->reset();
    self->mode = 4;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset_vibrate_sub;
        goto no_reset_vibrate_sub;
    } else if (self->end > self->start) goto no_reset_vibrate_sub;
reset_vibrate_sub:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset_vibrate_sub:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected_vibrate_sub;
    }
    ok = 1;
selected_vibrate_sub:
    if (!ok) return 0;
    input = (EffectInputVibrate *)self->inputs[1];
    input->reset();
    input->amp = value;
    if (input->step > 0) {
        if (input->end >= input->start) goto reset_input_vibrate;
        goto done_vibrate_sub;
    } else if (input->end > input->start) goto done_vibrate_sub;
reset_input_vibrate:
    input->start = 0;
    input->current = input->start;
    input->end = 10000;
    input->step = 1;
    input->active = 1;
done_vibrate_sub:
    return 1;
}





void clActionVibrate::Reset() { /* 0x8005C0C4 size:0x38 */
    ESCtor *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = *(float *)&lbl_806D297C;
}



extern "C" int EffectSteering_InitForVibrate(EffectSteeringScale *self, float duration,
                                              float value, float input_duration);

extern "C" int EffectSteering_InitForVibrate(EffectSteeringScale *self, float duration,
                                              float value, float input_duration) {
    unsigned char ok;
    EffectInputVibrate *input;
    int input_end;
    if (self->mode != 0) self->input->reset();
    self->mode = 2;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset_vibrate;
        goto no_reset_vibrate;
    } else if (self->end > self->start) goto no_reset_vibrate;
reset_vibrate:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset_vibrate:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected_vibrate;
    }
    ok = 1;
selected_vibrate:
    if (!ok) return 0;
    input = (EffectInputVibrate *)self->inputs[1];
    input->reset();
    input->amp = value;
    input->frames = (int)(lbl_806D2978 * input_duration);
    input_end = input->frames;
    if (input->step > 0) {
        if (input->end >= input->start) goto reset_input_vibrate;
        goto done_input_vibrate;
    } else if (input->end > input->start) goto done_input_vibrate;
reset_input_vibrate:
    input->start = 0;
    input->current = input->start;
    input->end = input_end;
    input->step = 1;
    input->active = 1;
done_input_vibrate:
    DebugPrintf(&lbl_806D298C, value);
    return 1;
}

extern "C" int EffectSteering_InitForLock(EffectSteeringScale *self, float duration, float value);

extern "C" int EffectSteering_InitForLock(EffectSteeringScale *self, float duration, float value) {
    unsigned char ok;
    EffectInputScale *input;
    if (self->mode != 0) self->input->reset();
    self->mode = 1;
    if (self->step > 0) {
        if (self->end >= self->start) goto reset_lock;
        goto no_reset_lock;
    } else if (self->end > self->start) goto no_reset_lock;
reset_lock:
    self->start = 0;
    self->current = self->start;
    self->end = (int)(lbl_806D2978 * duration);
    self->step = 1;
    self->active = 1;
no_reset_lock:
    switch (self->mode) {
    case 1: self->input = self->inputs[0]; break;
    case 2:
    case 4: self->input = self->inputs[1]; break;
    case 3: self->input = self->inputs[2]; break;
    case 5: self->input = self->inputs[3]; break;
    case 6: self->input = self->inputs[4]; break;
    case 7: self->input = self->inputs[5]; break;
    case 8: self->input = self->inputs[6]; break;
    case 9: self->input = self->inputs[7]; break;
    default: DebugPrintf("clEffectSteering::initStandard type err\n"); ok = 0; goto selected_lock;
    }
    ok = 1;
selected_lock:
    if (!ok) return 0;
    input = self->inputs[0];
    input->reset();
    ((clActionLock *)input)->offset = value;
    return 1;
}

void clActionLock::Reset() {
    ESCtor *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = *(float *)&lbl_806D297C;
}

ESDtor::~ESDtor()
{
    if (inputMode != 0) {
        input->Release();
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
ESCtor::ESCtor(void *p, unsigned char m)
    : owner((ESKart*)p), mode(m), start(0), end(0), step(0), active(0),
      inputMode(0), input(0), scale(this), shake(this), split(this),
      viscosity(this), vibrate(this), lock(this), range(this)
{
    delay = new clActionDelay(this, 13);
    out44 = lbl_806D297C;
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
    volatile float out = lbl_806D297C;

    ring.Pop((float *)&out);
    ring.Push(owner->owner->speed);
    owner->out44 = out;
}
void clActionScale::Reset() {
    ESCtor *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = lbl_806D297C;
}
void clActionScale::Step() {
    owner->out44 = scale * owner->Speed();
}
void clActionInputViscosity::Reset() {
    ESCtor *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = lbl_806D297C;
}
void clActionInputViscosity::Step() {
    value = Saturate_Double(value + (target > value ? lbl_806D2990 : lbl_806D2994),
                                  lo, hi);
    ESCmd2e(owner, value);
    owner->out44 = owner->owner->speed;
    owner->out48 = lbl_806D297C;
    ESCmd2d(owner, out);
}
void clActionShake::Step() {
    if (!counter.Tick()) {
        int period = this->period;
        if (counter.step > 0) {
            if (counter.end >= counter.start) {
                goto reset;
            }
            goto skip;
        } else if (counter.end > counter.start) {
            goto skip;
        }
    reset:
        counter.start = 0;
        counter.cur = counter.start;
        counter.end = period;
        counter.step = 1;
        counter.active = 1;
    skip:
        amp = -amp;
    }
    accum += amp;
    KartItem_SetStrPcbIntensityFromSpeed(owner->owner, accum);
    owner->out44 = owner->owner->speed;
    owner->out48 = accum;
    ESCmd2d(owner, out);
}
void clActionSplit::Step() {
    float k = lbl_806D2998;
    ESCtor *s = owner;
    float speed = s->owner->speed;
    int t = k * speed;

    if (t != 0) {
        int q = 1000 / steps;
        int n = t / q;
        s->out44 = (float)(n * q) / k;
    } else {
        s->out44 = lbl_806D297C;
    }
    if (SetValue(Clamp_Int(speed * steps, -steps, steps)) == 1) {
        timer = 2;
        ESCmd2e(owner, lbl_806D297C);
        owner->out48 = lbl_806D297C;
        ESCmd2d(owner, lbl_806D297C);
    }
    if (timer > 0) {
        timer--;
        if (timer <= 0) {
            timer = 0;
            s = owner;
            KartItem_ResetStrPcbToIdle(s->owner);
            s->out48 = lbl_806D297C;
            ESCmd2d(owner, lbl_806D2984);
            ESCmd2e(owner, lbl_806D2988);
        }
    }
}
void clActionViscosity::Reset() {
    ESCtor *s = owner;
    KartItem_ResetStrPcbToIdle(s->owner);
    s->out48 = lbl_806D297C;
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
    ESCmd2e(owner, value);
    owner->out44 = owner->owner->speed;
    owner->out48 = lbl_806D297C;
    ESCmd2d(owner, out);
}
void clActionVibrate::Step() {
    if (!counter.Tick()) {
        amp = -amp;
        counter.cur = counter.start;
        counter.active = 1;
    }
    owner->out44 = owner->owner->speed;
    ESCmd2f(owner, amp);
    owner->out48 = amp;
    ESCmd2d(owner, lbl_806D297C);
}
void clActionLock::Step() {
    owner->out44 = owner->owner->speed - offset;
    owner->out48 = owner->owner->speed - offset;
    KartItem_SetStrPcbIntensityFromSpeed(owner->owner, -offset);
}
