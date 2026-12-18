/* The kart's sound channel, 0x80058DE8..0x8005AA04: engine, surface, item
 * and voice sounds of one kart (eight split units joined). The file's tables stand at its top, in
 * .rodata order. */
#include "game/types/KartAudioChannel.h"
#include "game/types/SoundSource.h"
#include "game/types/Vec3.h"

extern void SoundMgr_Stop(int id);
extern int SoundMgr_PlaySE(unsigned int id);
extern void SoundMgr_SetPos(unsigned int id, Vec3 *pos);
extern void SoundMgr_SetPitch();
extern unsigned char SoundMgr_IsActive();
extern int Clamp_Int(int v, int lo, int hi);
extern float Saturate_Double(float v, float lo, float hi);
extern unsigned int Terrain_ApplyCup2FlagPatch(int flags);
extern int ItemAlias_DestToSource(unsigned int itemDestId, void *aliasOut);
extern int isJapanese(void);
extern void MemoryManager_TimedFree(void *);
extern void WeatherSystem_SetDuckLoopCA();
extern void WeatherSystem_SetDuckLoopA8();

/* Surface sound of a ground type; the list ends with ground 0. */
typedef struct SurfaceSE {
    unsigned int ground;
    int se;
} SurfaceSE;

/* .rodata 0x802EDC70..0x802EDD54 */
/* per-character voice base */
const int KartItemAudio_PlaySEByItemId_rodata_802EDC70[13] = {
    0xD7, 0xEC, 0x101, 0x116, 0x12B, 0x141, 0x156, 0x16B, 0x180, 0x195, 0x1AA, 0x1C0, 0x1D5,
};
const int IsAudioMutedItem_rodata_802EDCA4[6] = { 0x52, 0x53, 0xA7, 0x10A, 0x2A, 0xFB };
const SurfaceSE KartAudioChannel_PlayColorMatchSE_rodata_802EDCBC[13] = {
    { 4, 126 }, { 2048, 119 }, { 8, 118 }, { 64, 118 },
    { 128, 118 }, { 16, 124 }, { 1, 115 }, { 2, 115 },
    { 32, 116 }, { 512, 122 }, { 256, 121 }, { 1024, 127 },
    { 0, -1 }
};
const Vec3 KartItemAudio_PlaySEByItemId_rodata_802EDD24 = { 0.0f, 0.0f, 0.0f };
const Vec3 SoundVolumePan_Update_rodata_802EDD30 = { 0.0f, 0.0f, 0.0f };



#define CHANNEL_SE(self, id) ((((self)->channel & 0xF) << 27) | (id))

