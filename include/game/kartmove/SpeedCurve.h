#ifndef GAME_KARTMOVE_SPEEDCURVE_H
#define GAME_KARTMOVE_SPEEDCURVE_H

/* The kart class speed curves (inline functions, see types/Vec3c.h). */
#include "game/kartmove/CurveEval.h"
#include "game/types/SpeedCurve.h"

extern "C" {
inline void SpeedCurve::UpdateSpeedCap(float v) {
    float throttle = this->throttle;
    if (throttle <= speedTable[speedClass].coastLimit && this->brake <= 0.0f) {
        capped = 0;
        if (v <= 0.0) {
            driveSpeed = 0.0f;
            progress = 0.0f;
        } else {
            driveSpeed = v / 3.6f - speedTable[speedClass].coastOffset;
            if (driveSpeed < 0.0f) driveSpeed = 0.0f;
            progress = LookupFromSpeed(driveSpeed);
        }
    } else {
        float target;
        float a;
        float maxSpeed;
        float brake = this->brake;
        capped = 1;
        a = accelScale * speedTable[speedClass].accel;
        maxSpeed = speedTable[speedClass].maxProgress;
        target = throttle * maxSpeed;
        brake *= a;
        progress = progress - brake;
        if (progress < 0.0f) progress = 0.0f;
        if (progress > target) {
            progress -= a;
            if (progress < target) progress = target;
        } else if (progress < target) {
            progress += a;
            if (progress > target) progress = target;
        }
        if (progress > maxSpeed) progress = maxSpeed;
        driveSpeed = LookupFromProgress(progress);
    }
}

inline float SpeedCurve::LookupFromProgress(float t) {
    float out;
    Curve_EvalCatmullRomInverse((CurveKeyKV *)(CurveKey *)speedTable[speedClass].pts, speedTable[speedClass].count, t, &out);
    return out;
}

inline float SpeedCurve::LookupFromSpeed(float t) {
    float out;
    Curve_EvalCatmullRom((CurveKey *)speedTable[speedClass].pts, speedTable[speedClass].count, t, &out);
    if (clamp == 1 && out >= 55.555557f) out = 55.555557f;
    return out;
}
}

#endif /* GAME_KARTMOVE_SPEEDCURVE_H */
