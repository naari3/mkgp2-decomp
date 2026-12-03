/* KartAudioChannel: per-kart SE channel state. */

#include "game/types/KartAudioChannel.h"

extern const float lbl_806D2940;
extern void SoundMgr_Stop(int id);

void KartAudioChannel_Init(KartAudioChannel *self, void *owner, unsigned char flag,
                           unsigned char flag6, int channel, int param0C)
{
    self->owner = owner;
    self->enabled = flag;
    self->muted = flag;
    self->flag6 = flag6;
    self->channel = channel;
    self->source = (struct SoundSource *)param0C;
    self->targetVol = lbl_806D2940;
    self->vol = lbl_806D2940;
    self->playing = 0;
    self->targetPitch = lbl_806D2940;
    self->pitch = lbl_806D2940;
    self->mode = 0;
    self->pendingStopSE = -1;
    self->stopTimer = 0;
    self->surfaceSE = -1;
    self->skidState = -1;
}

void KartAudioChannel_ResetSEsAndSetFlag(KartAudioChannel *self, unsigned char flag)
{
    SoundMgr_Stop(((self->channel & 0xf) << 27) | 0x52);
    SoundMgr_Stop(((self->channel & 0xf) << 27) | 0x51);
    SoundMgr_Stop(((self->channel & 0xf) << 27) | 0x50);
    self->muted = flag;
}
