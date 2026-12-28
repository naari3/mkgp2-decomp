#ifndef GAME_SINGLETON_ITEMBOXMANAGER_H
#define GAME_SINGLETON_ITEMBOXMANAGER_H

/* The item box manager singleton (g_itemBoxManager, a clItemBoxManager) as
 * its users read it: null when there is no instance. One accessor for
 * all units; in its own header so that only its users carry the inline
 * (see game/MenuInput.h, the same thing for the menu input). */

#include "game/singleton.h"

struct clItemBoxManager;
extern "C" {
extern struct clItemBoxManager *g_itemBoxManager;
}

static inline struct clItemBoxManager *ItemBoxManager_Get(void) {
    return SINGLETON_INSTANCE(g_itemBoxManager);
}

#endif /* GAME_SINGLETON_ITEMBOXMANAGER_H */
