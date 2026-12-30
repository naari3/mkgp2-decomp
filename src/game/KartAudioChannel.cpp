/* The kart's sound channel: engine, surface, item and voice sounds of one kart
 * (eight split units joined). The file's tables stand at its top, in .rodata
 * order. */
#include "game/SoundIds.h"
#include "game/Clamp.h"
#include "game/GameIds.h"
#include "game/types/Vec.h"
#include "game/BootDispatcher.h"
#include "game/Terrain_FlagsToTypeId.h"
#include "game/TerrainFlags.h"
#include "game/ItemAlias.h"
#include "game/types/operator_new.h"

#include "game/types/KartAudioChannel.h"

#include "game/RaceSound.h"

#include "game/Debug.h"

/* One frame of a level that moves by `step` towards its target. */
static inline void StepTowards(float &value, const float &target, float step) {
    if (value != target) {
        if (value > target) {
            value -= step;
            if (value < target) {
                value = target;
            }
        } else {
            value += step;
            if (value > target) {
                value = target;
            }
        }
    }
}

/* Surface sound of a ground type; the list ends with ground 0. */
typedef struct SurfaceSE {
    unsigned int ground;  /* TerrainFlag */
    int se;
} SurfaceSE;

/* This unit's .rodata. */
/* The first voice of each character. */
const int kCharVoiceSeBase[CHARA_COUNT] = {
    SE_VOICE_MARIO, /* CHARA_MARIO */
    SE_VOICE_LUIGI, /* CHARA_LUIGI */
    SE_VOICE_WARIO, /* CHARA_WARIO */
    SE_VOICE_PEACH, /* CHARA_PEACH */
    SE_VOICE_BOWSER, /* CHARA_BOWSER */
    SE_VOICE_TOAD, /* CHARA_TOAD */
    SE_VOICE_DK, /* CHARA_DK */
    SE_VOICE_YOSHI, /* CHARA_YOSHI */
    SE_VOICE_PACMAN, /* CHARA_PACMAN */
    SE_VOICE_MSPACMAN, /* CHARA_MSPACMAN */
    SE_VOICE_BLINKY, /* CHARA_BLINKY */
    SE_VOICE_WALUIGI, /* CHARA_WALUIGI */
    SE_VOICE_MAMETCH /* CHARA_MAMETCH */
};

/* The long horn and conga items, each by its own id and by its card alias. */
const int kUnvoicedItems[6] = {
    ITEM_HIGH_BEAM, ITEM_HIGH_BEAM_HIT, ITEM_HIGH_BEAM_ALIAS, ITEM_HIGH_BEAM_HIT_ALIAS, ITEM_CONGA, ITEM_CONGA_ALIAS
};

const SurfaceSE kSurfaceSeTable[13] = {
    { TERRAINF_WOODROAD, 126 }, { TERRAINF_ISIDATAMI, 119 }, { TERRAINF_WATER, 118 }, { TERRAINF_WATER_SPLASH, 118 },
    { TERRAINF_MUD_SPLASH, 118 }, { TERRAINF_SAND, 124 }, { TERRAINF_ROAD, 115 }, { TERRAINF_RUNOFF, 115 },
    { TERRAINF_MUD, 116 }, { TERRAINF_KANAAMI2, 122 }, { TERRAINF_KANAAMI1, 121 }, { TERRAINF_GRASS, 127 },
    { 0, -1 }
};

/* ASSUMED: a debug print of the engine ("e") and skid ("s") sound levels.
 * Nothing calls it and the linker dropped its code; only its two format
 * strings are left, after the file's tables. Name and arguments are a guess. */
void KartAudioChannel_DebugPrint(float en, float et, float sn, float st) {
    DebugPrintf("e n %f t %f", en, et);
    DebugPrintf("s n %f t %f", sn, st);
}

/* The item an alias stands for; ids from 0x115 on have none. */
static int GetSourceItemId(int itemId) {

    if (itemId < ITEM_COUNT) {
        signed char aliasScratch;
        return ItemAlias_DestToSource(itemId & 0xFF, &aliasScratch);
    }
    return itemId;
}