KartAudioChannel *AudioChannel_DtorWithSeStop(KartAudioChannel *self, short flags) {
    if (self != 0) {
        SoundMgr_Stop(CHANNEL_SE(self, 0x50));
        SoundMgr_Stop(CHANNEL_SE(self, 0x51));
        SoundMgr_Stop(CHANNEL_SE(self, 0x52));
        if (self->surfaceSE >= 0) {
            SoundMgr_Stop(self->surfaceSE | ((self->channel & 0xF) << 27));
        }
        if (self->skidState != -1) {
            SoundMgr_Stop(CHANNEL_SE(self, 0x8A));
            self->skidState = -1;
        }
        if (flags > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

void KartAudioChannel_Init(KartAudioChannel *self, int charId, unsigned char flag,
                           unsigned char flag6, int channel, struct SoundSource *source)
{
    self->charId = charId;
    self->enabled = flag;
    self->muted = flag;
    self->flag6 = flag6;
    self->channel = channel;
    self->source = source;
    self->targetVol = 0.0f;
    self->vol = 0.0f;
    self->playing = 0;
    self->targetPitch = 0.0f;
    self->pitch = 0.0f;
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
 * ((channel & 0xF) << 27) | base.
 */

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

/* Play SE `mask` on the channel, with its positional copy at the kart when
 * the channel has a source and is not the player's own. The struct copy of
 * the zero vector is kept by CW although every member is overwritten. */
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

void SoundCtrl_SetVolume(KartAudioChannel *self, float volume) {
    self->targetPitch =
        Saturate_Double(volume, 0.0f, 1.0f);
}

/* Change the channel's engine state; leaving state 0 or 1 stops that
 * state's looping SE. */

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

void MediaBoard_PollCompletion(KartAudioChannel *self, float value) {
    self->targetVol =
        Saturate_Double(value, 0.0f, 1.0f);
}

/* KartAudioChannel_PlayColorMatchSE @ 0x8005967C (size 0x1B0).
 * Picks the surface SE for the two ground types under the kart (the lower
 * table index wins; speed <= 0 means "no surface"), and when it changed,
 * stops the previous loop and starts the new one (plus its positional copy
 * at the kart when the channel has a source and is not muted). */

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
    if (speed <= 0.0f) {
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

/*
 * KartItemAudio_PlaySEByItemId: plays the character voice line that goes
 * with using an item. The voice SE id is (per-character voice base +
 * per-item offset); six item ids have no voice. Every played voice is
 * followed by the positional update and pendingStopSE (0x28) is reset to -1.
 *
 * The target addresses the voice table, the exclusion list and the zero
 * vector through one hoisted base (table, then +0x34 / +0xB4), which CW
 * emits only for objects defined in the same file: the tables at the top.
 */

static inline unsigned char KartItemAudio_IsVoicedItem(int itemId) {
    const int *p = IsAudioMutedItem_rodata_802EDCA4;
    int i;
    for (i = 0; i < 6; i++, p++) {
        if (itemId == *p) {
            return 0;
        }
    }
    return 1;
}

#define KIA_PLAY_VOICE(self, ofs)                                       \
    if (self->flag6 != 0) {                                           \
        int se = KartItemAudio_PlaySEByItemId_rodata_802EDC70[self->charId] + (ofs);                    \
        isJapanese();                                                   \
        SoundMgr_PlaySE(se | ((self->channel & 0xF) << 27));            \
        if (self->muted == 0) {                                    \
            float *mtx = (float *)self->source;                                     \
            if (mtx != 0) {                                             \
                Vec3 pos = KartItemAudio_PlaySEByItemId_rodata_802EDD24;                                \
                pos.x = mtx[3];                                         \
                pos.y = mtx[7];                                         \
                pos.z = mtx[11];                                        \
                SoundMgr_SetPos(se | ((self->channel & 0xF) << 27), &pos);  \
            }                                                           \
        }                                                               \
        self->pendingStopSE = -1;                                         \
    }

#pragma exceptions on

void KartItemAudio_PlaySEByItemId(KartAudioChannel *self, int itemId) {
    unsigned char aliasScratch[4];
    int srcId;

    if (!KartItemAudio_IsVoicedItem(itemId)) {
        return;
    }
    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, aliasScratch);
    } else {
        srcId = itemId;
    }
    switch (srcId) {
    case 0x8:
    case 0x2B:
    case 0x2D:
    case 0x37:
    case 0x38:
    case 0x42:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x4A:
    case 0x4B:
    case 0x4D:
    case 0x50:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x65:
    case 0x69:
    case 0x137:
        KIA_PLAY_VOICE(self, 0xC);
        break;
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x121:
        KIA_PLAY_VOICE(self, 0x3);
        break;
    case 0x3D:
    case 0x3F:
        KIA_PLAY_VOICE(self, 0xD);
        break;
    case 0x64:
        KIA_PLAY_VOICE(self, 0xE);
        break;
    case 0x3E:
    case 0x4F:
    case 0x63:
        KIA_PLAY_VOICE(self, 0xF);
        break;
    case 0x39:
    case 0x3B:
        KIA_PLAY_VOICE(self, 0x10);
        break;
    case 0x53:
        break;
    case 0x3C:
    case 0x49:
    case 0x4C:
    default:
        KIA_PLAY_VOICE(self, 0xE);
        break;
    }
}

/*
 * SoundObj_PlaySE, 0x80059E70..0x80059F70: plays a character voice line
 * (voice base + offset) and its positional update.
 */

#pragma exceptions on

void SoundObj_PlaySE(KartAudioChannel *self, int ofs)
{
    int se;

    if (self->flag6 != 0) {
        se = ofs + KartItemAudio_PlaySEByItemId_rodata_802EDC70[self->charId];
        if (isJapanese() == 1 && self->charId == 10 && ofs == 0) {
            se = 0x1BF;
        }
        SoundMgr_PlaySE(se | ((self->channel & 0xF) << 27));
        if (self->muted == 0) {
            float *mtx = (float *)self->source;
            if (mtx != 0) {
                Vec3 pos = KartItemAudio_PlaySEByItemId_rodata_802EDD24;
                pos.x = mtx[3];
                pos.y = mtx[7];
                pos.z = mtx[11];
                SoundMgr_SetPos(se | ((self->channel & 0xF) << 27), &pos);
            }
        }
        self->pendingStopSE = -1;
    }
}

/* Stop SE 0x8A on the kart's channel; optionally forget its handle. */

void KartAudioChannel_StopSE8a(KartAudioChannel *self, unsigned char clear)
{
    if (self->skidState != -1) {
        SoundMgr_Stop(((self->channel & 0xf) << 27) | 0x8a);
        if (clear == 1) {
            self->skidState = -1;
        }
    }
}

/* Play the jump SE for a jump kind (0..2), and its positional copy at the
 * kart when the channel has a source and is not muted. */

void KartAudioChannel_PlayJumpSE(KartAudioChannel *self, int kind)
{
    unsigned int id;
    SoundSource *src;

    switch (kind) {
    case 0:
        id = 0x8b;
        break;
    case 1:
        id = 0x8c;
        break;
    case 2:
        id = 0x8a;
        break;
    default:
        return;
    }
    self->skidState = kind;
    SoundMgr_PlaySE(id | ((self->channel & 0xf) << 27));
    if (self->muted == 0) {
        src = self->source;
        if (src != 0) {
            Vec3 pos = KartItemAudio_PlaySEByItemId_rodata_802EDD24;
            pos.x = src->x;
            pos.y = src->y;
            pos.z = src->z;
            SoundMgr_SetPos(id | ((self->channel & 0xf) << 27), &pos);
        }
    }
}

#pragma push
#pragma exceptions off

int IsAudioMutedItem(void *self, int id) {
    const int *p = IsAudioMutedItem_rodata_802EDCA4;
    int i;

    for (i = 0; i < 6; i++, p++) {
        if (id == *p) {
            return 0;
        }
    }
    return 1;
}
#pragma pop

/*
 * KartItemAudio item-SE dispatchers.
 *
 *   KartItemAudio_StopSEByItemId     @ 0x8005A140 (size 0x1D4)
 *   KartItemAudio_PlayHitConfirmSE   @ 0x8005A314 (size 0x324)
 *   KartItemAudio_PlayThrowConfirmSE @ 0x8005A638 (size 0x3CC)
 *
 * All three take (KartAudioChannel *self, int itemId). itemIds < 0x115 are
 * canonicalized through ItemAlias_DestToSource first. The SE id is built as
 * ((self->channel & 0xF) << 27) | <seBase> (clrlslwi + ori in the target).
 *
 * If self->muted == 0 and self->mtx != NULL, every played SE is
 * followed by a positional update (SoundMgr_SetPos) using the translation
 * column of the 3x4 matrix at self->mtx ([3], [7], [11]). The Vec3 is
 * initialized from the shared zero vector KartItemAudio_PlaySEByItemId_rodata_802EDD24 and then overwritten
 * component-wise (the dead struct copy is emitted by CW and kept).
 *
 * StopSE / PlayHit are sparse switches that CW lowers to a comparison tree;
 * PlayThrowConfirmSE is dense enough to get a jump table
 * (jumptable_803F9968 in .data).
 */

#define KIA_SE_ID(self, base) (((self->channel & 0xF) << 27) | (base))

/* Play SE `base`, then update its 3D position from the kart matrix when
 * this audio context belongs to a remote kart with a valid matrix. */
#define KIA_PLAY_POSITIONAL(self, base)                     \
    SoundMgr_PlaySE(KIA_SE_ID(self, base));                 \
    if (self->muted == 0) {                            \
        float *mtx = (float *)self->source;                             \
        if (mtx != 0) {                                     \
            Vec3 pos = KartItemAudio_PlaySEByItemId_rodata_802EDD24;                        \
            pos.x = mtx[3];                                 \
            pos.y = mtx[7];                                 \
            pos.z = mtx[11];                                \
            SoundMgr_SetPos(KIA_SE_ID(self, base), &pos);       \
        }                                                   \
    }

#pragma exceptions on

void KartItemAudio_StopSEByItemId(KartAudioChannel *self, int itemId) {
    unsigned char aliasScratch[4];
    int srcId;

    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, aliasScratch);
    } else {
        srcId = itemId;
    }
    switch (srcId) {
    case 0xE:
    case 0x10:
    case 0x15:
    case 0x16:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x24:
    case 0x28:
        if (self->muted == 1) {
            WeatherSystem_SetDuckLoopCA(0);
        }
        break;
    case 0x21:
        if (self->muted == 1) {
            SoundMgr_Stop(KIA_SE_ID(self, 0xC5));
        }
        break;
    case 0x3C:
        if (self->muted == 1) {
            WeatherSystem_SetDuckLoopA8(0);
        }
        break;
    case 0x19:
        KIA_PLAY_POSITIONAL(self, 0xA2);
        break;
    case 0x2D:
    case 0x46:
    case 0x5D:
        SoundMgr_Stop(KIA_SE_ID(self, 0x8A));
        break;
    case 0x98:
        SoundMgr_Stop(KIA_SE_ID(self, 0xCF));
        break;
    }
}

void KartItemAudio_PlayHitConfirmSE(KartAudioChannel *self, int itemId) {
    unsigned char aliasScratch[4];
    int srcId;

    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, aliasScratch);
    } else {
        srcId = itemId;
    }
    KartItemAudio_PlaySEByItemId(self, srcId);
    switch (srcId) {
    case 0x2D:
    case 0x46:
    case 0x5D:
        KIA_PLAY_POSITIONAL(self, 0x63);
        KIA_PLAY_POSITIONAL(self, 0x8A);
        break;
    case 0x39:
    case 0x3A:
        KIA_PLAY_POSITIONAL(self, 0x85);
        break;
    case 0x50:
        KIA_PLAY_POSITIONAL(self, 0x84);
        break;
    case 0x3C:
        if (self->muted == 1) {
            WeatherSystem_SetDuckLoopA8(1);
        }
        break;
    case 0x98:
        KIA_PLAY_POSITIONAL(self, 0xCF);
        break;
    }
}

