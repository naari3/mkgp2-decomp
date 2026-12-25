#ifndef GAME_CARDSAVEDATA_PARSER_H
#define GAME_CARDSAVEDATA_PARSER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/LegacyCardData.h"

#ifdef __cplusplus
extern "C" {
#endif

void CardData_InitDefaults(LegacyCardData *data, unsigned char applyVolume);
unsigned char Items_PlayerOwnsAnyAlias(LegacyCardData *self, int wanted, unsigned char aliasMode);
int Items_ResolveOwnedAlias(LegacyCardData *self, int slot);
unsigned char card_unpack_legacy_dispatch(LegacyCardData *dest, const void *raw, unsigned char publish);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CARDSAVEDATA_PARSER_H */
