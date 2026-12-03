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

/*
 * SoundVolumePan_Update @ 0x80058F5C..0x800594D4: per-frame update of a
 * kart audio channel (layout set up by KartAudioChannel_Init). Fades the
 * engine loop volume (0x10/0x14) and the second channel (0x1C/0x20) toward
 * their targets in steps of 0.1, starts/stops the loop SEs, pushes volume
 * and pitch, and drives the 0x8A skid SE. SE ids are
 * ((channel & 0xF) << 27) | base, as in KartItemAudio.c.
 */

#include "game/types/Vec3.h"

extern const Vec3 KartItemAudio_PlaySEByItemId_rodata_802EDD24;
extern const Vec3 SoundVolumePan_Update_rodata_802EDD30;
extern int SoundMgr_PlaySE(unsigned int sound_id);
extern void SoundMgr_SetPos(unsigned int sound_id, Vec3 *pos);
extern void SoundMgr_Stop();
extern void SoundMgr_SetPitch();
extern unsigned char SoundMgr_IsActive();
extern int Clamp_Int(int v, int lo, int hi);

#define KAC_SE_ID(self, base) (((self->channel & 0xF) << 27) | (base))

#define KAC_PLAY_POSITIONAL(self, base)                     \
    SoundMgr_PlaySE(KAC_SE_ID(self, base));                 \
    if (self->muted == 0) {                            \
        float *mtx = (float *)self->source;                             \
        if (mtx != 0) {                                     \
            Vec3 pos = KartItemAudio_PlaySEByItemId_rodata_802EDD24;                        \
            pos.x = mtx[3];                                 \
            pos.y = mtx[7];                                 \
            pos.z = mtx[11];                                \
            SoundMgr_SetPos(KAC_SE_ID(self, base), &pos);       \
        }                                                   \
    }

/* Inline (not the macro) so its Vec3 gets the stack slot after the
 * skid position update's. */
static inline void KAC_PlaySkid(KartAudioChannel *self)
{
    KAC_PLAY_POSITIONAL(self, 0x8A);
}

void SoundVolumePan_Update(KartAudioChannel *self)
{
    int pitch;

    if (self->pendingStopSE >= 0) {
        if (--self->stopTimer <= 0) {
            SoundMgr_Stop(self->pendingStopSE | ((self->channel & 0xF) << 27));
            self->pendingStopSE = -1;
        }
    }

    if (self->vol != self->targetVol) {
        if (self->vol > self->targetVol) {
            self->vol -= 0.1f;
            if (self->vol < self->targetVol) {
                self->vol = self->targetVol;
            }
        } else {
            self->vol += 0.1f;
            if (self->vol > self->targetVol) {
                self->vol = self->targetVol;
            }
        }
    }
    if (self->vol <= 0.0f) {
        self->targetVol = 0.0f;
        self->vol = 0.0f;
        if (self->playing == 1) {
            switch (self->mode) {
            case 0:
                SoundMgr_Stop(KAC_SE_ID(self, 0x51));
                break;
            case 1:
                SoundMgr_Stop(KAC_SE_ID(self, 0x52));
                break;
            }
            self->playing = 0;
        }
    } else if (self->playing == 0) {
        self->playing = 1;
        if (self->enabled == 1) {
            switch (self->mode) {
            case 0:
                KAC_PLAY_POSITIONAL(self, 0x51);
                break;
            case 1:
                KAC_PLAY_POSITIONAL(self, 0x52);
                break;
            }
        }
    }
    if (self->playing == 1) {
        switch (self->mode) {
        case 0:
            SoundMgr_SetPitch(KAC_SE_ID(self, 0x51), (int)(16380.0f * self->vol));
            break;
        case 1:
            SoundMgr_SetPitch(KAC_SE_ID(self, 0x52), (int)(16380.0f * self->vol));
            break;
        }
    }

    if (self->pitch != self->targetPitch) {
        if (self->pitch > self->targetPitch) {
            self->pitch -= 0.1f;
            if (self->pitch < self->targetPitch) {
                self->pitch = self->targetPitch;
            }
        } else {
            self->pitch += 0.1f;
            if (self->pitch > self->targetPitch) {
                self->pitch = self->targetPitch;
            }
        }
    }
    if (self->pitch <= 0.0f) {
        self->targetPitch = 0.0f;
        self->pitch = 0.0f;
    }
    if (!SoundMgr_IsActive(KAC_SE_ID(self, 0x50)) && self->enabled == 1) {
        KAC_PLAY_POSITIONAL(self, 0x50);
    }
    pitch = Clamp_Int((int)(8192.0f * self->pitch) + 0x2000, 0x2000, 0x3F80);
    if (SoundMgr_IsActive(KAC_SE_ID(self, 0x50)) == 1 && self->enabled == 1) {
        SoundMgr_SetPitch(KAC_SE_ID(self, 0x50), (unsigned short)pitch);
    }

    if (self->skidState == 2) {
        if (self->pitch > 0.01f) {
            if (!SoundMgr_IsActive(KAC_SE_ID(self, 0x8A))) {
                self->skidState = 2;
                KAC_PlaySkid(self);
            }
            if (self->source != 0) {
                float *mtx = (float *)self->source;
                Vec3 pos = SoundVolumePan_Update_rodata_802EDD30;
                pos.x = mtx[3];
                pos.y = mtx[7];
                pos.z = mtx[11];
                SoundMgr_SetPos(KAC_SE_ID(self, 0x8A), &pos);
            }
        } else if (self->skidState != -1) {
            SoundMgr_Stop(KAC_SE_ID(self, 0x8A));
        }
    }
}

