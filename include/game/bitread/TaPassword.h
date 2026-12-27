#ifndef GAME_BITREAD_TAPASSWORD_H
#define GAME_BITREAD_TAPASSWORD_H

/* game/bitread/TaPassword.cpp: the time-attack password, built from a
 * finished run and decoded back into its fields.
 *
 * Declared the way the callers see them: TaPassword_Build takes the
 * player's data, whose first member is the name the definition reads, and
 * its four flags as int; the texts are char strings; the name buffer is
 * unsigned short. The definitions take a name pointer, byte flags, void *
 * texts and a short buffer, so TaPassword.cpp does not include this header. */

#ifdef __cplusplus
extern "C" {
#endif

void TaPassword_Build(const unsigned short *name, int chara, int kart, int ccClass, int cup,
                      int longRound, int reverse, int coins, int title, int titleParam,
                      int titleName,
                      int saveBackup, float time);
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

#ifdef __cplusplus
}
#endif

#endif /* GAME_BITREAD_TAPASSWORD_H */
