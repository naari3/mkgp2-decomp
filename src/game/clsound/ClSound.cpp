/* ClSound (0x80190768..0x80194184): the sound front end: the BGM streams,
 * the SE table and its groups, the card volume, and SoundHeap_Alloc /
 * SoundHeap_Free at the end. */
#include "game/Clamp.h"
#include "game/clstream/ClStream.h"
#include "game/Scene3D.h"
#include "game/SoundIds.h"
#include "game/types/ClStreamSlot.h"
#include "game/types/SoundEvent.h"
#include "dolphin/ai.h"
#include "dolphin/ar.h"
#include "game/types/ClSoundDef.h"
#include "game/clsound/ClSound.h"
#include "game/speed_curves.h"
#include "game/Debug.h"
#include "game/types/BackupData.h"
#include "game/PlayerData.h"
#include "game/Sci2CardRW.h"
#include "game/clGame.h"
#include "game/Profiler.h"
#include "game/OSAlloc_Game.h"
#include "game/DVDLoad.h"
#include "game/types/mem_fns.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
/* MusyX, as this unit was built against it. musyx/musyx.h is another
 * MusyX version: its sndFXStartEx takes the volume as u8, where the game
 * passes it as a full register, and it needs the MSL C headers. */
extern "C" {
/* That version's hook and effect layouts. */
typedef struct SND_HOOKS { void *alloc, *free; } SND_HOOKS;
typedef struct SND_AUX_REVERBHI {
    unsigned char work[0x1c4];
    unsigned char tempDisableFX, pad[3];
    float coloration, mix, time, damping, preDelay, crosstalk;
} SND_AUX_REVERBHI;
typedef struct SND_AUX_CHORUS {
    unsigned char work[0x90];
    unsigned int baseDelay, variation, period;
} SND_AUX_CHORUS;
/* Its functions, as this unit calls them (not musyx/musyx.h's, see above). */
extern void sndSetHooks(SND_HOOKS *hooks);
extern int sndInit(unsigned char voices, unsigned char music, unsigned char sfx, unsigned char studios, unsigned int flags, unsigned int aramSize);
extern unsigned char sndPushGroup(void *prjData, unsigned short gid, void *samples, void *sampdir, void *pool);
extern unsigned char sndAuxCallbackPrepareReverbHI(SND_AUX_REVERBHI *rev);
extern unsigned char sndAuxCallbackPrepareChorus(SND_AUX_CHORUS *ch);
extern void sndAuxCallbackReverbHI(unsigned char reason, void *info, void *user);
extern void sndAuxCallbackChorus(unsigned char reason, void *info, void *user);
extern void sndVolume(unsigned char volume, unsigned short time, unsigned char volGroup);
extern void sndQuit(void);
extern unsigned int sndFXCheck(unsigned int vid);
extern unsigned char sndFXKeyOff(unsigned int vid);
extern unsigned int sndFXStartEx(unsigned short fid, unsigned int vol, unsigned char pan, unsigned char studio);
extern void sndFXCtrl(unsigned int vid, unsigned char ctrl, unsigned int value);
extern void sndFXCtrl14(unsigned int vid, unsigned char ctrl, unsigned short value);
extern void sndSetAuxProcessingCallbacks(unsigned char studio,
    void (*auxA)(unsigned char reason, void *info, void *user), void *userA, unsigned char midiA, unsigned int seqIDA,
    void (*auxB)(unsigned char reason, void *info, void *user), void *userB, unsigned char midiB, unsigned int seqIDB);
}

/* ClSoundVec stays its own struct: written as Vec, ClSound.cpp no longer
 * builds the same (tried 2026-12-27). */
/* ClSoundVoice::flags, 0 for a free slot. The state field (CLVOICE_STATE) is 0 while the voice
 * plays, FADING while clSound::fadeOut / _FadeOutGroup lower its volume by
 * the step in bits 11-13 each frame, then STOPPING until it is keyed off.
 * The DIRTY bits ask clSound::updateVoices to send that setting to the voice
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
enum {
    CLSOUND_VOICES = 32, /* g_soundVoices */
    CLSOUND_DEFS = 490   /* g_soundDefs: the SE ids, channel bits aside */
};
/* An empty g_soundQueue entry, voice or stream handle. */
#define CLSOUND_NONE 0xFFFFFFFF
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
extern ClSoundVoice g_soundVoices[CLSOUND_VOICES];

extern "C" int OSRestoreInterrupts(int);

/* .rodata 0x80379100..0x8037D178: the speed curve header, the sound groups, the sound table,
 * the BGM file pairs and the stream/sound debug messages. */
