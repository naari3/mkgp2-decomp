#ifndef GAME_MENUINPUT_H
#define GAME_MENUINPUT_H

/* The menu input singleton (g_pInputState, a clMenuInput), as the flow
 * steps and menu scenes read it. Kept in its own header so that only its
 * users carry the inline (an inline in a widely included header renumbers
 * the @N extab names of every unit that includes it). clFlowCard keeps its
 * own GetInput, which copies the pointer to a local first: that form loads
 * it into a different register, so it is a different inline. */

#include "game/types/InputState.h"
#include "game/singleton.h"

#ifdef __cplusplus
extern "C" {
#endif
extern InputState *g_pInputState;
#ifdef __cplusplus
}
#endif

static inline InputState *MenuInput_Get(void) {
    return SINGLETON_INSTANCE(g_pInputState);
}

#endif /* GAME_MENUINPUT_H */
