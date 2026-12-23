#include "game/MathLib.h"
#ifndef GAME_TORNADO_FRAGMENTS_TI_SHARED_H
#define GAME_TORNADO_FRAGMENTS_TI_SHARED_H

extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *object);
extern float *KartDriver_GetJointByIdx(void *kart, int joint);
extern float *KartDriver_GetKartRootMtx(void *kart);
extern void SpriteSlot_Container_Free(void *self);
extern int Item_AdvanceTrackedHomingState(void *target, float *pos, float speed);

#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif

#endif
