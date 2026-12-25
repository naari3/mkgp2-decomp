/* The kart's sound channel, 0x80058DE8..0x8005AA04: engine, surface, item
 * and voice sounds of one kart (eight split units joined). The file's tables stand at its top, in
 * .rodata order. */
#include "game/types/KartAudioChannel.h"
#include "game/KartAudioChannel.h"
#include "game/types/SoundSource.h"
#include "game/GameIds.h"
#include "game/types/Vec3.h"
#include "game/BootDispatcher.h"
#include "game/StrPcbDevice.h"

extern int SoundMgr_Stop(unsigned int id); /* game/mapeffect/WeatherSystem.h declares it with other types than this unit uses */
extern int SoundMgr_PlaySE(unsigned int id); /* game/mapeffect/WeatherSystem.h declares it with other types than this unit uses */
extern int SoundMgr_SetPos(unsigned int id, const void *pos); /* game/mapeffect/WeatherSystem.h declares it with other types than this unit uses */
extern void SoundMgr_SetPitch(); /* game/mapeffect/WeatherSystem.h declares it with other types than this unit uses */
extern unsigned char SoundMgr_IsActive(unsigned int id);
#include "game/Terrain_FlagsToTypeId.h"
#include "game/ItemAlias.h"
#include "game/MemoryManager_Alloc.h"
extern void WeatherSystem_SetDuckLoopCA(); /* game/mapeffect/WeatherSystem.h declares it with other types than this unit uses */
extern void WeatherSystem_SetDuckLoopA8(); /* game/mapeffect/WeatherSystem.h declares it with other types than this unit uses */

/* Surface sound of a ground type; the list ends with ground 0. */
typedef struct SurfaceSE {
    unsigned int ground;
    int se;
} SurfaceSE;

/* .rodata 0x802EDC70..0x802EDD54 */
/* per-character voice base */
const int kCharVoiceSeBase[CHARA_COUNT] = {
    0xD7, /* CHARA_MARIO */
    0xEC, /* CHARA_LUIGI */
    0x101, /* CHARA_WARIO */
    0x116, /* CHARA_PEACH */
    0x12B, /* CHARA_BOWSER */
    0x141, /* CHARA_TOAD */
    0x156, /* CHARA_DK */
    0x16B, /* CHARA_YOSHI */
    0x180, /* CHARA_PACMAN */
    0x195, /* CHARA_MSPACMAN */
    0x1AA, /* CHARA_BLINKY */
    0x1C0, /* CHARA_WALUIGI */
    0x1D5 /* CHARA_MAMETCH */
};
const int kUnvoicedItems[6] = { 0x52, 0x53, 0xA7, 0x10A, 0x2A, 0xFB };
const SurfaceSE kSurfaceSeTable[13] = {
    { 4, 126 }, { 2048, 119 }, { 8, 118 }, { 64, 118 },
    { 128, 118 }, { 16, 124 }, { 1, 115 }, { 2, 115 },
    { 32, 116 }, { 512, 122 }, { 256, 121 }, { 1024, 127 },
    { 0, -1 }
};
/* Plays an SE on the kart's channel; every kart but the player's own also
 * gets the positional copy, at the translation column of its matrix. */
