#ifndef GAME_ITEMHITREGISTRY_H
#define GAME_ITEMHITREGISTRY_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;

extern "C" {

int ItemHitRegistry_AddEntry(struct ItemObject *item);
unsigned char ItemHitRegistry_RemoveEntry(struct ItemObject *item, int unused, int *outTotal);

}

#endif /* GAME_ITEMHITREGISTRY_H */
