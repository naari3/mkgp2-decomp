#ifndef GAME_NAMCAMCOUNTERS_H
#define GAME_NAMCAMCOUNTERS_H
/* The counters of types/clCounters.h with inline destructors. Every unit
 * that constructs one emits weak tables for all three; mwld keeps the earlier copies (fn_801F0CBC.cpp, HitMessageOverlay.cpp)
 * and zero-fills these, the nine zero words at 0x804E529C. */
#define CLCOUNTERS_INLINE_DTORS
#include "game/types/clCounters.h"
#endif
