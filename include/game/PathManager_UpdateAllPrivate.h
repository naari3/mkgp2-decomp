#ifndef GAME_PATHMANAGER_UPDATEALL_PRIVATE_H
#define GAME_PATHMANAGER_UPDATEALL_PRIVATE_H

#include "game/PathManager.h"
#include "game/PCBCheck.h"
#include "game/types/PathCursor.h"
#include "game/types/PathEntry.h"
#include "game/types/KartDriver.h"
#include "game/types/PathManager.h"
#include "game/RaceClock.h"
#include "game/clGame.h"
#include "game/KartItem.h"
#include "game/types/ISESlot.h"

/* The path manager's per-kart entries (types/PathEntry.h) and the karts
 * they track (types/KartDriver.h), as UpdateAll uses them. */
float *GetFinishLineSegment(void);
#endif