/* Sound groups pushed at start-up, in load order (-1 = none). */
static const int sSoundGroups[22] = { 19, 0, 1, 14, 13, 10, 9, 11, 18, 7, 12, 6, 8, 3, 2, 4, 5, 15, 16, 17, 20, 21 };
const ClSoundDef g_soundDefs[CLSOUND_DEFS] = {
    { 0x1C9, 0, 0, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0, 1, 0, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 1, 1, 0, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 2, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 3, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 4, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 5, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 6, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 7, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 8, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 9, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0xA, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0xB, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0xC, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0xD, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0xE, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0xF, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x10, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x11, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x12, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x13, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x14, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x15, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x16, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x17, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x18, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x19, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x1A, 1, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x1B, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 0xFF, 2 },
    { 0x1C, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x1D, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 0xFF, 2 },
    { 0x1E, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 0xFF, 2 },
    { 0x1F, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x20, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x21, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x22, 2, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 2 },
    { 0x15F, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x161, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x162, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x163, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x164, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x165, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x166, 3, 1, 600.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x168, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x171, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x174, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x175, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x17B, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x173, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x176, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x177, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x16F, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x170, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x17A, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x172, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x17C, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x178, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x179, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xFF, 3, 1, 200.0f, 1200.0f, 0x3C, 0, 0x2000, 0xA, 1, 0 },
    { 0x17F, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x17D, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x17E, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x180, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x181, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x182, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x183, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x184, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x185, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x186, 3, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x153, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x154, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x155, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x156, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x157, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 0xFF, 2 },
    { 0x159, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x15A, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x15B, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x15C, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x15D, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0x15E, 4, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0xC4, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xC5, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xC6, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xC8, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xC9, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xCA, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xCB, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xCC, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xCD, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0x3C, 1, 0 },
    { 0xCE, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0x3C, 1, 0 },
    { 0xCF, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD0, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD1, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD2, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD3, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD4, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD5, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD6, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xD7, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD8, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xD9, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xDB, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xDC, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xDD, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xDE, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xDF, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE0, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0xE1, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 2 },
    { 0xE2, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE3, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE4, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE5, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE6, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE7, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE8, 5, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xB7, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xB8, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xB9, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xBA, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xBB, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xBC, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xBD, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xBE, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xBF, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xC0, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xC1, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xC2, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0xC3, 6, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0, 1, 0 },
    { 0x12A, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xE9, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xEA, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x12B, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xEB, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xEC, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xED, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xEE, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xEF, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF0, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x12C, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x12D, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x12E, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF1, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF2, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF3, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF4, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF5, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF6, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF7, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF8, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xF9, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xFA, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xFB, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xFC, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xFD, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xFE, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0xFF, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x100, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x101, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x134, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x102, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x103, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x104, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x105, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x106, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x107, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x108, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x109, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x10A, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x125, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 0xFF, 0 },
    { 0x10B, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x10C, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x10D, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x10E, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x10F, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x110, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x110, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x111, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x112, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x113, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x114, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x115, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x116, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x117, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x118, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x11B, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x11C, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x119, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x11A, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x11D, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x11E, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x11F, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x126, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 0xFF, 0 },
    { 0x120, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x121, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x122, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x123, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x124, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x127, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x130, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x131, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x132, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x133, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x128, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 0xFF, 0 },
    { 0x129, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x135, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x136, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x137, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x138, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x139, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x13A, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x13B, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x13C, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x13D, 7, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x1C7, 8, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x1C8, 8, 1, 200.0f, 1200.0f, 0xFF, 0, 0x2000, 0xA, 1, 0 },
    { 0x8D, 9, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x8E, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x8F, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x90, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x91, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x92, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x93, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x94, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x95, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x96, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x97, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA1, 9, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x99, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x9A, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x9B, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x9C, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x9D, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x9E, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x9F, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA0, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x98, 9, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x13E, 0xA, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x13F, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x140, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x141, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x142, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x143, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x144, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x145, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x146, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x147, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x148, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x152, 0xA, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x14A, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x14B, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x14C, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x14D, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x14E, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x14F, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x150, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x151, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x149, 0xA, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x78, 0xB, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x79, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x7A, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x7B, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x7C, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x7D, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x7E, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x7F, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x80, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x81, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x82, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x8C, 0xB, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x84, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x85, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x86, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x87, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x88, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x89, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x8A, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x8B, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x83, 0xB, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA2, 0xC, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA3, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0xA4, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0xA5, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA6, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA7, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA8, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xA9, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xAA, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xAB, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xAC, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xB6, 0xC, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0xAE, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0xAF, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0xB0, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0xB1, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0xB2, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0xB3, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0xB4, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xB5, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0xAD, 0xC, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x38, 0xD, 2, 200.0f, 1200.0f, 0xE7, 0, 0x1000, 0x1E, 0, 0 },
    { 0x39, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0, 0, 0 },
    { 0x3A, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0, 0, 0 },
    { 0x3B, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x3C, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x3D, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x3E, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x3F, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x40, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x41, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x42, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x4D, 0xD, 2, 200.0f, 1200.0f, 0xFE, 0, 0x1000, 0xF0, 0, 0 },
    { 0x44, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0xF0, 0, 0 },
    { 0x45, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0xF0, 0, 0 },
    { 0x46, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0xF0, 0, 0 },
    { 0x47, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0xF0, 0, 0 },
    { 0x48, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0xF0, 0, 0 },
    { 0x49, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0xF0, 0, 0 },
    { 0x4A, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0xF0, 0, 0 },
    { 0x4B, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 1 },
    { 0x43, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x4C, 0xD, 2, 200.0f, 1200.0f, 0xCB, 0, 0x1000, 0x1E, 0, 0 },
    { 0x23, 0xE, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x24, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x25, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x26, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x27, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x28, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x29, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x2A, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x2B, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x2C, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x2D, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x37, 0xE, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x2F, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x30, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x31, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x32, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x33, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x34, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x35, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x36, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x2E, 0xE, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x4E, 0xF, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x4F, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x50, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x51, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x52, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x53, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x54, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x55, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x56, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 1 },
    { 0x57, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x58, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x62, 0xF, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x5A, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x5B, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x5C, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x5D, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x5E, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x5F, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x60, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x61, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 1 },
    { 0x59, 0xF, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x63, 0x10, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x64, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x65, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x66, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x67, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x68, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x69, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x6A, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x6B, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x6C, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x6D, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x77, 0x10, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x6F, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x70, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x71, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x72, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x73, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x74, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x75, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x76, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x6E, 0x10, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x187, 0x11, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x188, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x189, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x18A, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x18B, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x18C, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x18D, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x18E, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x18F, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x190, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x191, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x19B, 0x11, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x193, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x194, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x195, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x196, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x197, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x198, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x199, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x19A, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x192, 0x11, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x19C, 0x12, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x19D, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x19E, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x19F, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A0, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A1, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A2, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A3, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A4, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A5, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A6, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B0, 0x12, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1A8, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1A9, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1AA, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1AB, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1AC, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1AD, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1AE, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1AF, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1A7, 0x12, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B1, 0x13, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B2, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x1B3, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x1B4, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B5, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B6, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B7, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B8, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1B9, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1BA, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1BB, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1C6, 0x13, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1BD, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1BE, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1BF, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1C0, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1C1, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1C2, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1C3, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1C4, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1BC, 0x13, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1C5, 0x13, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1D8, 0x14, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1D9, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x1DA, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x1DB, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1DC, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1DD, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1DE, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1DF, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1E0, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1E1, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1E2, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1EC, 0x14, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1E4, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1E5, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1E6, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1E7, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1E8, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1E9, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1EA, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1EB, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1E3, 0x14, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1EF, 0x15, 2, 200.0f, 1200.0f, 0xE7, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F0, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x1F1, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0, 0, 0 },
    { 0x1F2, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F3, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F4, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F5, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F6, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F7, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F8, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1F9, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x203, 0x15, 2, 200.0f, 1200.0f, 0xFE, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1FB, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1FC, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1FD, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1FE, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x1FF, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x200, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0xF0, 0, 0 },
    { 0x201, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x202, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 },
    { 0x1FA, 0x15, 2, 200.0f, 1200.0f, 0xCB, 0, 0x2000, 0x1E, 0, 0 }
};
/* By BgmId: the left and right stream files; no right one plays in mono. */
struct ClBgmFiles {
    const char *left;
    const char *right;
};
const ClBgmFiles kBgmDspFilenameTable[21] = {
    {"bgm01_demoL.dsp", "bgm01_demoR.dsp"},
    {"bgm03_sysSltL.dsp", "bgm03_sysSltR.dsp"},
    {"bgm07_sysendL.dsp", "bgm07_sysendR.dsp"},
    {"bgm08_chasysL.dsp", "bgm08_chasysR.dsp"},
    {"bgm09_chagamL.dsp", "bgm09_chagamR.dsp"},
    {"bgm11_stg1_1L.dsp", "bgm11_stg1_1R.dsp"},
    {"bgm11_stg1_1sL.dsp", "bgm11_stg1_1sR.dsp"},
    {"bgm13_stg2_1L.dsp", "bgm13_stg2_1R.dsp"},
    {"bgm13_stg2_1sL.dsp", "bgm13_stg2_1sR.dsp"},
    {"bgm15_stg3_1L.dsp", "bgm15_stg3_1R.dsp"},
    {"bgm15_stg3_1sL.dsp", "bgm15_stg3_1sR.dsp"},
    {"bgm17_stg4_1L.dsp", "bgm17_stg4_1R.dsp"},
    {"bgm17_stg4_1sL.dsp", "bgm17_stg4_1sR.dsp"},
    {"bgm19_stg5_1L.dsp", "bgm19_stg5_1R.dsp"},
    {"bgm19_stg5_1sL.dsp", "bgm19_stg5_1sR.dsp"},
    {"bgm21_stg6_1L.dsp", "bgm21_stg6_1R.dsp"},
    {"bgm21_stg6_1sL.dsp", "bgm21_stg6_1sR.dsp"},
    {"bgm22_stg7L.dsp", "bgm22_stg7R.dsp"},
    {"bgm22_stg7sL.dsp", "bgm22_stg7sR.dsp"},
    {"bgm23_stg8L.dsp", "bgm23_stg8R.dsp"},
    {"bgm23_stg8sL.dsp", "bgm23_stg8sR.dsp"}
};

