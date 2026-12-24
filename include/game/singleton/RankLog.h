#ifndef GAME_SINGLETON_RANKLOG_H
#define GAME_SINGLETON_RANKLOG_H

/* The rank log (titles and per-race statistics) singleton (g_rankLog, a clRankLog) as
 * its users read it: null when there is no instance. One accessor for
 * all units; in its own header so that only its users carry the inline
 * (see game/MenuInput.h, the same thing for the menu input). */

#include "game/singleton.h"

struct clRankLog;
#ifdef __cplusplus
extern "C" {
#endif
extern struct clRankLog *g_rankLog;
#ifdef __cplusplus
}
#endif

static inline struct clRankLog *RankLog_Get(void) {
    return SINGLETON_INSTANCE(g_rankLog);
}

#endif /* GAME_SINGLETON_RANKLOG_H */
