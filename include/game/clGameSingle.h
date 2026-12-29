#ifndef GAME_CLGAMESINGLE_H
#define GAME_CLGAMESINGLE_H

/* Race state that clGameSingle.cpp defines and the time attack race
 * (clGameTimeAttack.cpp) shares. */

struct PathManager;
struct HSD_LObj;

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char g_rendererActivated;
extern struct PathManager *g_pathManager;
extern int g_raceEndExitTimer;
extern int g_playerKartSlot;
extern unsigned char g_lakituDropOrderIssued;
extern struct HSD_LObj *g_raceLight;
extern int g_raceRandSeed;
extern unsigned char g_fullThrottleHoldFlag;
extern unsigned int g_prevFrameTimestampHi;
extern unsigned int g_prevFrameTimestampLo;
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLGAMESINGLE_H */