extern SoundEvent g_soundQueue[SOUND_QUEUE_LEN];

unsigned char ClSound_Initialized;
SoundEvent g_soundQueue[SOUND_QUEUE_LEN];
unsigned char g_soundAttractMode;
void *g_sndPoolData;
void *g_sndProjectData;
void *g_sndSampleDir;
unsigned char g_soundReverbOn;
/* defined further down in this file, with its other zero data */
extern ClStreamSlot ClSound_ActiveStreams[4];


/* Volumes, 0x80 = full (.sdata). */
unsigned char g_soundSystemVolume = 0x80;
unsigned char g_soundGameVolume = 0x80;
unsigned char g_soundAttractVolume = 0x80;

/* the listener: camera right and forward axes, and the eye pushed 50 units forward */
static Vec s_listenerRight = {0.0f, 0.0f, 0.0f};
static Vec s_listenerForward = {0.0f, 0.0f, 0.0f};
typedef struct ListenerPos { Vec pos; float w; } ListenerPos;
static ListenerPos s_listenerPos = {{0.0f, 0.0f, 0.0f}, 0.0f};

extern unsigned char g_soundAttractVolume;

extern unsigned char g_soundGameVolume;

extern unsigned char g_soundSystemVolume;

/* Separate objects let MWCC retain the shared BSS base and subobject addresses. */
unsigned long g_aramBlockLengths[2];
static SND_AUX_REVERBHI ClSound_ReverbHI;
static SND_AUX_CHORUS ClSound_Chorus;
ClSoundVoice g_soundVoices[CLSOUND_VOICES];
ClStreamSlot ClSound_ActiveStreams[4];

static unsigned char VolumeFromScale(float f);

void *SoundHeap_Alloc(unsigned long size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

/* The sound system's heap hooks: allocate from and free to the current OS heap. */
void SoundHeap_Free(void *ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}

/* Reads file name whole into a heap buffer rounded up to 32 bytes (filled
 * with 0xE0 first) and stores it in *output, or 0 when the open, the
 * allocation or the read fails; the file is closed only after a good read. */
static void LoadSoundFile(const char *name, void **output) {
    DVDFileInfo file;
    unsigned long size; /* u32 */
    void *data = 0;
    if (!DVDOpen(name, &file)) {
        DebugPrintf("ERROR: Unable to open '%s'\n", name);
    } else if (file.length == 0) {
        DebugPrintf("ERROR: Zero length file '%s'\n", name);
    } else {
        size = (file.length + 31) & ~31;
        data = OSAllocFromHeap(__OSCurrHeap, size);
        if (!data) {
            DebugPrintf("ERROR: Unable to allocate buffer\n");
        } else {
            memset(data, 0xe0, size);
            unsigned int end = file.startAddr + file.length - 1;
            DVDLoad_WaitIfSamePage(file.startAddr);
            int result = DVDReadPrio(&file, data, size, 0, 2);
            DVDLoad_RecordOpStart(end);
            if (result <= 0) {
                DebugPrintf("ERROR: Failed to read data from '%s'\n", name);
                OSFreeToHeap(__OSCurrHeap, data);
                data = 0;
            } else {
                DVDClose(&file);
            }
        }
    }
    *output = data;
}

/* The reverb (5 s, half wet) and chorus settings of the two aux buses. */
static void PrepareEffects(SND_AUX_REVERBHI *reverb, SND_AUX_CHORUS *chorus) {
    reverb->tempDisableFX = 0;
    reverb->time = 5.0f;
    reverb->preDelay = 0.1f;
    reverb->damping = 0.6f;
    reverb->coloration = 0.9f;
    reverb->crosstalk = 0.0f;
    reverb->mix = 0.5f;
    chorus->baseDelay = 15;
    chorus->variation = 0;
    chorus->period = 500;
    sndAuxCallbackPrepareReverbHI(reverb);
    sndAuxCallbackPrepareChorus(chorus);
}

static void ResetEvents(SoundEvent *events) {
    for (int i = 0; i < SOUND_QUEUE_LEN; i++) {
        events[i].id = -1;
    }
}

static void ResetStreams(ClStreamSlot *streams) {
    for (int i = 0; i < 4; i++) {
        streams[i].id = -1;
    }
}

static void FreeSoundFile(void *data) {
    if (data) {
        OSFreeToHeap(__OSCurrHeap, data);
    }
}

/* Once: starts ARAM, the audio interface and MusyX, loads the four
 * sounddata files, pushes the sound groups of sSoundGroups, sets up the
 * reverb and chorus, clears the voice slots and starts the streams. If a
 * file fails to load, frees what was loaded and stays uninitialized. */
void clSound::initSoundSystem(void) {
    if (!ClSound_Initialized) {
        DebugPrintf("******** Initialize SoundSystem ********\n");
        ResetEvents(g_soundQueue);
        void *samples = 0;
        SND_HOOKS hooks = { (void *)SoundHeap_Alloc, (void *)SoundHeap_Free };
        unsigned int aramBase = ARInit(g_aramBlockLengths, 2);
        DebugPrintf("Base ARAMAddress : 0x%X\n", aramBase);
        ARQInit();
        AIInit(0);
        sndSetHooks(&hooks);
        sndInit(64, 0, 64, 1, 0, 0xc00000);
        LoadSoundFile("sounddata.pool", &g_sndPoolData);
        if (g_sndPoolData) {
            LoadSoundFile("sounddata.proj", &g_sndProjectData);
            if (g_sndProjectData) {
                LoadSoundFile("sounddata.sdir", &g_sndSampleDir);
                if (g_sndSampleDir) {
                    LoadSoundFile("sounddata.samp", &samples);
                    if (samples) {
                        for (int i = 0; i < 22; i++) {
                            int group = sSoundGroups[i];
                            if (group >= 0) {
                                sndPushGroup(g_sndProjectData, group, samples,
                                             g_sndSampleDir, g_sndPoolData);
                            }
                        }
                        OSFreeToHeap(__OSCurrHeap, samples);
                        PrepareEffects(&ClSound_ReverbHI, &ClSound_Chorus);
                        sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, &ClSound_ReverbHI,
                                                     255, 0, sndAuxCallbackChorus,
                                                     &ClSound_Chorus, 255, 0);
                        sndVolume(127, 0, 255);
                        for (int i = 0; i < CLSOUND_VOICES; i++) {
                            g_soundVoices[i].ResetVoice();
                        }
                        ResetStreams(ClSound_ActiveStreams);
                        clStream::init();
                        clStream::setGameVolume(g_soundGameVolume);
                        clStream::setAttractVolume(g_soundAttractVolume);
                        clStream::setAttractMode(g_soundAttractMode);
                        ClSound_Initialized = 1;
                        return;
                    }
                }
            }
        }
        FreeSoundFile(g_sndPoolData);
        FreeSoundFile(g_sndProjectData);
        FreeSoundFile(g_sndSampleDir);
        FreeSoundFile(samples);
        g_sndPoolData = 0;
        g_sndProjectData = 0;
        g_sndSampleDir = 0;
        ClSound_Initialized = 0;
    }
}

