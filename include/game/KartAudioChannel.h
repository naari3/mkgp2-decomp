#ifndef GAME_KARTAUDIOCHANNEL_H
#define GAME_KARTAUDIOCHANNEL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void AudioChannel_DtorWithSeStop(void *, int);
void SoundObj_PlaySE(void *, int);
void SoundObj_PlaySE_Direct(void *snd, int id);
void SoundVolumePan_Update(void *snd);

#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTAUDIOCHANNEL_H */
