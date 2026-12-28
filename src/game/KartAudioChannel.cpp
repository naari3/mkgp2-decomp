/* The kart's sound channel, 0x80058DE8..0x8005AA04: engine, surface, item
 * and voice sounds of one kart (eight split units joined). The file's tables stand at its top, in
 * .rodata order. */
#include "game/Clamp.h"
#include "game/types/SoundSource.h"
#include "game/GameIds.h"
#include "game/types/Vec.h"
#include "game/BootDispatcher.h"
#include "game/StrPcbDevice.h"
#include "game/Terrain_FlagsToTypeId.h"
#include "game/TerrainFlags.h"
#include "game/ItemAlias.h"
#include "game/types/operator_new.h"

#include "game/types/KartAudioChannel.h"

#include "game/RaceSound.h"

#include "game/Debug.h"

/* Surface sound of a ground type; the list ends with ground 0. */
typedef struct SurfaceSE {
    unsigned int ground;  /* TerrainFlag */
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
    { TERRAINF_WOODROAD, 126 }, { TERRAINF_ISIDATAMI, 119 }, { TERRAINF_WATER, 118 }, { TERRAINF_WATER_SPLASH, 118 },
    { TERRAINF_MUD_SPLASH, 118 }, { TERRAINF_SAND, 124 }, { TERRAINF_ROAD, 115 }, { TERRAINF_RUNOFF, 115 },
    { TERRAINF_MUD, 116 }, { TERRAINF_KANAAMI2, 122 }, { TERRAINF_KANAAMI1, 121 }, { TERRAINF_GRASS, 127 },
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

/* The item an alias stands for; ids from 0x115 on have none. */
static int GetSourceItemId(int itemId) {
    signed char aliasScratch;

    if (itemId < 0x115) {
        return ItemAlias_DestToSource(itemId & 0xFF, &aliasScratch);
    }
    return itemId;
}

/* The sound of an item's effect starting on this kart (with
 * SetPrimaryItemVisual and ItemEffectBus::ApplyItemConfirm): the power-up
 * loop for the own kart, or the item's start sound. */
void KartAudioChannel::PlayItemConfirmSE(int itemId) {
    int srcId = GetSourceItemId(itemId);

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
        if (this->muted == 1) {
            RaceSound_SetPowerUpLoop(1);
        }
        break;
    case ITEM_HEAVY_KINOKO:
        PlaySE(0xC6);
        break;
    case ITEM_HANSYA_SHIELD:
        PlaySE(0xA4);
        break;
    case ITEM_TOUMEI_KINOKO:
        PlaySE(0xC7);
        break;
    case ITEM_REIKONKA:
        PlaySE(0xC7);
        if (this->muted == 1) {
            PlaySE(0xC5);
        }
        break;
    case ITEM_KYODAIKA_KINOKO:
        PlaySE(0xA1);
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
        PlaySE(0x64);
        break;
    }
}

/* The sounds of an item hitting this kart (with SetSecondaryItemVisual). */
void KartAudioChannel::PlayHitConfirmSE(int itemId) {
    int srcId = GetSourceItemId(itemId);

    PlaySEByItemId(srcId);
    switch (srcId) {
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_KAKUKAKU_TIYA:
        PlaySE(0x63);
        PlaySE(0x8A);
        break;
    case ITEM_TARAI:
    case ITEM_GOLD_TARAI:
        PlaySE(0x85);
        break;
    case ITEM_PIE:
        PlaySE(0x84);
        break;
    case ITEM_ONCHI_SPEAKER:
        if (this->muted == 1) {
            RaceSound_SetSpeakerLoop(1);
        }
        break;
    case ITEM_GUNYA_GUMMI:
        PlaySE(0xCF);
        break;
    }
}

/*
 * KartItemAudio item-SE dispatchers.
 *
 *   KartAudioChannel::StopSEByItemId     @ 0x8005A140 (size 0x1D4)
 *   KartAudioChannel::PlayHitConfirmSE   @ 0x8005A314 (size 0x324)
 *   KartAudioChannel::PlayItemConfirmSE @ 0x8005A638 (size 0x3CC)
 *
 * All three take (KartAudioChannel *self, int itemId). itemIds < 0x115 are
 * canonicalized through ItemAlias_DestToSource first. The SE id is built as
 * ((self->channel & 0xF) << 27) | <seBase> (clrlslwi + ori in the target).
 *
 * If self->muted == 0 and self->mtx != NULL, every played SE is
 * followed by a positional update (SoundMgr_SetPos) using the translation
 * column of the 3x4 matrix at self->mtx ([3], [7], [11]). The Vec is
 * KartAudioChannel::PlaySE's local, initialised with zeroes (one image in .rodata,
 * kKartAudioZeroPos in symbols.txt, shared by every expansion) and then
 * overwritten component-wise.
 *
 * StopSE / PlayHit are sparse switches that CW lowers to a comparison tree;
 * PlayItemConfirmSE is dense enough to get a jump table
 * (jumptable_803F9968 in .data).
 */