#pragma push
#pragma exceptions off
/*
 * SoundObj_PlaySE_Direct @ 0x800594D4 (size 0xA8).
 *
 * Singleton TU: dtk reversed-extab group `auto_SoundObj_PlaySE_Dire_text`
 * is a 1-function bundle with its own extab/extabindex entries
 * (8B / 12B; flags 0x100A0000: has elf-vector, large frame, r30-r31 saved).
 *
 * Behavior:
 *   1) Always fire SoundMgr_PlaySE(mask | (self->channel_bits & 0xF) << 0x1B).
 *      The 4-bit channel id at +0x8 is rotated into the upper portion of
 *      the sound-id word.
 *   2) If the +0x4 gate byte is clear and the sub pointer at +0xC is
 *      non-null, build a local Vec3 by (a) struct-copying the constant
 *      template at KartItemAudio_PlaySEByItemId_rodata_802EDD24 (12 bytes, all-zero in the rom but emitted
 *      via lwz/stw so source must mirror that shape) and (b) overwriting
 *      each lane with sub->fXX. Pass &local as the second arg to
 *      SoundMgr_SetPos, reusing the same channel-id expression (CW 1.3.2
 *      does NOT CSE the `(self+8 & 0xF) << 0x1B` recompute).
 *
 * Struct shapes (opaque, byte offsets only):
 *   self  +0x4  : u8  gate (skip Vec3 branch when non-zero)
 *   self  +0x8  : u32 packed flags; low nibble = channel id
 *   self  +0xC  : sub*
 *   sub   +0xC  : float x
 *   sub   +0x1C : float y
 *   sub   +0x2C : float z
 */

#include "game/types/SoundSource.h"

#pragma exceptions on
void SoundObj_PlaySE_Direct(KartAudioChannel *self, unsigned int mask) {
    Vec3 local;

    SoundMgr_PlaySE(mask | (self->channel & 0xF) << 0x1B);

    if (self->muted == 0) {
        struct SoundSource *sub = self->source;
        if (sub != 0) {
            local = KartItemAudio_PlaySEByItemId_rodata_802EDD24;
            local.x = sub->x;
            local.y = sub->y;
            local.z = sub->z;
            SoundMgr_SetPos(
                mask | (self->channel & 0xF) << 0x1B, &local);
        }
    }
}
#pragma pop

