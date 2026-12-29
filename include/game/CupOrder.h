#ifndef GAME_CUPORDER_H
#define GAME_CUPORDER_H

#include "game/GameIds.h"

/* The order the menus list the cups in. A static table of the header: each
 * file that includes it has a copy. */
static const int kCupOrder[8] = {CUP_YI, CUP_MR, CUP_DN, CUP_DK, CUP_WC, CUP_PC, CUP_KP, CUP_RB};

#endif
