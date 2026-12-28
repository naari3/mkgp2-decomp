#ifndef GAME_TYPES_SPEEDCURVE_H
#define GAME_TYPES_SPEEDCURVE_H

#include "game/types/SpeedTable.h"

/* The drive side of a kart: where it is on the speed curve of its class.
 * KartMovement's member at 0x8; the functions are in kartmove/SpeedCurve.h. */
struct SpeedCurve {
    /* 0x00 */ int speedClass;      /* index into speedTable */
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
};

#endif /* GAME_TYPES_SPEEDCURVE_H */
