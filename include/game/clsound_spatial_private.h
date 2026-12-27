#ifndef CLSOUND_SPATIAL_PRIVATE_H
#define CLSOUND_SPATIAL_PRIVATE_H
/* ClSoundVec stays its own struct: written as Vec, ClSound.c no longer
 * builds the same (tried 2026-12-27). */
typedef struct ClSoundVec { float x, y, z; } ClSoundVec;
#include "game/types/ClSoundDef.h"
typedef struct ClSoundVoice {
    unsigned int flags, id;
    unsigned char group, reserved9[3];
    unsigned int handle;
    unsigned char scale, volume, pan, surround;
    unsigned short pitch, speed;
    unsigned char category, delay, reserved1a[2];
} ClSoundVoice;
extern unsigned char ClSound_Initialized;
extern const ClSoundDef g_soundDefs[];
extern ClSoundVoice g_soundVoices[32];
extern void PSVECSubtract(const ClSoundVec*, const ClSoundVec*, ClSoundVec*);
extern float PSVECMag(const ClSoundVec*);
extern float PSVECDotProduct(const ClSoundVec*, const ClSoundVec*);
#endif
