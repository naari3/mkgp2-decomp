#ifndef GAME_MAPEFFECT_WEATHERSYSTEM_H
#define GAME_MAPEFFECT_WEATHERSYSTEM_H

/* The race BGM / ambience controller and its sound-effect wrappers
 * (src/game/mapeffect/WeatherSystem.cpp). The SoundMgr_* functions forward
 * to ClSound unless g_raceSound is missing or muted. Only the
 * functions other files call are declared here; the object itself is in
 * game/types/RaceSound.h.
 *
 * SoundMgr_IsActive is declared as its callers read it (the low byte);
 * WeatherSystem.cpp defines it returning int and so does not include this
 * header. Five callers keep their own prototypes because the target
 * shows a different view there (an int flag or pan, an unsigned char
 * result): mapeffect.cpp, MapEffectFA.cpp, KartAudioChannel.c,
 * SoundMgr_SE.c and bbox/clPacnflower.cpp. */

#ifdef __cplusplus
extern "C" {
#endif

struct RaceSound;

/* Race events. */
void RaceSound_StartRace(void);
void RaceSound_OnLap(void);
void RaceSound_OnFinalLap(void);
void RaceSound_OnFinish(unsigned char on);
void RaceSound_SetReverseWarning(unsigned char on);
void RaceSound_SetDuckLoopA8(unsigned char on);
void RaceSound_SetDuckLoopCA(unsigned char on);
void RaceSound_CountDuckLoopBF(unsigned char on);

/* Sound effects. */
int SoundMgr_PlaySE(int sound_id);
int SoundMgr_Stop(unsigned int id);
int SoundMgr_FadeOut(unsigned int id, unsigned char step);
unsigned char SoundMgr_IsActive(unsigned int id);
int SoundMgr_IsReady(unsigned int id);
int SoundMgr_SetPos(unsigned int id, const void *pos);
int SoundMgr_SetPosXYZ(unsigned int id, float x, float y, float z);
int SoundMgr_SetPosNearest(unsigned int id, const void *points, int count);
int SoundMgr_SetVolume(unsigned int id, int volume);
int SoundMgr_SetVolumeScale(unsigned int id, float scale);
int SoundMgr_SetPan(unsigned int id, unsigned char pan);
int SoundMgr_SetSurround(unsigned int id, unsigned char surround);
int SoundMgr_SetPitch(unsigned int id, unsigned short pitch);
int SoundMgr_Calc3DParams(unsigned int id, const void *position, unsigned char *volume, unsigned char *pan, unsigned char *surround);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct RaceSound;
extern struct RaceSound *g_raceSound;
#ifdef __cplusplus
}
#endif

#endif /* GAME_MAPEFFECT_WEATHERSYSTEM_H */