/* Stops the streams and MusyX, resets ARAM and the audio interface, frees
 * the sound data files and clears the voices and stream slots. */
void clSound::shutdown(void) {
    if (ClSound_Initialized) {
        clStream::shutdown();
        sndQuit();
        ARReset();
        AIReset();
        FreeSoundFile(g_sndPoolData);
        FreeSoundFile(g_sndProjectData);
        FreeSoundFile(g_sndSampleDir);
        g_sndPoolData = 0;
        g_sndProjectData = 0;
        g_sndSampleDir = 0;
        for (int i = 0; i < CLSOUND_VOICES; i++) {
            g_soundVoices[i].ResetVoice();
        }
        ClSound_Initialized = 0;
        ResetStreams(ClSound_ActiveStreams);
    }
}

/* A pending event waits out its countdown and becomes active; a released
 * one waits out its countdown and is removed, the rest of the queue moving
 * up a place. */
static void UpdateSoundEvents(void) {
    SoundEvent *next;

    int i = 0;
    while (i < SOUND_QUEUE_LEN) {
        if (g_soundQueue[i].id == CLSOUND_NONE) {
            break;
        }
        if (g_soundQueue[i].state == SOUNDEVENT_PENDING) {
            if (g_soundQueue[i].countdown != 0) {
                g_soundQueue[i].countdown--;
            } else {
                g_soundQueue[i].state = SOUNDEVENT_ACTIVE;
            }
        }
        if (g_soundQueue[i].state == SOUNDEVENT_RELEASED) {
            if (g_soundQueue[i].countdown != 0) {
                g_soundQueue[i].countdown--;
            } else {
                for (int j = i; j < SOUND_QUEUE_LEN - 1; j++) {
                    next = &g_soundQueue[j + 1];
                    g_soundQueue[j].id = next->id;
                    g_soundQueue[j].state = next->state;
                    g_soundQueue[j].countdown = next->countdown;
                }
                continue;
            }
        }
        i++;
    }
}

static void UpdateActiveStreams(void) {
    for (int k = 0; k < 4; k++) {
        if (ClSound_ActiveStreams[k].handle != CLSOUND_NONE &&
            !clStream::isActive(ClSound_ActiveStreams[k].handle)) {
            ClSound_ActiveStreams[k].handle = CLSOUND_NONE;
        }
    }
}

/* Once a frame: the sound event queue, the voices, the sound streams and
 * the DVD streams. */
void clSound::update(void) {
    if (ClSound_Initialized) {
        UpdateSoundEvents();
        clSound::updateVoices();
        UpdateActiveStreams();
        clStream::updateAll();
    }
}

/* The debug list of queued sound events, one row each (up to 29): id and
 * category, coloured by whether it waits, plays or ended. */
static void DrawSoundEvents(void) {
    SoundEvent *event;
    int row = 0;
    event = g_soundQueue;
    for (int i = row; i < SOUND_QUEUE_LEN; i++, event++) {
        char text[64];
        if (event->id == CLSOUND_NONE) {
            break;
        }
        /* id with the bank field (bits 27..30) masked out, and the bank */
        sprintf(text, "ID:%03d(%d)", event->id & ~SE_CHANNEL_MASK, (event->id & SE_CHANNEL_MASK) >> 27);
        switch (event->state) {
        case SOUNDEVENT_PENDING:
            OverlayText_SetColor(4);
            OverlayText(1, 1, row + 2, text);
            break;
        case SOUNDEVENT_ACTIVE:
            OverlayText_SetColor(7);
            OverlayText(1, 1, row + 2, text);
            break;
        default:
            OverlayText_SetColor(0);
            OverlayText(1, 1, row + 2, text);
            break;
        }
        row++;
        if (row >= 29) {
            break;
        }
    }
    OverlayText_SetColor(7);
}

void clSound::drawDebugEvents(void) {
    if (ClSound_Initialized) {
        DrawSoundEvents();
    }
}

/* The test menu's volume setting (0-0x80), set at boot and from the test menu
 * together with clSound::setGameVolume. */
void clSound::setSystemVolume(unsigned char volume) {
    if (volume > 0x80) {
        volume = 0x80;
    }
    if (g_soundSystemVolume != volume) {
        g_soundSystemVolume = volume;
    }
    DebugPrintf("clSound::setSystemVolume( %d )\n", g_soundSystemVolume);
}

/* The streams' volume (0-0x80) outside attract mode. */
void clSound::setGameVolume(unsigned char volume) {
    if (volume > 0x80) {
        volume = 0x80;
    }
    if (g_soundGameVolume != volume) {
        g_soundGameVolume = volume;
        clStream::setGameVolume(volume);
    }
}

/* The streams' volume (0-0x80) in attract mode, from the test menu's attract
 * sound setting. */
void clSound::setAttractVolume(unsigned char volume) {
    if (volume > 0x80) {
        volume = 0x80;
    }
    if (g_soundAttractVolume != volume) {
        g_soundAttractVolume = volume;
        clStream::setAttractVolume(volume);
    }
    DebugPrintf("clSound::setAttractVolume( %d )\n", g_soundAttractVolume);
}

/* Switches the streams to the attract volume while the attract scene runs. */
void clSound::setAttractMode(unsigned char on) {
    if (g_soundAttractMode != on) {
        g_soundAttractMode = on;
        clStream::setAttractMode(on);
    }
}

/* 0x80192F04..0x801933D0, from here down to clSound::calc3DParams (highest
 * address first): the course-camera listener update, the volume level, the
 * reverb and listener-relative volume/pan. The unit owns the listener
 * vectors (.data 0x80495F20..0x80495F48). */

/* Puts the 3D sound listener on the course camera, 50 units in front of the
 * eye. */
void clSound::updateListenerFromCourseCamera(void) {
    if (GetCourseScene3D()) {
        float *m = GetCourseScene3D()->GetViewMatrix_Cached()[0];
        s_listenerRight.x = m[0];
        s_listenerRight.y = m[4];
        s_listenerRight.z = m[8];
        s_listenerForward.x = m[2];
        s_listenerForward.y = m[6];
        s_listenerForward.z = m[10];
        GetCourseScene3D()->GetEyePosition(&s_listenerPos.pos);
        s_listenerPos.pos.x += 50.0f * s_listenerForward.x;
        s_listenerPos.pos.y += 50.0f * s_listenerForward.y;
        s_listenerPos.pos.z += 50.0f * s_listenerForward.z;
    }
}

unsigned char clSound::getBgmVolume(void) {
    return 90;
}

/* The volume for setting forcedId 0-4 (0x00, 0x50, 0x5F, 0x73, 0x7F; anything
 * else 0x5F). -1 reads the setting from g_playerData.volume, or gives 0x5F
 * when no card is in the reader. */
unsigned char clSound::cardVolumeLevel(int forcedId) {
    if (forcedId < 0) {
        if (Sci2Card_IsCardInReader() == 0) {
            return 0x5F;
        }
        forcedId = g_playerData.volume;
    }
    switch (forcedId) {
    case 0:
        return 0x00;
    case 1:
        return 0x50;
    case 3:
        return 0x73;
    case 4:
        return 0x7F;
    case 2:
    default:
        return 0x5F;
    }
}

