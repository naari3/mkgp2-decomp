#ifndef GAME_SOUNDMGR_SE_H
#define GAME_SOUNDMGR_SE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Vec;

#ifdef __cplusplus
extern "C" {
#endif

int SoundMgr_CountActiveSEInstances(int se);
void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
void SoundMgr_PlaySE_WithChannel(int, struct Vec *, int);
void SoundMgr_StopSE_OrSpecial(int se, int ch);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SOUNDMGR_SE_H */
