#ifndef GAME_CLFLOWCARD_H
#define GAME_CLFLOWCARD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). CardEntry_Draw
 * and CardEntry_Update are defined inline in flowcard/card_entry.hpp. */

struct CardEntry;

#ifdef __cplusplus
extern "C" {
#endif

void CardEntry_Draw(struct CardEntry *self);
void CardEntry_Update(struct CardEntry *self);
void __dt__9CardEntryFv(struct CardEntry *self, int flags);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLFLOWCARD_H */
