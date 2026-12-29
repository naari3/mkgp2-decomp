#ifndef GAME_SHELLPILE_H
#define GAME_SHELLPILE_H

struct ItemObject;
struct ItemWorkCommon;

extern "C" {

void Item_ShellPile_Spawn(ItemObject *item, ItemWorkCommon *owner);

}

#endif /* GAME_SHELLPILE_H */
