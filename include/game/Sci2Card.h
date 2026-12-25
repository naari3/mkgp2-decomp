#ifndef GAME_SCI2CARD_H
#define GAME_SCI2CARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Sci2Card;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char Sci2Card_SendCmdCleaning(struct Sci2Card *);
struct Sci2Card *Sci2Card_Singleton_Get(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_H */
