#include "game/types/WeatherSystem.h"

extern unsigned int g_cupId;
extern unsigned char g_weatherSystemInitialized;
extern const int kBgmIdList_Cup1[2];
extern const int kBgmIdList_Cup2[2];
extern const int kBgmIdList_Cup3[2];
extern const int kBgmIdList_Cup4[2];
extern const int kBgmIdList_Cup5[2];
extern const int kBgmIdList_Cup6[2];
extern const int kBgmIdList_Cup7[2];
extern const int kBgmIdList_Cup8[2];
extern const int kBgmIdList_CupsExtra[2];
extern const int kBgmIdList_DefaultFallback[2];
extern const float kWeatherInitFloatA;
extern const float kWeatherInitFloatB;
extern unsigned char WeatherSystem_PickVariant(int x);

WeatherSystem *WeatherSystem_Init(WeatherSystem *w, unsigned char kind) {
    w->kind = kind;
    w->volume = WeatherSystem_PickVariant(-1);
    switch (g_cupId) {
    case 1: w->bgm = kBgmIdList_Cup1; break;
    case 2: w->bgm = kBgmIdList_Cup2; break;
    case 3: w->bgm = kBgmIdList_Cup3; break;
    case 4: w->bgm = kBgmIdList_Cup4; break;
    case 5: w->bgm = kBgmIdList_Cup5; break;
    case 6: w->bgm = kBgmIdList_Cup6; break;
    case 7: w->bgm = kBgmIdList_Cup7; break;
    case 8: w->bgm = kBgmIdList_Cup8; break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        w->bgm = kBgmIdList_CupsExtra; break;
    }
    if (w->bgm == 0) w->bgm = kBgmIdList_DefaultFallback;
    w->mode = 0;
    w->phase = 0;
    w->flag10 = 0;
    w->fade14 = kWeatherInitFloatA;
    w->flag18 = 0;
    w->fade1c = kWeatherInitFloatA;
    w->level = 0;
    w->fade24 = kWeatherInitFloatA;
    w->duck = kWeatherInitFloatB;
    w->muted = 0;
    w->player = -1;
    g_weatherSystemInitialized = 1;
    return w;
}
