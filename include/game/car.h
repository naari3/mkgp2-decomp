#ifndef GAME_CAR_H
#define GAME_CAR_H

void DebugOverlay_KartPhysicsForLocalPlayer();
extern "C" {

struct clCarObject;

unsigned char CarObject_GetDrift(struct clCarObject *__restrict self, float *__restrict outTime);

}

#endif /* GAME_CAR_H */
