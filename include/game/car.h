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
void CarObject_FrameUpdate(struct clCarObject *self, unsigned int buttons);
float KartItem_GetMaxSpeedWithBonus(struct clCarObject *self);
/* The kart constructor (clCarObject::clCarObject), parameters in its order. */
void CarObject_Init(struct CICar*,int,int,float,float,float,int,int,unsigned char,int,int,unsigned char);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CAR_H */