void KartAudioChannel::StopSEByItemId(int itemId) {
    int srcId = GetSourceItemId(itemId);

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
        if (this->muted == 1) {
            RaceSound_SetPowerUpLoop(0);
        }
        break;
    case ITEM_REIKONKA:
        if (this->muted == 1) {
            SoundMgr_Stop(CHANNEL_SE(this, 0xC5));
        }
        break;
    case ITEM_ONCHI_SPEAKER:
        if (this->muted == 1) {
            RaceSound_SetSpeakerLoop(0);
        }
        break;
    case ITEM_KYODAIKA_KINOKO:
        PlaySE(0xA2);
        break;
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_KAKUKAKU_TIYA:
        SoundMgr_Stop(CHANNEL_SE(this, 0x8A));
        break;
    case ITEM_GUNYA_GUMMI:
        SoundMgr_Stop(CHANNEL_SE(this, 0xCF));
        break;
    }
}

/* Six item ids have no voice line. */
unsigned char KartAudioChannel::IsVoicedItem(int id) {
    const int *p = kUnvoicedItems;
    int i;

    for (i = 0; i < 6; i++, p++) {
        if (id == *p) {
            return 0;
        }
    }
    return 1;
}

/* Play the tyre SE for a kind (0 tyres growing, 1 shrinking, 2 the loop
 * for square tyres or a puncture; clCarObject picks it from the tornado
 * effect's wheelScaleChange and the item flags), and its positional copy at
 * the kart when the channel has a source and is not muted. */
void KartAudioChannel::PlayTireSE(int kind)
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
    this->tireSE = kind;
    PlaySE(id);
}

/* Stop the tyre loop (0x8A) on the kart's channel; optionally forget which
 * tyre SE is playing. */
void KartAudioChannel::StopTireSE(unsigned char clear)
{
    if (this->tireSE != -1) {
        SoundMgr_Stop(CHANNEL_SE(this, 0x8a));
        if (clear == 1) {
            this->tireSE = -1;
        }
    }
}

/*
 * KartAudioChannel::PlayVoice, 0x80059E70..0x80059F70: plays a character voice line
 * (voice base + offset) and its positional update.
 */
void KartAudioChannel::PlayVoice(int ofs)
{
    int se;

    if (this->voicesOn != 0) {
        se = ofs + kCharVoiceSeBase[this->charId];
        if (isEnglishVersion() == 1 && this->charId == CHARA_BLINKY && ofs == 0) {
            se = 0x1BF;
        }
        PlaySE(se);
        this->pendingStopSE = -1;
    }
}

/*
 * KartAudioChannel::PlaySEByItemId: plays the character voice line that goes
 * with using an item. The voice SE id is (per-character voice base +
 * per-item offset); six item ids have no voice. Every played voice is
 * followed by the positional update and pendingStopSE (0x28) is reset to -1.
 *
 * The target addresses the voice table, the exclusion list and the zero
 * vector through one hoisted base (table, then +0x34 / +0xB4), which CW
 * emits only for objects defined in the same file: the tables at the top.
 */
