#ifndef GAME_TYPES_CLEFFECTSPEED_H
#define GAME_TYPES_CLEFFECTSPEED_H

#include "game/types/FrameCounter.h"

/* The kart's speed effect, owned by clCarObject (car.cpp); members in
 * game/ef_speed.cpp. The counterpart of clEffectSteering, whose debug text
 * gives the class name this one is modelled on. */
#include <memory>
class clCarObject;
extern "C++" {
namespace nsEffectSpeed {
class clAction;
class clActionSpeedScale;
class clActionMueScale;
}

/* clEffectSpeed::mode: which ramp is running. One at a time: a new
 * ApplySpeedScale / ApplyGripScale is refused until Stop sets it back to
 * NONE. */
enum SpeedEffectMode {
    SPEEDFX_NONE = 0,
    SPEEDFX_SPEED_SCALE = 1,  /* clActionSpeedScale */
    SPEEDFX_GRIP_SCALE = 2    /* clActionMueScale */
};
struct clEffectSpeed {
    clCarObject *kart;
    FrameCounter counter;     /* 0x04 frames the effect runs */
    int mode;                 /* 0x18 SpeedEffectMode */
    nsEffectSpeed::clAction *active;
    std::auto_ptr<nsEffectSpeed::clActionSpeedScale> scale;
    std::auto_ptr<nsEffectSpeed::clActionMueScale> mue;
    clEffectSpeed(clCarObject *);
    ~clEffectSpeed();

    bool ApplySpeedScale(float sec, float value);
    bool ApplyGripScale(float sec, float value);
    bool TickTimer();
    void Stop();
    bool StartUnused(float sec);
    template <class T>
    bool Start(int newMode, const std::auto_ptr<T> &action, float sec) {
        if (mode != SPEEDFX_NONE) {
            return false;
        }
        mode = newMode;
        counter.Restart((int)(60.0f * (60.0f * sec)));
        active = 0;
        active = action.get();
        return true;
    }
};
} /* extern "C++" */
#endif /* GAME_TYPES_CLEFFECTSPEED_H */
