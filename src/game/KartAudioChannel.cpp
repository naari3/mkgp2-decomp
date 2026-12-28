#include "game/KartAudioChannel.h"
#include "game/types/SoundSource.h"
#include "game/GameIds.h"
#include "game/types/Vec.h"
#include "game/BootDispatcher.h"
#include "game/StrPcbDevice.h"
#include "game/Terrain_FlagsToTypeId.h"
#include "game/ItemAlias.h"
#include "game/MemoryManager_Alloc.h"

/* The kart's sound channel, 0x80058DE8..0x8005AA04: engine, surface, item
 * and voice sounds of one kart (eight split units joined). The file's tables stand at its top, in
 * .rodata order. */
#include "game/types/KartAudioChannel.h"

#include "game/mapeffect/WeatherSystem.h"

#include "game/Debug.h"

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

/* The SE id on the kart's own sound channel. */
#define CHANNEL_SE(self, id) ((((self)->channel & 0xF) << 27) | (id))

/* ASSUMED: a debug print of the engine ("e") and skid ("s") sound levels.
 * Nothing calls it and the linker dropped its code; only its two format
 * strings are left, after the file's tables. Name and arguments are a guess. */
void KartAudioChannel_DebugPrint(float en, float et, float sn, float st) {
    DebugPrintf("e n %f t %f", en, et);
    DebugPrintf("s n %f t %f", sn, st);
}

void KartItemAudio_PlayThrowConfirmSE(KartAudioChannel *self, int itemId) {
    signed char aliasScratch;
    int srcId;

    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, &aliasScratch);
    } else {
        srcId = itemId;
    }
    switch (srcId) {
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_STAR:
    case ITEM_MONSTER_SHIELD:
        if (self->muted == 1) {
            RaceSound_SetDuckLoopCA(1);
        }
        break;
    case ITEM_HEAVY_KINOKO:
        KartAudioChannel_PlaySE(self, 0xC6);
        break;
    case ITEM_HANSYA_SHIELD:
        KartAudioChannel_PlaySE(self, 0xA4);
        break;
    case ITEM_TOUMEI_KINOKO:
        KartAudioChannel_PlaySE(self, 0xC7);
        break;
    case ITEM_REIKONKA:
        KartAudioChannel_PlaySE(self, 0xC7);
        if (self->muted == 1) {
            KartAudioChannel_PlaySE(self, 0xC5);
        }
        break;
    case ITEM_KYODAIKA_KINOKO:
        KartAudioChannel_PlaySE(self, 0xA1);
        break;
    case ITEM_CAKE:
    case ITEM_NINNIKU:
    case ITEM_MONSTER_ESA:
    case ITEM_MELON:
    case ITEM_OISII_BANANA:
    case ITEM_NIKU:
    case ITEM_GENKI_KINOKO:
    case ITEM_SPECIAL_COIN_L:
    case ITEM_SPECIAL_COIN_M:
    case ITEM_FAIRY:
        KartAudioChannel_PlaySE(self, 0x64);
        break;
    }
}

void KartItemAudio_PlayHitConfirmSE(KartAudioChannel *self, int itemId) {
    signed char aliasScratch;
    int srcId;

    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, &aliasScratch);
    } else {
        srcId = itemId;
    }
    KartItemAudio_PlaySEByItemId(self, srcId);
    switch (srcId) {
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_KAKUKAKU_TIYA:
        KartAudioChannel_PlaySE(self, 0x63);
        KartAudioChannel_PlaySE(self, 0x8A);
        break;
    case ITEM_TARAI:
    case ITEM_GOLD_TARAI:
        KartAudioChannel_PlaySE(self, 0x85);
        break;
    case ITEM_PIE:
        KartAudioChannel_PlaySE(self, 0x84);
        break;
    case ITEM_ONCHI_SPEAKER:
        if (self->muted == 1) {
            RaceSound_SetDuckLoopA8(1);
        }
        break;
    case ITEM_GUNYA_GUMMI:
        KartAudioChannel_PlaySE(self, 0xCF);
        break;
    }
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
 * column of the 3x4 matrix at self->mtx ([3], [7], [11]). The Vec is
 * KartAudioChannel_PlaySE's local, initialised with zeroes (one image in .rodata,
 * kKartAudioZeroPos in symbols.txt, shared by every expansion) and then
 * overwritten component-wise.
 *
 * StopSE / PlayHit are sparse switches that CW lowers to a comparison tree;
 * PlayThrowConfirmSE is dense enough to get a jump table
 * (jumptable_803F9968 in .data).
 */