static inline void KartAudio_Play(KartAudioChannel *self, unsigned int se)
{
    SoundMgr_PlaySE(se | ((self->channel & 0xF) << 27));
    if (self->muted == 0) {
        float *mtx = (float *)self->source;
        if (mtx != 0) {
            Vec3 pos = { 0.0f, 0.0f, 0.0f };
            pos.x = mtx[3];
            pos.y = mtx[7];
            pos.z = mtx[11];
            SoundMgr_SetPos(se | ((self->channel & 0xF) << 27), &pos);
        }
    }
}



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
                           unsigned char voicesOn, int channel, struct SoundSource *source)
{
    self->charId = charId;
    self->enabled = flag;
    self->muted = flag;
    self->voicesOn = voicesOn;
    self->channel = channel;
    self->source = source;
    self->loopTarget = 0.0f;
    self->loopLevel = 0.0f;
    self->loopPlaying = 0;
    self->engineTarget = 0.0f;
    self->engineLevel = 0.0f;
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


/* A second level of inlining: the Vec3 of the KartAudio_Play expanded here
 * takes its stack slot after those of the first-level inlines, the skid
 * position update included. */
static inline void KAC_PlaySkid(KartAudioChannel *self)
{
    KartAudio_Play(self, 0x8A);
}

/* Moves a looping SE with the kart, the player's own included. */
static inline void KartAudio_FollowSource(KartAudioChannel *self, unsigned int se)
{
    if (self->source != 0) {
        float *mtx = (float *)self->source;
        Vec3 pos = { 0.0f, 0.0f, 0.0f };
        pos.x = mtx[3];
        pos.y = mtx[7];
        pos.z = mtx[11];
        SoundMgr_SetPos(KAC_SE_ID(self, se), &pos);
    }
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

    if (self->loopLevel != self->loopTarget) {
        if (self->loopLevel > self->loopTarget) {
            self->loopLevel -= 0.1f;
            if (self->loopLevel < self->loopTarget) {
                self->loopLevel = self->loopTarget;
            }
        } else {
            self->loopLevel += 0.1f;
            if (self->loopLevel > self->loopTarget) {
                self->loopLevel = self->loopTarget;
            }
        }
    }
    if (self->loopLevel <= 0.0f) {
        self->loopTarget = 0.0f;
        self->loopLevel = 0.0f;
        if (self->loopPlaying == 1) {
            switch (self->mode) {
            case 0:
                SoundMgr_Stop(KAC_SE_ID(self, 0x51));
                break;
            case 1:
                SoundMgr_Stop(KAC_SE_ID(self, 0x52));
                break;
            }
            self->loopPlaying = 0;
        }
    } else if (self->loopPlaying == 0) {
        self->loopPlaying = 1;
        if (self->enabled == 1) {
            switch (self->mode) {
            case 0:
                KartAudio_Play(self, 0x51);
                break;
            case 1:
                KartAudio_Play(self, 0x52);
                break;
            }
        }
    }
    if (self->loopPlaying == 1) {
        switch (self->mode) {
        case 0:
            SoundMgr_SetPitch(KAC_SE_ID(self, 0x51), (int)(16380.0f * self->loopLevel));
            break;
        case 1:
            SoundMgr_SetPitch(KAC_SE_ID(self, 0x52), (int)(16380.0f * self->loopLevel));
            break;
        }
    }

    if (self->engineLevel != self->engineTarget) {
        if (self->engineLevel > self->engineTarget) {
            self->engineLevel -= 0.1f;
            if (self->engineLevel < self->engineTarget) {
                self->engineLevel = self->engineTarget;
            }
        } else {
            self->engineLevel += 0.1f;
            if (self->engineLevel > self->engineTarget) {
                self->engineLevel = self->engineTarget;
            }
        }
    }
    if (self->engineLevel <= 0.0f) {
        self->engineTarget = 0.0f;
        self->engineLevel = 0.0f;
    }
    if (!SoundMgr_IsActive(KAC_SE_ID(self, 0x50)) && self->enabled == 1) {
        KartAudio_Play(self, 0x50);
    }
    pitch = Clamp_Int((int)(8192.0f * self->engineLevel) + 0x2000, 0x2000, 0x3F80);
    if (SoundMgr_IsActive(KAC_SE_ID(self, 0x50)) == 1 && self->enabled == 1) {
        SoundMgr_SetPitch(KAC_SE_ID(self, 0x50), (unsigned short)pitch);
    }

    if (self->skidState == 2) {
        if (self->engineLevel > 0.01f) {
            if (!SoundMgr_IsActive(KAC_SE_ID(self, 0x8A))) {
                self->skidState = 2;
                KAC_PlaySkid(self);
            }
            KartAudio_FollowSource(self, 0x8A);
        } else if (self->skidState != -1) {
            SoundMgr_Stop(KAC_SE_ID(self, 0x8A));
        }
    }
}

/* Play SE `mask` on the channel, with its positional copy at the kart when
 * the channel has a source and is not the player's own: the out-of-line
 * copy of KartAudio_Play. */
void SoundObj_PlaySE_Direct(KartAudioChannel *self, unsigned int mask) {
    KartAudio_Play(self, mask);
}

void SoundCtrl_SetVolume(KartAudioChannel *self, float volume) {
    self->engineTarget =
        Saturate_Double(volume, 0.0f, 1.0f);
}

/* Change the channel's engine state; leaving state 0 or 1 stops that
 * state's looping SE. */

void KartAudioChannel_SetMode(KartAudioChannel *self, int state)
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
        self->loopPlaying = 0;
    }
    self->mode = state;
}

