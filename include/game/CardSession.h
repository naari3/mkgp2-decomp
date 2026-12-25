#ifndef GAME_CARDSESSION_H
#define GAME_CARDSESSION_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void CardSession_Step(void);
void CardSession_Start(int force); /* 1: even for a card with no plays left or an old format */

#ifdef __cplusplus
}
#endif

#endif /* GAME_CARDSESSION_H */