void KartAudioChannel::PlaySEByItemId(int itemId) {
    signed char aliasScratch;
    int srcId;

    if (!IsVoicedItem(itemId)) {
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
    case ITEM_NEBANEBA_OIL_HIT:
    case ITEM_WANWAN:
    case ITEM_PIE:
    case ITEM_ONBORO_HANDLE:
    case ITEM_DEKATIBI_TIYA:
    case ITEM_KAKUKAKU_TIYA:
    case ITEM_ENRAKU_HIT:
    case ITEM_KANNSYAKU_DAMA:
    case 0x137:
        PlayVoice(0xC);
        break;
    case ITEM_BANANA:
    case ITEM_GOLD_BANANA:
    case ITEM_JUMBO_BANANA:
    /* 0x116..0x121: ids past the end of g_itemClassTable (278 rows), with no
     * names; car.cpp marks a kart struck by ITEM_DENGEKI_STICK as 0x11C. */
    case 0x121:
        PlayVoice(0x3);
        break;
    case ITEM_MIDORI_KOURA:
    case ITEM_GOLD_KOURA:
        PlayVoice(0xD);
        break;
    case 0x64:
        PlayVoice(0xE);
        break;
    case ITEM_BLACK_KOURA:
    case ITEM_TATUMAKI_HIT:
    case ITEM_BOMB_EXPLOSION:
        PlayVoice(0xF);
        break;
    case ITEM_TARAI:
    case ITEM_DOSSUN:
        PlayVoice(0x10);
        break;
    case ITEM_HIGH_BEAM_HIT:
        break;
    case ITEM_ONCHI_SPEAKER:
    case ITEM_KINOKO_HOU_2_HIT:
    case ITEM_BOM_HEI:
    default:
        PlayVoice(0xE);
        break;
    }
}

/* KartAudioChannel::SetSurfaceSE @ 0x8005967C (size 0x1B0).
 * Picks the surface SE for the two ground types under the kart (the lower
 * table index wins; speed <= 0 means "no surface"), and when it changed,
 * stops the previous loop and starts the new one (plus its positional copy
 * at the kart when the channel has a source and is not muted). */
