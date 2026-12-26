#ifndef GAME_KARTMOVE_SPEEDCURVE_H
#define GAME_KARTMOVE_SPEEDCURVE_H

/* The kart class speed curves (inline functions, see types/Vec3c.h). */
#include "game/kartmove/CurveEval.h"
#include "game/types/SpeedCurve.h"

extern "C" {
float SpeedCurve_LookupFromProgress(SpeedCurve *s, float t);
float SpeedCurve_LookupFromSpeed(SpeedCurve *s, float t);
inline void SpeedCurve_UpdateSpeedCap(SpeedCurve *s, float v) {
    float throttle = s->throttle;
    if (throttle <= s->speedTable[s->speedClass].coastLimit && s->brake <= 0.0f) {
        s->capped = 0;
        if (v <= 0.0) {
            s->driveSpeed = 0.0f;
            s->progress = 0.0f;
        } else {
            s->driveSpeed = v / 3.6f - s->speedTable[s->speedClass].coastOffset;
            if (s->driveSpeed < 0.0f) s->driveSpeed = 0.0f;
            s->progress = SpeedCurve_LookupFromSpeed(s, s->driveSpeed);
        }
    } else {
        float target;
        float a;
        float maxSpeed;
        float brake = s->brake;
        s->capped = 1;
        a = s->accelScale * s->speedTable[s->speedClass].accel;
        maxSpeed = s->speedTable[s->speedClass].maxProgress;
        target = throttle * maxSpeed;
        brake *= a;
        s->progress = s->progress - brake;
        if (s->progress < 0.0f) s->progress = 0.0f;
        if (s->progress > target) {
            s->progress -= a;
            if (s->progress < target) s->progress = target;
        } else if (s->progress < target) {
            s->progress += a;
            if (s->progress > target) s->progress = target;
        }
        if (s->progress > maxSpeed) s->progress = maxSpeed;
        s->driveSpeed = SpeedCurve_LookupFromProgress(s, s->progress);
    }
}

inline float SpeedCurve_LookupFromProgress(SpeedCurve *s, float t) {
    float out;
    Curve_EvalCatmullRomInverse((CurveKeyKV *)(CurveKey *)s->speedTable[s->speedClass].pts, s->speedTable[s->speedClass].count, t, &out);
    return out;
}

inline float SpeedCurve_LookupFromSpeed(SpeedCurve *s, float t) {
    float out;
    Curve_EvalCatmullRom((CurveKey *)s->speedTable[s->speedClass].pts, s->speedTable[s->speedClass].count, t, &out);
    if (s->clamp == 1 && out >= 55.555557f) out = 55.555557f;
    return out;
}
}

#endif /* GAME_KARTMOVE_SPEEDCURVE_H */
