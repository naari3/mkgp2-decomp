#ifndef GAME_PATHMANAGER_UPDATEALL_PRIVATE_H
#define GAME_PATHMANAGER_UPDATEALL_PRIVATE_H
#include "game/PathManager.h"

#include "game/PCBCheck.h"
/* The path manager's per-kart entries (types/PathEntry.h) and the karts
 * they track (types/KartDriver.h), as UpdateAll uses them. */
#include "game/types/PathCursor.h"
#include "game/types/PathEntry.h"
#include "game/types/KartDriver.h"
#include "game/types/PathManager.h"
extern int g_gameMode, g_cupId, g_longRoundFlag, g_reverseRoundFlag;
#include "game/RaceClock.h"
extern int g_courseObjectLap;
extern unsigned char g_isCommHost, g_playDemoActive;
float *GetFinishLineSegment(void);
#include "game/clGame.h"
#include "game/KartItem.h"
#include "game/types/ISESlot.h"
#endif
