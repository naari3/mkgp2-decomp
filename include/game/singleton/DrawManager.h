#ifndef GAME_SINGLETON_DRAWMANAGER_H
#define GAME_SINGLETON_DRAWMANAGER_H

/* The draw manager singleton (g_drawManager, a clDrawManager) as
 * its users read it: null when there is no instance. One accessor for
 * all units; in its own header so that only its users carry the inline
 * (see game/MenuInput.h, the same thing for the menu input). */

#include "game/singleton.h"

struct clDrawManager;
#ifdef __cplusplus
extern "C" {
#endif
extern struct clDrawManager *g_drawManager;
#ifdef __cplusplus
}
#endif

static inline struct clDrawManager *DrawManager_Get(void) {
    return SINGLETON_INSTANCE(g_drawManager);
}

#endif /* GAME_SINGLETON_DRAWMANAGER_H */