/* The sound of an item's effect starting on this kart (with
 * SetPrimaryItemVisual and ItemEffectBus::ApplyItemConfirm): the power-up
 * loop for the own kart, or the item's start sound. */
void KartAudioChannel::PlayItemConfirmSE(int itemId) {
    switch (GetSourceItemId(itemId)) {
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_STAR:
    case ITEM_MONSTER_SHIELD:
        if (muted == 1) {
            RaceSound_SetPowerUpLoop(1);
        }
        break;
    case ITEM_HEAVY_KINOKO:
        PlaySE(SE_HEAVY_KINOKO);
        break;
    case ITEM_HANSYA_SHIELD:
        PlaySE(SE_HANSYA_SHIELD);
        break;
    case ITEM_TOUMEI_KINOKO:
        PlaySE(SE_VANISH);
        break;
    case ITEM_REIKONKA:
        PlaySE(SE_VANISH);
        if (muted == 1) {
            PlaySE(SE_REIKONKA);
        }
        break;
    case ITEM_KYODAIKA_KINOKO:
        PlaySE(SE_KYODAIKA_KINOKO);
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
        PlaySE(SE_RECOVER);
        break;
    }
}

/* The sounds of an item hitting this kart (with SetSecondaryItemVisual). */
void KartAudioChannel::PlayHitConfirmSE(int itemId) {
    int srcId = GetSourceItemId(itemId);

    PlayItemHitVoice(srcId);
    switch (srcId) {
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_KAKUKAKU_TIYA:
        PlaySE(SE_SPIKE_HIT);
        PlaySE(SE_TIRE_BROKEN);
        break;
    case ITEM_TARAI:
    case ITEM_GOLD_TARAI:
        PlaySE(SE_TARAI_HIT);
        break;
    case ITEM_PIE:
        PlaySE(SE_PIE_HIT);
        break;
    case ITEM_ONCHI_SPEAKER:
        if (muted == 1) {
            RaceSound_SetSpeakerLoop(1);
        }
        break;
    case ITEM_GUNYA_GUMMI:
        PlaySE(SE_GUNYA_GUMMI_HIT);
        break;
    }
}

/* The item sounds: StopSEByItemId, PlayHitConfirmSE and PlayItemConfirmSE
 * each take an item id; ids below 0x115 go through ItemAlias_DestToSource
 * first, so an alias id plays its item's sound. The channel goes into the
 * sound id's top bits ((channel & 0xF) << 27). When the channel is not
 * muted and has a matrix, each sound is then placed at the matrix's
 * translation (SoundMgr_SetPos); the position starts as PlaySE's zeroed
 * local, one .rodata image (kKartAudioZeroPos) that every expansion shares.
 * StopSEByItemId and PlayHitConfirmSE compile to comparison trees,
 * PlayItemConfirmSE to a jump table (jumptable_803F9968 in .data). */
void KartAudioChannel::StopSEByItemId(int itemId) {
    switch (GetSourceItemId(itemId)) {
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_STAR:
    case ITEM_MONSTER_SHIELD:
        if (muted == 1) {
            RaceSound_SetPowerUpLoop(0);
        }
        break;
    case ITEM_REIKONKA:
        if (muted == 1) {
            SoundMgr_Stop(ChannelSe(SE_REIKONKA));
        }
        break;
    case ITEM_ONCHI_SPEAKER:
        if (muted == 1) {
            RaceSound_SetSpeakerLoop(0);
        }
        break;
    case ITEM_KYODAIKA_KINOKO:
        PlaySE(SE_KYODAIKA_KINOKO_END);
        break;
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_KAKUKAKU_TIYA:
        SoundMgr_Stop(ChannelSe(SE_TIRE_BROKEN));
        break;
    case ITEM_GUNYA_GUMMI:
        SoundMgr_Stop(ChannelSe(SE_GUNYA_GUMMI_HIT));
        break;
    }
}

/* Six item ids have no voice line. */
unsigned char KartAudioChannel::IsVoicedItem(int id) {

    for (int i = 0; i < 6; i++) {
        if (id == kUnvoicedItems[i]) {
            return 0;
        }
    }
    return 1;
}

