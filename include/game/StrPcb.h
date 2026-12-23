#ifndef GAME_STRPCB_H
#define GAME_STRPCB_H

/* StrPcb: steering force-feedback PCB controller. */

typedef unsigned char u8;

typedef struct StrPcbCmd {
    u8 pad_00[4];
    float intensityScale;
    int intensityMode;
    int positionTarget;
    int position10;
    int positionOffset;
    u8 dirty18;
    u8 pad_19[7];
    int state20;
    u8 status24;
    u8 statusSent25;
    u8 commError26;
    u8 positionAck27;
    int position28;
    u8 pad_2C;
    u8 forceLevel;
    u8 damperLevel;
    u8 vibrationLevel;
    u8 shakeLevel;
    u8 pad_31[3];
    int shakeFrames;
    int shakePeriod;
    u8 pulseLevel;
    u8 pad_3D[3];
    int pulseFrames;
    int receivedPosData;
    float value48;
    float value4C;
    int value50;
    int value54;
    u8 errorCode[3];
    u8 pad_5B;
    u8 stickyError5C;
    u8 pad_5D[3];
    int state60;
    float effectTimer64;
    void *buffer68;
    u8 effectId;
} StrPcbCmd;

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

static inline void StrPcb_ClearTransient(StrPcbCmd *pcb)
{
    pcb->shakeLevel = 0;
    pcb->shakeFrames = 0;
    pcb->shakePeriod = 0;
    pcb->pulseLevel = 0;
    pcb->pulseFrames = 0;
}

static inline void StrPcb_SetNeutralCommands(StrPcbCmd *pcb)
{
    pcb->dirty18 = 1; pcb->forceLevel = 0x2D;
    pcb->dirty18 = 1; pcb->damperLevel = 0x14;
    pcb->dirty18 = 1; pcb->vibrationLevel = 0;
    pcb->dirty18 = 1; pcb->positionOffset = 0;
    StrPcb_ClearTransient(pcb);
}

static inline void StrPcb_ResetNeutralDefault(StrPcbCmd *pcb)
{
    pcb->value4C = (-0.016666668f);
    StrPcb_SetNeutralCommands(pcb);
}

static inline void StrPcb_ForceRun(StrPcbCmd *pcb)
{
    if (pcb->state20 != 0) {
        pcb->state20 = 3;
    }
    pcb->status24 |= 0x80;
    pcb->value4C = 0.016666668f;
    g_strPcbLastResponseTick.m_start = OSGetTick();
    StrPcb_SetNeutralCommands(pcb);
}

static inline u8 StrPcb_HasErrorInline(StrPcbCmd *pcb)
{
    if ((char)pcb->errorCode[0] == 'E') {
        if ((char)pcb->errorCode[1] != '0' || (char)pcb->errorCode[2] != '0') {
            return 1;
        }
    }
    return pcb->stickyError5C;
}

#endif
