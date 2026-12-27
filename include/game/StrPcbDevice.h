#ifndef GAME_STRPCBDEVICE_H
#define GAME_STRPCBDEVICE_H

/* The functions of StrPcbDevice.cpp (the steering-wheel board), as they are
 * defined there. */

struct StrPcb;

#ifdef __cplusplus
extern "C" {
#endif

int Clamp_Int(int, int, int);
float Saturate_Double(float v, float lo, float hi);

struct StrPcb *StrPcb_GetInstance(void);
void StrPcb_Shutdown(void);
void StrPcb_EnsureInstance(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "game/types/StrPcb.h"
extern "C" {
#endif
/* Methods of StrPcb (C++ calls the members), by the C names their symbols
 * keep: the C units call these. */
void StrPcb_StateTick(struct StrPcb *pcb);
unsigned char StrPcb_ParseResponse(struct StrPcb *pcb, const unsigned char *resp);
void StrPcb_InputTick(struct StrPcb *pcb);
void StrPcb_OutputTick(struct StrPcb *pcb);
int StrPcb_TimerTick(struct StrPcb *pcb);
void StrPcb_BeginTimedNeutral(struct StrPcb *pcb);
unsigned char StrPcb_HasError(struct StrPcb *pcb);
unsigned char StrPcb_GetCommErrorFlag(struct StrPcb *pcb);
char *StrPcb_GetErrorCodeString(struct StrPcb *pcb);
void StrPcb_ResetCommands_Zero(struct StrPcb *pcb, unsigned char resetValues);
void StrPcb_ResetCommands_Neutral(struct StrPcb *pcb, unsigned char resetValues);
int StrPcb_WaitForState1(struct StrPcb *pcb);
int StrPcb_RunAndWaitIdle(struct StrPcb *pcb);
void StrPcb_ResetCommands_NeutralDefault(struct StrPcb *pcb);
void StrPcb_ForceRun_Neutral(struct StrPcb *pcb);
void StrPcb_ClearStatusBits(struct StrPcb *pcb, unsigned char bits);
void StrPcb_SetStatusBits(struct StrPcb *pcb, unsigned char bits, unsigned char force);
void StrPcb_StartPulse(struct StrPcb *pcb, float time, int mode);
void StrPcb_StartShake(struct StrPcb *pcb, int shakeFrames, int shakePeriod, float time);
void StrPcb_SetVibrationLevel(struct StrPcb *pcb, unsigned char value);
void StrPcb_SetDamperLevel(struct StrPcb *pcb, unsigned char value);
void StrPcb_SetForceLevel(struct StrPcb *pcb, unsigned char value);
void StrPcb_SetPositionOffset(struct StrPcb *pcb, int value);
int StrPcb_GetReceivedPosData(struct StrPcb *pcb);
void StrPcb_SetPositionTarget(struct StrPcb *pcb, short target);
unsigned char StrPcb_IsInErrorState(struct StrPcb *pcb);
float StrPcb_GetIntensityScale(struct StrPcb *pcb);
void StrPcb_SetIntensityMode(struct StrPcb *pcb, int mode);
void StrPcb_BeginEffect(struct StrPcb *pcb, int effect);
void StrPcb_DrainInputBuffer(struct StrPcb *pcb); /* the board is passed but not read */
#ifdef __cplusplus
}
#endif

#endif /* GAME_STRPCBDEVICE_H */
