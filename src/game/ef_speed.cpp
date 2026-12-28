#include <memory>
#include "game/types/size_t.h"
#include "game/ItemEffectBus.h"
#include "game/MemoryManager_Alloc.h"
#include "game/ef_speed.h"
#include "game/types/clCarObject.h"
#include "game/types/KartDriver.h"

extern "C" {
#include "game/car.h"
}



extern "C" const char g_efSpeedSourceFile[] = "ef_speed.cpp";

inline void *operator new(size_t n, const char *file, int line) {
    return MemoryManager_AllocTagged(n, file, line);
}

namespace nsEffectSpeed {
class clAction;
class clActionSpeedScale;
class clActionMueScale;
}

/* SpeedInitOwner::mode: which ramp is running. One at a time: a new
 * EffectSpeed_ApplySpeedScale / EffectSpeed_ApplyGripScale is refused until
 * EffectSpeed_Stop sets it back to NONE. */
enum SpeedEffectMode {
    SPEEDFX_NONE = 0,
    SPEEDFX_SPEED_SCALE = 1,  /* clActionSpeedScale */
    SPEEDFX_GRIP_SCALE = 2    /* clActionMueScale */
};
struct SpeedInitOwner {
    clCarObject *kart;
    int startFrame, endFrame, frame, step;
    unsigned char running;
    int mode;
    nsEffectSpeed::clAction *active;
    std::auto_ptr<nsEffectSpeed::clActionSpeedScale> scale;
    std::auto_ptr<nsEffectSpeed::clActionMueScale> mue;
    SpeedInitOwner(clCarObject *);
    ~SpeedInitOwner();
};

/* What a speed effect does to the kart while it runs. The three classes are
 * inline throughout: the destructors come out behind ~SpeedInitOwner, which
 * names them through its two auto_ptr members, and the Reset functions
 * behind the constructor. */
namespace nsEffectSpeed {
class clAction {
public:
  clAction() {}
  virtual bool Process() = 0;
  virtual void Reset() = 0;
  virtual ~clAction() {}
  SpeedInitOwner *owner;
  float value;
};
class clActionSpeedScale : public clAction {
public:
    clActionSpeedScale(SpeedInitOwner *p) { owner = p; Reset(); }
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
    clActionMueScale(SpeedInitOwner *p) { owner = p; Reset(); }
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

static inline unsigned char Ramp(SpeedInitOwner *o) {
    if (o->running == 0) {
        return 0;
    }
    o->frame += o->step;
    if (o->step > 0) {
        if (o->endFrame < o->frame) {
            o->running = 0;
            o->frame = o->endFrame;
        }
    } else {
        if (o->endFrame > o->frame) {
            o->running = 0;
            o->frame = o->endFrame;
        }
    }
    return o->running;
}

/* Start counting to `frames` again, unless the count is still running. */
static inline void RestartTimer(SpeedInitOwner *o, int frames) {
    if (o->step > 0) {
        if (o->endFrame < o->startFrame) {
            return;
        }
    } else if (o->endFrame > o->startFrame) {
        return;
    }
    o->startFrame = 0;
    o->frame = o->startFrame;
    o->endFrame = frames;
    o->step = 1;
    o->running = 1;
}
template <class T>
static inline bool Start(SpeedInitOwner *o, int mode, const std::auto_ptr<T> &action, float sec) {
    if (o->mode != SPEEDFX_NONE) {
        return false;
    }
    o->mode = mode;
    RestartTimer(o, (int)(60.0f * (60.0f * sec)));
    o->active = 0;
    o->active = action.get();
    return true;
}

/* 0x80065558 */
extern "C" bool EffectSpeed_ApplySpeedScale(SpeedInitOwner *o, float sec, float value) {
    if (!Start(o, SPEEDFX_SPEED_SCALE, o->scale, sec)) {
        return false;
    }
    nsEffectSpeed::clActionSpeedScale *a = o->scale.get();
    a->Reset();
    a->value = value;
    return true;
}


/* 0x80065458 */
extern "C" bool EffectSpeed_ApplyGripScale(SpeedInitOwner *o, float sec, float value) {
    if (!Start(o, SPEEDFX_GRIP_SCALE, o->mue, sec)) {
        return false;
    }
    nsEffectSpeed::clActionMueScale *a = o->mue.get();
    a->Reset();
    a->value = value;
    return true;
}


/* 0x8006533C */
extern "C" bool EffectSpeed_TickTimer(SpeedInitOwner *o) {
    if (o->mode == SPEEDFX_NONE) {
        return false;
    }
    if (!Ramp(o) || !o->active->Process()) {
        EffectSpeed_Stop(o);
    }
    return true;
}


/* 0x800652D4 */
extern "C" void EffectSpeed_Stop(SpeedInitOwner *o) {
    if (o->active) o->active->Reset();
    o->active = 0;
    o->mode = SPEEDFX_NONE;
    KartDriver *render = o->kart->GetDriver();
    ItemEffectBus_ClearMask(render->itemBus, 0ULL);
}

SpeedInitOwner::SpeedInitOwner(clCarObject *p) :
    kart(p), startFrame(0), endFrame(0), step(0), running(0), mode(0), active(0),
    scale(new(g_efSpeedSourceFile, 0x95) nsEffectSpeed::clActionSpeedScale(this)),
    mue(new(g_efSpeedSourceFile, 0x96) nsEffectSpeed::clActionMueScale(this)) {
    if (active) {
        active->Reset();
    }
    active = 0;
    mode = SPEEDFX_NONE;
    KartDriver *render = kart->GetDriver();
    ItemEffectBus_ClearMask(render->itemBus, 0ULL);
}

/* 0x80064F58: the first function of the file in the binary. */
SpeedInitOwner::~SpeedInitOwner() {}

/* ASSUMED: a function the linker dropped. The file is generated last
 * function first, and its pool starts with the 60.0f of Start() although the
 * two Reset() functions (1.0f, 0.0f) are generated before the two starters
 * that survive. A third starter at the end of the file explains that; its
 * name, mode and action are not known. */
extern "C" bool EffectSpeed_StartUnused(SpeedInitOwner *o, float sec) {
    return Start(o, 0, o->scale, sec);
}
