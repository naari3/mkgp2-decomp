#ifndef GAME_TYPES_WEATHERSYSTEM_H
#define GAME_TYPES_WEATHERSYSTEM_H

#ifdef __cplusplus

/* WeatherSystem_Init takes the kind as unsigned char. */
struct WeatherSystem { char data[0x1B4]; WeatherSystem(unsigned char kind); ~WeatherSystem(); };

#else

/* The race BGM / ambience controller g_weatherSystem (0x1B4 bytes; the C++
 * users above see it opaque). WeatherSystem_Init fills it, WeatherSystem_Update
 * runs it once a frame, WeatherSystem_Command takes the scene's commands. */
typedef struct WeatherSystem {
    /* 0x000 */ unsigned char kind;     /* 0 = no BGM */
    /* 0x001 */ unsigned char volume;   /* WeatherSystem_PickVariant */
    /* 0x002 */ unsigned char pad_002[0x2];
    /* 0x004 */ const int *bgm;         /* the cup's two stream ids */
    /* 0x008 */ int mode;
    /* 0x00C */ int phase;
    /* 0x010 */ unsigned char loopA8On;
    /* 0x014 */ float loopA8Fade;
    /* 0x018 */ unsigned char loopCAOn;
    /* 0x01C */ float loopCAFade;
    /* 0x020 */ int level;           /* open requests for loop SE 0xBF */
    /* 0x024 */ float loopBFFade;
    /* 0x028 */ float duck;             /* BGM volume factor */
    /* 0x02C */ unsigned char muted;    /* SoundMgr_* SE starters do nothing */
    /* 0x030 */ int player;
    /* 0x034 */ float matrix[8][3][4];
} WeatherSystem;

#endif

#endif /* GAME_TYPES_WEATHERSYSTEM_H */
