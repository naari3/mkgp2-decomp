#ifndef NS_EFFECT_SPEED_CLASSES_H
#define NS_EFFECT_SPEED_CLASSES_H
#include "game/types/size_t.h"
#include "game/ItemEffectBus.h"
extern "C" {
void *MemoryManager_AllocTagged(unsigned long, const char *, int);
extern const char g_efSpeedSourceFile[];
}
inline void *operator new(size_t n, const char *file, int line) { return MemoryManager_AllocTagged(n,file,line); }
struct SpeedInitOwner;
namespace nsEffectSpeed {
struct clAction {
    clAction() {}
    virtual bool Process() = 0;
    virtual void Reset() = 0;
    virtual ~clAction();
    SpeedInitOwner *owner;
    float value;
};
struct clActionSpeedScale : clAction {
    virtual bool Process();
    virtual ~clActionSpeedScale();
    virtual void Reset();
    clActionSpeedScale(SpeedInitOwner *p) { owner=p; Reset(); }
};
struct clActionMueScale : clAction {
    virtual void Reset();
    virtual ~clActionMueScale();
    virtual bool Process();
    clActionMueScale(SpeedInitOwner *p) { owner=p; Reset(); }
};
}
typedef nsEffectSpeed::clAction SpeedInitAction;
typedef nsEffectSpeed::clActionMueScale SpeedInitMue;
typedef nsEffectSpeed::clActionSpeedScale SpeedInitScale;
struct SpeedScaleHolder {
    SpeedInitScale *p;
    SpeedScaleHolder(SpeedInitScale *v):p(v) {}
    ~SpeedScaleHolder() throw();
};
struct SpeedMueHolder {
    SpeedInitMue *p;
    SpeedMueHolder(SpeedInitMue *v):p(v) {}
    ~SpeedMueHolder() throw();
};
/* SpeedInitOwner::mode: which ramp is running. One at a time: a new
 * EffectSpeed_ApplySpeedScale / EffectSpeed_ApplyGripScale is refused until
 * EffectSpeed_Stop sets it back to NONE. */
enum SpeedEffectMode {
    SPEEDFX_NONE = 0,
    SPEEDFX_SPEED_SCALE = 1,  /* clActionSpeedScale */
    SPEEDFX_GRIP_SCALE = 2    /* clActionMueScale */
};
struct SpeedInitOwner {
    class clCarObject *kart;
    int startFrame, endFrame, frame, step;
    unsigned char running;
    int mode;
    SpeedInitAction *active;
    SpeedScaleHolder scale;
    SpeedMueHolder mue;
    SpeedInitOwner(class clCarObject *);
    ~SpeedInitOwner();
};
#endif
