#ifndef CLSOUND_SPATIAL_PRIVATE_H
#define CLSOUND_SPATIAL_PRIVATE_H
/* ClSoundVec stays its own struct: written as Vec, ClSound.cpp no longer
 * builds the same (tried 2026-12-27). */
#include "dolphin/mtx.h"
#include "game/types/ClSoundDef.h"
/* ClSoundVoice::flags, 0 for a free slot. The state field (CLVOICE_STATE) is 0 while the voice
 * plays, FADING while ClSound_FadeOut / _FadeOutGroup lower its volume by
 * the step in bits 11-13 each frame, then STOPPING until it is keyed off.
 * The DIRTY bits ask ClSound_UpdateVoices to send that setting to the voice
 * (sndFXCtrl); RESTARTED marks a looping sound already started again once. */
enum ClSoundVoiceFlags {
    CLVOICE_IN_USE = 0x1,
    CLVOICE_FADING = 0x2,
    CLVOICE_STOPPING = 0x4,
    CLVOICE_STATE = 0x6,
    CLVOICE_DIRTY_VOLUME = 0x10,
    CLVOICE_DIRTY_PAN = 0x20,
    CLVOICE_DIRTY_SURROUND = 0x40,
    CLVOICE_DIRTY_PITCH = 0x80,
    CLVOICE_DIRTY_SPEED = 0x100,
    CLVOICE_DIRTY_REVERB = 0x200,
    CLVOICE_DIRTY = 0x3F0,
    CLVOICE_RESTARTED = 0x400,
    CLVOICE_FADE_STEP_SHIFT = 11
};
typedef struct ClSoundVoice {
    unsigned int flags, id;
    unsigned char group, reserved9[3];
    unsigned int handle;
    unsigned char scale, volume, pan, surround;
    unsigned short pitch, speed;
    unsigned char category;
    unsigned char replayDelay; /* frames left in which SoundMgr_Play of the same id does nothing */
    unsigned char reserved1a[2];
    void ResetVoice();
} ClSoundVoice;
extern unsigned char ClSound_Initialized;
extern const ClSoundDef g_soundDefs[];
extern ClSoundVoice g_soundVoices[32];
#endif