/* Play the tyre SE for a kind (enum KartTireSe; clCarObject picks it from the tornado
 * effect's wheelScaleChange and the item flags), and its positional copy at
 * the kart when the channel has a source and is not muted. */
void KartAudioChannel::PlayTireSE(int kind)
{
    unsigned int id;

    switch (kind) {
    case TIRESE_GROW:
        id = SE_TIRE_GROW;
        break;
    case TIRESE_SHRINK:
        id = SE_TIRE_SHRINK;
        break;
    case TIRESE_BROKEN:
        id = SE_TIRE_BROKEN;
        break;
    default:
        return;
    }
    tireSE = kind;
    PlaySE(id);
}

/* Stop the tyre loop (SE_TIRE_BROKEN) on the kart's channel; optionally forget which
 * tyre SE is playing. */
void KartAudioChannel::StopTireSE(unsigned char clear)
{
    if (tireSE != TIRESE_NONE) {
        SoundMgr_Stop(ChannelSe(SE_TIRE_BROKEN));
        if (clear == 1) {
            tireSE = TIRESE_NONE;
        }
    }
}

/* Plays a character voice line (enum CharaVoice) and its positional
 * update. */
void KartAudioChannel::PlayVoice(int line)
{
    if (voicesOn != 0) {
        int se = line + kCharVoiceSeBase[charId];
        if (isEnglishVersion() == 1 && charId == CHARA_BLINKY && line == 0) {
            se = 0x1BF;
        }
        PlaySE(se);
        pendingStopSE = -1;
    }
}

/* Plays the character's voice line for being hit by an item. The voice SE
 * id is (per-character voice base + per-item offset); six item ids have no
 * voice. Every played voice is followed by the positional update and
 * pendingStopSE is reset to -1.
 *
 * The target addresses the voice table, the exclusion list and the zero
 * vector through one hoisted base (table, then +0x34 / +0xB4), which CW
 * emits only for objects defined in the same file: the tables at the top. */
void KartAudioChannel::PlayItemHitVoice(int itemId) {
    int srcId;

    if (!IsVoicedItem(itemId)) {
        return;
    }
    if (itemId < ITEM_COUNT) {
        signed char aliasScratch;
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
        PlayVoice(CHARAVOICE_TROUBLE);
        break;
    case ITEM_BANANA:
    case ITEM_GOLD_BANANA:
    case ITEM_JUMBO_BANANA:
    /* 0x116..0x121: ids past the end of g_itemClassTable (278 rows), not ITEM_*_X2 here;
     * car.cpp marks a kart struck by ITEM_DENGEKI_STICK as 0x11C. */
    case 0x121:
        PlayVoice(CHARAVOICE_SLIP);
        break;
    case ITEM_MIDORI_KOURA:
    case ITEM_GOLD_KOURA:
        PlayVoice(CHARAVOICE_SHELL_HIT);
        break;
    case 0x64:
        PlayVoice(CHARAVOICE_ITEM_HIT);
        break;
    case ITEM_BLACK_KOURA:
    case ITEM_TATUMAKI_HIT:
    case ITEM_BOMB_EXPLOSION:
        PlayVoice(CHARAVOICE_BLOWN_UP);
        break;
    case ITEM_TARAI:
    case ITEM_DOSSUN:
        PlayVoice(CHARAVOICE_CRUSHED);
        break;
    case ITEM_HIGH_BEAM_HIT:
        break;
    case ITEM_ONCHI_SPEAKER:
    case ITEM_KINOKO_HOU_2_HIT:
    case ITEM_BOM_HEI:
    default:
        PlayVoice(CHARAVOICE_ITEM_HIT);
        break;
    }
}

/* Picks the surface SE for the two ground types under the kart (the lower
 * table index wins; speed <= 0 means "no surface"), and when it changed,
 * stops the previous loop and starts the new one (plus its positional copy at
 * the kart when the channel has a source and is not muted). */
