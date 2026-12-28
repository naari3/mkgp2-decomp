#ifndef GAME_SOUNDMGR_SE_H
#define GAME_SOUNDMGR_SE_H

/* Declarations of this unit's functions that other units call, with the
 * definitions' types: the position goes by value (MWCC passes the address
 * of a copy the caller makes). */

#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

int SoundMgr_CountActiveSEInstances(unsigned int id);
void SoundMgr_PlaySE_Positional(unsigned int se, struct Vec pos, int ch);
void SoundMgr_PlaySE_WithChannel(unsigned int id, Vec pos, int channel);
void SoundMgr_StopSE_OrSpecial(unsigned int id, int ch);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SOUNDMGR_SE_H */
