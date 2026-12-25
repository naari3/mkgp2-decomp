#ifndef GAME_SOUNDMGR_SE_H
#define GAME_SOUNDMGR_SE_H

/* Declarations of this unit's functions that other units call, with the
 * definitions' types: the position goes by value (MWCC passes the address
 * of a copy the caller makes). Units that pass the address of their own
 * copy keep a pointer prototype where the by-value call puts the copies
 * in other stack slots (docs/open_work.md, "SoundMgr_*"). */

#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif

int SoundMgr_CountActiveSEInstances(unsigned int id);
#ifdef SOUNDMGR_PLAYSE_POS_PTR
/* The pointer view: the caller passes the address of its own copy. */
void SoundMgr_PlaySE_Positional(unsigned int se, struct Vec *pos, int ch);
#else
void SoundMgr_PlaySE_Positional(unsigned int se, struct Vec pos, int ch);
#endif
void SoundMgr_PlaySE_WithChannel(unsigned int id, struct Vec pos, int ch);
void SoundMgr_StopSE_OrSpecial(unsigned int id, int ch);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SOUNDMGR_SE_H */
