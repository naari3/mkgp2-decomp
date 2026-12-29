#ifndef GAME_RANKLOG_H
#define GAME_RANKLOG_H

#include "game/types/clRankLog.h"

extern "C" {

clRankLog *TitleTracker_GetOrCreateSingleton(void);

}

#endif /* GAME_RANKLOG_H */
