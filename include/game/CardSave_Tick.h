#ifndef GAME_CARDSAVE_TICK_H
#define GAME_CARDSAVE_TICK_H

/* CardSave_Tick (Sci2CardRW.cpp): one frame of the card save started by
 * card_save_trigger. 0 while it runs, 1 once it is over, the result then in
 * Sci2Card_GetPrintErrorCode. */

extern "C" {

unsigned char CardSave_Tick(void);

}

#endif /* GAME_CARDSAVE_TICK_H */
