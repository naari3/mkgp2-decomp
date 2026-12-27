#ifndef GAME_RACECLOCK_H
#define GAME_RACECLOCK_H

/* The race's HUD, clock, lap and place, shared by the game modes
 * (clGameSingle, clGameTimeAttack, clGameBattle) and the race code.
 * Defined in clGameMain.cpp. */
#ifdef __cplusplus
extern "C" {
#endif

struct HudManager;
extern struct HudManager *g_raceHud;
extern float g_raceTimeRemaining;
extern float g_lapBonusTimeDelta;
extern float g_bestLapTime;
extern float g_currentLapTime;
extern float g_totalRaceTime;
extern int g_finalRacePosition;
extern int g_currentLap;
extern int g_totalLaps;
extern int g_tamagoPickCursor; /* the kart NazoNoTamago picks next */
extern int g_vsSharedSeed;
extern unsigned char g_finalLapBannerShown;
extern unsigned char g_lapChangePending;

#ifdef __cplusplus
}
#endif

#endif /* GAME_RACECLOCK_H */
