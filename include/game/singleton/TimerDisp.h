#ifndef GAME_SINGLETON_TIMERDISP_H
#define GAME_SINGLETON_TIMERDISP_H

/* The countdown clock the card, continue and result screens share
 * (g_flowCardFader, a clTimerDisp): made on first use. One accessor for
 * all units; in its own header so that only its users carry the inline. */

#include "game/types/clTimerDisp.h"

extern clTimerDisp *g_flowCardFader;

static inline clTimerDisp *TimerDisp_GetOrCreate() {
    return g_flowCardFader ? g_flowCardFader : (g_flowCardFader = new clTimerDisp);
}

#endif /* GAME_SINGLETON_TIMERDISP_H */
