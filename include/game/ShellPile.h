#ifndef GAME_SHELLPILE_H
#define GAME_SHELLPILE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
struct ItemWorkCommon;

extern "C" {

void Item_ShellPile_Spawn(ItemObject *item, ItemWorkCommon *owner);

}

#endif /* GAME_SHELLPILE_H */
