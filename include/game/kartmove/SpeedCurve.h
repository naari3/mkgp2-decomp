#ifndef GAME_KARTMOVE_SPEEDCURVE_H
#define GAME_KARTMOVE_SPEEDCURVE_H

/* The kart class speed curves (inline functions, see types/Vec3c.h). */
#include "game/kartmove/CurveEval.h"

struct SpeedCurveTbl {
    CurveKey *keys;
    int n;
    float maxSpeed;
    float accel;
    float limit;
    float offset;
};

struct SpeedCurve {
    int idx;
    float speed;
    float prog;
    float throttle;
    float brake;      /* slows the kart by brake * accel per frame; any brake caps the speed */
    float accelScale; /* scales the class acceleration */
    unsigned char capped;
    char pad19;
    unsigned char clamp;
    char pad1b;
    SpeedCurveTbl *tbl;
};

extern "C" {
float SpeedCurve_LookupFromProgress(SpeedCurve *s, float t);
float SpeedCurve_LookupFromSpeed(SpeedCurve *s, float t);
inline void SpeedCurve_UpdateSpeedCap(SpeedCurve *s, float v) {
    float throttle = s->throttle;
    if (throttle <= s->tbl[s->idx].limit && s->brake <= 0.0f) {
        s->capped = 0;
        if (v <= 0.0) {
            s->prog = 0.0f;
            s->speed = 0.0f;
        } else {
            s->prog = v / 3.6f - s->tbl[s->idx].offset;
            if (s->prog < 0.0f) s->prog = 0.0f;
            s->speed = SpeedCurve_LookupFromSpeed(s, s->prog);
        }
    } else {
        float target;
        float a;
        float maxSpeed;
        float brake = s->brake;
        s->capped = 1;
        a = s->accelScale * s->tbl[s->idx].accel;
        maxSpeed = s->tbl[s->idx].maxSpeed;
        target = throttle * maxSpeed;
        brake *= a;
        s->speed = s->speed - brake;
        if (s->speed < 0.0f) s->speed = 0.0f;
        if (s->speed > target) {
            s->speed -= a;
            if (s->speed < target) s->speed = target;
        } else if (s->speed < target) {
            s->speed += a;
            if (s->speed > target) s->speed = target;
        }
        if (s->speed > maxSpeed) s->speed = maxSpeed;
        s->prog = SpeedCurve_LookupFromProgress(s, s->speed);
    }
}

inline float SpeedCurve_LookupFromProgress(SpeedCurve *s, float t) {
    float out;
    Curve_EvalCatmullRomInverse((CurveKeyKV *)s->tbl[s->idx].keys, s->tbl[s->idx].n, t, &out);
    return out;
}

inline float SpeedCurve_LookupFromSpeed(SpeedCurve *s, float t) {
    float out;
    Curve_EvalCatmullRom(s->tbl[s->idx].keys, s->tbl[s->idx].n, t, &out);
    if (s->clamp == 1 && out >= 55.555557f) out = 55.555557f;
    return out;
}
}

#endif /* GAME_KARTMOVE_SPEEDCURVE_H */
