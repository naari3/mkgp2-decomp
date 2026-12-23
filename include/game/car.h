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

void CarObject_FrameUpdate(void *, int);
void CarObject_Init(struct CICar*,int,int,int,int,unsigned char,int,int,unsigned char,float,float,float);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CAR_H */