void MediaBoard_PollCompletion(KartAudioChannel *self, float value) {
    self->loopTarget =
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
        if (type0 == kSurfaceSeTable[i].ground) {
            idx0 = i;
            break;
        }
    }
    for (i = 0; i < 13; i++) {
        if (type1 == kSurfaceSeTable[i].ground) {
            idx1 = i;
            break;
        }
    }
    idx = (idx0 < idx1) ? idx0 : idx1;

    if (self->surfaceSE == kSurfaceSeTable[idx].se) {
        return;
    }
    if (self->surfaceSE >= 0) {
        SoundMgr_Stop(self->surfaceSE | ((self->channel & 0xf) << 27));
    }
    self->surfaceSE = kSurfaceSeTable[idx].se;
    se = self->surfaceSE;
    if (se >= 0) {
        KartAudio_Play(self, se);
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
    const int *p = kUnvoicedItems;
    int i;
    for (i = 0; i < 6; i++, p++) {
        if (itemId == *p) {
            return 0;
        }
    }
    return 1;
}

static inline void KartAudio_PlayVoice(KartAudioChannel *self, int ofs)
{
    if (self->voicesOn != 0) {
        int se = kCharVoiceSeBase[self->charId] + ofs;
        isJapanese();
        KartAudio_Play(self, se);
        self->pendingStopSE = -1;
    }
}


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
        KartAudio_PlayVoice(self, 0xC);
        break;
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x121:
        KartAudio_PlayVoice(self, 0x3);
        break;
    case 0x3D:
    case 0x3F:
        KartAudio_PlayVoice(self, 0xD);
        break;
    case 0x64:
        KartAudio_PlayVoice(self, 0xE);
        break;
    case 0x3E:
    case 0x4F:
    case 0x63:
        KartAudio_PlayVoice(self, 0xF);
        break;
    case 0x39:
    case 0x3B:
        KartAudio_PlayVoice(self, 0x10);
        break;
    case 0x53:
        break;
    case 0x3C:
    case 0x49:
    case 0x4C:
    default:
        KartAudio_PlayVoice(self, 0xE);
        break;
    }
}

/*
 * SoundObj_PlaySE, 0x80059E70..0x80059F70: plays a character voice line
 * (voice base + offset) and its positional update.
 */


void SoundObj_PlaySE(KartAudioChannel *self, int ofs)
{
    int se;

    if (self->voicesOn != 0) {
        se = ofs + kCharVoiceSeBase[self->charId];
        if (isJapanese() == 1 && self->charId == CHARA_BLINKY && ofs == 0) {
            se = 0x1BF;
        }
        KartAudio_Play(self, se);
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
    KartAudio_Play(self, id);
}


int IsAudioMutedItem(void *self, int id) {
    const int *p = kUnvoicedItems;
    int i;

    for (i = 0; i < 6; i++, p++) {
        if (id == *p) {
            return 0;
        }
    }
    return 1;
}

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
 * KartAudio_Play's local, initialised with zeroes (one image in .rodata,
 * kKartAudioZeroPos in symbols.txt, shared by every expansion) and then
 * overwritten component-wise.
 *
 * StopSE / PlayHit are sparse switches that CW lowers to a comparison tree;
 * PlayThrowConfirmSE is dense enough to get a jump table
 * (jumptable_803F9968 in .data).
 */

#define KIA_SE_ID(self, base) (((self->channel & 0xF) << 27) | (base))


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
        KartAudio_Play(self, 0xA2);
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
        KartAudio_Play(self, 0x63);
        KartAudio_Play(self, 0x8A);
        break;
    case 0x39:
    case 0x3A:
        KartAudio_Play(self, 0x85);
        break;
    case 0x50:
        KartAudio_Play(self, 0x84);
        break;
    case 0x3C:
        if (self->muted == 1) {
            WeatherSystem_SetDuckLoopA8(1);
        }
        break;
    case 0x98:
        KartAudio_Play(self, 0xCF);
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
        KartAudio_Play(self, 0xC6);
        break;
    case 0x23:
        KartAudio_Play(self, 0xA4);
        break;
    case 0x1C:
        KartAudio_Play(self, 0xC7);
        break;
    case 0x21:
        KartAudio_Play(self, 0xC7);
        if (self->muted == 1) {
            KartAudio_Play(self, 0xC5);
        }
        break;
    case 0x19:
        KartAudio_Play(self, 0xA1);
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
        KartAudio_Play(self, 0x64);
        break;
    }
}

/* ASSUMED: a debug print of the engine ("e") and skid ("s") sound levels.
 * Nothing calls it and the linker dropped its code; only its two format
 * strings are left, after the file's tables. Name and arguments are a guess. */
#include "game/Debug.h"
void KartAudioChannel_DebugPrint(float en, float et, float sn, float st) {
    DebugPrintf("e n %f t %f", en, et);
    DebugPrintf("s n %f t %f", sn, st);
}