#pragma push
#pragma exceptions off

extern float Saturate_Double(float v, float lo, float hi);
extern const float lbl_806D2954;

#pragma exceptions on
void SoundCtrl_SetVolume(KartAudioChannel *self, float volume) {
    self->targetPitch =
        Saturate_Double(volume, lbl_806D2940, lbl_806D2954);
}
#pragma pop

/* Change the channel's engine state; leaving state 0 or 1 stops that
 * state's looping SE. */

extern void SoundMgr_Stop(unsigned int id);

void KartAudioChannel_Set24WithSeStop(KartAudioChannel *self, int state)
{
    if (self->mode != state) {
        switch (self->mode) {
        case 0:
            SoundMgr_Stop(((self->channel & 0xf) << 27) | 0x51);
            break;
        case 1:
            SoundMgr_Stop(((self->channel & 0xf) << 27) | 0x52);
            break;
        default:
            return;
        }
        self->playing = 0;
    }
    self->mode = state;
}

#pragma push
#pragma exceptions off

#pragma exceptions on
void MediaBoard_PollCompletion(KartAudioChannel *self, float value) {
    self->targetVol =
        Saturate_Double(value, lbl_806D2940, lbl_806D2954);
}
#pragma pop

/* KartAudioChannel_PlayColorMatchSE @ 0x8005967C (size 0x1B0).
 * Picks the surface SE for the two ground types under the kart (the lower
 * table index wins; speed <= 0 means "no surface"), and when it changed,
 * stops the previous loop and starts the new one (plus its positional copy
 * at the kart when the channel has a source and is not muted). */
#include "game/types/Vec.h"

typedef struct SurfaceSE {
    unsigned int ground;
    int se;
} SurfaceSE;

extern SurfaceSE KartAudioChannel_PlayColorMatchSE_rodata_802EDCBC[13];
extern unsigned int Terrain_ApplyCup2FlagPatch(int flags);

void KartAudioChannel_PlayColorMatchSE(KartAudioChannel *self, int ground0, int ground1, float speed)
{
    unsigned int type0;
    unsigned int type1;
    int idx0;
    int idx1;
    int i;
    int idx;
    int se;
    SoundSource *src;

    if (self->enabled == 0) {
        return;
    }
    if (speed <= lbl_806D2940) {
        ground0 = 0;
        ground1 = 0;
    }
    type0 = Terrain_ApplyCup2FlagPatch(ground0);
    type1 = Terrain_ApplyCup2FlagPatch(ground1);

    idx0 = 12;
    idx1 = 12;
    for (i = 0; i < 13; i++) {
        if (type0 == KartAudioChannel_PlayColorMatchSE_rodata_802EDCBC[i].ground) {
            idx0 = i;
            break;
        }
    }
    for (i = 0; i < 13; i++) {
        if (type1 == KartAudioChannel_PlayColorMatchSE_rodata_802EDCBC[i].ground) {
            idx1 = i;
            break;
        }
    }
    idx = (idx0 < idx1) ? idx0 : idx1;

    if (self->surfaceSE == KartAudioChannel_PlayColorMatchSE_rodata_802EDCBC[idx].se) {
        return;
    }
    if (self->surfaceSE >= 0) {
        SoundMgr_Stop(self->surfaceSE | ((self->channel & 0xf) << 27));
    }
    self->surfaceSE = KartAudioChannel_PlayColorMatchSE_rodata_802EDCBC[idx].se;
    se = self->surfaceSE;
    if (se >= 0) {
        SoundMgr_PlaySE(se | ((self->channel & 0xf) << 27));
        if (self->muted == 0) {
            src = self->source;
            if (src != 0) {
                Vec3 pos = KartItemAudio_PlaySEByItemId_rodata_802EDD24;
                pos.x = src->x;
                pos.y = src->y;
                pos.z = src->z;
                SoundMgr_SetPos(se | ((self->channel & 0xf) << 27), &pos);
            }
        }
    }
}

