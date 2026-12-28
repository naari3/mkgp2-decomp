#ifndef GAME_MENUINPUTENABLE_H
#define GAME_MENUINPUTENABLE_H

/* Switching the menu input on or off, as the flow steps write it: either
 * way the held and edge bits are dropped. The callers test
 * GetInstance() first. */

#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"

static inline void MenuInput_SetEnabled(unsigned char on) {
    clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
    in->enabled = on;
    in->held = 0;
    in->edge = 0;
}

#endif /* GAME_MENUINPUTENABLE_H */
