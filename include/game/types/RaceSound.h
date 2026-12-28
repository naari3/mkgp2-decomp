#ifndef GAME_TYPES_RACESOUND_H
#define GAME_TYPES_RACESOUND_H

/* The race BGM and kart-sound controller g_raceSound (0x1B4 bytes,
 * game/mapeffect/WeatherSystem.cpp). The constructor fills it, Update runs it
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

#endif /* GAME_TYPES_RACESOUND_H */
