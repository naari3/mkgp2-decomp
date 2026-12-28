#ifndef GAME_CAR_H
#define GAME_CAR_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
struct KartDriver;

extern "C" {

struct clCarObject;
float KartItem_GetMaxSpeedWithBonus(struct clCarObject *self);

unsigned char CarObject_GetDrift(struct clCarObject *__restrict self, float *__restrict outTime);
void DebugOverlay_KartPhysicsForLocalPlayer(void);

}

#endif /* GAME_CAR_H */
