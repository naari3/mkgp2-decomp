#ifndef GAME_MENUINPUTENABLE_H
#define GAME_MENUINPUTENABLE_H

/* Switching the menu input on or off, as the flow steps write it: either
 * way the held and edge bits are dropped. The callers test
 * MenuInput_Get() first. Apart from game/MenuInput.h, which many headers
 * include: a new inline there renumbers the @N names of every unit that
 * reaches it (12-25: the build then links another image although every
 * raw object is the same). */

#include "game/MenuInput.h"

static inline void MenuInput_SetEnabled(unsigned char on) {
    InputState *in = MenuInput_Get();
    in->enabled = on;
    in->held = 0;
    in->edge = 0;
}

#endif /* GAME_MENUINPUTENABLE_H */
