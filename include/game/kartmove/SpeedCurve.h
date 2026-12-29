#ifndef GAME_KARTMOVE_SPEEDCURVE_H
#define GAME_KARTMOVE_SPEEDCURVE_H

/* The kart class speed curves (inline functions, see types/Vec3c.h). */
#include "game/kartmove/CurveEval.h"
#include "game/types/KartSpeedClass.h"
#include "game/types/SpeedTable.h"
#include "game/types/math_fns.h"

/* The drive side of a kart: where it is on the speed curve of its class.
 * KartMovement's member at 0x8; the functions are in kartmove/SpeedCurve.h. */
struct SpeedCurve {
    /* 0x00 */ int speedClass;      /* enum KartSpeedClass: index into speedTable */
    /* 0x04 */ float progress;      /* KartMovement::SetTravelProgress */
    /* 0x08 */ float driveSpeed;
    /* 0x0C */ float throttle;
    /* 0x10 */ float brake;         /* slows the kart by brake * accel per frame; any brake caps the speed */
    /* 0x14 */ float accelScale;    /* scales the class acceleration */
    /* 0x18 */ unsigned char capped;
    /* 0x19 */ unsigned char reverse;
    /* 0x1A */ bool clamp;          /* top speed 200 km/h (VS) */
    /* 0x1C */ const SpeedTable *speedTable;
    /* 0x20 */ int numSpeedCurves;
    SpeedCurve(const SpeedTable *table, int curveCount, bool clampSpeed); /* inline, KartMovement.cpp */

    float LookupFromProgress(float t);

    float LookupFromSpeed(float t);

    void UpdateSpeedCap(float v);

    /* The speed (m/s) at the table's maximum progress. */
    float TopSpeed() const
    {
        float speed = 0.0f;
        for (int i = 0; i < Table().count; i++) {
            if (fabsf(Table().pts[i].key - Table().maxProgress) < 1.0f) {
                speed = Table().pts[i].speed;
                break;
            }
        }
        return speed;
    }
    /* The same, at most 200 km/h while clamped. */
    float ClampedTopSpeed() const
    {
        float speed = TopSpeed();
        if (clamp == 1) {
            if (speed >= 200.0f / 3.6f) {
                speed = 200.0f / 3.6f;
            }
        }
        return speed;
    }
    /* Moves the kart along the table, not past its end. */
    void SetProgress(float p)
    {
        /* Table() here changes four words in KartMovement::SetTravelProgress. */
        if (p > speedTable[speedClass].maxProgress) {
            p = speedTable[speedClass].maxProgress;
        }
        progress = p;
    }
    /* The table in use. */
    const SpeedTable &Table() const { return speedTable[speedClass]; }
    /* How far the kart is along the table, 0 to 1. */
    float ProgressRatio() const { return progress / speedTable[speedClass].maxProgress; }
};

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
    CurveEval((CurveKeyKV *)(CurveKey *)speedTable[speedClass].pts, speedTable[speedClass].count, t, &out);
    return out;
}

inline float SpeedCurve::LookupFromSpeed(float t) {
    float out;
    CurveEval((CurveKey *)speedTable[speedClass].pts, speedTable[speedClass].count, t, &out);
    if (clamp == 1 && out >= 200.0f / 3.6f) out = 200.0f / 3.6f;
    return out;
}
}

#endif /* GAME_KARTMOVE_SPEEDCURVE_H */
