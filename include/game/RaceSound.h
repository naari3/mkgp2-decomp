#ifndef GAME_RACESOUND_H
#define GAME_RACESOUND_H

/* The race BGM and kart-sound controller and its sound-effect wrappers
 * (src/game/RaceSound.cpp). The SoundMgr_* functions forward
 * to ClSound unless g_raceSound is missing or muted. Only the
 * functions other files call are declared here, with the object itself.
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
unsigned char SoundMgr_PlaySE(int id);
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
extern struct RaceSound *g_raceSound;
}

/* The race BGM and kart-sound controller g_raceSound (0x1B4 bytes,
 * game/RaceSound.cpp). The constructor fills it, Update runs it
 * once a frame, Command takes the scene's commands. */
typedef struct RaceSound {
    /* 0x000 */ unsigned char kind;     /* 0 = no BGM */
    /* 0x001 */ unsigned char volume;   /* ClSound_CardVolumeLevel */
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ const int *bgm;         /* the cup's two stream ids */
    /* 0x008 */ int mode;
    /* 0x00C */ int phase;
    /* 0x010 */ unsigned char speakerLoopOn;
    /* 0x014 */ float speakerLoopFade;
    /* 0x018 */ unsigned char powerUpLoopOn;
    /* 0x01C */ float powerUpLoopFade;
    /* 0x020 */ int level;           /* open requests for loop SE 0xBF */
    /* 0x024 */ float loopBFFade;
    /* 0x028 */ float duck;             /* BGM volume factor */
    /* 0x02C */ unsigned char muted;    /* SoundMgr_* SE starters do nothing */
    /* 0x030 */ int player;
    /* 0x034 */ float matrix[8][3][4]; /* each kart's root matrix of the last frame */
    RaceSound(unsigned char kind);
    ~RaceSound();
    void Update();
    void Command(unsigned int cmd, int on);
    void StopBgm(int i);
    void FadeBgm(int i);
    void UpdateBgmVolume(int i);
    void EndMode();
} RaceSound;

#endif /* GAME_RACESOUND_H */
