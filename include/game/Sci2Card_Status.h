#ifndef GAME_SCI2CARD_STATUS_H
#define GAME_SCI2CARD_STATUS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsIdleOrExhausted(void *card);
unsigned char Sci2Card_IsRetryExhausted(void *card);
unsigned char Sci2Card_IsStatus1OneTwoThree(void *card);
unsigned char Sci2Card_IsStatus1Zero(void *card);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus2Five(void *card);
unsigned char Sci2Card_IsStatus2One(void *card);
unsigned char Sci2Card_IsStatus2Three(void *card);
unsigned char Sci2Card_IsStatus2Two(void *card);
unsigned char Sci2Card_IsStatus3Five(void *);
unsigned char Sci2Card_IsStatusOkNonTerm(void *card);
void Sci2Card_ResetRetryCount(void *card);
void Sci2Card_SendCmdRetry(void *, int);
unsigned char Sci2Card_SendCmdSpace(void *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_STATUS_H */
