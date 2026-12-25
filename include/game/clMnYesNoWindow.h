#ifndef GAME_CLMNYESNOWINDOW_H
#define GAME_CLMNYESNOWINDOW_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char YesNo_GetPromptActive(void);
void clMnYesNoManager_Free(void);
void clMnYesNoManager_Draw(void);
void clMnYesNoManager_Update(void);
void YesNo_Open(int, int);
void YesNo_SetChoice(int);
void YesNo_SetPromptActive(int v);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int YesNo_Close(void);
int YesNo_Finish(void);
void YesNo_ShowButtonText(int);
void clMnYesNoManager_Load(int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNYESNOWINDOW_H */
