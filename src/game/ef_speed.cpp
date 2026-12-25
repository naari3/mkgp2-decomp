#include "game/types/nsEffectSpeed.h"
#include "game/types/clCarObject.h"
#include "game/types/KartDriver.h"

extern "C" {
#include "game/car.h"
/* kept local: with game/MemoryManager_Alloc.h in place of the local copies this unit does not build */
void MemoryManager_TimedFree(void *p);
}

extern "C" void MediaBoard_SendAndCheck(SpeedInitOwner *o);


extern "C" const char g_efSpeedSourceFile[] = "ef_speed.cpp";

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
        if (o->endFrame < o->startFrame) return;
    } else if (o->endFrame > o->startFrame) {
        return;
    }
    o->startFrame = 0;
    o->frame = o->startFrame;
    o->endFrame = frames;
    o->step = 1;
    o->running = 1;
}
static inline bool Start(SpeedInitOwner *o, int mode, SpeedInitAction *const *holder, float sec) {
    if (o->mode != SPEEDFX_NONE) {
        return false;
    }
    o->mode = mode;
    RestartTimer(o, (int)(60.0f * (60.0f * sec)));
    o->active = 0;
    o->active = *holder;
    return true;
}



/* 0x80065688 */
bool nsEffectSpeed::clActionSpeedScale::Process() {
    owner->kart->SetSpeedScale(value);
    return true;
}


/* 0x80065658 */
bool nsEffectSpeed::clActionMueScale::Process() {
    owner->kart->SetGripScale(value);
    return true;
}


/* 0x80065558 */
extern "C" bool EffectSpeed_ApplySpeedScale(SpeedInitOwner *o, float sec, float value) {
    if (!Start(o, SPEEDFX_SPEED_SCALE, (SpeedInitAction *const *)&o->scale.p, sec)) {
        return false;
    }
    SpeedInitScale *a = o->scale.p;
    a->Reset();
    a->value = value;
    return true;
}


/* 0x80065458 */
extern "C" bool InterpolationStep(SpeedInitOwner *o, float sec, float value) {
    if (!Start(o, SPEEDFX_GRIP_SCALE, (SpeedInitAction *const *)&o->mue.p, sec)) {
        return false;
    }
    SpeedInitMue *a = o->mue.p;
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
        MediaBoard_SendAndCheck(o);
    }
    return true;
}


/* 0x800652D4 */
extern "C" void MediaBoard_SendAndCheck(SpeedInitOwner *o) {
    if (o->active) o->active->Reset();
    o->active = 0;
    o->mode = SPEEDFX_NONE;
    KartDriver *render = o->kart->GetDriver();
    ItemEffectBus_ClearMask(render->itemBus, 0ULL);
}


/* 0x8006528C */
nsEffectSpeed::clAction::~clAction() {}


/* 0x8006524C */
void nsEffectSpeed::clActionSpeedScale::Reset() {
    owner->kart->SetSpeedScale(1.0f);
    value = 0.0f;
}


#include "src/game/ef_speed_holders.inc"

/* 0x8006520C */
void nsEffectSpeed::clActionMueScale::Reset() {
    owner->kart->SetGripScale(1.0f);
    value = 0.0f;
}



SpeedInitOwner::SpeedInitOwner(clCarObject *p)
 : kart(p), startFrame(0), endFrame(0), step(0), running(0), mode(0), active(0),
   scale(new(g_efSpeedSourceFile,0x95) SpeedInitScale(this)),
   mue(new(g_efSpeedSourceFile,0x96) SpeedInitMue(this)) {
    if (active) active->Reset();
    active=0;
    mode=SPEEDFX_NONE;
    KartDriver *render=kart->GetDriver();
    ItemEffectBus_ClearMask(render->itemBus, 0ULL);
}

nsEffectSpeed::clActionMueScale::~clActionMueScale() {}
nsEffectSpeed::clActionSpeedScale::~clActionSpeedScale() {}

/* 0x80064F58: the first function of the file in the binary. */
SpeedInitOwner::~SpeedInitOwner() {}

/* ASSUMED: a function the linker dropped. The file is generated last
 * function first, and its pool starts with the 60.0f of Start() although the
 * two Reset() functions (1.0f, 0.0f) are generated before the two starters
 * that survive. A third starter at the end of the file explains that; its
 * name, mode and action are not known. */
extern "C" bool EffectSpeed_StartUnused(SpeedInitOwner *o, float sec) {
    return Start(o, 0, (SpeedInitAction *const *)&o->scale.p, sec);
}
