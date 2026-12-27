#ifndef GAME_CLMNYESNOWINDOW_H
#define GAME_CLMNYESNOWINDOW_H

/* The yes/no popup service (clMnYesNoWindow.cpp), in the definitions' form. */

#ifdef __cplusplus
extern "C" {
#endif

void clMnYesNoManager_Load(int layer);
void clMnYesNoManager_Free(void);
int YesNo_SetChoice(int choice);
unsigned char YesNo_GetPromptActive(void);
int YesNo_SetPromptActive(unsigned char v);
int YesNo_Open(int kind, unsigned char defYes);
int YesNo_Close(void);
int YesNo_Finish(void);
unsigned char YesNo_IsOpen(void);
void clMnYesNoManager_Update(void);
void clMnYesNoManager_Draw(void);
#ifdef __cplusplus
void YesNo_ShowButtonText(bool show);
#endif

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNYESNOWINDOW_H */
