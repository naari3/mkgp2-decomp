/* ef_speed.cpp (the name is in its allocation tags), 0x80064F58..0x800657D8:
 * clEffectSpeed, the timed speed scale or grip ("mue", the friction
 * coefficient) scale an item effect puts on a kart. Stop also commits the
 * kart's item bus mask again (ClearMask(0) clears no bit). */
#include "game/ItemEffectBusPrivate.h"
#include "game/types/size_t.h"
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

/* 0x80065558 */
bool clEffectSpeed::ApplySpeedScale(float sec, float value) {
    if (!Start(SPEEDFX_SPEED_SCALE, scale, sec)) {
        return false;
    }
    nsEffectSpeed::clActionSpeedScale *a = scale.get();
    a->Reset();
    a->value = value;
    return true;
}

/* 0x80065458 */
bool clEffectSpeed::ApplyGripScale(float sec, float value) {
    if (!Start(SPEEDFX_GRIP_SCALE, mue, sec)) {
        return false;
    }
    nsEffectSpeed::clActionMueScale *a = mue.get();
    a->Reset();
    a->value = value;
    return true;
}

/* 0x8006533C */
bool clEffectSpeed::TickTimer() {
    if (mode == SPEEDFX_NONE) {
        return false;
    }
    if (!counter.Tick() || !active->Process()) {
        Stop();
    }
    return true;
}

/* 0x800652D4 */
void clEffectSpeed::Stop() {
    if (active) {
        active->Reset();
    }
    active = 0;
    mode = SPEEDFX_NONE;
    KartDriver *driver = kart->GetDriver();
    driver->itemBus->ClearMask(0ULL);
}

clEffectSpeed::clEffectSpeed(clCarObject *p) :
    kart(p), mode(SPEEDFX_NONE), active(0),
    scale(new(__FILE__, 0x95) nsEffectSpeed::clActionSpeedScale(this)),
    mue(new(__FILE__, 0x96) nsEffectSpeed::clActionMueScale(this)) {
    Stop();
}

/* 0x80064F58: the first function of the file in the binary. */
clEffectSpeed::~clEffectSpeed() {}

/* ASSUMED: a function the linker dropped. The file is generated last
 * function first, and its pool starts with the 60.0f of Start() although the
 * two Reset() functions (1.0f, 0.0f) are generated before the two starters
 * that survive. A third starter at the end of the file explains that; its
 * name, mode and action are not known. */
bool clEffectSpeed::StartUnused(float sec) {
    return Start(0, scale, sec);
}
