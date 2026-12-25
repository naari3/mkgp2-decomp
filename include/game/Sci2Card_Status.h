#ifndef GAME_SCI2CARD_STATUS_H
#define GAME_SCI2CARD_STATUS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct Sci2Card;
unsigned char Sci2Card_GetResponseStatus(struct Sci2Card *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsIdleOrExhausted(struct Sci2Card *card);
unsigned char Sci2Card_IsRetryExhausted(struct Sci2Card *card);
unsigned char Sci2Card_IsStatus1OneTwoThree(struct Sci2Card *card);
unsigned char Sci2Card_IsStatus1Zero(struct Sci2Card *card);
unsigned char Sci2Card_IsSystemError(struct Sci2Card *);
unsigned char Sci2Card_IsPrinterError(struct Sci2Card *card);
unsigned char Sci2Card_IsCardUnusable(struct Sci2Card *card);
unsigned char Sci2Card_IsCardJam(struct Sci2Card *card);
unsigned char Sci2Card_IsWriteError(struct Sci2Card *card);
unsigned char Sci2Card_IsCardEmpty(struct Sci2Card *);
unsigned char Sci2Card_IsStatusOkNonTerm(struct Sci2Card *card);
void Sci2Card_ResetRetryCount(struct Sci2Card *card);
unsigned char Sci2Card_SendCmdRetry(struct Sci2Card *, int);
unsigned char Sci2Card_SendCmdSpace(struct Sci2Card *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_STATUS_H */
