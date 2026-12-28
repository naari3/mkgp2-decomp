#ifndef GAME_CLCARDERRCHECK_H
#define GAME_CLCARDERRCHECK_H

/* The card error checks of MnCardSys.cpp: each maps a Sci2Card result
 * code to a CARDACT_* action (game/CardRwResult.h) and records it in
 * g_cardErrorAction. */

extern "C" {

/* After a card save: on an error that is not fatal they start the save
 * again, as a renewal (renew screens: the card in the reader is written as
 * updated and ejected, then a new card takes its data) or as a new card from
 * the dispenser (buy screen). */
int CardErr_CheckRewrite(int code);
int CardErr_CheckNewCardSave(int code);
int CardErr_CheckEject(int code);
int CardErr_CheckRead(int code);
int CardErr_CheckCancel(void);
int CardErr_CheckInsert(int code, unsigned char retry);

}

#endif /* GAME_CLCARDERRCHECK_H */
