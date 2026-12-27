#ifndef GAME_CARDSAVE_TICK_H
#define GAME_CARDSAVE_TICK_H

/* CardSave_Tick (Sci2CardRW.cpp, the card save step). It is defined returning int; every
 * caller reads only the low byte, and the target shows that view at each
 * call, so the definition does not include this header. */

#ifdef __cplusplus
extern "C" {
#endif

unsigned char CardSave_Tick(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CARDSAVE_TICK_H */