void KartItemAudio_StopSEByItemId(KartAudioChannel *self, int itemId) {
    signed char aliasScratch;
    int srcId;

    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, &aliasScratch);
    } else {
        srcId = itemId;
    }
    switch (srcId) {
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_STAR:
    case ITEM_MONSTER_SHIELD:
        if (self->muted == 1) {
            RaceSound_SetDuckLoopCA(0);
        }
        break;
    case ITEM_REIKONKA:
        if (self->muted == 1) {
            SoundMgr_Stop(CHANNEL_SE(self, 0xC5));
        }
        break;
    case ITEM_ONCHI_SPEAKER:
        if (self->muted == 1) {
            RaceSound_SetDuckLoopA8(0);
        }
        break;
    case ITEM_KYODAIKA_KINOKO:
        KartAudioChannel_PlaySE(self, 0xA2);
        break;
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_KAKUKAKU_TIYA:
        SoundMgr_Stop(CHANNEL_SE(self, 0x8A));
        break;
    case ITEM_GUNYA_GUMMI:
        SoundMgr_Stop(CHANNEL_SE(self, 0xCF));
        break;
    }
}

/* Six item ids have no voice line. */
unsigned char KartItemAudio_IsVoicedItem(KartAudioChannel *self, int id) {
    const int *p = kUnvoicedItems;
    int i;

    for (i = 0; i < 6; i++, p++) {
        if (id == *p) {
            return 0;
        }
    }
    return 1;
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
    KartAudioChannel_PlaySE(self, id);
}

/* Stop the skid SE (0x8A) on the kart's channel; optionally forget its handle. */
void KartAudioChannel_StopSkidSE(KartAudioChannel *self, unsigned char clear)
{
    if (self->skidState != -1) {
        SoundMgr_Stop(CHANNEL_SE(self, 0x8a));
        if (clear == 1) {
            self->skidState = -1;
        }
    }
}

/*
 * KartAudioChannel_PlayVoice, 0x80059E70..0x80059F70: plays a character voice line
 * (voice base + offset) and its positional update.
 */
