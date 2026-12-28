#ifndef GAME_CLITEMBOX_H
#define GAME_CLITEMBOX_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/DebrisResponder.h"

/* The three materials the item boxes are drawn in, one pass each
 * (clItemBoxManager::Draw_Inner). */
enum ItemBoxChannel {
    ITEMBOX_CHANNEL_A = 0,
    ITEMBOX_CHANNEL_B = 1,
    ITEMBOX_CHANNEL_DEBRIS = 2
};

extern "C" {

void clItemBoxManager_Bind(int index); /* enum ItemBoxChannel */
void clItemBoxManager_LoadAssets();
void clItemBoxManager_TeardownAssets();
void clItemBoxManager_UnbindCurrent();

}

#endif /* GAME_CLITEMBOX_H */
