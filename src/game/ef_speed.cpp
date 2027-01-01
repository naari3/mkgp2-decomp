/* ef_speed.cpp (the name is in its allocation tags): clEffectSpeed, the timed
 * speed scale or grip ("mue", the friction coefficient) scale an item effect
 * puts on a kart. Stop also commits the kart's item bus mask again
 * (ClearMask(0) clears no bit). */
#include "game/ItemEffectBusPrivate.h"
#include "game/types/operator_new.h"
#include "game/types/clEffectSpeed.h"
#include "game/types/clCarObject.h"
#include "game/types/KartDriver.h"
#include "game/car.h"
#include <memory>

/* What a speed effect does to the kart while it runs. The three classes are
 * inline throughout: the destructors come out behind ~clEffectSpeed, which
 * names them through its two auto_ptr members, and the Reset functions
 * behind the constructor. */
namespace nsEffectSpeed {
class clAction {
public:
    clAction() {}
    virtual bool Process() = 0;
    virtual void Reset() = 0;
    virtual ~clAction() {}
    clEffectSpeed *owner;
    float value;
};
class clActionSpeedScale : public clAction {
public:
    clActionSpeedScale(clEffectSpeed *p) { owner = p; Reset(); }
    virtual bool Process() {
        owner->kart->SetSpeedScale(value);
        return true;
    }
    virtual void Reset() {
        owner->kart->SetSpeedScale(1.0f);
        value = 0.0f;
    }
    virtual ~clActionSpeedScale() {}
};
class clActionMueScale : public clAction {
public:
    clActionMueScale(clEffectSpeed *p) { owner = p; Reset(); }
    virtual bool Process() {
        owner->kart->SetGripScale(value);
        return true;
    }
    virtual void Reset() {
        owner->kart->SetGripScale(1.0f);
        value = 0.0f;
    }
    virtual ~clActionMueScale() {}
};
}

bool clEffectSpeed::ApplySpeedScale(float sec, float value) {
    if (!Start(SPEEDFX_SPEED_SCALE, sec)) {
        return false;
    }
    nsEffectSpeed::clActionSpeedScale *a = scale.get();
    a->Reset();
    a->value = value;
    return true;
}

bool clEffectSpeed::ApplyGripScale(float sec, float value) {
    if (!Start(SPEEDFX_GRIP_SCALE, sec)) {
        return false;
    }
    nsEffectSpeed::clActionMueScale *a = mue.get();
    a->Reset();
    a->value = value;
    return true;
}

bool clEffectSpeed::TickTimer() {
    if (mode == SPEEDFX_NONE) {
        return false;
    }
    if (!counter.Tick() || !active->Process()) {
        Stop();
    }
    return true;
}

void clEffectSpeed::Stop() {
    if (active) {
        active->Reset();
    }
    active = 0;
    mode = SPEEDFX_NONE;
    kart->GetDriver()->itemBus->ClearMask(0ULL);
}

clEffectSpeed::clEffectSpeed(clCarObject *p) :
    kart(p), mode(SPEEDFX_NONE), active(0),
    scale(new(__FILE__, 149) nsEffectSpeed::clActionSpeedScale(this)),
    mue(new(__FILE__, 150) nsEffectSpeed::clActionMueScale(this)) {
    Stop();
}

/* The first function of the file in the binary. */
clEffectSpeed::~clEffectSpeed() {}

/* Takes the effect for `sec` seconds; false while another one runs. */
bool clEffectSpeed::Start(int newMode, float sec) {
    if (mode != SPEEDFX_NONE) {
        return false;
    }
    mode = newMode;
    counter.Restart((int)(60.0f * (60.0f * sec)));
    active = 0;
    switch (newMode) {
    case SPEEDFX_SPEED_SCALE:
        active = scale.get();
        break;
    case SPEEDFX_GRIP_SCALE:
        active = mue.get();
        break;
    }
    return true;
}