void KartAudioChannel_PlayVoice(KartAudioChannel *self, int ofs)
{
    int se;

    if (self->voicesOn != 0) {
        se = ofs + kCharVoiceSeBase[self->charId];
        if (isEnglishVersion() == 1 && self->charId == CHARA_BLINKY && ofs == 0) {
            se = 0x1BF;
        }
        KartAudioChannel_PlaySE(self, se);
        self->pendingStopSE = -1;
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
void KartItemAudio_PlaySEByItemId(KartAudioChannel *self, int itemId) {
    signed char aliasScratch;
    int srcId;

    if (!KartItemAudio_IsVoicedItem(self, itemId)) {
        return;
    }
    if (itemId < 0x115) {
        srcId = ItemAlias_DestToSource(itemId & 0xFF, &aliasScratch);
    } else {
        srcId = itemId;
    }
    switch (srcId) {
    case ITEM_DENGEKI_STICK:
    case ITEM_TERESA:
    case ITEM_HARISENBON:
    case ITEM_TARU:
    case ITEM_GOROGOR_TAMAGO:
    case ITEM_HEART:
    case ITEM_GABYOU:
    case ITEM_DOKU_KINOKO:
    case ITEM_GENKAKU_KINOKO:
    case ITEM_NEBANEBA_OIL:
    case 0x4B:
    case ITEM_WANWAN:
    case ITEM_PIE:
    case ITEM_ONBORO_HANDLE:
    case ITEM_DEKATIBI_TIYA:
    case ITEM_KAKUKAKU_TIYA:
    case 0x65:
    case ITEM_KANNSYAKU_DAMA:
    case 0x137:
        KartAudioChannel_PlayVoice(self, 0xC);
        break;
    case ITEM_BANANA:
    case ITEM_GOLD_BANANA:
    case ITEM_JUMBO_BANANA:
    case 0x121:
        KartAudioChannel_PlayVoice(self, 0x3);
        break;
    case ITEM_MIDORI_KOURA:
    case ITEM_GOLD_KOURA:
        KartAudioChannel_PlayVoice(self, 0xD);
        break;
    case 0x64:
        KartAudioChannel_PlayVoice(self, 0xE);
        break;
    case ITEM_BLACK_KOURA:
    case 0x4F:
    case 0x63:
        KartAudioChannel_PlayVoice(self, 0xF);
        break;
    case ITEM_TARAI:
    case ITEM_DOSSUN:
        KartAudioChannel_PlayVoice(self, 0x10);
        break;
    case 0x53:
        break;
    case ITEM_ONCHI_SPEAKER:
    case 0x49:
    case ITEM_BOM_HEI:
    default:
        KartAudioChannel_PlayVoice(self, 0xE);
        break;
    }
}

/* KartAudioChannel_SetSurfaceSE @ 0x8005967C (size 0x1B0).
 * Picks the surface SE for the two ground types under the kart (the lower
 * table index wins; speed <= 0 means "no surface"), and when it changed,
 * stops the previous loop and starts the new one (plus its positional copy
 * at the kart when the channel has a source and is not muted). */
void KartAudioChannel_SetSurfaceSE(KartAudioChannel *self, int ground0, int ground1, float speed)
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
        KartAudioChannel_PlaySE(self, se);
    }
}

void MediaBoard_PollCompletion(KartAudioChannel *self, float value) {
    self->loopTarget =
        Saturate_Double(value, 0.0f, 1.0f);
}

/* Change the channel's engine state; leaving state 0 or 1 stops that
 * state's looping SE. */
void KartAudioChannel_SetMode(KartAudioChannel *self, int state)
{
    if (self->mode != state) {
        switch (self->mode) {
        case KARTAUDIO_GRIP:
            SoundMgr_Stop(CHANNEL_SE(self, 0x51));
            break;
        case KARTAUDIO_DRIFT:
            SoundMgr_Stop(CHANNEL_SE(self, 0x52));
            break;
        default:
            return;
        }
        self->loopPlaying = 0;
    }
    self->mode = state;
}

void KartAudioChannel_SetEngineVolume(KartAudioChannel *self, float volume) {
    self->engineTarget =
        Saturate_Double(volume, 0.0f, 1.0f);
}

/* Plays an SE on the kart's channel; every kart but the player's own also
 * gets the positional copy, at the translation column of its matrix. */
void KartAudioChannel_PlaySE(KartAudioChannel *self, unsigned int mask) {
    SoundMgr_PlaySE(mask | ((self->channel & 0xF) << 27));
    if (self->muted == 0) {
        float *mtx = (float *)self->source;
        if (mtx != 0) {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            pos.x = mtx[3];
            pos.y = mtx[7];
            pos.z = mtx[11];
            SoundMgr_SetPos(mask | ((self->channel & 0xF) << 27), &pos);
        }
    }
}

/* Moves a looping SE with the kart, the player's own included. */
static inline void KartAudio_FollowSource(KartAudioChannel *self, unsigned int se)
{
    if (self->source != 0) {
        float *mtx = (float *)self->source;
        Vec pos = { 0.0f, 0.0f, 0.0f };
        pos.x = mtx[3];
        pos.y = mtx[7];
        pos.z = mtx[11];
        SoundMgr_SetPos(CHANNEL_SE(self, se), &pos);
    }
}

