#ifndef GAME_CAR_H
#define GAME_CAR_H

extern "C" {

struct clCarObject;

unsigned char CarObject_GetDrift(struct clCarObject *__restrict self, float *__restrict outTime);
void DebugOverlay_KartPhysicsForLocalPlayer();

}

#endif /* GAME_CAR_H */