void KartAudioChannel::SetSurfaceSE(int ground0, int ground1, float speed)
{
    unsigned int type0;
    unsigned int type1;
    int idx0;
    int idx1;
    int i;
    int idx;
    int se;
    SoundSource *src;

    if (this->enabled == 0) {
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

    if (this->surfaceSE == kSurfaceSeTable[idx].se) {
        return;
    }
    if (this->surfaceSE >= 0) {
        SoundMgr_Stop(this->surfaceSE | ((this->channel & 0xf) << 27));
    }
    this->surfaceSE = kSurfaceSeTable[idx].se;
    se = this->surfaceSE;
    if (se >= 0) {
        PlaySE(se);
    }
}

/* The level of the mode's looping SE (clCarObject: 1 while the kart turns
 * past its yaw threshold on the ground, else 0). */
void KartAudioChannel::SetLoopVolume(float value) {
    this->loopTarget =
        Saturate<float>(value, 0.0f, 1.0f);
}

/* Change the channel's engine state; leaving state 0 or 1 stops that
 * state's looping SE. */
void KartAudioChannel::SetMode(int state)
{
    if (this->mode != state) {
        switch (this->mode) {
        case KARTAUDIO_GRIP:
            SoundMgr_Stop(CHANNEL_SE(this, 0x51));
            break;
        case KARTAUDIO_DRIFT:
            SoundMgr_Stop(CHANNEL_SE(this, 0x52));
            break;
        default:
            return;
        }
        this->loopPlaying = 0;
    }
    this->mode = state;
}

void KartAudioChannel::SetEngineVolume(float volume) {
    this->engineTarget =
        Saturate<float>(volume, 0.0f, 1.0f);
}

/* Plays an SE on the kart's channel; every kart but the player's own also
 * gets the positional copy, at the translation column of its matrix. */
void KartAudioChannel::PlaySE(unsigned int mask) {
    SoundMgr_PlaySE(mask | ((this->channel & 0xF) << 27));
    if (this->muted == 0) {
        float *mtx = (float *)this->source;
        if (mtx != 0) {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            pos.x = mtx[3];
            pos.y = mtx[7];
            pos.z = mtx[11];
            SoundMgr_SetPos(mask | ((this->channel & 0xF) << 27), &pos);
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
 * KartAudioChannel::Update @ 0x80058F5C..0x800594D4: per-frame update of a
 * kart audio channel (laid out by the constructor). Fades the
 * engine loop volume (0x10/0x14) and the second channel (0x1C/0x20) toward
 * their targets in steps of 0.1, starts/stops the loop SEs, pushes volume
 * and pitch, and keeps the tyre loop (0x8A, PlayTireSE kind 2) going while
 * the engine runs. SE ids are
 * ((channel & 0xF) << 27) | base.
 */
void KartAudioChannel::Update()
{
    int pitch;

    if (this->pendingStopSE >= 0) {
        if (--this->stopTimer <= 0) {
            SoundMgr_Stop(this->pendingStopSE | ((this->channel & 0xF) << 27));
            this->pendingStopSE = -1;
        }
    }

    if (this->loopLevel != this->loopTarget) {
        if (this->loopLevel > this->loopTarget) {
            this->loopLevel -= 0.1f;
            if (this->loopLevel < this->loopTarget) {
                this->loopLevel = this->loopTarget;
            }
        } else {
            this->loopLevel += 0.1f;
            if (this->loopLevel > this->loopTarget) {
                this->loopLevel = this->loopTarget;
            }
        }
    }
    if (this->loopLevel <= 0.0f) {
        this->loopTarget = 0.0f;
        this->loopLevel = 0.0f;
        if (this->loopPlaying == 1) {
            switch (this->mode) {
            case KARTAUDIO_GRIP:
                SoundMgr_Stop(CHANNEL_SE(this, 0x51));
                break;
            case KARTAUDIO_DRIFT:
                SoundMgr_Stop(CHANNEL_SE(this, 0x52));
                break;
            }
            this->loopPlaying = 0;
        }
    } else if (this->loopPlaying == 0) {
        this->loopPlaying = 1;
        if (this->enabled == 1) {
            switch (this->mode) {
            case KARTAUDIO_GRIP:
                PlaySE(0x51);
                break;
            case KARTAUDIO_DRIFT:
                PlaySE(0x52);
                break;
            }
        }
    }
    if (this->loopPlaying == 1) {
        switch (this->mode) {
        case KARTAUDIO_GRIP:
            SoundMgr_SetPitch(CHANNEL_SE(this, 0x51), 16380.0f * this->loopLevel);
            break;
        case KARTAUDIO_DRIFT:
            SoundMgr_SetPitch(CHANNEL_SE(this, 0x52), 16380.0f * this->loopLevel);
            break;
        }
    }

    if (this->engineLevel != this->engineTarget) {
        if (this->engineLevel > this->engineTarget) {
            this->engineLevel -= 0.1f;
            if (this->engineLevel < this->engineTarget) {
                this->engineLevel = this->engineTarget;
            }
        } else {
            this->engineLevel += 0.1f;
            if (this->engineLevel > this->engineTarget) {
                this->engineLevel = this->engineTarget;
            }
        }
    }
    if (this->engineLevel <= 0.0f) {
        this->engineTarget = 0.0f;
        this->engineLevel = 0.0f;
    }
    if (!SoundMgr_IsActive(CHANNEL_SE(this, 0x50)) && this->enabled == 1) {
        PlaySE(0x50);
    }
    pitch = Clamp<int>((int)(8192.0f * this->engineLevel) + 0x2000, 0x2000, 0x3F80);
    if (SoundMgr_IsActive(CHANNEL_SE(this, 0x50)) == 1 && this->enabled == 1) {
        SoundMgr_SetPitch(CHANNEL_SE(this, 0x50), (unsigned short)pitch);
    }

    if (this->tireSE == 2) {
        if (this->engineLevel > 0.01f) {
            if (!SoundMgr_IsActive(CHANNEL_SE(this, 0x8A))) {
                PlayTireSE(2);
            }
            KartAudio_FollowSource(this, 0x8A);
        } else {
            StopTireSE(0);
        }
    }
}

void KartAudioChannel::StopEngineSE(unsigned char flag)
{
    SoundMgr_Stop(CHANNEL_SE(this, 0x52));
    SoundMgr_Stop(CHANNEL_SE(this, 0x51));
    SoundMgr_Stop(CHANNEL_SE(this, 0x50));
    this->muted = flag;
}

KartAudioChannel::KartAudioChannel(int chara, unsigned char player, unsigned char enabled, int slot, float *mtx)
{
    charId = chara;
    this->enabled = player;
    muted = player;
    voicesOn = enabled;
    channel = slot;
    source = (SoundSource *)mtx;
    loopTarget = 0.0f;
    loopLevel = 0.0f;
    loopPlaying = 0;
    engineTarget = 0.0f;
    engineLevel = 0.0f;
    mode = KARTAUDIO_GRIP;
    pendingStopSE = -1;
    stopTimer = 0;
    surfaceSE = -1;
    tireSE = -1;
}

KartAudioChannel::~KartAudioChannel() {
    SoundMgr_Stop(CHANNEL_SE(this, 0x50));
    SoundMgr_Stop(CHANNEL_SE(this, 0x51));
    SoundMgr_Stop(CHANNEL_SE(this, 0x52));
    if (surfaceSE >= 0) {
        SoundMgr_Stop(surfaceSE | ((channel & 0xF) << 27));
    }
    StopTireSE(1);
}
