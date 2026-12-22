#ifndef GAME_STRPCBDEVICE_H
#define GAME_STRPCBDEVICE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int Clamp_Int(int, int, int);
float Saturate_Double(float v, float lo, float hi);
void StrPcb_ClearStatusBits(void *pcb, int bits);
void StrPcb_ForceRun_Neutral(void *pcb);
void *StrPcb_GetInstance(void);
int StrPcb_GetReceivedPosData(void *pcb);
void StrPcb_ResetCommands_Neutral(void *, int);
void StrPcb_ResetCommands_NeutralDefault(void *pcb);
void StrPcb_ResetCommands_Zero(void *pcb, int arg);
void StrPcb_SetPositionTarget(void *, short);
void StrPcb_SetStatusBits(void *pcb, int bits, int on);

#ifdef __cplusplus
}
#endif

#endif /* GAME_STRPCBDEVICE_H */
