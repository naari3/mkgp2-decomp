#ifndef GAME_CLMNSETTING_H
#define GAME_CLMNSETTING_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

class clInputInterface;
struct clMnSetting;

extern "C" {

int MenuInput_GetDir(clInputInterface *input);
struct clMnSetting *clMnSetting_GetInstance(void);
void clMnSetting_Destroy(void);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern const int g_countdownFrames;
extern const int g_mnFadeFrames;
extern const int g_mnProceedButtons[2];
extern const float g_pedalPromptX;
extern const float g_pedalPromptY;
}

#endif /* GAME_CLMNSETTING_H */