/* Turns reverb on or off for the playing sounds whose def allows it. */
void clSound::setReverb(unsigned char on) {
    if (g_soundReverbOn == on) {
        return;
    }
    g_soundReverbOn = on;
    for (int i = 0; i < CLSOUND_VOICES; i++) {
        if (g_soundVoices[i].id != -1) {
            g_soundVoices[i].flags |=
                (g_soundDefs[g_soundVoices[i].id & ~SE_CHANNEL_MASK].attributes & 2) ? 0 : CLVOICE_DIRTY_REVERB;
        }
    }
}

/* The volume, pan and surround of sound id heard from position: the volume
 * is 127 within the def's near distance and falls to 0 at its far distance;
 * pan and surround follow the offset along the listener's right and forward
 * axes, at their ends from the near distance on (pan 0 towards the right
 * axis, surround 127 ahead). Any output may be null. 0 when nothing is
 * computed (not initialized, no position, a bad id). */
unsigned char clSound::calc3DParams(unsigned int id, const Vec *position, unsigned char *volume,
                                   unsigned char *pan, unsigned char *surround) {
    Vec delta;
    float near_distance, far_distance;
    if (!ClSound_Initialized) {
        return 0;
    }
    if (!position) {
        return 0;
    }
    id &= ~SE_CHANNEL_MASK;
    if (id >= CLSOUND_DEFS) {
        return 0;
    }
    near_distance = g_soundDefs[id].near_distance;
    far_distance = g_soundDefs[id].far_distance;
    PSVECSubtract(position, &s_listenerPos.pos, &delta);
    float distance = PSVECMag(&delta);
    if (distance >= far_distance) {
        if (volume) {
            *volume = 0;
        }
        if (pan) {
            *pan = 64;
        }
        if (surround) {
            *surround = 64;
        }
    } else {
        if (volume) {
            if (distance <= near_distance) {
                *volume = 127;
            } else {
                *volume =
                    (int)(127.0f - 127.0f * ((distance - near_distance) / (far_distance - near_distance)));
            }
        }
        if (pan) {
            distance = PSVECDotProduct(&delta, &s_listenerRight);
            if (distance >= near_distance) {
                *pan = 0;
            } else if (distance <= -near_distance) {
                *pan = 127;
            } else {
                *pan = (int)(64.0f - 63.0f * (distance / near_distance));
            }
        }
        if (surround) {
            distance = PSVECDotProduct(&delta, &s_listenerForward);
            if (distance >= near_distance) {
                *surround = 127;
            } else if (distance <= -near_distance) {
                *surround = 0;
            } else {
                *surround = (int)(64.0f + 63.0f * (distance / near_distance));
            }
        }
    }
    return 1;
}

/* Marks a queued sound as released and moves it up behind the ones released
 * before it. */
static void SoundQueue_Stop(unsigned int id) {
    for (int i = 0; i < SOUND_QUEUE_LEN; i++) {
        if (g_soundQueue[i].id == CLSOUND_NONE) {
            break;
        }
        if (id == g_soundQueue[i].id) {
            g_soundQueue[i].state = SOUNDEVENT_RELEASED;
            g_soundQueue[i].countdown = 0;
            for (; i > 0; i--) {
                if (g_soundQueue[i - 1].state == SOUNDEVENT_RELEASED) {
                    break;
                }
                SoundEvent t = g_soundQueue[i];
                g_soundQueue[i] = g_soundQueue[i - 1];
                g_soundQueue[i - 1] = t;
            }
            break;
        }
    }
}

/* The slot of a playing sound id, or -1 (stopped or stopping slots skipped). */
static int FindSlot(unsigned int id) {
    for (int i = 0; i < CLSOUND_VOICES; i++) {
        if (id == g_soundVoices[i].id && !(g_soundVoices[i].flags & CLVOICE_STATE)) {
            return i;
        }
    }
    return -1;
}

/* The index of id in the event queue, or -1 (the queue ends at the first
 * empty entry). */
static int SoundQueue_Find(unsigned int id) {
    for (int i = 0; i < SOUND_QUEUE_LEN; i++) {
        if (g_soundQueue[i].id == CLSOUND_NONE) {
            return -1;
        }
        if (id == g_soundQueue[i].id) {
            return i;
        }
    }
    return -1;
}

static void SoundQueue_RemoveAt(int found) {
    for (int i = found; i < SOUND_QUEUE_LEN - 1; i++) {
        g_soundQueue[i] = g_soundQueue[i + 1];
    }
    g_soundQueue[SOUND_QUEUE_LEN - 1].id = CLSOUND_NONE;
}

/* Moves id to the end of the event queue as pending, 10 frames to go. */
static void SoundQueue_Push(unsigned int id) {
    int i = SoundQueue_Find(id);
    if (i >= 0) {
        SoundQueue_RemoveAt(i);
    }
    for (i = 0; i < SOUND_QUEUE_LEN; i++) {
        if (g_soundQueue[i].id == CLSOUND_NONE) {
            g_soundQueue[i].id = id;
            g_soundQueue[i].state = SOUNDEVENT_PENDING;
            g_soundQueue[i].countdown = 10;
            break;
        }
    }
}

/* Starts sound id (bits 27-30 are a category; the rest index g_soundDefs,
 * below CLSOUND_DEFS). Within its replay delay a playing id is left alone and 1 is
 * returned; else the playing copy is stopped. A def of mode 2 also stops
 * the other sounds of its group and category. The sound takes a free voice
 * slot (clSound::updateVoices starts it) and its id goes on the sound
 * queue. Returns 0 when nothing is started (not initialized, a bad id or
 * no free slot). */
unsigned char SoundMgr_Play(unsigned int id) {
    int i;

    if (ClSound_Initialized == 0) {
        return 0;
    }
    unsigned int index = id & 0x87FFFFFF;
    unsigned int category = id & SE_CHANNEL_MASK;
    if (index >= CLSOUND_DEFS) {
        return 0;
    }
    int slot = FindSlot(id);
    if (slot >= 0) {
        if (g_soundVoices[slot].replayDelay != 0) {
            return 1;
        }
        SoundQueue_Stop(g_soundVoices[slot].id);
        g_soundVoices[slot].flags = (g_soundVoices[slot].flags & ~CLVOICE_STATE) | CLVOICE_STOPPING;
    }
    if (g_soundDefs[index].mode == 2) {
        for (i = 0; i < CLSOUND_VOICES; i++) {
            ClSoundVoice *voice = &g_soundVoices[i];
            if (voice->id != CLSOUND_NONE && voice->group == g_soundDefs[index].group &&
                category == (voice->id & SE_CHANNEL_MASK) && (voice->flags & CLVOICE_STATE) == 0) {
                SoundQueue_Stop(voice->id);
                voice->flags = (voice->flags & ~CLVOICE_STATE) | CLVOICE_STOPPING;
            }
        }
    }
    for (i = 0; i < CLSOUND_VOICES; i++) {
        if (g_soundVoices[i].flags == 0) {
            break;
        }
    }
    if (i >= CLSOUND_VOICES) {
        return 0;
    }
    g_soundVoices[i].flags =
        (((g_soundDefs[index].attributes >> 1) & 1) ? 0 : CLVOICE_DIRTY_REVERB) | CLVOICE_DIRTY_VOLUME | CLVOICE_IN_USE;
    g_soundVoices[i].id = id;
    g_soundVoices[i].group = g_soundDefs[index].group;
    g_soundVoices[i].category = g_soundDefs[index].category;
    g_soundVoices[i].handle = -1;
    g_soundVoices[i].scale = 0x80;
    g_soundVoices[i].volume = 0x7F;
    g_soundVoices[i].pan = 0x40;
    g_soundVoices[i].surround = 0x40;
    g_soundVoices[i].pitch = g_soundDefs[index].pitch;
    g_soundVoices[i].speed = 0x2000;
    g_soundVoices[i].replayDelay = g_soundDefs[index].replayDelay;
    if (g_soundVoices[i].pitch != 0x2000) {
        g_soundVoices[i].flags |= CLVOICE_DIRTY_PITCH;
    }
    SoundQueue_Push(g_soundVoices[i].id);
    return 1;
}

