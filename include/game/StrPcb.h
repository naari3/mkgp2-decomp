#ifndef GAME_STRPCB_H
#define GAME_STRPCB_H

/* StrPcb: steering force-feedback PCB controller. */

/* The controller object itself, class StrPcb, is in
 * game/StrPcbLifetimePrivate.h; include that first. */

extern unsigned int OSGetTick(void);

/* The two tick stamps (.sbss 0x806D1008/0x806D100C) are stopwatches: global
 * objects of a class with a destructor, which the file's static initializer
 * registers for destruction at exit. */
#pragma cplusplus on
#include "game/types/Stopwatch.h"
extern "C" {
extern Stopwatch g_strPcbLastOutputTick;
extern Stopwatch g_strPcbLastResponseTick;
}
#pragma cplusplus reset
extern void Frame_PostDrawOverlay(void);
extern void Frame_UpdatePerFrameState(void);

static inline void StrPcb_ForceRun(StrPcb *pcb)
{
    if (pcb->linkState != 0) {
        pcb->linkState = 3;
    }
    pcb->status |= 0x80;
    pcb->gainStep = 0.016666668f;
    g_strPcbLastResponseTick.m_start = OSGetTick();
    StrPcb_SetNeutralCommands(pcb);
}

#endif
