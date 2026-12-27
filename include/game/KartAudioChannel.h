#ifndef GAME_KARTAUDIOCHANNEL_H
#define GAME_KARTAUDIOCHANNEL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct KartAudioChannel;

#ifdef __cplusplus
extern "C" {
#endif

struct KartAudioChannel *AudioChannel_DtorWithSeStop(struct KartAudioChannel *self, short flags);
void KartAudioChannel_ResetSEsAndSetFlag(struct KartAudioChannel *self, unsigned char flag);
void SoundVolumePan_Update(struct KartAudioChannel *self);
void SoundObj_PlaySE_Direct(struct KartAudioChannel *self, unsigned int mask);
void KartItemAudio_PlaySEByItemId(struct KartAudioChannel *self, int itemId);
void SoundObj_PlaySE(struct KartAudioChannel *self, int ofs);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/KartAudioChannel.h"

#ifdef __cplusplus
extern "C" {
#endif

void KartAudioChannel_PlayColorMatchSE(KartAudioChannel *self, int ground0, int ground1, float speed);
void KartAudioChannel_PlayJumpSE(KartAudioChannel *self, int kind);
void KartAudioChannel_StopSE8a(KartAudioChannel *self, unsigned char clear);
void KartAudioChannel_SetMode(KartAudioChannel *self, int state);
unsigned char KartItemAudio_IsVoicedItem(KartAudioChannel *self, int id);
void KartItemAudio_PlayHitConfirmSE(KartAudioChannel *self, int itemId);
void KartItemAudio_PlayThrowConfirmSE(KartAudioChannel *self, int itemId);
void KartItemAudio_StopSEByItemId(KartAudioChannel *self, int itemId);
void MediaBoard_PollCompletion(KartAudioChannel *self, float value);
void SoundCtrl_SetVolume(KartAudioChannel *self, float volume);

#ifdef __cplusplus
}
#endif

#endif /* GAME_KARTAUDIOCHANNEL_H */
