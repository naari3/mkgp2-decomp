#ifndef GAME_PATHMANAGER_UPDATEALL_PRIVATE_H
#define GAME_PATHMANAGER_UPDATEALL_PRIVATE_H
/* The path manager's per-kart entries (types/PathEntry.h) and the karts
 * they track (types/KartDriver.h), as UpdateAll uses them. */
#include "game/types/PathCursor.h"
#include "game/types/PathEntry.h"
#include "game/types/KartDriver.h"
typedef struct UpdateManager {
    PathCursor cursor;
    PathEntry entries[8];
    int bonusLap;
} UpdateManager;
extern int g_gameMode, g_cupId, g_longRoundFlag, g_reverseRoundFlag;
#include "game/RaceClock.h"
extern int g_courseObjectLap;
extern unsigned char g_isCommHost, g_playDemoActive;
float *GetFinishLineSegment(void);
#include "game/clGame.h"
signed char CommBroadcast_GetKartLap(int);
void CommBroadcast_SetKartLap(int, signed char);
int CommBroadcast_GetKartRankNibble(int);
void CommBroadcast_SetKartRankNibble(int, int);
unsigned char Math_Segment2DIntersect(float, float, float, float, float, float, float, float, float *, float *);
#include "game/KartItem.h"
#include "game/ISESlot.h"
#endif
