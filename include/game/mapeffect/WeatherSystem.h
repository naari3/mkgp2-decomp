#ifndef GAME_MAPEFFECT_WEATHERSYSTEM_H
#define GAME_MAPEFFECT_WEATHERSYSTEM_H

/* The race BGM / ambience controller and its sound-effect wrappers
 * (src/game/mapeffect/WeatherSystem.cpp). The SoundMgr_* functions forward
 * to ClSound unless g_raceSound is missing or muted. Only the
 * functions other files call are declared here; the object itself is in
 * game/types/RaceSound.h.
 */

extern "C" {

struct Vec;
struct RaceSound;

/* Race events. */
void RaceSound_StartRace(void);
void RaceSound_OnLap(void);
void RaceSound_OnFinalLap(void);
void RaceSound_OnFinish(unsigned char on);
void RaceSound_SetReverseWarning(unsigned char on);
void RaceSound_SetSpeakerLoop(unsigned char on);
void RaceSound_SetPowerUpLoop(unsigned char on);
void RaceSound_CountDuckLoopBF(unsigned char on);

/* Sound effects. */
unsigned char SoundMgr_PlaySE(int sound_id);
unsigned char SoundMgr_Stop(unsigned int id);
unsigned char SoundMgr_FadeOut(unsigned int id, unsigned char step);
unsigned char SoundMgr_IsActive(unsigned int id);
unsigned char SoundMgr_IsReady(unsigned int id);
unsigned char SoundMgr_SetPos(unsigned int id, const struct Vec *pos);
unsigned char SoundMgr_SetPosXYZ(unsigned int id, float x, float y, float z);
unsigned char SoundMgr_SetPosNearest(unsigned int id, const struct Vec *points, int count);
unsigned char SoundMgr_SetVolume(unsigned int id, unsigned char volume);
unsigned char SoundMgr_SetVolumeScale(unsigned int id, float scale);
unsigned char SoundMgr_SetPan(unsigned int id, unsigned char pan);
unsigned char SoundMgr_SetSurround(unsigned int id, unsigned char surround);
unsigned char SoundMgr_SetPitch(unsigned int id, unsigned short pitch);
unsigned char SoundMgr_Calc3DParams(unsigned int id, const struct Vec *position, unsigned char *volume, unsigned char *pan, unsigned char *surround);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
struct RaceSound;
extern struct RaceSound *g_raceSound;
}

#endif /* GAME_MAPEFFECT_WEATHERSYSTEM_H */
