#ifndef GAME_CLCARDERRCHECK_H
#define GAME_CLCARDERRCHECK_H

/* The card error checks of clCardErrCheck.cpp: each maps a Sci2Card result
 * code to a CARDACT_* action (game/CardRwResult.h) and records it in
 * g_cardErrorAction. */

#ifdef __cplusplus
extern "C" {
#endif

int CardErr_CheckSave(int code);
int CardErr_CheckSaveAlt(int code);
int CardErr_CheckEject(int code);
int CardErr_CheckRead(int code);
int CardErr_CheckPing(void);
int CardErr_CheckCleaning(int code, unsigned char clean);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLCARDERRCHECK_H */