void KartAudioChannel::SetSurfaceSE(int ground0, int ground1, float speed)
{

    if (enabled == 0) {
        return;
    }
    if (speed <= 0.0f) {
        ground0 = 0;
        ground1 = 0;
    }
    unsigned int type0 = Terrain_ApplyCup2FlagPatch(ground0);
    unsigned int type1 = Terrain_ApplyCup2FlagPatch(ground1);

    int idx0 = 12;
    int idx1 = 12;
    for (int i = 0; i < 13; i++) {
        if (type0 == kSurfaceSeTable[i].ground) {
            idx0 = i;
            break;
        }
    }
    for (int i = 0; i < 13; i++) {
        if (type1 == kSurfaceSeTable[i].ground) {
            idx1 = i;
            break;
        }
    }
    int idx = (idx0 < idx1) ? idx0 : idx1;

    if (surfaceSE == kSurfaceSeTable[idx].se) {
        return;
    }
    if (surfaceSE >= 0) {
        SoundMgr_Stop(surfaceSE | SE_CHANNEL(channel));
    }
    surfaceSE = kSurfaceSeTable[idx].se;
    if (surfaceSE >= 0) {
        PlaySE(surfaceSE);
    }
}

/* The level of the mode's looping SE (clCarObject: 1 while the kart turns
 * past its yaw threshold on the ground, else 0). */
void KartAudioChannel::SetLoopVolume(float value) {
    loopTarget =
        Saturate<float>(value, 0.0f, 1.0f);
}

/* Change the channel's engine state; leaving state 0 or 1 stops that
 * state's looping SE. */
void KartAudioChannel::SetMode(int state)
{
    if (mode != state) {
        switch (mode) {
        case KARTAUDIO_GRIP:
            SoundMgr_Stop(ChannelSe(SE_KART_GRIP));
            break;
        case KARTAUDIO_DRIFT:
            SoundMgr_Stop(ChannelSe(SE_KART_DRIFT));
            break;
        default:
            return;
        }
        loopPlaying = 0;
    }
    mode = state;
}

void KartAudioChannel::SetEngineVolume(float volume) {
    engineTarget =
        Saturate<float>(volume, 0.0f, 1.0f);
}

/* Plays an SE on the kart's channel; every kart but the player's own also
 * gets the positional copy, at the translation column of its matrix. */
void KartAudioChannel::PlaySE(unsigned int mask) {
    SoundMgr_PlaySE(mask | SE_CHANNEL(channel));
    if (muted == 0) {
        float(*mtx)[4] = source;
        if (mtx != 0) {
            Vec pos = { 0.0f, 0.0f, 0.0f };
            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            SoundMgr_SetPos(mask | SE_CHANNEL(channel), &pos);
        }
    }
}

/* Moves a looping SE with the kart, the player's own included. */
inline void KartAudioChannel::FollowSource(unsigned int se) {
    if (source != 0) {
        float(*mtx)[4] = source;
        Vec pos = { 0.0f, 0.0f, 0.0f };
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        SoundMgr_SetPos(ChannelSe(se), &pos);
    }
}

/* A broken tire keeps sounding, at the kart, while the engine runs. */
inline void KartAudioChannel::KeepBrokenTireSE() {
    if (tireSE == TIRESE_BROKEN) {
        if (engineLevel > 0.01f) {
            if (!SoundMgr_IsActive(ChannelSe(SE_TIRE_BROKEN))) {
                PlayTireSE(TIRESE_BROKEN);
            }
            FollowSource(SE_TIRE_BROKEN);
        } else {
            StopTireSE(0);
        }
    }
}

/* While the grip or drift loop plays, its pitch follows its level. */
inline void KartAudioChannel::PitchSlideLoop() {
    if (loopPlaying == 1) {
        switch (mode) {
        case KARTAUDIO_GRIP:
            SoundMgr_SetPitch(ChannelSe(SE_KART_GRIP), 16380.0f * loopLevel);
            break;
        case KARTAUDIO_DRIFT:
            SoundMgr_SetPitch(ChannelSe(SE_KART_DRIFT), 16380.0f * loopLevel);
            break;
        }
    }
}

