#ifndef GAME_CLMNSETTING_H
#define GAME_CLMNSETTING_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#ifdef __cplusplus
class clInputInterface;
#else
typedef struct clInputInterface clInputInterface;
#endif
struct clMnSetting;

#ifdef __cplusplus
extern "C" {
#endif

int MenuInput_GetDir(clInputInterface *input);
struct clMnSetting *clMnSetting_GetInstance(void);
void clMnSetting_Destroy(void);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern const int g_countdownFrames;
extern const int g_mnFadeFrames;
extern const int g_mnProceedButtons[2];
extern const float g_pedalPromptX;
extern const float g_pedalPromptY;
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMNSETTING_H */
