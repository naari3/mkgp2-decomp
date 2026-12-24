#include "game/MathLib.h"
#include "game/Item.h"
#ifndef GAME_TORNADO_FRAGMENTS_TI_SHARED_H
#define GAME_TORNADO_FRAGMENTS_TI_SHARED_H

extern float *KartDriver_GetJointByIdx(void *kart, int joint);
extern float *KartDriver_GetKartRootMtx(struct KartDriver *kart);
struct ItemObject;
extern void SpriteSlot_Container_Free(struct ItemObject *self);

#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif

#endif
