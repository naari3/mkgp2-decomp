#ifndef GAME_TYPES_CLRANKLOG_H
#define GAME_TYPES_CLRANKLOG_H

/* The title tracker singleton (game/RankLog.cpp): per-race stat counters
 * that pick the player's title after a race. The including unit declares
 * teSingleton first (RankLog.cpp has its own variant that publishes the
 * instance to g_rankLog). */
class clRankLog : public teSingleton<clRankLog> {
public:
    virtual ~clRankLog();
};

#endif /* GAME_TYPES_CLRANKLOG_H */
