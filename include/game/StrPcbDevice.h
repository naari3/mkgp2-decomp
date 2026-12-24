#ifndef GAME_STRPCBDEVICE_H
#define GAME_STRPCBDEVICE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int Clamp_Int(int, int, int);
float Saturate_Double(float v, float lo, float hi);
void StrPcb_ClearStatusBits(struct StrPcb *pcb, int bits);
void StrPcb_ForceRun_Neutral(struct StrPcb *pcb);
struct StrPcb *StrPcb_GetInstance(void);
int StrPcb_GetReceivedPosData(struct StrPcb *pcb);
void StrPcb_ResetCommands_Neutral(struct StrPcb *, int);
void StrPcb_ResetCommands_NeutralDefault(struct StrPcb *pcb);
void StrPcb_ResetCommands_Zero(struct StrPcb *pcb, int arg);
void StrPcb_SetPositionTarget(struct StrPcb *, short);
void StrPcb_SetStatusBits(struct StrPcb *pcb, int bits, int on);

#ifdef __cplusplus
}
#endif

#endif /* GAME_STRPCBDEVICE_H */
