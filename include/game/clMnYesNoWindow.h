#ifndef GAME_CLMNYESNOWINDOW_H
#define GAME_CLMNYESNOWINDOW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char YesNo_GetPromptActive(void);
void YesNo_Open(int, int);
void YesNo_SetChoice(int);
void YesNo_SetPromptActive(int arg);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNYESNOWINDOW_H */
