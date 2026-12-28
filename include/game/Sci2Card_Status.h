#ifndef GAME_SCI2CARD_STATUS_H
#define GAME_SCI2CARD_STATUS_H

#include "game/types/Sci2Card.h"

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct Sci2Card;
unsigned char Sci2Card_IsNoCard(struct Sci2Card *card);
unsigned char Sci2Card_IsCardUnusable(struct Sci2Card *card);
void Sci2Card_ResetRetryCount(struct Sci2Card *card);
unsigned char Sci2Card_SendCmdSpace(struct Sci2Card *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCI2CARD_STATUS_H */
