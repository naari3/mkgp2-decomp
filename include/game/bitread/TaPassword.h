#ifndef GAME_BITREAD_TAPASSWORD_H
#define GAME_BITREAD_TAPASSWORD_H

/* game/bitread/TaPassword.cpp: the time-attack password, built from a
 * finished run and decoded back into its fields.
 *
 * Declared the way the callers pass them: TaPassword_Build's coins and its
 * four title and backup flags are int here, where the definition takes an
 * unsigned int and bytes, so TaPassword.cpp does not include this header. */

void TaPassword_Clear(void);
char *TaPassword_GetText(void);
char *TaPassword_GetSavedText(void);
void TaPassword_ClearSavedText(void);
float TaPassword_GetRecord(void);
int TaPassword_GetDir(void);
int TaPassword_GetType(void);
int TaPassword_GetStage(void);
int TaPassword_GetClass(void);
int TaPassword_GetChara(void);
void TaPassword_GetName(unsigned short *dest);
extern "C" {

void TaPassword_Build(const unsigned short *name, int chara, int kart, int ccClass, int cup,
                      int longRound, int reverse, int coins, int title, int titleParam,
                      int titleName,
                      int saveBackup, float time);


}

#endif /* GAME_BITREAD_TAPASSWORD_H */
