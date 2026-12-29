#ifndef GAME_CLSOUND_CLSOUND_H
#define GAME_CLSOUND_CLSOUND_H

#include "game/Clamp.h"

/* The sound effect and BGM stream driver (src/game/clsound/ClSound.cpp):
 * MusyX voices addressed by sound id, their 3D placement against the
 * camera listener, the BGM stream slots and the volume settings. Only
 * the functions other files call are declared here. */

extern "C" {

struct Vec;

/* System. */
void ClSound_InitSoundSystem(void);
void ClSound_Shutdown(void);
void ClSound_Update(void);
void ClSound_DrawDebugEvents(void);
void *SoundHeap_Alloc(unsigned long size);
void SoundHeap_Free(void *ptr);

/* Sound effects, by sound id. SoundMgr_Play returns 0 before the system
 * is up, for an id past the table or when all 32 voices are busy, else 1
 * (also when the id is still in its replay delay, and is left playing).
 * IsReady is 0 while the id is in its replay delay, IsActive 1 while it
 * plays. The others return 1, also when the id is not playing. */
unsigned char SoundMgr_Play(unsigned int id);
unsigned char ClSound_Stop(unsigned int id);
unsigned char ClSound_StopGroup(unsigned int group);
unsigned char ClSound_StopAll(void);
unsigned char ClSound_FadeOut(unsigned int id, unsigned char speed);
unsigned char ClSound_FadeOutGroup(unsigned int group, unsigned char speed);
unsigned char ClSound_IsReady(unsigned int id);
unsigned char ClSound_IsActive(unsigned int id);
unsigned char ClSound_SetVolume(unsigned int id, unsigned char volume);
unsigned char ClSound_SetVolumeScale(unsigned int id, float scale);
unsigned char ClSound_SetPan(unsigned int id, unsigned char pan);
unsigned char ClSound_SetSurround(unsigned int id, unsigned char surround);
unsigned char ClSound_SetPitch(unsigned int id, unsigned short pitch);
unsigned char ClSound_GetDefaultVolume(int i);
void ClSound_SetReverb(unsigned char on);

/* 3D placement against the listener (the course camera). SetPos and
 * SetPosNearest return 0 without a position, otherwise 1. */
void ClSound_UpdateListenerFromCourseCamera(void);
unsigned char ClSound_SetPos(unsigned int id, const struct Vec *pos);
unsigned char ClSound_SetPosXYZ(unsigned int id, float x, float y, float z);
unsigned char ClSound_SetPosNearest(unsigned int id, const struct Vec *points, int count);
unsigned char ClSound_Calc3DParams(unsigned int id, const struct Vec *position, unsigned char *volume, unsigned char *pan, unsigned char *surround);

/* BGM stream slots. PlayBgmStream returns 1 once the stream has started,
 * 0 otherwise. stop, StopAll and fade return 0 when the stream driver
 * fails, else 1; setVolume likewise, and 0 before the system is up.
 * IsPlaying is 1 while a slot holds the id. */
unsigned char ClSound_PlayBgmStream(unsigned int id, unsigned char rate = 0);
unsigned char clStream_stop(unsigned int id);
unsigned char clStream_StopAll(void);
unsigned char clStream_fade(unsigned int id, unsigned char speed);
unsigned char clStream_setVolume(unsigned int id, unsigned char vol);
unsigned char clStream_setPan(unsigned int id, unsigned char pan);
unsigned char clStream_setSpeed(unsigned int id, unsigned char speed);
unsigned char clStream_IsPlaying(unsigned int id);

/* Volume settings. */
unsigned char ClSound_GetBgmVolume(void);
/* The stream volume for a card VOLUME setting 0..4 (0, 0x50, 0x5F, 0x73,
 * 0x7F); forcedId < 0 takes the inserted card's, 0x5F without a card. */
unsigned char ClSound_CardVolumeLevel(int forcedId);
void ClSound_SetGameVolume(unsigned char volume);
void ClSound_SetAttractMode(unsigned char on);
void clSound_setAttractVolume(unsigned char volume);
void clSound_setSystemVolume(unsigned char volume);

}

/* Starts a music stream at the volume set for the music. */
static inline void ClSound_PlayBgm(unsigned int id) {
    ClSound_PlayBgmStream(id);
    clStream_setVolume(id, ClSound_GetBgmVolume());
}

static inline void clStream_StopIfPlaying(unsigned int id) {
    if (clStream_IsPlaying(id)) {
        clStream_stop(id);
    }
}

#endif /* GAME_CLSOUND_CLSOUND_H */
