#ifndef GAME_SINGLETON_TIMERDISP_H
#define GAME_SINGLETON_TIMERDISP_H

/* The countdown clock the card, continue and result screens share
 * (g_timerDisp, a clTimerDisp): made on first use. One accessor for
 * all units; in its own header so that only its users carry the inline. */

#include "game/types/clTimerDisp.h"

extern "C" clTimerDisp *g_timerDisp;

static inline clTimerDisp *TimerDisp_GetOrCreate() {
    return g_timerDisp ? g_timerDisp : (g_timerDisp = new clTimerDisp);
}

static inline void TimerDisp_Destroy(void) {
    if (g_timerDisp != 0) {
        delete g_timerDisp;
        g_timerDisp = 0;
    }
}

#endif /* GAME_SINGLETON_TIMERDISP_H */