/* Fades sound id out: its voice steps the volume down by speed (1-7) each
 * update (CLVOICE_FADING) and keys off at 0. */
unsigned char clSound::fadeOut(unsigned int id, unsigned char speed) {
    if (!ClSound_Initialized) {
        return 1;
    }
    int slot = FindSlot(id);
    unsigned char c = Clamp<unsigned char>(speed, 1, 7);
    if (slot >= 0) {
        SoundQueue_Stop(g_soundVoices[slot].id);
        g_soundVoices[slot].flags =
            (c << CLVOICE_FADE_STEP_SHIFT) | ((g_soundVoices[slot].flags & ~CLVOICE_STATE) | CLVOICE_FADING);
    }
    return 1;
}

/* Fades out every sound of group that is not already stopping, at speed 1-7.
 * */
unsigned char clSound::fadeOutGroup(unsigned int group, unsigned char speed) {
    if (!ClSound_Initialized) {
        return 1;
    }
    unsigned int v = Clamp<unsigned char>(speed, 1, 7) << CLVOICE_FADE_STEP_SHIFT;
    for (int i = 0; i < CLSOUND_VOICES; i++) {
        ClSoundVoice *s = &g_soundVoices[i];
        if (s->id != CLSOUND_NONE && group == s->group && !(s->flags & CLVOICE_STATE)) {
            SoundQueue_Stop(s->id);
            s->flags = v | ((s->flags & ~CLVOICE_STATE) | CLVOICE_FADING);
        }
    }
    return 1;
}

/* clSound::stop, _StopGroup and _StopAll drop the pending events of the
 * sound, the group's sounds or every sound and mark their voices stopping
 * (the next update silences them). They return 1, also before the sound
 * system starts. */
unsigned char clSound::stop(unsigned int id) {
    if (!ClSound_Initialized) {
        return 1;
    }
    int i = FindSlot(id);
    if (i >= 0) {
        SoundQueue_Stop(g_soundVoices[i].id);
        g_soundVoices[i].flags = (g_soundVoices[i].flags & ~CLVOICE_STATE) | CLVOICE_STOPPING;
    }
    return 1;
}

unsigned char clSound::stopGroup(unsigned int group) {
    if (!ClSound_Initialized) {
        return 1;
    }
    for (int i = 0; i < CLSOUND_VOICES; i++) {
        ClSoundVoice *s = &g_soundVoices[i];
        if (s->id != CLSOUND_NONE && group == s->group && !(s->flags & CLVOICE_STATE)) {
            SoundQueue_Stop(s->id);
            s->flags = (s->flags & ~CLVOICE_STATE) | CLVOICE_STOPPING;
        }
    }
    return 1;
}

unsigned char clSound::stopAll(void) {
    if (!ClSound_Initialized) {
        return 1;
    }
    for (int i = 0; i < CLSOUND_VOICES; i++) {
        ClSoundVoice *s = &g_soundVoices[i];
        if (s->id != CLSOUND_NONE && !(s->flags & CLVOICE_STATE)) {
            SoundQueue_Stop(s->id);
            s->flags = (s->flags & ~CLVOICE_STATE) | CLVOICE_STOPPING;
        }
    }
    return 1;
}

unsigned char clSound::isActive(unsigned int id) {
    if (FindSlot(id) >= 0) {
        return 1;
    }
    return 0;
}

/* False while the sound is still inside its replay delay (a new
 * SoundMgr_Play of it would do nothing). */
unsigned char clSound::isReady(unsigned int id) {
    if (!ClSound_Initialized) {
        return 0;
    }
    int i = FindSlot(id);
    if (i >= 0 && g_soundVoices[i].replayDelay) {
        return 0;
    }
    return 1;
}

/* clSound::setPosXYZ and _SetPos move a playing 3D sound; 1 when it does
 * not play or before the sound system starts, and SetPos gives 0 for no
 * position. */
unsigned char clSound::setPosXYZ(unsigned int id, float x, float y, float z) {
    if (!ClSound_Initialized) {
        return 1;
    }
    Vec v = { 0.0f, 0.0f, 0.0f };
    v.x = x;
    v.y = y;
    v.z = z;
    int i = FindSlot(id);
    if (i >= 0) {
        return clSound::update3DVoice(i, &v);
    }
    return 1;
}

unsigned char clSound::setPos(unsigned int id, const Vec *pos) {
    if (!ClSound_Initialized) {
        return 1;
    }
    if (pos == 0) {
        return 0;
    }
    int i = FindSlot(id);
    if (i >= 0) {
        return clSound::update3DVoice(i, pos);
    }
    return 1;
}

/* Places sound id at the one of count points nearest the listener. Returns 0
 * for no points. */
unsigned char clSound::setPosNearest(unsigned int id, const Vec *points, int count) {

    if (!ClSound_Initialized) {
        return 1;
    }
    if (points == 0) {
        return 0;
    }
    if (count <= 0) {
        return 0;
    }
    int slot = FindSlot(id);
    if (slot >= 0) {
        int best = -1;
        for (int i = 0; i < count; i++) {
            Vec diff;
            float bestD;
            PSVECSubtract(&points[i], &s_listenerPos.pos, &diff);
            float d = PSVECSquareMag(&diff);
            if (best < 0) {
                bestD = d;
                best = i;
            } else if (d < bestD) {
                best = i;
                bestD = d;
            }
        }
        return clSound::update3DVoice(slot, &points[best]);
    }
    return 1;
}

static void SetVol(int i, unsigned char vol) {
    if (vol != g_soundVoices[i].scale) {
        g_soundVoices[i].scale = vol;
        g_soundVoices[i].flags |= CLVOICE_DIRTY_VOLUME;
    }
}

/* Scales sound id's volume by scale (0 to 1). */
unsigned char clSound::setVolumeScale(unsigned int id, float scale) {
    if (!ClSound_Initialized) {
        return 1;
    }
    int i = FindSlot(id);
    if (i >= 0) {
        SetVol(i, VolumeFromScale(scale));
        return 1;
    }
    return 1;
}

/* clSound::setVolume, _SetPan, _SetSurround and _SetPitch change a playing
 * sound; they return 1 when it does not play. */
unsigned char clSound::setVolume(unsigned int id, unsigned char volume) {
    if (!ClSound_Initialized) {
        return 1;
    }
    int i = FindSlot(id);
    if (i >= 0) {
        if (volume != g_soundVoices[i].volume) {
            g_soundVoices[i].volume = volume;
            g_soundVoices[i].flags |= CLVOICE_DIRTY_VOLUME;
        }
        return 1;
    }
    return 1;
}

