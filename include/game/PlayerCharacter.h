#ifndef GAME_PLAYERCHARACTER_H
#define GAME_PLAYERCHARACTER_H

#include "game/clGame.h"

/* The character the player chose, through an inline getter: the challenge
 * scenes read it ahead of their other constructor arguments. */
static inline int GetChara() { return g_characterId; }

#endif /* GAME_PLAYERCHARACTER_H */
