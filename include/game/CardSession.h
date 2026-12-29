#ifndef GAME_CARDSESSION_H
#define GAME_CARDSESSION_H

extern "C" {

void CardSession_Reset(void);
void CardSession_Step(void);
int CardSession_PrintResults(void);
int CardSession_GetEjectError(void);
int CardSession_GetRwError(void);
unsigned char CardSession_IsFinished(void);
unsigned char CardSession_IsRwDone(void);
unsigned char CardSession_IsRwStarted(void);
void CardSession_RequestEject(void);
void CardSession_Start(unsigned char force); /* 1: even for a card with no plays left or an old format */

}

#endif /* GAME_CARDSESSION_H */
