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

#endif /* GAME_KARTAUDIOCHANNEL_H */
