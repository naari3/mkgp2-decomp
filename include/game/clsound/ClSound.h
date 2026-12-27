#ifndef GAME_CLSOUND_CLSOUND_H
#define GAME_CLSOUND_CLSOUND_H

/* The sound effect and BGM stream driver (src/game/clsound/ClSound.c):
 * MusyX voices addressed by sound id, their 3D placement against the
 * camera listener, the BGM stream slots and the volume settings. Only
 * the functions other files call are declared here.
 *
 * mapeffect/WeatherSystem.cpp keeps its own prototypes: its SoundMgr_*
 * wrappers pass the volume as an int and read SoundMgr_Play and
 * ClSound_IsActive as int, and the target shows that view there. */

#ifdef __cplusplus
extern "C" {
#endif

struct ClSoundVec;

/* System. */
void ClSound_InitSoundSystem(void);
void ClSound_Shutdown(void);
void ClSound_Update(void);
void ClSound_DrawDebugEvents(void);
void *SoundHeap_Alloc(unsigned long size);
void SoundHeap_Free(void *ptr);
unsigned char ClampU8(unsigned char v, unsigned char lo, unsigned char hi);

/* Sound effects, by sound id. */
unsigned char SoundMgr_Play(unsigned int id);
int ClSound_Stop(unsigned int id);
int ClSound_StopGroup(unsigned int group);
int ClSound_StopAll(void);
int ClSound_FadeOut(unsigned int id, unsigned char speed);
int ClSound_FadeOutGroup(unsigned int group, unsigned char speed);
int ClSound_IsReady(unsigned int id);
unsigned char ClSound_IsActive(unsigned int id);
int ClSound_SetVolume(unsigned int id, unsigned char vol);
int ClSound_SetVolumeScale(unsigned int id, float f);
int ClSound_SetPan(unsigned int id, unsigned char vol);
int ClSound_SetSurround(unsigned int id, unsigned char vol);
int ClSound_SetPitch(unsigned int id, unsigned short vol);
unsigned char ClSound_GetDefaultVolume(int i);
void ClSound_SetReverb(unsigned char on);

/* 3D placement against the listener (the course camera). */
void ClSound_UpdateListenerFromCourseCamera(void);
int ClSound_SetPos(unsigned int id, const struct ClSoundVec *pos);
int ClSound_SetPosXYZ(unsigned int id, float x, float y, float z);
int ClSound_SetPosNearest(unsigned int id, const struct ClSoundVec *pts, int n);
int ClSound_Calc3DParams(unsigned int id, const struct ClSoundVec *position, unsigned char *volume, unsigned char *pan, unsigned char *surround);

/* BGM stream slots. */
unsigned char ClSound_PlayBgmStream(unsigned int id, unsigned int rate);
int clStream_stop(unsigned int id);
int clStream_StopAll(void);
int clStream_fade(unsigned int id, unsigned int speed);
int clStream_setVolume(unsigned int id, unsigned char vol);
unsigned char clStream_IsPlaying(unsigned int id);

/* Volume settings. */
unsigned char ClSound_GetBgmVolume(void);
unsigned char ClSound_CardVolumeLevel(int forcedId);
void ClSound_SetGameVolume(unsigned char volume);
void ClSound_SetAttractMode(unsigned char on);
void clSound_setAttractVolume(unsigned char volume);
void clSound_setSystemVolume(unsigned char volume);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLSOUND_CLSOUND_H */