unsigned char clSound::setPan(unsigned int id, unsigned char pan) {
    if (!ClSound_Initialized) {
        return 1;
    }
    int i = FindSlot(id);
    if (i >= 0) {
        if (pan != g_soundVoices[i].pan) {
            g_soundVoices[i].pan = pan;
            g_soundVoices[i].flags |= CLVOICE_DIRTY_PAN;
        }
        return 1;
    }
    return 1;
}

unsigned char clSound::setSurround(unsigned int id, unsigned char surround) {
    if (!ClSound_Initialized) {
        return 1;
    }
    int i = FindSlot(id);
    if (i >= 0) {
        if (surround != g_soundVoices[i].surround) {
            g_soundVoices[i].surround = surround;
            g_soundVoices[i].flags |= CLVOICE_DIRTY_SURROUND;
        }
        return 1;
    }
    return 1;
}

unsigned char clSound::setPitch(unsigned int id, unsigned short pitch) {
    if (!ClSound_Initialized) {
        return 1;
    }
    int i = FindSlot(id);
    if (i >= 0) {
        if (pitch != g_soundVoices[i].pitch) {
            g_soundVoices[i].pitch = pitch;
            g_soundVoices[i].flags |= CLVOICE_DIRTY_PITCH;
        }
        return 1;
    }
    return 1;
}

unsigned char clSound::getDefaultVolume(int i) {
    return g_soundDefs[i].volume;
}

/* Voice index heard from position: the volume falls linearly from 127 at
 * the definition's near_distance to 0 at its far_distance; pan and surround
 * follow the offset along s_listenerRight and s_listenerForward and reach
 * their ends at near_distance. At far_distance or beyond the voice is
 * silent and centred (64, 64). Marks only the values that changed dirty. */
unsigned char clSound::update3DVoice(int index, const Vec *position) {
    Vec delta;
    float near_distance, far_distance;
    int volume, pan, surround;
    unsigned int sound_id = g_soundVoices[index].id & ~SE_CHANNEL_MASK;
    const ClSoundDef *definition = &g_soundDefs[sound_id];
    near_distance = definition->near_distance;
    far_distance = definition->far_distance;
    PSVECSubtract(position, &s_listenerPos.pos, &delta);
    float distance = PSVECMag(&delta);
    if (distance >= far_distance) {
        volume = 0;
        surround = pan = 64;
    } else {
        if (distance <= near_distance) {
            volume = 127;
        } else {
            volume = (int)(127.0f - 127.0f * ((distance - near_distance) / (far_distance - near_distance)));
        }
        distance = PSVECDotProduct(&delta, &s_listenerRight);
        if (distance >= near_distance) {
            pan = 0;
        } else if (distance <= -near_distance) {
            pan = 127;
        } else {
            pan = (int)(64.0f - 63.0f * (distance / near_distance));
        }
        distance = PSVECDotProduct(&delta, &s_listenerForward);
        if (distance >= near_distance) {
            surround = 127;
        } else if (distance <= -near_distance) {
            surround = 0;
        } else {
            surround = (int)(64.0f + 63.0f * (distance / near_distance));
        }
    }
    if ((unsigned char)volume != g_soundVoices[index].volume) {
        g_soundVoices[index].volume = volume;
        g_soundVoices[index].flags |= CLVOICE_DIRTY_VOLUME;
    }
    if ((unsigned char)pan != g_soundVoices[index].pan) {
        g_soundVoices[index].pan = pan;
        g_soundVoices[index].flags |= CLVOICE_DIRTY_PAN;
    }
    if ((unsigned char)surround != g_soundVoices[index].surround) {
        g_soundVoices[index].surround = surround;
        g_soundVoices[index].flags |= CLVOICE_DIRTY_SURROUND;
    }
    return 1;
}

/* The voices and the listener. */

/* A 0..1 volume scale as a 0..128 volume. Its constants stand in front of the
 * 3D voice ones in the pool, so it is defined here, ahead of them. */
static unsigned char VolumeFromScale(float f) {
    return 128.0f * Saturate<float>(f, 0.0f, 1.0f);
}

inline void ClSoundVoice::ResetVoice() {
    id = -1;
    group = 255;
    category = 255;
    flags = 0;
}

/* Once a frame, interrupts off: steps the fades, keys off the stopping
 * voices, starts the voices still waiting to start, starts a
 * looping sound that ended once more, and sends each voice's dirty
 * settings. */
void clSound::updateVoices(void) {
    int interrupts = OSDisableInterrupts();
    for (int i = 0; i < CLSOUND_VOICES; i++) {
        ClSoundVoice *voice = &g_soundVoices[i];
        if (voice->id == -1) {
            continue;
        }
        unsigned int id = voice->id & ~SE_CHANNEL_MASK;
        if ((voice->flags & CLVOICE_STATE) == CLVOICE_FADING) {
            if (voice->handle == -1 || sndFXCheck(voice->handle) == -1) {
                voice->ResetVoice();
                continue;
            }
            unsigned int step = (voice->flags >> CLVOICE_FADE_STEP_SHIFT) & 7;
            if (voice->volume > step) {
                voice->volume -= step;
                voice->flags |= CLVOICE_DIRTY_VOLUME;
            } else {
                voice->volume = 0;
                voice->flags |= CLVOICE_DIRTY_VOLUME;
                voice->flags = (voice->flags & ~CLVOICE_STATE) | CLVOICE_STOPPING;
            }
        } else if ((voice->flags & CLVOICE_STATE) == CLVOICE_STOPPING) {
            if (voice->handle == -1 || sndFXCheck(voice->handle) == -1) {
                voice->ResetVoice();
                continue;
            }
            if (voice->volume) {
                voice->volume = 0;
                voice->flags |= CLVOICE_DIRTY_VOLUME;
            } else {
                if (sndFXKeyOff(voice->handle)) {
                    voice->ResetVoice();
                }
                continue;
            }
        } else {
            if (voice->replayDelay) {
                voice->replayDelay--;
            }
            if (voice->handle == -1) {
                if (voice->id != 1 && voice->id != 2) {
                    if (voice->category == 0 || voice->category == 1) {
                        float gain = 1.0f / 128.0f;
                        voice->handle = sndFXStartEx(
                            g_soundDefs[id].effect,
                            (int)((float)g_soundDefs[id].volume * ((float)g_backupData.sound.seGain * gain)), 255,
                            0);
                    } else {
                        voice->handle = sndFXStartEx(g_soundDefs[id].effect, g_soundDefs[id].volume, 255, 0);
                    }
                } else {
                    voice->handle = sndFXStartEx(g_soundDefs[id].effect, g_soundDefs[id].volume, 255, 0);
                }
                if (voice->handle == -1) {
                    DebugPrintf("sndFXStart( %d ) is failed.\n", g_soundDefs[id].effect);
                    continue;
                }
            } else if (sndFXCheck(voice->handle) == -1) {
                voice->handle = -1;
                if ((g_soundDefs[id].attributes & 1) && !(voice->flags & CLVOICE_RESTARTED)) {
                    voice->flags |= ((g_soundDefs[id].attributes & 2) ? 0 : CLVOICE_DIRTY_REVERB) | CLVOICE_RESTARTED |
                                    CLVOICE_DIRTY_VOLUME;
                    if (voice->pan != 64) {
                        voice->flags |= CLVOICE_DIRTY_PAN;
                    }
                    if (voice->surround != 64) {
                        voice->flags |= CLVOICE_DIRTY_SURROUND;
                    }
                    if (voice->pitch != 0x2000) {
                        voice->flags |= CLVOICE_DIRTY_PITCH;
                    }
                    if (voice->speed != 0x2000) {
                        voice->flags |= CLVOICE_DIRTY_SPEED;
                    }
                    continue;
                }
                SoundQueue_Stop(voice->id);
                voice->ResetVoice();
                continue;
            }
        }
        if (voice->flags & CLVOICE_DIRTY) {
            if (voice->flags & CLVOICE_DIRTY_VOLUME) {
                unsigned int volume;
                unsigned char scaled = (voice->volume * voice->scale * g_soundSystemVolume) >> 14;
                /* Both branches alike (docs/notes/original_bugs.md). */
                if (g_soundDefs[id].mode == 0) {
                    volume = (unsigned char)Clamp<int>(scaled, 0, 127);
                } else {
                    volume = (unsigned char)Clamp<int>(scaled, 0, 127);
                }
                if (voice->id != 1 && voice->id != 2 && (voice->category == 0 || voice->category == 1)) {
                    float gain = 1.0f / 128.0f;
                    float level = (float)(unsigned char)volume;
                    float setting = (float)g_backupData.sound.seGain;
                    float product = level * setting;
                    volume = (int)(product * gain);
                }
                sndFXCtrl(voice->handle, 7, volume);
                voice->flags &= ~CLVOICE_DIRTY_VOLUME;
            }
            if (voice->flags & CLVOICE_DIRTY_PAN) {
                sndFXCtrl(voice->handle, 10, voice->pan);
                voice->flags &= ~CLVOICE_DIRTY_PAN;
            }
            if (voice->flags & CLVOICE_DIRTY_SURROUND) {
                sndFXCtrl(voice->handle, 0x83, voice->surround);
                voice->flags &= ~CLVOICE_DIRTY_SURROUND;
            }
            if (voice->flags & CLVOICE_DIRTY_PITCH) {
                sndFXCtrl14(voice->handle, 0x80, voice->pitch);
                voice->flags &= ~CLVOICE_DIRTY_PITCH;
            }
            if (voice->flags & CLVOICE_DIRTY_SPEED) {
                sndFXCtrl14(voice->handle, 0x84, voice->speed);
                voice->flags &= ~CLVOICE_DIRTY_SPEED;
            }
            if (voice->flags & CLVOICE_DIRTY_REVERB) {
                if (g_soundReverbOn) {
                    sndFXCtrl(voice->handle, 0x5b, 127);
                } else {
                    sndFXCtrl(voice->handle, 0x5b, 0);
                }
                voice->flags &= ~CLVOICE_DIRTY_REVERB;
            }
        }
    }
    OSRestoreInterrupts(interrupts);
}

