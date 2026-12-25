#ifndef GAME_SINGLETON_SCREENEFFECT_H
#define GAME_SINGLETON_SCREENEFFECT_H

/* The screen effect (fades and transitions) singleton (g_screenEffect, a clScreenEffect) as
 * its users read it: null when there is no instance. One accessor for
 * all units; in its own header so that only its users carry the inline
 * (see game/MenuInput.h, the same thing for the menu input). */

#include "game/singleton.h"

struct clScreenEffect;
#ifdef __cplusplus
extern "C" {
#endif
extern struct clScreenEffect *g_screenEffect;
#ifdef __cplusplus
}
#endif

static inline struct clScreenEffect *ScreenEffect_Get(void) {
    return SINGLETON_INSTANCE(g_screenEffect);
}

#endif /* GAME_SINGLETON_SCREENEFFECT_H */
