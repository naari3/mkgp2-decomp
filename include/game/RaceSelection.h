#ifndef GAME_RACESELECTION_H
#define GAME_RACESELECTION_H

#include "game/clGame.h"

/* What the player chose for the next race, through inline getters. The
 * functions that take several of these values at once load them ahead of their
 * other arguments, in five units: a global named in the call is loaded at its
 * own argument. ASSUMED: the names, and that the getters were shared. */
static inline int GetChara() { return g_characterId; }
static inline int GetKartVariant() { return g_kartVariant; }
static inline int GetCcClass() { return g_ccClass; }
static inline int GetCupId() { return g_cupId; }
static inline int GetLongRound() { return g_longRoundFlag; }
static inline int GetReverseRound() { return g_reverseRoundFlag; }

#endif /* GAME_RACESELECTION_H */