/* The grip or drift loop faded out: it stops. */
inline void KartAudioChannel::StopSlideLoop() {
    if (loopPlaying == 1) {
        switch (mode) {
        case KARTAUDIO_GRIP:
            SoundMgr_Stop(ChannelSe(SE_KART_GRIP));
            break;
        case KARTAUDIO_DRIFT:
            SoundMgr_Stop(ChannelSe(SE_KART_DRIFT));
            break;
        }
        loopPlaying = 0;
    }
}

/* A sound effect asked to stop later stops when its timer runs out. */
inline void KartAudioChannel::StepPendingStop() {
    if (pendingStopSE >= 0) {
        if (--stopTimer <= 0) {
            SoundMgr_Stop(pendingStopSE | SE_CHANNEL(channel));
            pendingStopSE = -1;
        }
    }
}

/* Per-frame update of a kart audio channel (laid out by the constructor).
 * Fades the engine loop volume (0x10/0x14) and the second channel (0x1C/0x20)
 * toward their targets in steps of 0.1, starts/stops the loop SEs, pushes
 * volume and pitch, and keeps the tyre loop (0x8A, PlayTireSE kind 2) going
 * while the engine runs. SE ids are SE_CHANNEL(channel) | base. */
void KartAudioChannel::Update()
{
    StepPendingStop();

    StepTowards(loopLevel, loopTarget, 0.1f);
    if (loopLevel <= 0.0f) {
        loopTarget = 0.0f;
        loopLevel = 0.0f;
        StopSlideLoop();
    } else if (loopPlaying == 0) {
        loopPlaying = 1;
        if (enabled == 1) {
            switch (mode) {
            case KARTAUDIO_GRIP:
                PlaySE(SE_KART_GRIP);
                break;
            case KARTAUDIO_DRIFT:
                PlaySE(SE_KART_DRIFT);
                break;
            }
        }
    }
    PitchSlideLoop();

    StepTowards(engineLevel, engineTarget, 0.1f);
    if (engineLevel <= 0.0f) {
        engineTarget = 0.0f;
        engineLevel = 0.0f;
    }
    if (!SoundMgr_IsActive(ChannelSe(SE_KART_ENGINE)) && enabled == 1) {
        PlaySE(SE_KART_ENGINE);
    }
    int pitch = Clamp<int>((int)(8192.0f * engineLevel) + 0x2000, 0x2000, 0x3F80);
    if (SoundMgr_IsActive(ChannelSe(SE_KART_ENGINE)) == 1 && enabled == 1) {
        SoundMgr_SetPitch(ChannelSe(SE_KART_ENGINE), pitch);
    }

    KeepBrokenTireSE();
}

void KartAudioChannel::StopEngineSE(unsigned char flag)
{
    SoundMgr_Stop(ChannelSe(SE_KART_DRIFT));
    SoundMgr_Stop(ChannelSe(SE_KART_GRIP));
    SoundMgr_Stop(ChannelSe(SE_KART_ENGINE));
    muted = flag;
}

KartAudioChannel::KartAudioChannel(int chara, unsigned char player, unsigned char enabled, int slot, float (*mtx)[4])
{
    charId = chara;
    this->enabled = player;
    muted = player;
    voicesOn = enabled;
    channel = slot;
    source = mtx;
    loopTarget = 0.0f;
    loopLevel = 0.0f;
    loopPlaying = 0;
    engineTarget = 0.0f;
    engineLevel = 0.0f;
    mode = KARTAUDIO_GRIP;
    pendingStopSE = -1;
    stopTimer = 0;
    surfaceSE = -1;
    tireSE = TIRESE_NONE;
}

KartAudioChannel::~KartAudioChannel() {
    SoundMgr_Stop(ChannelSe(SE_KART_ENGINE));
    SoundMgr_Stop(ChannelSe(SE_KART_GRIP));
    SoundMgr_Stop(ChannelSe(SE_KART_DRIFT));
    if (surfaceSE >= 0) {
        SoundMgr_Stop(surfaceSE | SE_CHANNEL(channel));
    }
    StopTireSE(1);
}