/* Plays BGM id (0-20) as a stream at rate in the first of the four stream
 * slots that is free, after stopping the same id: stereo when the id has a
 * right-channel file. 1 when it started. */
unsigned char clSound::playStream(unsigned int id, unsigned char rate) {
    if (!ClSound_Initialized) {
        return 0;
    }
    if (id >= 21) {
        return 0;
    }
    if (!clSound::stopStream(id)) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1) {
            if (clStream::isActive(ClSound_ActiveStreams[i].handle)) {
                continue;
            }
            ClSound_ActiveStreams[i].handle = -1;
        }
        if (kBgmDspFilenameTable[id].right) {
            ClSound_ActiveStreams[i].handle = clStream::playStereo(kBgmDspFilenameTable[id].left, kBgmDspFilenameTable[id].right, rate);
        } else {
            ClSound_ActiveStreams[i].handle = clStream::playMono(kBgmDspFilenameTable[id].left, rate, 0);
        }
        ClSound_ActiveStreams[i].id = id;
        if (ClSound_ActiveStreams[i].handle != -1) {
            return 1;
        }
        DebugPrintf("clSound::playStream( %d ) return false.\n", id);
        return 0;
    }
    DebugPrintf("clSound::playStream( %d ) MAX_STREAM over!.\n", id);
    return 0;
}

/* Fades out every stream slot playing BGM id. Returns 0 when a fade fails. */
unsigned char clSound::fadeStream(unsigned int id, unsigned char speed) {
    if (!ClSound_Initialized) {
        return 1;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!clStream::fade(ClSound_ActiveStreams[i].handle, speed)) {
                DebugPrintf("clStream::fade( %d ) is failed.\n", ClSound_ActiveStreams[i].handle);
                return 0;
            }
        }
    }
    return 1;
}

/* clSound::stopStream and clSound::stopAllStreams stop the streams with sound id (or
 * all four); 0 if the stream player refuses. */
unsigned char clSound::stopStream(unsigned int id) {
    if (!ClSound_Initialized) {
        return 1;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!clStream::stop(ClSound_ActiveStreams[i].handle)) {
                DebugPrintf("clStream::stop( %d ) is failed.\n", ClSound_ActiveStreams[i].handle);
                return 0;
            }
            ClSound_ActiveStreams[i].handle = -1;
        }
    }
    return 1;
}

unsigned char clSound::stopAllStreams(void) {
    if (!ClSound_Initialized) {
        return 1;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1) {
            if (!clStream::stop(ClSound_ActiveStreams[i].handle)) {
                DebugPrintf("clStream::stop( %d ) is failed.\n", ClSound_ActiveStreams[i].handle);
                return 0;
            }
            ClSound_ActiveStreams[i].handle = -1;
        }
    }
    return 1;
}

/* Whether a stream with sound id plays. */
unsigned char clSound::isStreamPlaying(unsigned int id) {
    if (!ClSound_Initialized) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            return 1;
        }
    }
    return 0;
}

/* Sets the volume of the playing stream with sound id; 1 also when no
 * such stream plays. */
unsigned char clSound::setStreamVolume(unsigned int id, unsigned char vol) {
    if (!ClSound_Initialized) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!clStream::setVolume(ClSound_ActiveStreams[i].handle, vol)) {
                DebugPrintf("clStream::setVolume( %d, %d ) is failed.\n", ClSound_ActiveStreams[i].handle,
                            vol);
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

/* ASSUMED: setPan and setSpeed of a playing stream, two functions nothing calls
 * and the linker dropped. Their messages are left in .rodata between the
 * initializer of clSound::setPosXYZ and setVolume's message; the bodies follow
 * setVolume. */
unsigned char clSound::setStreamPan(unsigned int id, unsigned char pan) {
    if (!ClSound_Initialized) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!clStream::setPan(ClSound_ActiveStreams[i].handle, pan)) {
                DebugPrintf("clStream::setPan( %d, %d ) is failed.\n", ClSound_ActiveStreams[i].handle, pan);
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

unsigned char clSound::setStreamSpeed(unsigned int id, unsigned char speed) {
    if (!ClSound_Initialized) {
        return 0;
    }
    for (int i = 0; i < 4; i++) {
        if (ClSound_ActiveStreams[i].handle != -1 && id == ClSound_ActiveStreams[i].id) {
            if (!clStream::setSpeed(ClSound_ActiveStreams[i].handle, speed)) {
                DebugPrintf("clStream::setSpeed( %d, %d ) is failed.\n", ClSound_ActiveStreams[i].handle, speed);
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
