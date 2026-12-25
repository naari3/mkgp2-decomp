#ifndef GAME_CAR_H
#define GAME_CAR_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
struct CICar;
struct KartDriver;

#ifdef __cplusplus
extern "C" {
#endif

struct clCarObject;
float KartItem_GetMaxSpeedWithBonus(struct clCarObject *self);
/* The kart constructor (clCarObject::clCarObject), parameters in its order. */
void CarObject_Init(struct CICar*,int,int,float,float,float,int,int,unsigned char,int,int,unsigned char);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char CarObject_GetDrift(struct clCarObject *__restrict self, float *__restrict outTime);
void DebugOverlay_KartPhysicsForLocalPlayer(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CAR_H */