/*
 * KartAudioChannel_Update @ 0x80058F5C..0x800594D4: per-frame update of a
 * kart audio channel (layout set up by KartAudioChannel_Init). Fades the
 * engine loop volume (0x10/0x14) and the second channel (0x1C/0x20) toward
 * their targets in steps of 0.1, starts/stops the loop SEs, pushes volume
 * and pitch, and drives the 0x8A skid SE. SE ids are
 * ((channel & 0xF) << 27) | base.
 */
void KartAudioChannel_Update(KartAudioChannel *self)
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
            case KARTAUDIO_GRIP:
                SoundMgr_Stop(CHANNEL_SE(self, 0x51));
                break;
            case KARTAUDIO_DRIFT:
                SoundMgr_Stop(CHANNEL_SE(self, 0x52));
                break;
            }
            self->loopPlaying = 0;
        }
    } else if (self->loopPlaying == 0) {
        self->loopPlaying = 1;
        if (self->enabled == 1) {
            switch (self->mode) {
            case KARTAUDIO_GRIP:
                KartAudioChannel_PlaySE(self, 0x51);
                break;
            case KARTAUDIO_DRIFT:
                KartAudioChannel_PlaySE(self, 0x52);
                break;
            }
        }
    }
    if (self->loopPlaying == 1) {
        switch (self->mode) {
        case KARTAUDIO_GRIP:
            SoundMgr_SetPitch(CHANNEL_SE(self, 0x51), 16380.0f * self->loopLevel);
            break;
        case KARTAUDIO_DRIFT:
            SoundMgr_SetPitch(CHANNEL_SE(self, 0x52), 16380.0f * self->loopLevel);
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
    if (!SoundMgr_IsActive(CHANNEL_SE(self, 0x50)) && self->enabled == 1) {
        KartAudioChannel_PlaySE(self, 0x50);
    }
    pitch = Clamp_Int((int)(8192.0f * self->engineLevel) + 0x2000, 0x2000, 0x3F80);
    if (SoundMgr_IsActive(CHANNEL_SE(self, 0x50)) == 1 && self->enabled == 1) {
        SoundMgr_SetPitch(CHANNEL_SE(self, 0x50), (unsigned short)pitch);
    }

    if (self->skidState == 2) {
        if (self->engineLevel > 0.01f) {
            if (!SoundMgr_IsActive(CHANNEL_SE(self, 0x8A))) {
                KartAudioChannel_PlayJumpSE(self, 2);
            }
            KartAudio_FollowSource(self, 0x8A);
        } else {
            KartAudioChannel_StopSkidSE(self, 0);
        }
    }
}

void KartAudioChannel_StopEngineSE(KartAudioChannel *self, unsigned char flag)
{
    SoundMgr_Stop(CHANNEL_SE(self, 0x52));
    SoundMgr_Stop(CHANNEL_SE(self, 0x51));
    SoundMgr_Stop(CHANNEL_SE(self, 0x50));
    self->muted = flag;
}

extern "C" void KartAudioChannel_Init(KartAudioChannel *self, int charId, unsigned char flag,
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
    self->mode = KARTAUDIO_GRIP;
    self->pendingStopSE = -1;
    self->stopTimer = 0;
    self->surfaceSE = -1;
    self->skidState = -1;
}

KartAudioChannel *KartAudioChannel_Dtor(KartAudioChannel *self, short flags) {
    if (self != 0) {
        SoundMgr_Stop(CHANNEL_SE(self, 0x50));
        SoundMgr_Stop(CHANNEL_SE(self, 0x51));
        SoundMgr_Stop(CHANNEL_SE(self, 0x52));
        if (self->surfaceSE >= 0) {
            SoundMgr_Stop(self->surfaceSE | ((self->channel & 0xF) << 27));
        }
        KartAudioChannel_StopSkidSE(self, 1);
        if (flags > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}
