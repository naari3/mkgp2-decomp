#ifndef GAME_CARDSESSION_H
#define GAME_CARDSESSION_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CardSession_Reset(void);
void CardSession_Step(void);
int CardSession_AbortForService(void);
int CardSession_GetEjectError(void);
int CardSession_GetRwError(void);
unsigned char CardSession_IsFinished(void);
unsigned char CardSession_IsRwDone(void);
unsigned char CardSession_IsRwStarted(void);
void CardSession_RequestEject(void);
void CardSession_Start(unsigned char force); /* 1: even for a card with no plays left or an old format */

#ifdef __cplusplus
}
#endif

#endif /* GAME_CARDSESSION_H */
