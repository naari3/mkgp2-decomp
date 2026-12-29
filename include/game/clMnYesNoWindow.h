#ifndef GAME_CLMNYESNOWINDOW_H
#define GAME_CLMNYESNOWINDOW_H

/* The yes/no popup service (clMnYesNoWindow.cpp), in the definitions' form. */

extern "C" {

int YesNo_SetChoice(int choice);
unsigned char YesNo_GetPromptActive(void);
int YesNo_SetPromptActive(unsigned char v);
int YesNo_Open(int kind, unsigned char defYes);
int YesNo_Close(void);
int YesNo_Finish(void);
unsigned char YesNo_IsOpen(void);
void YesNo_ShowButtonText(bool show);

}

/* The yes/no service's task list; the log names load and free
 * ("clMnYesNoManager::load()"). */
class clMnYesNoManager {
public:
    static void load(int layer);
    static void free(void);
    static void update(void);
    static void draw(void);
};

#endif /* GAME_CLMNYESNOWINDOW_H */
