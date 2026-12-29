#ifndef GAME_CARDSAVEDATA_PARSER_H
#define GAME_CARDSAVEDATA_PARSER_H

#include "game/Debug.h"
#include <dolphin/types_base.h>

/* The unit's functions are LegacyCardData members (types/LegacyCardData.h);
 * here are the unlock rule table's row and the bit-packed field reader that
 * card2.cpp shares with it. */

typedef struct CardUnlockRule {
    int id, category, savedFlag, group, slot;
} CardUnlockRule;
extern "C" u8 bitpack_read_field_by_name(void *, const char *, unsigned int *, int);

#endif /* GAME_CARDSAVEDATA_PARSER_H */