void KartItemAudio_PlayThrowConfirmSE(KartAudioChannel *self, int itemId) {
    unsigned char aliasScratch[4];
    int srcId;

    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, aliasScratch);
    } else {
        srcId = itemId;
    }
    switch (srcId) {
    case 0xE:
    case 0x10:
    case 0x15:
    case 0x16:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x24:
    case 0x28:
        if (self->muted == 1) {
            WeatherSystem_SetDuckLoopCA(1);
        }
        break;
    case 0x1D:
        KIA_PLAY_POSITIONAL(self, 0xC6);
        break;
    case 0x23:
        KIA_PLAY_POSITIONAL(self, 0xA4);
        break;
    case 0x1C:
        KIA_PLAY_POSITIONAL(self, 0xC7);
        break;
    case 0x21:
        KIA_PLAY_POSITIONAL(self, 0xC7);
        if (self->muted == 1) {
            KIA_PLAY_POSITIONAL(self, 0xC5);
        }
        break;
    case 0x19:
        KIA_PLAY_POSITIONAL(self, 0xA1);
        break;
    case 0xC:
    case 0xD:
    case 0xF:
    case 0x11:
    case 0x13:
    case 0x14:
    case 0x18:
    case 0x25:
    case 0x26:
    case 0x27:
        KIA_PLAY_POSITIONAL(self, 0x64);
        break;
    }
}

/* ASSUMED: a debug print of the engine ("e") and skid ("s") sound levels.
 * Nothing calls it and the linker dropped its code; only its two format
 * strings are left, after the file's tables. Name and arguments are a guess. */
extern void DebugPrintf(const char *fmt, ...);
void KartAudioChannel_DebugPrint(float en, float et, float sn, float st) {
    DebugPrintf("e n %f t %f", en, et);
    DebugPrintf("s n %f t %f", sn, st);
}
